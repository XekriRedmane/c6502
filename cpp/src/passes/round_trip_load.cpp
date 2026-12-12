// Drops the load of an adjacent `STA M; LDA M` round trip when A
// already holds M and N and Z reflect A after the instruction before
// the store. Also rewrites the variant where the load of M is hidden
// inside a move from memory to memory, `Mov(M, dst_mem)`.
//
// Pattern A, an explicit LDA
//
// Three consecutive instructions:
//
//     [i-1]   <leaves N/Z reflecting A>
//     [i]     Mov(Reg(A), <mem M>)    // STA M
//     [i+1]   Mov(<mem M>, Reg(A))    // LDA M of the same M
//
// The pass drops [i+1].
//
// Pattern B, a move from memory to memory
//
// The same first two instructions, with [i+1] a move `Mov(M, dst)`,
// which is emitted as `LDA M; STA dst`:
//
//     [i-1]   <leaves N/Z reflecting A>
//     [i]     Mov(Reg(A), <mem M>)    // STA M
//     [i+1]   Mov(<mem M>, <dst_mem>) // LDA M; STA dst
//
// The pass rewrites [i+1] to `Mov(Reg(A), <dst_mem>)`, which drops the
// hidden LDA. That saves the bytes and cycles of one load and keeps A's
// value.
//
// The rewritten `Mov(Reg(A), dst)` is emitted as an `STA dst`, which
// leaves the flags alone, while the original `LDA M; STA dst` set N/Z
// from M, which equals A after [i], so the flags come out the same.
//
// Pattern C, flags from A
//
// When N and Z don't reflect A after the instruction before the
// `STA M` (a `JSR`, say), the `LDA M` is there for its flags.
// `ORA #$00` sets the same N/Z from A, which equals M, and like the
// load leaves C and V alone, in 2 cycles where the load takes 3 or 4:
//
//     Mov(Reg(A), <mem M>)    // STA M
//     Mov(<mem M>, Reg(A))    // LDA M
//
// becomes
//
//     Mov(Reg(A), <mem M>)    // STA M
//     Or(Imm(0), Reg(A))      // ORA #$00
//
// When nothing reads the flags, the load goes with no `ORA`. A
// volatile M is left alone.
//
// Soundness
//
// After [i-1], A holds some value V, N = bit7(V), and Z = (V == 0).
// After [i] (STA M), A = V and M = V, with the flags unchanged. After
// [i+1] (LDA M), A = M = V, N = bit7(V), and Z = (V == 0). So [i+1]
// changes nothing a reader could see: A is unchanged, and the flags
// already held what [i+1] would set. Dropping it is sound whether or
// not a later instruction reads A or the flags.
//
// The instruction before the store ([i-1])
//
// It qualifies when N and Z reflect A after it, which `nz_from_after`
// (asm_effects.h) gives for the code `asm_emit` writes. A load or a
// transfer into A, AND, ORA, EOR, ADC, SBC, PLA, a shift of A, and a
// compare of A with 0 qualify. A compare with anything else leaves N/Z
// from the subtraction, and an `Inc(M)`, `Dec(M)`, or shift of memory
// sets them from memory. A `Mov(A, A)` qualifies only when the code
// before it set N and Z from A, since `asm_emit` writes nothing for it,
// and the pass doesn't look that far back.
#include "passes/round_trip_load.h"

#include <utility>
#include <vector>

#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

bool operands_equal(const ir::Type_operand& a, const ir::Type_operand& b) {
  if (const auto* da = as<ir::Data>(a)) {
    const auto* db = as<ir::Data>(b);
    return db != nullptr && da->name == db->name && da->offset == db->offset;
  }
  if (const auto* za = as<ir::ZP>(a)) {
    const auto* zb = as<ir::ZP>(b);
    return zb != nullptr && za->address == zb->address && za->offset == zb->offset;
  }
  return false;
}

const ir::Mov* as_sta(const ir::Type_instruction& instr) {
  const auto* m = as<ir::Mov>(instr);
  if (m != nullptr && !m->is_volatile && is_reg_a(m->src) &&
      isa<ir::ZP, ir::Data>(m->dst)) {
    return m;
  }
  return nullptr;
}

bool is_lda_same_addr(const ir::Type_instruction& instr, const ir::Mov& sta) {
  const auto* m = as<ir::Mov>(instr);
  return m != nullptr && !m->is_volatile && is_reg_a(m->dst) &&
         operands_equal(m->src, sta.dst);
}

bool is_mem_to_mem_from(const ir::Type_instruction& instr, const ir::Mov& sta) {
  const auto* m = as<ir::Mov>(instr);
  return m != nullptr && !m->is_volatile && !isa<ir::Reg>(m->dst) &&
         operands_equal(m->src, sta.dst);
}

void rewrite_function(ir::Function& fn) {
  const std::vector<ir::Type_instruction>& instrs = fn.instructions;
  std::vector<ir::Type_instruction> out;
  out.reserve(instrs.size());
  bool changed = false;
  std::size_t i = 0;
  while (i < instrs.size()) {
    if (i + 2 < instrs.size() && nz_from_after(instrs[i], kLocA, false)) {
      if (const ir::Mov* sta = as_sta(instrs[i + 1])) {
        const ir::Type_instruction& third = instrs[i + 2];
        if (is_lda_same_addr(third, *sta)) {
          out.push_back(instrs[i]);
          out.push_back(instrs[i + 1]);
          i += 3;
          changed = true;
          continue;
        }
        if (is_mem_to_mem_from(third, *sta)) {
          const auto& mov = std::get<ir::Mov>(third);
          out.push_back(instrs[i]);
          out.push_back(instrs[i + 1]);
          out.push_back(ir::Mov{.src = ir::Reg{.reg = ir::A{}},
                                .dst = mov.dst,
                                .is_volatile = mov.is_volatile});
          i += 3;
          changed = true;
          continue;
        }
      }
    }
    if (i + 1 < instrs.size()) {
      if (const ir::Mov* sta = as_sta(instrs[i]);
          sta != nullptr && is_lda_same_addr(instrs[i + 1], *sta)) {
        out.push_back(instrs[i]);
        if (!flags_dead_at(instrs, i + 2)) {
          out.push_back(ir::Or{.src = ir::Imm{.value = 0},
                               .dst = ir::Reg{.reg = ir::A{}}});
        }
        i += 2;
        changed = true;
        continue;
      }
    }
    out.push_back(instrs[i]);
    ++i;
  }
  if (changed) {
    fn.instructions = std::move(out);
  }
}

}  // namespace

asm_ast::Program apply_round_trip_load_drop(asm_ast::Program prog) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      rewrite_function(*fn);
    }
  }
  return prog;
}

}  // namespace c6502::passes
