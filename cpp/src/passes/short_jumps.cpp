// Makes jumps shorter once branches have their final reach: a jump to a
// stub that only jumps to another function goes there itself, the stub
// goes, and a `JMP` where a flag's value is known becomes a branch on
// that flag when its label is in reach.
//
// - A `JMP .L`, with no register arguments, where the first instruction
//   at `.L` and the labels with it is a `JMP f` to a name outside the
//   function (a tail call) with none either, becomes `JMP f`. So does
//   an entry `.L` of a jump table.
// - A `JMP .L` where the first instruction at `.L` is a return that
//   `asm_to_asm2` writes as a lone `RTS` becomes that return.
// - A label that no branch, jump, jump table, or operand names any
//   more, after an instruction that doesn't fall through, goes, and so
//   does the code after it up to the next label.
// - A `JMP .L` to a label in the function, where every path to it
//   leaves one of N, Z, C, or V with a known value, becomes the branch
//   that the value makes go, when the branch reaches `.L` with a margin
//   of a byte each way. A load of a constant sets N and Z, `CLC` and
//   `SEC` set C, a conditional branch gives its flag on each of its
//   two ways, and stores keep them (`known_states`). The displacements
//   come from the code as it stands, and every rewrite here only
//   removes bytes, so a branch that reaches its label still does after
//   the others.
// - `Bxx .L; RTS; .L:` becomes `B!xx` to another return of the same
//   kind in reach, which gets a label when it has none. The branch
//   changes no register, flag, or memory, so the other return runs
//   from the state the dropped one would have.
// - `Bxx .L1; B!xx .L2; .L1:` becomes `B!xx .L2`.
// - `STA n; JMP .L` into a loop's test `.L: LDA n; Bxx .T`, with `.T`
//   right after the `JMP` and N and Z from A, becomes `B!xx` to the
//   instruction after the test (`jumps_into_tests`).
//
// The rewrite reads flags that instructions before the `JMP` set, which
// the code generator doesn't otherwise do (cpp/src/passes/CLAUDE.md).
// The passes after this one move code into other functions whole, and
// a `JSR` and an `RTS` leave the flags, so those passes keep the flags
// the branch reads. They can make `apply_y_peephole` keep an `LDY #k`
// it would have dropped, though, so after an `LDY` that the text may
// drop, a flag counts as known only when it already holds what the
// `LDY` sets (`nz_after`). A call counts as forgetting every flag, so no
// branch reads the N and Z of a call whose callee promises them
// (nz_return.h). The promise's check takes a branch to fall through as
// well as to go. When the branches that the flags allow make the check
// fail, a `JMP` becomes a branch only where that extra way leaves the
// check's states as they were (`keeps_nz_walks`).
#include "passes/short_jumps.h"

#include <algorithm>
#include <cstddef>
#include <optional>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>

#include "passes/asm_liveness.h"
#include "passes/asm_operands.h"
#include "passes/long_branches.h"
#include "passes/nz_return.h"
#include "sim/assembler.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

using Instructions = std::vector<ir::Type_instruction>;

bool is_terminator(const ir::Type_instruction& ins) {
  return isa<ir::Jump, ir::Return, ir::Ret, ir::JumpTable>(ins);
}

// Returns whether `ins` is a return that `asm_to_asm2` writes as a lone
// `RTS`.
bool bare_return(const ir::Type_instruction& ins) {
  if (isa<ir::Return>(ins)) {
    return true;
  }
  const auto* ret = as<ir::Ret>(ins);
  return ret != nullptr && ret->arg_bytes + ret->local_bytes == 0;
}

// Returns whether `a` and `b` are returns whose code is the same, so that
// either one does what the other does from the same state.
bool same_return(const ir::Type_instruction& a, const ir::Type_instruction& b) {
  if (bare_return(a) && bare_return(b)) {
    return true;
  }
  return isa<ir::Ret>(a) && a == b;
}

// Returns the first instruction at the label `name` that isn't a label,
// or null.
const ir::Type_instruction* first_at(const Instructions& instrs, const LabelMap& labels,
                                     const std::string& name) {
  const long found = labels.find(name);
  if (found < 0) {
    return nullptr;
  }
  std::size_t k = static_cast<std::size_t>(found);
  while (k < instrs.size() && isa<ir::Label>(instrs[k])) {
    k += 1;
  }
  return k < instrs.size() ? &instrs[k] : nullptr;
}

std::optional<std::string> tail_call_at(const Instructions& instrs, const LabelMap& labels,
                                        const std::string& name) {
  const ir::Type_instruction* at = first_at(instrs, labels, name);
  const auto* jump = at != nullptr ? as<ir::Jump>(*at) : nullptr;
  if (jump != nullptr && jump->reg_args.empty() && !jump->target.starts_with(".")) {
    return jump->target;
  }
  return std::nullopt;
}

Instructions thread_to_tail_calls(const Instructions& instrs) {
  const LabelMap labels(instrs);
  Instructions out;
  out.reserve(instrs.size());
  for (const auto& ins : instrs) {
    if (const auto* jump = as<ir::Jump>(ins)) {
      if (jump->reg_args.empty() && jump->target.starts_with(".")) {
        if (auto f = tail_call_at(instrs, labels, jump->target)) {
          out.push_back(ir::Jump{.target = std::move(*f)});
          continue;
        }
        const ir::Type_instruction* at = first_at(instrs, labels, jump->target);
        if (at != nullptr && bare_return(*at)) {
          out.push_back(*at);
          continue;
        }
      }
    } else if (const auto* table = as<ir::JumpTable>(ins)) {
      ir::JumpTable copy = *table;
      // A label target of a table with a `return_to` either starts
      // with the pops of the pushed address, so it is never a tail
      // call, or keeps the address (`apply_jump_table_returns`), and
      // then the function its `JMP` names returns to `return_to`, as
      // it does when the table names the function.
      for (auto& t : copy.targets) {
        if (auto f = tail_call_at(instrs, labels, t)) {
          t = std::move(*f);
        }
      }
      if (copy.return_to) {
        if (auto f = tail_call_at(instrs, labels, *copy.return_to)) {
          copy.return_to = std::move(*f);
        }
      }
      out.push_back(std::move(copy));
      continue;
    }
    out.push_back(ins);
  }
  return out;
}

std::unordered_set<std::string> referenced(const Instructions& instrs) {
  std::unordered_set<std::string> out;
  for (const auto& ins : instrs) {
    if (const auto* jump = as<ir::Jump>(ins)) {
      out.insert(jump->target);
    } else if (const auto* branch = as<ir::Branch>(ins)) {
      out.insert(branch->target);
    } else if (const auto* table = as<ir::JumpTable>(ins)) {
      for (auto& name : table_labels(*table)) {
        out.insert(std::move(name));
      }
    }
    const auto add_name = [&](const ir::Type_operand& op) {
      std::visit(
          [&](const auto& o) {
            if constexpr (requires { o.name; }) {
              out.insert(o.name);
            }
          },
          op);
    };
    if (isa<ir::Phi>(ins)) {
      for_each_operand<false>(ins, add_name);
    } else {
      for_each_operand<true>(ins, add_name);
    }
  }
  return out;
}

Instructions drop_dead_stubs(Instructions instrs) {
  const auto used = referenced(instrs);
  Instructions out;
  out.reserve(instrs.size());
  bool dropping = false;
  for (auto& ins : instrs) {
    if (const auto* label = as<ir::Label>(ins)) {
      const bool dead = !used.contains(label->name) && !out.empty() &&
                        (dropping || is_terminator(out.back()));
      if (dead) {
        dropping = true;
        continue;
      }
      dropping = false;
    }
    if (dropping) {
      continue;
    }
    out.push_back(std::move(ins));
  }
  return out;
}

// `apply_y_peephole` holds no value of Y, as after a `JSR` or a `TAY`,
// or at a label that two ways reach with different values.
struct YFree {
  bool operator==(const YFree&) const = default;
};

// `apply_y_peephole` may hold a value of Y that `known_states` doesn't
// follow, as after the `LDY #off` of an operand's setup.
struct YOpaque {
  bool operator==(const YOpaque&) const = default;
};

// What `apply_y_peephole` has recorded of Y in the emitted text, as a
// value from 0 to 255, `YFree`, or `YOpaque`. `apply_y_peephole` drops
// an `LDY #k` only when the record holds k.
using YRecord = std::variant<int, YFree, YOpaque>;

// What the flags N, Z, C, and V hold before an instruction, each empty
// when it isn't known, and what `apply_y_peephole` has recorded of Y
// there.
struct Known {
  std::optional<bool> n;
  std::optional<bool> z;
  std::optional<bool> c;
  std::optional<bool> v;
  YRecord y = YFree{};
  bool operator==(const Known&) const = default;
};

// Returns the meet of two ways into a label. The result's Y is what the
// ways carry, which `y_at_label` turns into what `apply_y_peephole`
// records at the label. `apply_y_peephole` has no value of Y at a label
// when a way into it has none, or when two ways carry different values.
Known meet(const Known& a, const Known& b) {
  const auto same = [](const std::optional<bool>& p, const std::optional<bool>& q) {
    return p == q ? p : std::nullopt;
  };
  YRecord y = YOpaque{};
  if (std::holds_alternative<YFree>(a.y) || std::holds_alternative<YFree>(b.y) ||
      (std::holds_alternative<int>(a.y) && std::holds_alternative<int>(b.y) && a.y != b.y)) {
    y = YFree{};
  } else if (a.y == b.y) {
    y = a.y;
  }
  return Known{.n = same(a.n, b.n),
               .z = same(a.z, b.z),
               .c = same(a.c, b.c),
               .v = same(a.v, b.v),
               .y = y};
}

// Returns what `apply_y_peephole` has recorded of Y at a label whose
// ways carry `ways`. When every way carries one value, the record holds
// it only if `apply_y_peephole` follows Y into the label, which depends
// on the final text. This pass and the ones after it can still add a
// way, such as the fall through of a `JMP` that this pass turns into a
// branch, so the record is `YOpaque`.
YRecord y_at_label(const YRecord& ways) {
  return std::holds_alternative<int>(ways) ? YRecord{YOpaque{}} : ways;
}

// Returns the flag that `cond` tests, and the value that makes the
// branch go.
std::pair<std::optional<bool> Known::*, bool> tested(const ir::Type_condition& cond) {
  switch (ir::kind(cond)) {
    case ir::Kind_condition::EQ:
      return {&Known::z, true};
    case ir::Kind_condition::NE:
      return {&Known::z, false};
    case ir::Kind_condition::CS:
      return {&Known::c, true};
    case ir::Kind_condition::CC:
      return {&Known::c, false};
    case ir::Kind_condition::MI:
      return {&Known::n, true};
    case ir::Kind_condition::PL:
      return {&Known::n, false};
    case ir::Kind_condition::VS:
      return {&Known::v, true};
    case ir::Kind_condition::VC:
      return {&Known::v, false};
  }
  return {&Known::z, true};
}

bool plain_operand(const ir::Type_operand& op) {
  return isa<ir::Reg, ir::Data, ir::ZP, ir::IndexedData>(op);
}

// Returns the byte that `ins` loads when it is a `Mov` of an immediate,
// and the `Mov`'s destination, or none for any other instruction.
std::optional<std::pair<int, const ir::Type_operand*>> immediate_load(
    const ir::Type_instruction& ins) {
  const auto* mov = as<ir::Mov>(ins);
  const ir::Imm* imm = mov != nullptr ? as<ir::Imm>(mov->src) : nullptr;
  if (imm == nullptr) {
    return std::nullopt;
  }
  return std::make_pair(static_cast<int>(asdl::floor_mod(imm->value, 256)), &mov->dst);
}

// Returns the operand that `ins` increments or decrements, or none.
const ir::Type_operand* step_operand(const ir::Type_instruction& ins) {
  if (const auto* inc = as<ir::Inc>(ins)) {
    return &inc->dst;
  }
  if (const auto* dec = as<ir::Dec>(ins)) {
    return &dec->dst;
  }
  return nullptr;
}

// Returns whether `ins` increments or decrements a plain operand. Such a
// step is written with `INC`, `DEC`, or a register's step, which leave C
// and V. A step of any other operand may be written with an `ADC` or a
// `SBC`.
bool plain_step(const ir::Type_instruction& ins) {
  const ir::Type_operand* dst = step_operand(ins);
  return dst != nullptr && plain_operand(*dst);
}

// Returns whether `ins` shifts or rotates a plain operand.
bool plain_shift(const ir::Type_instruction& ins) {
  bool out = false;
  std::visit(
      [&](const auto& i) {
        using T = std::remove_cvref_t<decltype(i)>;
        if constexpr (std::is_same_v<T, ir::ArithmeticShiftLeft> ||
                      std::is_same_v<T, ir::LogicalShiftRight> ||
                      std::is_same_v<T, ir::RotateLeft> || std::is_same_v<T, ir::RotateRight>) {
          out = plain_operand(i.dst);
        }
      },
      ins);
  return out;
}

// Returns N and Z after `ins`, given `k` before it.
std::pair<std::optional<bool>, std::optional<bool>> nz_after(const Known& k,
                                                             const ir::Type_instruction& ins) {
  std::optional<int> loaded;
  bool keep = false;
  if (const auto load = immediate_load(ins)) {
    const auto [value, dst] = *load;
    if (is_reg_y(*dst)) {
      // `apply_y_peephole` drops the `LDY` when its record of Y holds
      // `value`, and otherwise writes an `LDY`, `INY`, or `DEY` that
      // sets N and Z from `value`. `outline_runs` and `shared_tails`
      // run after this pass and move code into a function of its own,
      // and `outline_runs` calls it with a `JSR`. `apply_y_peephole` has
      // no value of Y at the start of that function or after the `JSR`,
      // so the text can keep an `LDY` that this walk records as
      // dropped. When the record is `YOpaque` or holds `value`, the
      // text may keep or drop the `LDY`, so N or Z is known after it
      // only when it already holds what the `LDY` sets.
      const int* recorded = std::get_if<int>(&k.y);
      if (!std::holds_alternative<YOpaque>(k.y) && (recorded == nullptr || *recorded != value)) {
        loaded = value;
      } else {
        const bool n = (value & 0x80) != 0;
        const bool z = value == 0;
        return {k.n == n ? k.n : std::nullopt, k.z == z ? k.z : std::nullopt};
      }
    } else if (isa<ir::Reg, ir::Data, ir::ZP>(*dst)) {
      // A constant goes into A or X as `LDA #k` or `LDX #k`, and into
      // memory as `LDA #k; STA m`.
      loaded = value;
    } else {
      keep = !sets_flags(ins);
    }
  } else if (isa<ir::Mov>(ins)) {
    keep = !sets_flags(ins);
  } else {
    keep = isa<ir::SetCarry, ir::ClearCarry>(ins);
  }
  if (loaded) {
    return {(*loaded & 0x80) != 0, *loaded == 0};
  }
  if (keep) {
    return {k.n, k.z};
  }
  return {std::nullopt, std::nullopt};
}

// Returns C after `ins`, given `c` before it.
std::optional<bool> c_after(std::optional<bool> c, const ir::Type_instruction& ins) {
  if (isa<ir::SetCarry>(ins)) {
    return true;
  }
  if (isa<ir::ClearCarry>(ins)) {
    return false;
  }
  if (plain_step(ins) || isa<ir::Mov, ir::And, ir::Or, ir::Xor, ir::BitTest, ir::Push,
                             ir::Pop>(ins)) {
    return c;
  }
  return std::nullopt;
}

// Returns V after `ins`, given `v` before it. Only `ADC`, `SBC`, `BIT`,
// `CLV`, and code that calls out change V.
std::optional<bool> v_after(std::optional<bool> v, const ir::Type_instruction& ins) {
  if (plain_step(ins) || plain_shift(ins) ||
      isa<ir::Mov, ir::And, ir::Or, ir::Xor, ir::Compare, ir::SetCarry, ir::ClearCarry,
          ir::Push, ir::Pop>(ins)) {
    return v;
  }
  return std::nullopt;
}

// Returns what `apply_y_peephole` has recorded of Y after `ins`, given
// `y` before it. An instruction that the walk doesn't list as leaving Y
// alone may emit an `LDY #k` of its own.
YRecord y_after(const YRecord& y, const ir::Type_instruction& ins) {
  if (const auto load = immediate_load(ins); load && is_reg_y(*load->second)) {
    return load->first;
  }
  if (const ir::Type_operand* dst = step_operand(ins); dst != nullptr && is_reg_y(*dst)) {
    if (const int* recorded = std::get_if<int>(&y)) {
      return (*recorded + (isa<ir::Inc>(ins) ? 1 : 255)) & 0xFF;
    }
    return y;
  }
  if (sets_up_y(ins)) {
    return YOpaque{};
  }
  if (isa<ir::Call>(ins)) {
    return YFree{};
  }
  if (const auto* mov = as<ir::Mov>(ins)) {
    // `TAY`, `TXA; TAY`, `LDY m`, and `LDY #<name` leave
    // `apply_y_peephole` with no value of Y.
    return is_reg_y(mov->dst) ? YRecord{YFree{}} : y;
  }
  if (kills_y(ins)) {
    return YOpaque{};
  }
  if (isa<ir::And, ir::Or, ir::Xor, ir::Compare, ir::BitTest, ir::Add, ir::Sub, ir::Inc,
          ir::Dec, ir::ArithmeticShiftLeft, ir::LogicalShiftRight, ir::RotateLeft,
          ir::RotateRight, ir::SetCarry, ir::ClearCarry, ir::Push, ir::Pop, ir::Branch>(ins)) {
    return y;
  }
  return YOpaque{};
}

// Returns what the flags and Y hold after `ins`, given `k` before it.
// Only the instructions whose effect on a flag is certain keep it or
// give it a value, and every other one forgets it.
Known after(const Known& k, const ir::Type_instruction& ins) {
  const auto [n, z] = nz_after(k, ins);
  return Known{.n = n,
               .z = z,
               .c = c_after(k.c, ins),
               .v = v_after(k.v, ins),
               .y = y_after(k.y, ins)};
}

// Returns, for each instruction, what the flags and Y hold before it,
// or none where no path reaches it. A label's state is the meet of the
// paths into it, which are the fall-through and the branches and jumps
// that name it. A label that a jump table or an operand names is
// reached from elsewhere, so nothing is known there. The states only
// go down, so the walk ends.
std::vector<std::optional<Known>> known_states(const Instructions& instrs) {
  std::unordered_map<std::string, std::optional<Known>> at;
  for (const auto& ins : instrs) {
    if (const auto* label = as<ir::Label>(ins)) {
      at.emplace(label->name, std::nullopt);
    }
  }
  const auto pin = [&](const std::string& name) {
    if (auto it = at.find(name); it != at.end()) {
      it->second = Known{};
    }
  };
  for (const auto& ins : instrs) {
    if (const auto* table = as<ir::JumpTable>(ins)) {
      for (const auto& name : table_labels(*table)) {
        pin(name);
      }
    }
    const auto name_of = [&](const ir::Type_operand& op) {
      std::visit(
          [&](const auto& o) {
            if constexpr (requires { o.name; }) {
              pin(o.name);
            }
          },
          op);
    };
    for_each_operand<true>(ins, name_of);
  }
  const auto flow = [&](const std::string& name, const Known& k) {
    auto it = at.find(name);
    if (it == at.end()) {
      return false;
    }
    const std::optional<Known> next = it->second ? meet(*it->second, k) : k;
    if (next == it->second) {
      return false;
    }
    it->second = next;
    return true;
  };
  std::vector<std::optional<Known>> before(instrs.size());
  bool changed = true;
  while (changed) {
    changed = false;
    std::optional<Known> cur = Known{};
    for (std::size_t k = 0; k < instrs.size(); ++k) {
      const auto& ins = instrs[k];
      if (const auto* label = as<ir::Label>(ins)) {
        if (cur) {
          changed = flow(label->name, *cur) || changed;
        }
        cur = at.at(label->name);
        if (cur) {
          cur->y = y_at_label(cur->y);
        }
        before[k] = cur;
        continue;
      }
      before[k] = cur;
      if (!cur) {
        continue;
      }
      if (const auto* branch = as<ir::Branch>(ins)) {
        const auto [flag, value] = tested(branch->cond);
        Known taken = *cur;
        taken.*flag = value;
        changed = flow(branch->target, taken) || changed;
        (*cur).*flag = !value;
      } else if (const auto* jump = as<ir::Jump>(ins)) {
        changed = flow(jump->target, *cur) || changed;
        cur.reset();
      } else if (isa<ir::Return, ir::Ret, ir::JumpTable>(ins)) {
        cur.reset();
      } else {
        cur = after(*cur, ins);
      }
    }
  }
  return before;
}

// Returns the branch that always goes where a `JMP` does when `k` holds
// before it, or none.
std::optional<ir::Type_condition> always_taken(const Known& k) {
  if (k.z) {
    return *k.z ? ir::Type_condition{ir::EQ{}} : ir::Type_condition{ir::NE{}};
  }
  if (k.n) {
    return *k.n ? ir::Type_condition{ir::MI{}} : ir::Type_condition{ir::PL{}};
  }
  if (k.c) {
    return *k.c ? ir::Type_condition{ir::CS{}} : ir::Type_condition{ir::CC{}};
  }
  if (k.v) {
    return *k.v ? ir::Type_condition{ir::VS{}} : ir::Type_condition{ir::VC{}};
  }
  return std::nullopt;
}

// Returns whether a branch in place of the `JMP` at `k` leaves both
// walks of `check_nz_returns` as they were. Those walks take a branch
// to fall through as well, so the branch adds a way into the
// instruction after it that no run takes. A way that brings N and Z
// from A leaves the state of an instruction the walk reaches as it was,
// and so does any way into an instruction that already has them from
// something else. An instruction the walk doesn't reach must stay
// unreached, because its code was never checked, and a `Ret` whose
// frame teardown doesn't end with `PLA` or a tail call of a function
// without the promise there would make `check_nz_returns` throw.
bool keeps_nz_walks(const NzStates& nz, std::size_t k) {
  if (k + 1 >= nz.size()) {
    return true;
  }
  for (std::size_t entry = 0; entry < 2; ++entry) {
    const std::optional<bool>& here = nz[k][entry];
    const std::optional<bool>& next = nz[k + 1][entry];
    if (here.has_value() && !(next.has_value() && (*here || !*next))) {
      return false;
    }
  }
  return true;
}

Instructions known_flag_jumps_to_branches(Instructions instrs, const NzStates* nz) {
  std::unordered_map<std::string, long> labels;
  std::vector<long> addrs;
  addrs.reserve(instrs.size());
  long addr = 0;
  for (const auto& ins : instrs) {
    addrs.push_back(addr);
    if (const auto* label = as<ir::Label>(ins)) {
      labels[label->name] = addr;
    } else {
      addr += sim::instruction_size(ins);
    }
  }
  const std::vector<std::optional<Known>> before = known_states(instrs);
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    const auto* jump = as<ir::Jump>(instrs[k]);
    if (!(jump != nullptr && jump->reg_args.empty() && labels.contains(jump->target) &&
          before[k])) {
      continue;
    }
    const std::optional<ir::Type_condition> cond = always_taken(*before[k]);
    if (!cond || (nz != nullptr && !keeps_nz_walks(*nz, k))) {
      continue;
    }
    const long disp = labels.at(jump->target) - (addrs[k] + 2);
    if (disp < -127 || disp > 126) {
      continue;
    }
    instrs[k] = ir::Branch{.cond = *cond, .target = jump->target};
  }
  return instrs;
}

// Returns whether `ins` sets N and Z from the value it leaves in A: a
// load into A or an operation on A. A load's operand may be written
// with an `LDY #off` first, which the load's own flags then replace.
bool sets_nz_from_a(const ir::Type_instruction& ins) {
  using K = ir::Kind_instruction;
  switch (ir::kind(ins)) {
    case K::Mov: {
      const auto& m = std::get<ir::Mov>(ins);
      return is_reg_a(m.dst) && !is_reg_a(m.src);
    }
    case K::Pop:
      return is_reg_a(std::get<ir::Pop>(ins).dst);
    case K::Xor:
      return is_reg_a(std::get<ir::Xor>(ins).dst);
    case K::Add:
      return is_reg_a(std::get<ir::Add>(ins).dst);
    case K::Sub:
      return is_reg_a(std::get<ir::Sub>(ins).dst);
    case K::And:
      return is_reg_a(std::get<ir::And>(ins).dst);
    case K::Or:
      return is_reg_a(std::get<ir::Or>(ins).dst);
    case K::ArithmeticShiftLeft:
      return is_reg_a(std::get<ir::ArithmeticShiftLeft>(ins).dst);
    case K::LogicalShiftRight:
      return is_reg_a(std::get<ir::LogicalShiftRight>(ins).dst);
    case K::RotateLeft:
      return is_reg_a(std::get<ir::RotateLeft>(ins).dst);
    case K::RotateRight:
      return is_reg_a(std::get<ir::RotateRight>(ins).dst);
    default:
      return false;
  }
}

// Returns the byte that `ins` stores A to, when it's a `Data` or `ZP`
// byte, or null. Such a store changes no flag.
const ir::Type_operand* plain_store_of_a(const ir::Type_instruction& ins) {
  const auto* m = as<ir::Mov>(ins);
  if (m == nullptr || !is_reg_a(m->src) || !isa<ir::Data, ir::ZP>(m->dst)) {
    return nullptr;
  }
  return &m->dst;
}

// Rewrites each `STA n; JMP .L`, where `.L: LDA n; Bxx .T` is a loop's
// test, `.T` is the label right after the `JMP`, and N and Z at the
// `JMP` come from A, as `B!xx .E` to the instruction after `Bxx .T`.
// A holds n on both ways, as the load would leave it, and N and Z are
// the load's, so the test goes the same way it went. The branch is a
// byte shorter than the `JMP` and saves the load and the test. `.E`
// gets a label when it has none, and the rewrite takes only a branch
// that reaches it with a byte to spare each way, so the bytes the
// rewrites remove keep every branch in reach.
Instructions jumps_into_tests(Instructions instrs, const std::string& fn_name) {
  std::unordered_set<std::string> names;
  for (const auto& ins : instrs) {
    if (const auto* label = as<ir::Label>(ins)) {
      names.insert(label->name);
    }
  }
  int counter = 0;
  for (std::size_t k = 1; k < instrs.size(); ++k) {
    const auto* jump = as<ir::Jump>(instrs[k]);
    const ir::Type_operand* n = plain_store_of_a(instrs[k - 1]);
    if (jump == nullptr || !jump->reg_args.empty() || n == nullptr) {
      continue;
    }
    std::size_t setter = k - 1;
    while (setter > 0 && plain_store_of_a(instrs[setter]) != nullptr) {
      --setter;
    }
    if (!sets_nz_from_a(instrs[setter])) {
      continue;
    }
    const LabelMap labels(instrs);
    const long at = labels.find(jump->target);
    if (at < 0) {
      continue;
    }
    std::size_t load = static_cast<std::size_t>(at);
    while (load < instrs.size() && isa<ir::Label>(instrs[load])) {
      ++load;
    }
    if (load + 1 >= instrs.size()) {
      continue;
    }
    const auto* lda = as<ir::Mov>(instrs[load]);
    const auto* test = as<ir::Branch>(instrs[load + 1]);
    if (lda == nullptr || lda->is_volatile || !is_reg_a(lda->dst) || !(lda->src == *n) ||
        test == nullptr || !isa<ir::EQ, ir::NE, ir::MI, ir::PL>(test->cond)) {
      continue;
    }
    bool falls_to_target = false;
    for (std::size_t j = k + 1; j < instrs.size() && isa<ir::Label>(instrs[j]); ++j) {
      falls_to_target = falls_to_target || std::get<ir::Label>(instrs[j]).name == test->target;
    }
    if (!falls_to_target) {
      continue;
    }
    const std::size_t exit = load + 2;
    if (exit >= instrs.size()) {
      continue;
    }
    const ir::Type_condition cond = long_branches::invert(test->cond);
    std::string target;
    long exit_addr = 0;
    long jump_addr = 0;
    long addr = 0;
    for (std::size_t j = 0; j < instrs.size(); ++j) {
      if (j == exit) {
        exit_addr = addr;
      }
      if (j == k) {
        jump_addr = addr;
      }
      if (!isa<ir::Label>(instrs[j])) {
        addr += sim::instruction_size(instrs[j]);
      }
    }
    const long disp = exit_addr - (jump_addr + 2);
    if (disp < -127 || disp > 126) {
      continue;
    }
    if (const auto* label = as<ir::Label>(instrs[exit])) {
      target = label->name;
    } else {
      do {
        target = "." + fn_name + "@test@" + std::to_string(counter++);
      } while (names.contains(target));
      names.insert(target);
      instrs.insert(instrs.begin() + static_cast<std::ptrdiff_t>(exit), ir::Label{.name = target});
      if (exit < k) {
        k += 1;
      }
    }
    instrs[k] = ir::Branch{.cond = cond, .target = target};
  }
  return instrs;
}

// Returns the index of the first `Bxx .L; <return>; .L:` in `instrs`
// whose branch reaches another return of the same kind, with that
// return's index, or none. Of the returns in reach, one with a label
// before it is taken first, since it adds no label that `shared_tails`
// would have to keep a segment from, and the nearest after that.
std::optional<std::pair<std::size_t, std::size_t>> branch_around_return(
    const Instructions& instrs) {
  std::vector<long> addrs;
  addrs.reserve(instrs.size());
  long addr = 0;
  for (const auto& ins : instrs) {
    addrs.push_back(addr);
    if (!isa<ir::Label>(ins)) {
      addr += sim::instruction_size(ins);
    }
  }
  for (std::size_t k = 0; k + 2 < instrs.size(); ++k) {
    const auto* branch = as<ir::Branch>(instrs[k]);
    if (branch == nullptr || !isa<ir::Return, ir::Ret>(instrs[k + 1])) {
      continue;
    }
    bool around = false;
    std::size_t after = k + 2;
    for (; after < instrs.size() && isa<ir::Label>(instrs[after]); ++after) {
      around = around || std::get<ir::Label>(instrs[after]).name == branch->target;
    }
    if (!around) {
      continue;
    }
    if (after < instrs.size() && same_return(instrs[after], instrs[k + 1])) {
      return std::make_pair(k, after);
    }
    std::optional<std::size_t> best;
    long best_dist = 0;
    bool best_labeled = false;
    for (std::size_t j = 0; j < instrs.size(); ++j) {
      if (j == k + 1 || !same_return(instrs[j], instrs[k + 1])) {
        continue;
      }
      // The addresses are those before the dropped return goes, which
      // only brings a later target nearer.
      const long disp = addrs[j] - (addrs[k] + 2);
      if (disp < -127 || disp > 126) {
        continue;
      }
      const bool labeled = j > 0 && isa<ir::Label>(instrs[j - 1]);
      const long dist = disp < 0 ? -disp : disp;
      if (!best || (labeled && !best_labeled) || (labeled == best_labeled && dist < best_dist)) {
        best = j;
        best_dist = dist;
        best_labeled = labeled;
      }
    }
    if (best) {
      return std::make_pair(k, *best);
    }
  }
  return std::nullopt;
}

// Rewrites each `Bxx .L; <return>; .L:` of the function `fn_name` as
// `B!xx` to another return of the same kind in reach, or drops the
// branch and the return when `.L` starts with a return of the same kind.
// Each rewrite removes a byte or more and adds none, so the branches
// that reached their labels before it still do.
Instructions branches_to_returns(Instructions instrs, const std::string& fn_name) {
  std::unordered_set<std::string> names;
  for (const auto& ins : instrs) {
    if (const auto* label = as<ir::Label>(ins)) {
      names.insert(label->name);
    }
  }
  int counter = 0;
  while (const auto found = branch_around_return(instrs)) {
    auto [k, j] = *found;
    if (j > k && std::all_of(instrs.begin() + static_cast<std::ptrdiff_t>(k + 2),
                             instrs.begin() + static_cast<std::ptrdiff_t>(j),
                             [](const auto& ins) { return isa<ir::Label>(ins); })) {
      instrs.erase(instrs.begin() + static_cast<std::ptrdiff_t>(k),
                   instrs.begin() + static_cast<std::ptrdiff_t>(k + 2));
      continue;
    }
    std::string target;
    if (const auto* label = j > 0 ? as<ir::Label>(instrs[j - 1]) : nullptr) {
      target = label->name;
    } else {
      do {
        target = "." + fn_name + "@rts@" + std::to_string(counter++);
      } while (names.contains(target));
      names.insert(target);
      instrs.insert(instrs.begin() + static_cast<std::ptrdiff_t>(j), ir::Label{.name = target});
      if (j < k) {
        k += 1;
      }
    }
    const ir::Type_condition cond = long_branches::invert(std::get<ir::Branch>(instrs[k]).cond);
    instrs[k] = ir::Branch{.cond = cond, .target = std::move(target)};
    instrs.erase(instrs.begin() + static_cast<std::ptrdiff_t>(k + 1));
  }
  return instrs;
}

// Drops the first branch of each `Bxx .L1; B!xx .L2; .L1:`. When xx
// holds, the second branch falls through to `.L1`, where the first
// went, so every path is the one it was. The pair comes from a `JMP`
// that `known_flag_jumps_to_branches` made a branch, after the jump
// layout had put `Bxx .L1` around it.
Instructions drop_branches_over_inverse(Instructions instrs) {
  for (std::size_t k = 0; k + 2 < instrs.size();) {
    const auto* first = as<ir::Branch>(instrs[k]);
    const auto* second = as<ir::Branch>(instrs[k + 1]);
    bool lands = false;
    if (first != nullptr && second != nullptr &&
        second->cond == long_branches::invert(first->cond)) {
      for (std::size_t j = k + 2; j < instrs.size() && isa<ir::Label>(instrs[j]); ++j) {
        lands = lands || std::get<ir::Label>(instrs[j]).name == first->target;
      }
    }
    if (lands) {
      instrs.erase(instrs.begin() + static_cast<std::ptrdiff_t>(k));
      continue;
    }
    ++k;
  }
  return instrs;
}

// Applies `branches_to_returns` and `drop_branches_over_inverse` to
// every function of `prog`.
asm_ast::Program returns_in_reach(asm_ast::Program prog) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      fn->instructions = drop_branches_over_inverse(
          branches_to_returns(std::move(fn->instructions), fn->name));
    }
  }
  return prog;
}

}  // namespace

asm_ast::Program apply_short_jumps(asm_ast::Program prog, const NameSet& promised,
                                   const NameSet& noreturn) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      fn->instructions = drop_dead_stubs(thread_to_tail_calls(fn->instructions));
    }
  }
  asm_ast::Program all = prog;
  for (auto& tl : all.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      fn->instructions = jumps_into_tests(
          known_flag_jumps_to_branches(std::move(fn->instructions), nullptr), fn->name);
    }
  }
  if (promised.empty() || !broken_nz_return(all, promised, noreturn)) {
    return returns_in_reach(std::move(all));
  }
  const auto nz = nz_states(prog, promised, noreturn);
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      const auto it = nz.find(fn->name);
      fn->instructions = known_flag_jumps_to_branches(std::move(fn->instructions),
                                                      it == nz.end() ? nullptr : &it->second);
    }
  }
  return returns_in_reach(std::move(prog));
}

}  // namespace c6502::passes
