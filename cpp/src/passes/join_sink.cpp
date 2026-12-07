#include "passes/join_sink.h"

#include <cstddef>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "passes/label_numbers.h"
#include "passes/redundant_compare.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

using Instructions = std::vector<ir::Type_instruction>;

bool movable(const ir::Type_instruction& ins) {
  return isa<ir::Mov, ir::Add, ir::Sub, ir::And, ir::Or, ir::Xor, ir::Compare, ir::BitTest,
             ir::ClearCarry, ir::SetCarry, ir::Inc, ir::Dec, ir::Push, ir::Pop,
             ir::ArithmeticShiftLeft, ir::LogicalShiftRight, ir::RotateLeft,
             ir::RotateRight>(ins);
}

bool falls_through(const ir::Type_instruction& ins) {
  return !isa<ir::Jump, ir::Return, ir::Ret, ir::JumpTable>(ins);
}

// Returns the load half of a move into memory from an operand that isn't
// a register, which `asm_emit` writes as `LDA src; STA dst`. A volatile
// move isn't split, since its flag doesn't say which operand is volatile.
std::optional<ir::Mov> load_half(const ir::Type_instruction& ins) {
  const auto* mov = as<ir::Mov>(ins);
  if (mov == nullptr || mov->is_volatile || isa<ir::Reg>(mov->src) || isa<ir::Reg>(mov->dst) ||
      mov->src == mov->dst) {
    return std::nullopt;
  }
  return ir::Mov{.src = mov->src, .dst = ir::Reg{.reg = ir::A{}}};
}

// Returns the instruction before the way in at `w`, or its store half
// when `load_half` splits it, or nothing when the instruction can't move.
std::optional<ir::Type_instruction> copy_before(const Instructions& instrs, std::size_t w) {
  if (w == 0 || !movable(instrs[w - 1])) {
    return std::nullopt;
  }
  if (load_half(instrs[w - 1])) {
    return ir::Mov{.src = ir::Reg{.reg = ir::A{}}, .dst = std::get<ir::Mov>(instrs[w - 1]).dst};
  }
  return instrs[w - 1];
}

bool sink_one(ir::Function& fn, asdl::Int& counter) {
  Instructions& instrs = fn.instructions;
  const redundant_compare::LabelRefs refs = redundant_compare::refs_with_tables(instrs);
  // Callers also enter at the labels that start a function, and they
  // would then run the moved instruction, so the search skips those labels.
  for (std::size_t i = 1; i < instrs.size(); ++i) {
    if (!isa<ir::Label>(instrs[i]) || isa<ir::Label>(instrs[i - 1])) {
      continue;
    }
    std::size_t end = i;
    bool skip = false;
    std::vector<std::size_t> ways;
    for (; end < instrs.size() && isa<ir::Label>(instrs[end]); ++end) {
      const std::string& name = std::get<ir::Label>(instrs[end]).name;
      if (refs.table_targets.contains(name)) {
        skip = true;
      }
      if (const auto* r = refs.get(name)) {
        for (const long w : *r) {
          if (w < 0) {
            skip = true;
          } else {
            ways.push_back(static_cast<std::size_t>(w));
          }
        }
      }
    }
    std::vector<std::optional<ir::Type_instruction>> copies;
    for (const std::size_t w : ways) {
      const auto* jump = as<ir::Jump>(instrs[w]);
      if (jump != nullptr && !jump->reg_args.empty()) {
        skip = true;
      }
      copies.push_back(jump != nullptr ? copy_before(instrs, w) : std::nullopt);
    }
    if (skip) {
      continue;
    }
    // The fall-through has no target that could go past the moved
    // instruction, so the instruction before the labels is the one that
    // moves. Without a fall-through, the instruction that the most `JMP`s
    // share moves.
    const bool falls = falls_through(instrs[i - 1]);
    std::optional<ir::Type_instruction> pick;
    if (falls) {
      pick = copy_before(instrs, i);
    } else {
      std::size_t most = 0;
      for (const auto& a : copies) {
        std::size_t n = 0;
        for (const auto& b : copies) {
          n += a && b && *a == *b ? 1 : 0;
        }
        if (n > most) {
          most = n;
          pick = a;
        }
      }
    }
    if (!pick) {
      continue;
    }
    std::vector<bool> drop(instrs.size(), false);
    std::vector<bool> retarget(instrs.size(), false);
    std::size_t moved = falls ? 1 : 0;
    if (falls) {
      drop[i - 1] = true;
    }
    for (std::size_t k = 0; k < ways.size(); ++k) {
      if (copies[k] && *copies[k] == *pick) {
        drop[ways[k] - 1] = true;
        moved += 1;
      } else {
        retarget[ways[k]] = true;
      }
    }
    if (moved < 2) {
      continue;
    }
    std::string after;
    if (moved < ways.size() + (falls ? 1 : 0)) {
      after = ".sink@" + asdl::int_to_string(counter);
      counter += 1;
    }
    Instructions out;
    out.reserve(instrs.size() + 2);
    for (std::size_t k = 0; k <= instrs.size(); ++k) {
      if (k == end) {
        out.push_back(*pick);
        if (!after.empty()) {
          out.push_back(ir::Label{.name = after});
        }
      }
      if (k == instrs.size()) {
        break;
      }
      if (drop[k]) {
        if (const auto load = load_half(instrs[k])) {
          out.push_back(*load);
        }
        continue;
      }
      if (retarget[k]) {
        if (auto* jump = as<ir::Jump>(instrs[k])) {
          jump->target = after;
        } else {
          std::get<ir::Branch>(instrs[k]).target = after;
        }
      }
      out.push_back(std::move(instrs[k]));
    }
    instrs = std::move(out);
    return true;
  }
  return false;
}

}  // namespace

asm_ast::Program apply_join_sink(asm_ast::Program prog) {
  asdl::Int counter = next_label_number(prog, {".sink@"});
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      while (sink_one(*fn, counter)) {
      }
    }
  }
  return prog;
}

}  // namespace c6502::passes
