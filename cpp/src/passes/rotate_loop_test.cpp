// Moves a loop's test from its top to its bottom.
//
// A `for` or `while` loop that tests at the top and ends with a `JMP`
// back to the test,
//
//     L:      <test>          ; ends in Bcc EXIT
//     B:      <body>
//             JMP L
//     EXIT:
//
// gets the test at the bottom, inverted to go back to the body, and is
// entered with a `JMP` to it:
//
//             JMP L           ; only when L is reached by falling in
//     B:      <body>
//     L:      <test>          ; ends in B!cc B
//     EXIT:
//
// When the test is known to pass the first time, the entry `JMP` goes
// too, and the loop is entered at the body. `first_test_states` runs
// the test from the facts `KnownStateAnalysis` (known_state.h) gives on
// the way into `L` from the code in front of it, and `entry_fixup`
// checks that the test writes no memory and reads no volatile byte.
// Each register the test writes, N and Z, and C must also be dead at
// the body or hold the same known value before the test as after it,
// and V must be dead. When C differs and the test leaves a known carry,
// a `CLC` or `SEC` in front of the body sets it, 1 byte in place of the
// entry's 2-byte branch or 3-byte `JMP`. A counted loop's body often
// starts by reading the counter the test left in A, which the code in
// front of the loop has just stored from A, and adds to it with the
// carry the test's `BCC` left clear.
//
// A loop whose test exits to a label other than one right after the
// `JMP L`, such as the top of an outer loop, moves too, with a `JMP
// EXIT` after the bottom test. That `JMP` costs what `JMP L` did, so
// the loop moves only when nothing has to go in front of the body, and
// each pass through it then runs one `JMP` fewer. When nothing else
// jumps to `L`, its label goes, so the end of the body runs straight
// into the test, and a load of the counter right after the body's `DEC`
// of it can go. When `L` is a `keep` loop's start label, the body's
// label takes a name made from it, `L@rot@<n>`, which marks the loop
// for the linker (passes/keep_loops.h).
//
// Eligibility
//
// - `L` is a label earlier in the function than `JMP L`.
// - The instructions from `L` up to the first branch, the test, contain
//   no label, jump, or return, and that branch is a conditional one to
//   EXIT, a label other than `L`.
// - When EXIT isn't right after `JMP L`, nothing goes in front of the
//   body. Either the code before `L` doesn't fall into it, or the test
//   is known to pass the first time and C needs no `CLC` or `SEC`.
// - The backward branch from the end of the test to the body fits in
//   the 8-bit range, with a margin, since `expand_long_branches` would
//   otherwise turn it into a branch around a `JMP`, 3 bytes more.
//
// Other jumps and branches to `L`, such as a `continue`, still go to
// `L`, which moves with the test.
#include "passes/rotate_loop_test.h"

#include <cstddef>
#include <optional>
#include <set>
#include <span>
#include <string>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

#include "errors.h"
#include "passes/asm_aliasing.h"
#include "passes/asm_liveness.h"
#include "passes/keep_loops.h"
#include "passes/known_state.h"
#include "passes/long_branches.h"
#include "sim/assembler.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

using InstrVec = std::vector<ir::Type_instruction>;
using Span = std::span<const ir::Type_instruction>;

// The longest body and test, in bytes, that the backward branch is
// expected to reach. The 6502's branch reaches 128 bytes back, and the
// margin covers long branches that `expand_long_branches` may add
// inside the body.
constexpr int kMaxReach = 112;

std::set<std::string, std::less<>> labels_from(const InstrVec& instrs, std::size_t k) {
  std::set<std::string, std::less<>> out;
  while (k < instrs.size()) {
    const auto* label = as<ir::Label>(instrs[k]);
    if (label == nullptr) {
      break;
    }
    out.insert(label->name);
    ++k;
  }
  return out;
}

std::optional<std::size_t> test_end(const InstrVec& instrs, std::size_t l,
                                    std::size_t j) {
  for (std::size_t k = l + 1; k < j; ++k) {
    const auto& ins = instrs[k];
    if (isa<ir::Branch>(ins)) {
      return k;
    }
    if (isa<ir::Label, ir::Jump, ir::Return, ir::Ret, ir::FunctionPrologue,
            ir::AllocateStack>(ins)) {
      return std::nullopt;
    }
  }
  return std::nullopt;
}

int size_of(const ir::Type_instruction& ins) {
  return isa<ir::Label>(ins) ? 0 : sim::instruction_size(ins);
}

template <class T>
constexpr bool kHasOperandDst = requires(const T& t) {
  requires std::is_same_v<std::remove_cvref_t<decltype(t.dst)>, ir::Type_operand>;
};

const ir::Type_operand* dst_operand(const ir::Type_instruction& ins) {
  return std::visit(
      [](const auto& i) -> const ir::Type_operand* {
        if constexpr (kHasOperandDst<std::remove_cvref_t<decltype(i)>>) {
          return &i.dst;
        } else {
          return nullptr;
        }
      },
      ins);
}

const ir::Type_reg* dst_reg(const ir::Type_instruction& ins) {
  const ir::Type_operand* dst = dst_operand(ins);
  if (dst == nullptr) {
    return nullptr;
  }
  const auto* r = as<ir::Reg>(*dst);
  return r != nullptr ? &r->reg : nullptr;
}

bool has_side_effect(const ir::Type_instruction& ins) {
  if (const auto* mov = as<ir::Mov>(ins)) {
    return mov->is_volatile || !isa<ir::Reg>(mov->dst);
  }
  if (isa<ir::Inc, ir::Dec, ir::ArithmeticShiftLeft, ir::LogicalShiftRight,
          ir::RotateLeft, ir::RotateRight, ir::Add, ir::Sub, ir::And, ir::Or,
          ir::Xor>(ins)) {
    return !isa<ir::Reg>(*dst_operand(ins));
  }
  // A compare carries no volatile bit, and `volatile_void_read_cmp`
  // makes one of a volatile read through a pointer that the program
  // doesn't use, such as the left side of `(void)*p, i < n`.
  if (const auto* cmp = as<ir::Compare>(ins)) {
    return isa<ir::Indirect, ir::IndirectY, ir::IndirectZp, ir::IndirectZpY>(cmp->right);
  }
  return !isa<ir::BitTest, ir::SetCarry, ir::ClearCarry, ir::Branch>(ins);
}

// Returns the states in front of the test, on the way into `L` from the
// code before it, and after the test, when the test's branch out of the
// loop is known not to be taken the first time, or none.
std::optional<std::pair<KnownState, KnownState>> first_test_states(const KnownStateAnalysis& known,
                                                                   std::size_t l, Span test) {
  const KnownState before = l == 0 ? entry_state() : known.after(l - 1);
  if (!before.reached) {
    return std::nullopt;
  }
  KnownState state = before;
  for (std::size_t k = 0; k + 1 < test.size(); ++k) {
    state = known.step(test[k], state);
  }
  const auto& cond = std::get<ir::Branch>(test.back()).cond;
  if (refine(state, cond, true, known.names()).reached) {
    return std::nullopt;
  }
  return std::make_pair(before, refine(state, cond, false, known.names()));
}

// Returns the instructions that go in front of the body when the loop
// can be entered there, skipping the test, or none when it can't.
std::optional<InstrVec> entry_fixup(const InstrVec& instrs, const LabelMap& labels, Span test,
                                    std::size_t body, const KnownState& before,
                                    const KnownState& after) {
  for (const auto& ins : test) {
    if (has_side_effect(ins)) {
      return std::nullopt;
    }
  }
  bool a = false;
  bool x = false;
  bool y = false;
  for (const auto& ins : test) {
    if (const auto* r = dst_reg(ins)) {
      a = a || isa<ir::A>(*r);
      x = x || isa<ir::X>(*r);
      y = y || isa<ir::Y>(*r);
    }
    if (sets_up_y(ins)) {
      y = true;
    }
  }
  const auto same = [&](Locs r) {
    const int i = reg_index(r);
    return before.reg[i] != kUnknownByte && before.reg[i] == after.reg[i];
  };
  if ((a && !same(kLocA) && !a_dead_at(instrs, labels, body)) ||
      (x && !same(kLocX) && !x_dead_at(instrs, labels, body)) ||
      (y && !same(kLocY) && !y_dead_at(instrs, labels, body))) {
    return std::nullopt;
  }
  const bool nz_same =
      before.n >= 0 && before.z >= 0 && before.n == after.n && before.z == after.z;
  if (!nz_same && !flags_dead_at(instrs, labels, body)) {
    return std::nullopt;
  }
  if (!v_dead_at(instrs, labels, body)) {
    return std::nullopt;
  }
  InstrVec out;
  if (!(before.c >= 0 && before.c == after.c) && !c_dead_at(instrs, labels, body)) {
    if (after.c < 0) {
      return std::nullopt;
    }
    if (after.c == 1) {
      out.push_back(ir::SetCarry{});
    } else {
      out.push_back(ir::ClearCarry{});
    }
  }
  return out;
}

std::optional<InstrVec> rotate_one(const InstrVec& instrs, const std::string& fn_name,
                                   int& counter, const AsmContext& ctx) {
  const LabelMap labels(instrs);
  for (std::size_t j = 0; j < instrs.size(); ++j) {
    const auto* jump = as<ir::Jump>(instrs[j]);
    if (jump == nullptr || !jump->reg_args.empty()) {
      continue;
    }
    const long found = labels.find(jump->target);
    if (found < 0 || static_cast<std::size_t>(found) >= j) {
      continue;
    }
    const auto l = static_cast<std::size_t>(found);
    const auto after = labels_from(instrs, j + 1);
    const auto end = test_end(instrs, l, j);
    if (!end) {
      continue;
    }
    const auto& branch = std::get<ir::Branch>(instrs[*end]);
    const bool exits_after = after.contains(branch.target);
    if (!exits_after && branch.target == jump->target) {
      continue;
    }
    const Span test(instrs.data() + l + 1, *end - l);
    const Span body(instrs.data() + *end + 1, j - *end - 1);
    int size = 0;
    for (const auto& ins : test) {
      size += size_of(ins);
    }
    for (const auto& ins : body) {
      size += size_of(ins);
    }
    if (size > kMaxReach) {
      continue;
    }
    std::string body_label;
    InstrVec head;
    if (!body.empty() && isa<ir::Label>(body.front())) {
      body_label = std::get<ir::Label>(body.front()).name;
    } else {
      body_label = "." + fn_name + "@rot@" + std::to_string(counter);
      ++counter;
      head.push_back(ir::Label{.name = body_label});
    }
    const bool falls_in =
        l == 0 || !isa<ir::Jump, ir::Return, ir::Ret>(instrs[l - 1]);
    InstrVec entry;
    if (falls_in) {
      std::optional<InstrVec> fixup;
      const KnownStateAnalysis known(instrs, KnownStateOptions{.ctx = &ctx});
      if (auto states = first_test_states(known, l, test)) {
        fixup = entry_fixup(instrs, labels, test, *end + 1, states->first, states->second);
      }
      if (fixup) {
        entry = std::move(*fixup);
      } else {
        entry.push_back(ir::Jump{.target = jump->target});
      }
    }
    if (!exits_after && !entry.empty()) {
      continue;
    }
    InstrVec out;
    out.reserve(instrs.size() + 2);
    out.insert(out.end(), instrs.begin(), instrs.begin() + static_cast<std::ptrdiff_t>(l));
    out.insert(out.end(), entry.begin(), entry.end());
    out.insert(out.end(), head.begin(), head.end());
    out.insert(out.end(), body.begin(), body.end());
    out.push_back(instrs[l]);
    out.insert(out.end(), test.begin(), test.end() - 1);
    out.push_back(ir::Branch{.cond = long_branches::invert(branch.cond), .target = body_label});
    if (!exits_after) {
      out.push_back(ir::Jump{.target = branch.target});
    }
    out.insert(out.end(), instrs.begin() + static_cast<std::ptrdiff_t>(j + 1),
               instrs.end());
    const std::string target = jump->target;
    bool referenced = false;
    for (const auto& i : out) {
      if (const auto* jj = as<ir::Jump>(i); jj != nullptr && jj->target == target) {
        referenced = true;
        break;
      }
      if (const auto* bb = as<ir::Branch>(i); bb != nullptr && bb->target == target) {
        referenced = true;
        break;
      }
    }
    if (!referenced) {
      InstrVec kept;
      kept.reserve(out.size());
      for (auto& i : out) {
        const auto* label = as<ir::Label>(i);
        if (label != nullptr && label->name == target) {
          continue;
        }
        kept.push_back(std::move(i));
      }
      out = std::move(kept);
      if (keep_loops::anchor_loop(target) && !keep_loops::anchor_loop(body_label)) {
        const std::string renamed = target + "@rot@" + std::to_string(counter);
        ++counter;
        for (auto& i : out) {
          if (auto* label = std::get_if<ir::Label>(&i); label && label->name == body_label) {
            label->name = renamed;
          } else if (auto* jj = std::get_if<ir::Jump>(&i); jj && jj->target == body_label) {
            jj->target = renamed;
          } else if (auto* bb = std::get_if<ir::Branch>(&i); bb && bb->target == body_label) {
            bb->target = renamed;
          } else if (auto* table = std::get_if<ir::JumpTable>(&i)) {
            for (auto& t : table->targets) {
              if (t == body_label) t = renamed;
            }
          }
        }
      }
    }
    return out;
  }
  return std::nullopt;
}

}  // namespace

asm_ast::Program apply_rotate_loop_test(asm_ast::Program prog, const AsmContext& outer) {
  const AsmContext ctx = outer.with_pointer_proof(unreachable_by_pointer(prog));
  int counter = 0;
  for (auto& tl : prog.top_level) {
    auto* fn = as<ir::Function>(tl);
    if (fn == nullptr) {
      continue;
    }
    // The `JMP` to an exit elsewhere can lead to another rotation, so
    // more rotations than the function has instructions throw.
    const std::size_t cap = fn->instructions.size();
    std::size_t rotations = 0;
    while (auto rotated = rotate_one(fn->instructions, fn->name, counter, ctx)) {
      fn->instructions = std::move(*rotated);
      if (++rotations > cap) {
        throw InternalError("rotate_loop_test doesn't settle in `" + fn->name + "`");
      }
    }
  }
  return prog;
}

}  // namespace c6502::passes
