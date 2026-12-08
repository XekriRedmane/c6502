#include "passes/branch_hoist.h"

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

#include "passes/asm_liveness.h"
#include "passes/redundant_compare.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

using Instructions = std::vector<ir::Type_instruction>;

// The flags a branch reads.
enum class Read { kNZ, kC, kV };

Read flag_read(const ir::Type_condition& cond) {
  if (isa<ir::CC, ir::CS>(cond)) {
    return Read::kC;
  }
  if (isa<ir::VC, ir::VS>(cond)) {
    return Read::kV;
  }
  return Read::kNZ;
}

bool of_a(const ir::Type_instruction& ins) {
  if (const auto* inc = as<ir::Inc>(ins)) {
    return is_reg_a(inc->dst);
  }
  if (const auto* dec = as<ir::Dec>(ins)) {
    return is_reg_a(dec->dst);
  }
  return false;
}

// Returns whether the 6502 code for `ins` leaves the flag `flag` as it
// was. A move, a push or pull, and a logical operation never touch C or
// V, but `Inc` and `Dec` of A are `CLC; ADC #1` and `SEC; SBC #1`.
// Nearly everything sets N and Z, so only a store (an `STA`, `STX`, or
// `STY` with no `LDY #off` setup), `CLC`, `SEC`, and `PHA` count for them.
bool keeps(const ir::Type_instruction& ins, Read flag) {
  if (flag == Read::kNZ) {
    if (isa<ir::ClearCarry, ir::SetCarry>(ins)) {
      return true;
    }
    if (const auto* push = as<ir::Push>(ins)) {
      return is_reg_a(push->src);
    }
    return isa<ir::Mov>(ins) && !sets_flags(ins);
  }
  if (isa<ir::Mov, ir::Push, ir::Pop, ir::And, ir::Or, ir::Xor>(ins)) {
    return true;
  }
  if (isa<ir::Inc, ir::Dec>(ins)) {
    return !of_a(ins);
  }
  if (flag == Read::kC) {
    return isa<ir::BitTest>(ins);
  }
  return isa<ir::Compare, ir::ClearCarry, ir::SetCarry, ir::ArithmeticShiftLeft,
             ir::LogicalShiftRight, ir::RotateLeft, ir::RotateRight>(ins);
}

bool falls_through(const ir::Type_instruction& ins) {
  return !isa<ir::Jump, ir::Return, ir::Ret, ir::JumpTable>(ins);
}

// Returns whether only the branch at `b` enters the run of labels that
// holds `instrs[t]`: no other branch, jump, jump table, or label operand
// names one of them, and the instruction before the run doesn't fall
// into it. Callers enter at a run that starts the function.
bool entered_only_by(const Instructions& instrs, const redundant_compare::LabelRefs& refs,
                     std::size_t b, std::size_t t, std::size_t* body) {
  std::size_t first = t;
  while (first > 0 && isa<ir::Label>(instrs[first - 1])) {
    --first;
  }
  if (first == 0 || falls_through(instrs[first - 1])) {
    return false;
  }
  std::size_t end = first;
  for (; end < instrs.size() && isa<ir::Label>(instrs[end]); ++end) {
    const std::string& name = std::get<ir::Label>(instrs[end]).name;
    if (refs.table_targets.contains(name)) {
      return false;
    }
    if (const auto* r = refs.get(name)) {
      for (const long w : *r) {
        if (w != static_cast<long>(b)) {
          return false;
        }
      }
    }
  }
  *body = end;
  return true;
}

// Returns whether the branch at `b` ends a loop's test at its top: the
// code from a label to `b` has no other way out, and an instruction
// after `b` goes back to the label. `rotate_loop_test` moves such a
// test to the bottom, and skips the test on the way in when it can
// evaluate it there, which a load moved in front of the branch prevents.
bool ends_top_test(const Instructions& instrs, const redundant_compare::LabelRefs& refs,
                   std::size_t b) {
  std::size_t k = b;
  while (k > 0 && !isa<ir::Label>(instrs[k - 1])) {
    if (isa<ir::Branch>(instrs[k - 1]) || !falls_through(instrs[k - 1])) {
      return false;
    }
    --k;
  }
  for (; k > 0 && isa<ir::Label>(instrs[k - 1]); --k) {
    if (const auto* r = refs.get(std::get<ir::Label>(instrs[k - 1]).name)) {
      for (const long w : *r) {
        if (w > static_cast<long>(b)) {
          return true;
        }
      }
    }
  }
  return false;
}

bool hoist_one(ir::Function& fn) {
  Instructions& instrs = fn.instructions;
  const redundant_compare::LabelRefs refs = redundant_compare::refs_with_tables(instrs);
  const LabelMap labels(instrs);
  for (std::size_t b = 0; b + 1 < instrs.size(); ++b) {
    const auto* branch = as<ir::Branch>(instrs[b]);
    if (branch == nullptr || isa<ir::Label>(instrs[b + 1])) {
      continue;
    }
    const long t = labels.find(branch->target);
    std::size_t body = 0;
    if (t < 0 || !entered_only_by(instrs, refs, b, static_cast<std::size_t>(t), &body) ||
        ends_top_test(instrs, refs, b)) {
      continue;
    }
    const Read flag = flag_read(branch->cond);
    // Neither run can pass a label or the branch, since neither is an
    // instruction that `keeps` accepts, so the two runs don't overlap.
    std::size_t n = 0;
    while (b + 1 + n < instrs.size() && body + n < instrs.size() &&
           instrs[b + 1 + n] == instrs[body + n] && keeps(instrs[body + n], flag)) {
      ++n;
    }
    if (n == 0) {
      continue;
    }
    Instructions out;
    out.reserve(instrs.size() - n);
    for (std::size_t k = 0; k < instrs.size(); ++k) {
      if (k == b) {
        for (std::size_t j = 0; j < n; ++j) {
          out.push_back(instrs[body + j]);
        }
      }
      if ((k > b && k <= b + n) || (k >= body && k < body + n)) {
        continue;
      }
      out.push_back(std::move(instrs[k]));
    }
    instrs = std::move(out);
    return true;
  }
  return false;
}

}  // namespace

asm_ast::Program apply_branch_hoist(asm_ast::Program prog) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      while (hoist_one(*fn)) {
      }
    }
  }
  return prog;
}

}  // namespace c6502::passes
