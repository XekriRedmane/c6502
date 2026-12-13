// Propagation of the immediates that memory bytes hold.
//
// The pass takes what each byte of memory holds before each instruction
// from `KnownStateAnalysis` (known_state.h), and puts the immediate in
// place of a read of a byte known to hold one, in an operand that takes
// an `Imm`.
//
// The case that motivated it
//
// `(uchar & 0x80) != 0` after integer promotion lowers, once the byte
// shuffle of the shift, the fold of `Mov(Imm, A); And(Imm, A)`, and the
// truncation of the high byte have run, to
//
//     LDA #$00
//     STA M_hi        ; M_hi = 0
//     LDA M_lo
//     ORA M_hi        ; reads the 0 just stored
//
// `ORA M_hi` takes an `Imm` as its source. Since `M_hi` is known to be
// 0, it becomes `ORA #$00`, which `const_arith_fold` then drops as an
// identity, and the store to `M_hi` is left dead for `asm_dead_store`.
//
// The substitution
//
// Only the operands that take an `Imm` are candidates: the source of a
// `Mov` into A, of an `And`, `Or`, `Add`, or `Sub`, the source of an
// `Xor` other than A, and the right side of a `Compare`. A volatile
// `Mov` keeps its source, and the analysis keeps no fact about a byte a
// volatile access may reach.
//
// A store of the value its byte already holds goes, when its code writes
// no register or flag that the code left in its place doesn't write
// alike. `LDA #k; STA m` keeps its `LDA #k`, which later passes drop when
// A and the flags are dead, and a `STA m` of a register holding the
// byte's value goes whole. A store through FP, SSP, or DPTR loads Y
// first, and keeping or dropping it would leave Y different, which moves
// the byte a later `(zp),Y` names, so it stays.
//
// What the analysis proves past a branch, such as the 0 that `LDA m;
// BNE` leaves in m on the way that falls through, or the 0 in m on the
// way past `LDA m; SBC #0; BCS`, is substituted like any other fact.
//
// Where it runs
//
// Inside the peephole fixed point, before `const_arith_fold`, so that the
// identity drop sees the substituted operand. It runs after
// `replace_pseudoregisters`, so no `Pseudo` is left, and before
// `expand_long_branches`. It changes no branch.
//
// Each rewrite leaves the registers, the flags, and memory as the
// instruction did, so the analysis of the input holds for the output
// too, and the rewrites of one run don't depend on each other.
#include "passes/mem_const_prop.h"

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "passes/asm_aliasing.h"
#include "passes/asm_effects.h"
#include "passes/known_state.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;
using K = ir::Kind_instruction;
using Instructions = std::vector<ir::Type_instruction>;

bool is_reg_a(const ir::Type_operand& op) {
  const auto* r = as<ir::Reg>(op);
  return r != nullptr && isa<ir::A>(r->reg);
}

int low_byte(asdl::Int v) { return static_cast<int>(asdl::floor_mod(v, 256)); }

// Returns the `Imm` that the byte of memory `op` holds in `s`.
std::optional<ir::Type_operand> known_imm(const KnownStateAnalysis& known, const KnownState& s,
                                          const ir::Type_operand& op) {
  if (!fact_loc(op)) {
    return std::nullopt;
  }
  std::optional<ir::Type_operand> v = known.mem_value(s, op);
  if (!v || !isa<ir::Imm>(*v)) {
    return std::nullopt;
  }
  return v;
}

std::optional<ir::Type_instruction> substitute(const ir::Type_instruction& instr,
                                               const KnownStateAnalysis& known,
                                               const KnownState& s) {
  if (const auto* mov = as<ir::Mov>(instr)) {
    if (!mov->is_volatile && is_reg_a(mov->dst)) {
      if (auto src = known_imm(known, s, mov->src)) {
        return ir::Mov{.src = std::move(*src), .dst = mov->dst};
      }
    }
    return std::nullopt;
  }
  ir::Type_instruction out = instr;
  ir::Type_operand* src = nullptr;
  switch (ir::kind(out)) {
    case K::And:
      src = &std::get<ir::And>(out).src;
      break;
    case K::Or:
      src = &std::get<ir::Or>(out).src;
      break;
    case K::Add:
      src = &std::get<ir::Add>(out).src;
      break;
    case K::Sub:
      src = &std::get<ir::Sub>(out).src;
      break;
    case K::Compare:
      src = &std::get<ir::Compare>(out).right;
      break;
    case K::Xor: {
      auto& x = std::get<ir::Xor>(out);
      src = is_reg_a(x.src1) ? &x.src2 : &x.src1;
      break;
    }
    default:
      return std::nullopt;
  }
  auto imm = known_imm(known, s, *src);
  if (!imm) {
    return std::nullopt;
  }
  *src = std::move(*imm);
  return out;
}

// Returns none when the store at `instr` stays, and otherwise what
// replaces it, where an empty instruction drops the store.
std::optional<std::optional<ir::Type_instruction>> known_store(const ir::Type_instruction& instr,
                                                               const KnownStateAnalysis& known,
                                                               const KnownState& s) {
  const auto* mov = as<ir::Mov>(instr);
  if (mov == nullptr || mov->is_volatile || !fact_loc(mov->dst)) {
    return std::nullopt;
  }
  const Effects e = effects(instr);
  if (isa<ir::Imm>(mov->src)) {
    const std::optional<ir::Type_operand> held = known_imm(known, s, mov->dst);
    if (!held || low_byte(std::get<ir::Imm>(*held).value) != low_byte(std::get<ir::Imm>(mov->src).value)) {
      return std::nullopt;
    }
    ir::Type_instruction load = ir::Mov{.src = mov->src, .dst = ir::Reg{.reg = ir::A{}}};
    const Effects le = effects(load);
    if (le.writes != e.writes || le.nz != e.nz) {
      return std::nullopt;
    }
    return std::optional<ir::Type_instruction>(std::move(load));
  }
  if (isa<ir::Reg>(mov->src) && e.writes == 0 && known.mem_holds(s, mov->dst, mov->src)) {
    return std::optional<ir::Type_instruction>();
  }
  return std::nullopt;
}

void rewrite_function(ir::Function& fn, const AsmContext& ctx, const SymbolAddrs* zp_slot_symbols) {
  Instructions out;
  {
    const KnownStateAnalysis known(
        fn.instructions,
        KnownStateOptions{.ctx = &ctx, .alias = MayAliasOptions{.zp_slot_symbols = zp_slot_symbols}});
    out.reserve(fn.instructions.size());
    for (std::size_t i = 0; i < fn.instructions.size(); ++i) {
      const ir::Type_instruction& instr = fn.instructions[i];
      const KnownState& s = known.before(i);
      if (auto rewritten = substitute(instr, known, s)) {
        out.push_back(std::move(*rewritten));
      } else if (auto kept = known_store(instr, known, s)) {
        if (*kept) {
          out.push_back(std::move(**kept));
        }
      } else {
        out.push_back(instr);
      }
    }
  }
  fn.instructions = std::move(out);
}

}  // namespace

asm_ast::Program apply_mem_const_prop(asm_ast::Program prog, const AsmContext& ctx,
                                      const SymbolAddrs* zp_slot_symbols) {
  const AsmContext inner = ctx.with_pointer_proof(unreachable_by_pointer(prog));
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      rewrite_function(*fn, inner, zp_slot_symbols);
    }
  }
  return prog;
}

}  // namespace c6502::passes
