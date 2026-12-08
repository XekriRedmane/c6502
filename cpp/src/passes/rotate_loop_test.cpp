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
// too, and the loop is entered at the body. `entry_state` evaluates
// the test on the constants that the straight-line code in front of the
// loop leaves in the registers and in memory, and `entry_fixup` checks
// that the test writes no memory and reads no volatile byte. Each
// register the test writes, N and Z, and C must also be dead at the
// body or hold the same known value before the test as after it, and
// V, which the evaluation doesn't follow, must be dead. When C differs
// and the test leaves a known carry, a `CLC` or `SEC` in front of the
// body sets it, 1 byte in place of the entry's 2-byte branch or 3-byte
// `JMP`. A counted loop's body often starts by
// reading the counter the test left in A, which the code in front of
// the loop has just stored from A, and adds to it with the carry the
// test's `BCC` left clear.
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
  return !isa<ir::Compare, ir::BitTest, ir::SetCarry, ir::ClearCarry, ir::Branch>(ins);
}

int reg_index(const ir::Type_operand& op) {
  const auto* r = as<ir::Reg>(op);
  if (r == nullptr) {
    return -1;
  }
  return static_cast<int>(ir::kind(r->reg));
}

bool is_memory(const ir::Type_operand& op) { return isa<ir::Data, ir::ZP>(op); }

class State {
 public:
  explicit State(const AsmContext& ctx) : ctx_(ctx) {}

  void step(const ir::Type_instruction& ins) {
    if (sets_up_y(ins)) {
      regs_[static_cast<int>(ir::Kind_reg::Y)].reset();
    }
    switch (ir::kind(ins)) {
      case ir::Kind_instruction::Mov: {
        const auto& mov = std::get<ir::Mov>(ins);
        if (mov.is_volatile) {
          forget();
          return;
        }
        const auto v = value(mov.src);
        const int src_reg = reg_index(mov.src);
        const int dst_reg = reg_index(mov.dst);
        if (src_reg < 0 && dst_reg < 0) {
          regs_[static_cast<int>(ir::Kind_reg::A)] = v;
        }
        write(mov.dst, v);
        if (!(src_reg >= 0 && dst_reg < 0)) {
          set_nz(v);
        }
        return;
      }
      case ir::Kind_instruction::Compare: {
        const auto& cmp = std::get<ir::Compare>(ins);
        const auto a = value(cmp.left);
        const auto b = value(cmp.right);
        if (!a || !b) {
          n_.reset();
          z_.reset();
          c_.reset();
        } else {
          c_ = *a >= *b;
          z_ = *a == *b;
          n_ = ((*a - *b) & 0x80) != 0;
        }
        return;
      }
      case ir::Kind_instruction::Inc:
      case ir::Kind_instruction::Dec: {
        const bool inc = isa<ir::Inc>(ins);
        const auto& dst = inc ? std::get<ir::Inc>(ins).dst : std::get<ir::Dec>(ins).dst;
        auto v = value(dst);
        if (v) {
          v = (*v + (inc ? 1 : -1)) & 0xFF;
        }
        write(dst, v);
        set_nz(v);
        return;
      }
      case ir::Kind_instruction::And:
      case ir::Kind_instruction::Or: {
        const bool is_and = isa<ir::And>(ins);
        const auto& src = is_and ? std::get<ir::And>(ins).src : std::get<ir::Or>(ins).src;
        const auto& dst = is_and ? std::get<ir::And>(ins).dst : std::get<ir::Or>(ins).dst;
        logic(dst, value(src), value(dst), is_and ? '&' : '|');
        return;
      }
      case ir::Kind_instruction::Xor: {
        const auto& x = std::get<ir::Xor>(ins);
        logic(x.dst, value(x.src1), value(x.src2), '^');
        return;
      }
      case ir::Kind_instruction::SetCarry:
        c_ = true;
        return;
      case ir::Kind_instruction::ClearCarry:
        c_ = false;
        return;
      case ir::Kind_instruction::Label:
        return;
      default:
        forget();
        return;
    }
  }

  std::optional<int> reg(ir::Kind_reg r) const { return regs_[static_cast<int>(r)]; }
  std::optional<bool> n() const { return n_; }
  std::optional<bool> z() const { return z_; }
  std::optional<bool> c() const { return c_; }

  std::optional<bool> branch_taken(const ir::Type_condition& cond) const {
    std::optional<bool> flag;
    bool want = true;
    switch (ir::kind(cond)) {
      case ir::Kind_condition::EQ:
        flag = z_;
        break;
      case ir::Kind_condition::NE:
        flag = z_;
        want = false;
        break;
      case ir::Kind_condition::CS:
        flag = c_;
        break;
      case ir::Kind_condition::CC:
        flag = c_;
        want = false;
        break;
      case ir::Kind_condition::MI:
        flag = n_;
        break;
      case ir::Kind_condition::PL:
        flag = n_;
        want = false;
        break;
      default:
        return std::nullopt;
    }
    if (!flag) {
      return std::nullopt;
    }
    return *flag == want;
  }

 private:
  std::optional<int> value(const ir::Type_operand& op) const {
    if (const auto* imm = as<ir::Imm>(op)) {
      return static_cast<int>(asdl::floor_mod(imm->value, 256));
    }
    const int r = reg_index(op);
    if (r >= 0) {
      return regs_[r];
    }
    if (is_memory(op)) {
      for (const auto& [cell, v] : mem_) {
        if (cell == op) {
          return v;
        }
      }
    }
    return std::nullopt;
  }

  // Writes `a op b` to `dst` (A, since `AND`, `ORA`, and `EOR` leave
  // their result there) and sets N and Z from it.
  void logic(const ir::Type_operand& dst, std::optional<int> a, std::optional<int> b,
             char op) {
    std::optional<int> v;
    if (a && b) {
      v = op == '&' ? (*a & *b) : op == '|' ? (*a | *b) : (*a ^ *b);
    }
    write(dst, v);
    set_nz(v);
  }

  void set_nz(std::optional<int> v) {
    if (!v) {
      n_.reset();
      z_.reset();
      return;
    }
    n_ = (*v & 0x80) != 0;
    z_ = *v == 0;
  }

  void write(const ir::Type_operand& op, std::optional<int> v) {
    const int r = reg_index(op);
    if (r >= 0) {
      regs_[r] = v;
      return;
    }
    if (is_memory(op)) {
      std::vector<std::pair<ir::Type_operand, int>> kept;
      for (auto& entry : mem_) {
        if (!may_alias(entry.first, op, ctx_)) {
          kept.push_back(std::move(entry));
        }
      }
      mem_ = std::move(kept);
      if (v) {
        mem_.emplace_back(op, *v);
      }
      return;
    }
    mem_.clear();
  }

  void forget() {
    for (auto& r : regs_) {
      r.reset();
    }
    mem_.clear();
    n_.reset();
    z_.reset();
    c_.reset();
  }

  const AsmContext& ctx_;
  std::optional<int> regs_[3];
  std::vector<std::pair<ir::Type_operand, int>> mem_;
  std::optional<bool> n_;
  std::optional<bool> z_;
  std::optional<bool> c_;
};

// Returns the states in front of the test and after it, when the
// test's branch out of the loop is known not to be taken the first
// time, or none.
std::optional<std::pair<State, State>> entry_state(const InstrVec& instrs, std::size_t l,
                                                   Span test, const AsmContext& ctx) {
  std::size_t start = l;
  while (start > 0 && !isa<ir::Label, ir::Jump, ir::Branch, ir::Return, ir::Ret>(
                          instrs[start - 1])) {
    --start;
  }
  State state(ctx);
  for (std::size_t k = start; k < l; ++k) {
    state.step(instrs[k]);
  }
  State before = state;
  for (std::size_t k = 0; k + 1 < test.size(); ++k) {
    state.step(test[k]);
  }
  const auto taken = state.branch_taken(std::get<ir::Branch>(test.back()).cond);
  if (!taken.has_value() || *taken) {
    return std::nullopt;
  }
  return std::make_pair(std::move(before), std::move(state));
}

// Returns the instructions that go in front of the body when the loop
// can be entered there, skipping the test, or none when it can't.
std::optional<InstrVec> entry_fixup(const InstrVec& instrs, const LabelMap& labels, Span test,
                                    std::size_t body, const State& before,
                                    const State& after) {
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
  const auto same = [&](ir::Kind_reg r) {
    return before.reg(r).has_value() && before.reg(r) == after.reg(r);
  };
  if ((a && !same(ir::Kind_reg::A) && !a_dead_at(instrs, labels, body)) ||
      (x && !same(ir::Kind_reg::X) && !x_dead_at(instrs, labels, body)) ||
      (y && !same(ir::Kind_reg::Y) && !y_dead_at(instrs, labels, body))) {
    return std::nullopt;
  }
  const bool nz_same = before.n().has_value() && before.z().has_value() &&
                       before.n() == after.n() && before.z() == after.z();
  if (!nz_same && !flags_dead_at(instrs, labels, body)) {
    return std::nullopt;
  }
  if (!v_dead_at(instrs, labels, body)) {
    return std::nullopt;
  }
  InstrVec out;
  if (!(before.c().has_value() && before.c() == after.c()) &&
      !c_dead_at(instrs, labels, body)) {
    if (!after.c().has_value()) {
      return std::nullopt;
    }
    if (*after.c()) {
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
      if (auto states = entry_state(instrs, l, test, ctx)) {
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
      // The start label of a `keep` loop is how the compiler finds the
      // loop again, so the body's label, now the loop's head, takes a
      // name made from it (passes/keep_loops.h).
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

asm_ast::Program apply_rotate_loop_test(asm_ast::Program prog, const AsmContext& ctx) {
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
