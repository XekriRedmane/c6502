// Drops the test of a loop's counter where the counter's step already
// set N and Z from it.
//
// A counted loop steps its counter with `DEC M`, `INC M`, `DEX`, or
// `DEY`, and the test before the branch back reads the counter again
// with a load or transfer (`LDA M`, `LDX M`, `TXA`) or with a `CPX #0`
// or `CPY #0`. When an
// instruction between the step and the test sets N and Z again, such as
// the `INC` of a pointer stepped with the counter, the step's own N and
// Z are lost. The pass moves the step down to the test, and drops the
// test.
//
//         DEC n                        INX
//         INX                          INC src
//         INC src                      BNE .s
//         BNE .s           ->          INC src+1
//         INC src+1                .s:
//     .s:                              DEC n
//         LDA n                        BNE .loop
//         BNE .loop
//
// A test is dropped only where `KnownStateAnalysis` (known_state.h)
// finds N and Z set from the counter's value on every way into the test.
// Such a test goes without a move when the step's flags already reach it,
// as an `LDA n` does after a label that the loop's entry jumps to with
// N and Z set from n. A step is moved only when the test then goes,
// since the move alone saves nothing.
//
// The counter is a `Data` or `ZP` byte, or X or Y, that an `Inc` or
// `Dec` in the function steps. No volatile access in the function may
// reach the byte.
//
// The test
//
// - is a `Mov` of the counter into A, X, or Y that isn't volatile, or a
//   `Compare` of X or Y with 0, followed by a branch on N or Z.
// - writes nothing but its register and the flags. The register is dead
//   after it, and so is C after a compare, which sets C where the step
//   leaves C alone.
//
// The step's move
//
// The region is the instructions between the step and the test.
//
// - Nothing in the region reads or writes the counter (asm_aliasing.h
//   for a byte, asm_effects.h for a register). The step then changes the
//   same value when it runs later, and no instruction of the region
//   depends on when it runs.
// - N and Z are dead after the step, so nothing in the region reads the
//   flags the step set, and the step leaves C and V alone.
// - Every path from the step reaches the test, and every path into the
//   region comes through the step, so the step runs as often as it did.
//   The region holds no jump, return, or call, and no stack setup or
//   decimal-mode instruction, and each of its branches goes to a label
//   between the step and the test. The step goes in
//   front of the first label right before the test that a way from
//   outside the region reaches, or right before the test, and no way
//   from outside reaches a label in front of the step's new place. A
//   branch of the region to a label after that place goes to a label
//   `.cstep@N` put in front of the step instead, so that it doesn't
//   skip the step. tm_render.c's loop needs that, since its entry jumps
//   to the label that the pointer's step branches to.
#include "passes/counter_step_sink.h"

#include <algorithm>
#include <cstddef>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "passes/asm_aliasing.h"
#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"
#include "passes/known_state.h"
#include "passes/label_numbers.h"
#include "passes/redundant_compare.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

using InstrVec = std::vector<ir::Type_instruction>;

// The farthest that a step may be in front of the labels right before
// its test, in instructions. It bounds the walk back from each test.
constexpr std::size_t kMaxRegion = 48;

constexpr Locs kRegs = kLocA | kLocX | kLocY;

bool is_counter(const ir::Type_operand& op) {
  const Locs r = loc_of(op);
  return isa<ir::Data, ir::ZP>(op) || r == kLocX || r == kLocY;
}

// Returns the counter that the test `ins` reads, or null when `ins`
// isn't a test.
const ir::Type_operand* tested(const ir::Type_instruction& ins) {
  if (const auto* m = as<ir::Mov>(ins)) {
    if (m->is_volatile || (loc_of(m->dst) & kRegs) == 0 || m->src == m->dst ||
        !is_counter(m->src)) {
      return nullptr;
    }
    return &m->src;
  }
  if (const auto* c = as<ir::Compare>(ins)) {
    const auto* k = as<ir::Imm>(c->right);
    const Locs r = loc_of(c->left);
    if (k != nullptr && k->value == 0 && (r == kLocX || r == kLocY)) {
      return &c->left;
    }
  }
  return nullptr;
}

// Returns the operand that `ins` steps, or null when it isn't a step.
const ir::Type_operand* stepped_by(const ir::Type_instruction& ins) {
  if (const auto* inc = as<ir::Inc>(ins)) {
    return &inc->dst;
  }
  if (const auto* dec = as<ir::Dec>(ins)) {
    return &dec->dst;
  }
  return nullptr;
}

bool branches_on_nz(const ir::Type_instruction& ins) {
  const auto* b = as<ir::Branch>(ins);
  return b != nullptr && isa<ir::EQ, ir::NE, ir::MI, ir::PL>(b->cond);
}

struct Query {
  const AsmContext& ctx;
  MayAliasOptions alias;
  KnownStateOptions known;
};

// Returns whether `ins` may read or write the counter.
bool touches(const ir::Type_instruction& ins, const ir::Type_operand& counter,
             const Query& q) {
  const Locs r = loc_of(counter);
  if (r != 0) {
    const Effects e = effects(ins);
    return ((e.reads | e.writes) & r) != 0 || (r == kLocY && sets_up_y(ins));
  }
  return reads_memory(ins, counter, q.ctx, q.alias) ||
         writes_memory(ins, counter, q.ctx, q.alias);
}

bool volatile_reaches(Instrs instrs, const ir::Type_operand& counter, const Query& q) {
  if (loc_of(counter) != 0) {
    return false;
  }
  for (const auto& ins : instrs) {
    const auto* m = as<ir::Mov>(ins);
    if (m != nullptr && m->is_volatile && touches(ins, counter, q)) {
      return true;
    }
  }
  return false;
}

// Returns whether N and Z reflect the value of the counter in `s`.
bool flags_reflect(const KnownStateAnalysis& known, const KnownState& s,
                   const ir::Type_operand& counter) {
  if (!s.reached) {
    return false;
  }
  const Locs r = loc_of(counter);
  if (r != 0) {
    return (s.nz & r) != 0;
  }
  if (known.nz_from(s, counter)) {
    return true;
  }
  const MemFact* f = find_fact(s, counter, known.names());
  return f != nullptr && (s.nz & f->regs) != 0;
}

// Returns whether dropping the test at `instrs[t]` changes nothing that
// a later instruction reads, apart from N and Z.
bool droppable(Instrs instrs, std::size_t t) {
  const LabelMap labels(instrs);
  const Effects e = effects(instrs[t]);
  if (const auto* m = as<ir::Mov>(instrs[t])) {
    const Locs r = loc_of(m->dst);
    if ((e.writes & ~(r | kLocNZ)) != 0) {
      return false;
    }
    if (r == kLocA) {
      return a_dead_at(instrs, labels, t + 1);
    }
    return r == kLocX ? x_dead_at(instrs, labels, t + 1) : y_dead_at(instrs, labels, t + 1);
  }
  return (e.writes & ~(kLocNZ | kLocC)) == 0 && c_dead_at(instrs, labels, t + 1);
}

// Returns `instrs` without the test at `instrs[t]`, when N and Z
// reflect its counter on the way into it.
std::optional<InstrVec> drop_test(Instrs instrs, std::size_t t, const ir::Type_operand& counter,
                                  const KnownStateAnalysis& known) {
  if (!flags_reflect(known, known.before(t), counter) || !droppable(instrs, t)) {
    return std::nullopt;
  }
  InstrVec out(instrs.begin(), instrs.end());
  out.erase(out.begin() + static_cast<std::ptrdiff_t>(t));
  return out;
}

// The instructions with a step moved, and the index of the test in them.
struct Sunk {
  InstrVec instrs;
  std::size_t t = 0;
  // Whether the step took the label `.cstep@<number>`.
  bool labeled = false;
};

// Returns `instrs` with the counter's step moved down to the test at
// `instrs[t]`, as the comment at the top describes, or nothing when no
// step can move. A label in front of the step, when one is needed, is
// named with `number`.
std::optional<Sunk> sink_step(Instrs instrs, std::size_t t, const ir::Type_operand& counter,
                              asdl::Int number, const Query& q) {
  std::size_t first_label = t;
  while (first_label > 0 && isa<ir::Label>(instrs[first_label - 1])) {
    --first_label;
  }
  std::optional<std::size_t> found;
  for (std::size_t j = first_label; j-- > 0 && first_label - j <= kMaxRegion;) {
    const auto& ins = instrs[j];
    if (const ir::Type_operand* s = stepped_by(ins); s != nullptr && *s == counter) {
      found = j;
      break;
    }
    if (isa<ir::Label, ir::Branch>(ins)) {
      continue;
    }
    if (isa<ir::Jump, ir::Return, ir::Ret, ir::JumpTable, ir::JumpIndirect, ir::Call,
            ir::FunctionPrologue, ir::AllocateStack, ir::SetDecimal, ir::ClearDecimal,
            ir::DecimalArith>(ins) ||
        touches(ins, counter, q)) {
      return std::nullopt;
    }
  }
  if (!found) {
    return std::nullopt;
  }
  const std::size_t d = *found;
  const redundant_compare::LabelRefs refs = redundant_compare::refs_with_tables(instrs);
  // Returns whether a way from outside the region reaches the label.
  const auto from_outside = [&](const std::string& name) {
    if (refs.table_targets.contains(name)) {
      return true;
    }
    const std::vector<long>* from = refs.get(name);
    return from != nullptr && std::any_of(from->begin(), from->end(), [&](long r) {
             return r <= static_cast<long>(d) || r >= static_cast<long>(t);
           });
  };
  std::size_t p = t;
  for (std::size_t j = first_label; j < t; ++j) {
    if (from_outside(std::get<ir::Label>(instrs[j]).name)) {
      p = j;
      break;
    }
  }
  if (p == d + 1) {
    return std::nullopt;
  }
  const LabelMap labels(instrs);
  // Whether a branch of the region goes to a label at or after the
  // step's new place, in which case the step gets a `.cstep` label in
  // front of it for the branch to go to.
  bool past = false;
  for (std::size_t j = d + 1; j < t; ++j) {
    if (const auto* label = as<ir::Label>(instrs[j])) {
      if (j < p && from_outside(label->name)) {
        return std::nullopt;
      }
    } else if (const auto* branch = as<ir::Branch>(instrs[j])) {
      const long target = labels.find(branch->target);
      if (target <= static_cast<long>(d) || target >= static_cast<long>(t)) {
        return std::nullopt;
      }
      past = past || target >= static_cast<long>(p);
    }
  }
  if (!flags_dead_at(instrs, labels, d + 1)) {
    return std::nullopt;
  }
  Sunk out{.t = past ? t + 1 : t};
  const std::string fresh = ".cstep@" + asdl::int_to_string(number);
  for (std::size_t j = 0; j < instrs.size(); ++j) {
    if (j == p) {
      if (past) {
        out.instrs.push_back(ir::Label{.name = fresh});
      }
      out.instrs.push_back(instrs[d]);
    }
    if (j == d) {
      continue;
    }
    const auto* branch = as<ir::Branch>(instrs[j]);
    if (past && branch != nullptr && j > d && j < p &&
        labels.find(branch->target) >= static_cast<long>(p)) {
      out.instrs.push_back(ir::Branch{.cond = branch->cond, .target = fresh});
    } else {
      out.instrs.push_back(instrs[j]);
    }
  }
  out.labeled = past;
  return out;
}

bool steps(Instrs instrs, const ir::Type_operand& counter) {
  for (const auto& ins : instrs) {
    if (const ir::Type_operand* s = stepped_by(ins); s != nullptr && *s == counter) {
      return true;
    }
  }
  return false;
}

// Returns whether it changed `fn`.
bool rewrite_function(ir::Function& fn, asdl::Int& number, const Query& q) {
  InstrVec& instrs = fn.instructions;
  bool changed = false;
  // The analysis of `instrs` as they are, built at the first test that
  // needs it after each change.
  std::optional<KnownStateAnalysis> known;
  for (std::size_t t = 0; t + 1 < instrs.size(); ++t) {
    const ir::Type_operand* test = tested(instrs[t]);
    if (test == nullptr || !branches_on_nz(instrs[t + 1]) || !steps(instrs, *test)) {
      continue;
    }
    const ir::Type_operand counter = *test;
    if (volatile_reaches(instrs, counter, q)) {
      continue;
    }
    if (!known) {
      known.emplace(instrs, q.known);
    }
    std::optional<InstrVec> out = drop_test(instrs, t, counter, *known);
    if (!out) {
      if (const std::optional<Sunk> moved = sink_step(instrs, t, counter, number, q)) {
        const KnownStateAnalysis after(moved->instrs, q.known);
        out = drop_test(moved->instrs, moved->t, counter, after);
        if (out && moved->labeled) {
          ++number;
        }
      }
    }
    if (out) {
      known.reset();
      instrs = std::move(*out);
      changed = true;
    }
  }
  return changed;
}

}  // namespace

asm_ast::Program apply_counter_step_sink(asm_ast::Program prog, const AsmContext& ctx,
                                         const SymbolAddrs* zp_slot_symbols,
                                         UnchangedFunctions* unchanged) {
  asdl::Int number = next_label_number(prog, {".cstep@"});
  return rewrite_functions(std::move(prog), ctx, unchanged,
                           [&](ir::Function& fn, const AsmContext& inner) {
                             const MayAliasOptions alias{.zp_slot_symbols = zp_slot_symbols};
                             const Query q{.ctx = inner,
                                           .alias = alias,
                                           .known = KnownStateOptions{.ctx = &inner,
                                                                      .alias = alias}};
                             return rewrite_function(fn, number, q);
                           });
}

}  // namespace c6502::passes
