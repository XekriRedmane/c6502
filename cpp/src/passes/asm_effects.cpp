#include "passes/asm_effects.h"

#include <algorithm>
#include <string>
#include <vector>

#include "passes/decimal_arith.h"

namespace c6502::passes {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

Locs loc_of(const ir::Type_reg& reg) {
  switch (ir::kind(reg)) {
    case ir::Kind_reg::A:
      return kLocA;
    case ir::Kind_reg::X:
      return kLocX;
    case ir::Kind_reg::Y:
      return kLocY;
  }
  return 0;
}

Locs loc_of(const ir::Type_operand& op) {
  const auto* r = as<ir::Reg>(op);
  return r == nullptr ? 0 : loc_of(r->reg);
}

namespace {

Locs names_loc(const std::vector<std::string>& names) {
  Locs out = 0;
  for (const std::string& n : names) {
    if (n == "A") {
      out |= kLocA;
    } else if (n == "X") {
      out |= kLocX;
    } else if (n == "Y") {
      out |= kLocY;
    } else if (n == "C") {
      out |= kLocC;
    }
  }
  return out;
}

// Returns whether the emitter writes an `LDY #off` before the access of
// `op`.
bool has_setup(const ir::Type_operand& op) {
  return isa<ir::Indirect, ir::IndirectZp, ir::Frame, ir::Stack>(op);
}

// The index register the access of `op` reads.
Locs index_of(const ir::Type_operand& op) {
  if (const auto* d = as<ir::IndexedData>(op)) {
    return loc_of(d->index);
  }
  return isa<ir::IndirectY, ir::IndirectZpY>(op) ? kLocY : 0;
}

bool is_imm(const ir::Type_operand& op) {
  return isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh>(op);
}

// A byte that `LDA` and `STA` reach, `asm_emit`'s `is_memory_operand`,
// with a `Pseudo` taken as a `Data` byte.
bool is_memory(const ir::Type_operand& op) {
  return isa<ir::Stack, ir::Frame, ir::Data, ir::Indirect, ir::IndirectY, ir::IndirectZp,
             ir::IndirectZpY, ir::ZP, ir::Pseudo>(op);
}

// A byte that `LDX`, `STX`, `INC`, and the shifts reach with absolute or
// zero-page addressing.
bool is_absolute(const ir::Type_operand& op) { return isa<ir::Data, ir::ZP, ir::Pseudo>(op); }

bool is_x_indexed(const ir::Type_operand& op) {
  const auto* d = as<ir::IndexedData>(op);
  return d != nullptr && isa<ir::X>(d->index);
}

// The effects of a run of 6502 instructions, one added at a time in the
// order the emitter writes them.
class Code {
 public:
  // One instruction that reads `reads`, writes `writes`, and, when it
  // writes N and Z, sets them from the register `nz` (0 for anything
  // else).
  void op(Locs reads, Locs writes, Locs nz) {
    e_.reads |= reads & ~e_.writes;
    e_.writes |= writes;
    e_.nz = (writes & kLocNZ) != 0 ? nz : (e_.nz & ~writes);
  }
  // Adds a transfer such as `TXA` or `TAY`. N and Z then come from the
  // copied value, which every register that held it before still holds.
  void transfer(Locs from, Locs to) {
    const Locs same = (e_.nz & from) != 0 ? e_.nz : from;
    op(from, to | kLocNZ, 0);
    e_.nz = (same & ~to) | from | to;
  }
  // The `LDY #off` before an access of `operand`, when it has one.
  void setup(const ir::Type_operand& operand) {
    if (has_setup(operand)) {
      op(0, kLocY | kLocNZ, 0);
    }
  }
  void load(Locs reg, const ir::Type_operand& src) {
    setup(src);
    op(index_of(src), reg | kLocNZ, reg);
  }
  void store(Locs reg, const ir::Type_operand& dst) {
    setup(dst);
    op(reg | index_of(dst), 0, 0);
  }
  // An `ADC`, `SBC`, `AND`, `ORA`, `EOR`, or `CMP` of `src` into A, from
  // `acc_arith_src`, which reads `reads` besides and writes `writes`.
  void acc(const ir::Type_operand& src, Locs reads, Locs writes, Locs nz) {
    if (!(is_imm(src) || isa<ir::Stack, ir::Frame, ir::Data, ir::ZP, ir::Pseudo, ir::IndexedData,
                              ir::IndirectZp, ir::IndirectZpY, ir::IndirectY>(src))) {
      invalid();
      return;
    }
    setup(src);
    op(reads | index_of(src), writes, nz);
  }
  void invalid() { invalid_ = true; }
  Effects done() const {
    if (invalid_) {
      return Effects{.reads = kLocAll, .writes = kLocAll, .nz = 0};
    }
    return e_;
  }

 private:
  Effects e_;
  bool invalid_ = false;
};

// `Emitter::mov`, case for case and in its order.
void mov(Code& code, const ir::Type_operand& src, const ir::Type_operand& dst) {
  if (src == dst) {
    return;
  }
  const Locs s = loc_of(src);
  const Locs d = loc_of(dst);
  if (is_imm(src) && d != 0) {
    code.op(0, d | kLocNZ, d);
    return;
  }
  if (s != 0 && d != 0) {
    if (s == kLocA || d == kLocA) {
      code.transfer(s, d);
    } else {
      code.transfer(s, kLocA);
      code.transfer(kLocA, d);
    }
    return;
  }
  if (is_imm(src) && is_memory(dst)) {
    code.op(0, kLocA | kLocNZ, kLocA);
    code.store(kLocA, dst);
    return;
  }
  if (isa<ir::IndexedData>(src)) {
    const Locs index = index_of(src);
    if (d == kLocA || (d != 0 && d != index)) {
      code.load(d, src);
    } else if (is_memory(dst)) {
      code.load(kLocA, src);
      code.store(kLocA, dst);
    } else {
      code.invalid();
    }
    return;
  }
  if (isa<ir::IndexedData>(dst)) {
    if (s == kLocA) {
      code.store(kLocA, dst);
    } else {
      code.invalid();
    }
    return;
  }
  if (is_memory(src) && d == kLocA) {
    code.load(kLocA, src);
    return;
  }
  if (is_absolute(src) && d != 0) {
    code.load(d, src);
    return;
  }
  if (s != 0 && is_absolute(dst)) {
    code.store(s, dst);
    return;
  }
  if (s != 0 && is_memory(dst)) {
    if (s != kLocA) {
      code.transfer(s, kLocA);
    }
    code.store(kLocA, dst);
    return;
  }
  if (is_memory(src) && is_memory(dst)) {
    // asm_emit rejects these, since the source's `LDY #off` replaces
    // the destination's index.
    if (has_setup(src) && isa<ir::IndirectY, ir::IndirectZpY>(dst)) {
      code.invalid();
      return;
    }
    code.load(kLocA, src);
    code.store(kLocA, dst);
    return;
  }
  code.invalid();
}

// `Emitter::acc_shift`.
void shift(Code& code, const ir::Type_operand& dst, bool rotate) {
  const Locs c = rotate ? kLocC : 0;
  if (loc_of(dst) == kLocA) {
    code.op(kLocA | c, kLocA | kLocNZ | kLocC, kLocA);
  } else if (is_absolute(dst) || is_x_indexed(dst)) {
    code.op(c | index_of(dst), kLocNZ | kLocC, 0);
  } else if (isa<ir::Stack, ir::Frame>(dst)) {
    code.load(kLocA, dst);
    code.op(kLocA | c, kLocA | kLocNZ | kLocC, kLocA);
    code.store(kLocA, dst);
  } else {
    code.invalid();
  }
}

// `Emitter::step`.
void step(Code& code, const ir::Type_operand& dst) {
  const Locs r = loc_of(dst);
  if (r == kLocX || r == kLocY) {
    code.op(r, r | kLocNZ, r);
  } else if (is_absolute(dst) || is_x_indexed(dst)) {
    code.op(index_of(dst), kLocNZ, 0);
  } else {
    code.invalid();
  }
}

// `Emitter::compare`. `CPX` and `CPY` have only immediate and absolute
// modes. A compare with 0 sets N and Z from the register.
void compare(Code& code, const ir::Type_operand& left, const ir::Type_operand& right) {
  const Locs r = loc_of(left);
  if (r == 0 || loc_of(right) != 0) {
    code.invalid();
    return;
  }
  if (r != kLocA && !(is_imm(right) || is_absolute(right))) {
    code.invalid();
    return;
  }
  const auto* imm = as<ir::Imm>(right);
  const Locs nz = imm != nullptr && imm->value == 0 ? r : 0;
  if (r == kLocA) {
    if (isa<ir::Indirect>(right)) {
      code.setup(right);
      code.op(kLocA, kLocNZ | kLocC, nz);
      return;
    }
    code.acc(right, kLocA, kLocNZ | kLocC, nz);
    return;
  }
  code.op(r, kLocNZ | kLocC, nz);
}

// `Emitter::load_address`: the address's low byte, then its high byte.
void load_address(Code& code, const ir::Type_operand& src, const ir::Type_operand& dst) {
  // `shift_offset` in asm_emit.cpp names the high byte of these forms only.
  if (!isa<ir::Data, ir::ZP, ir::Frame, ir::Stack, ir::Pseudo>(dst)) {
    code.invalid();
    return;
  }
  if (isa<ir::Data>(src)) {
    for (int k = 0; k < 2; ++k) {
      code.op(0, kLocA | kLocNZ, kLocA);
      code.store(kLocA, dst);
    }
    return;
  }
  if (isa<ir::Frame, ir::Pseudo>(src)) {
    code.op(0, kLocC, 0);
    for (int k = 0; k < 2; ++k) {
      code.op(0, kLocA | kLocNZ, kLocA);
      code.op(kLocA | kLocC, kLocA | kLocNZ | kLocC | kLocV, kLocA);
      code.store(kLocA, dst);
    }
    return;
  }
  code.invalid();
}

// The expansion `asm_to_asm2` writes for a `FunctionPrologue`: the SSP
// subtract, the save of FP through `(SSP),Y`, the copy of SSP into FP,
// and the save of each callee-saved byte through `(FP),Y`.
void prologue(Code& code, const ir::FunctionPrologue& p) {
  if (p.arg_bytes + p.local_bytes == 0) {
    return;
  }
  const ir::Type_operand data = ir::Data{.name = "SSP", .offset = 0};
  const ir::Type_operand stack = ir::Stack{.offset = 1};
  code.op(0, kLocC, 0);
  for (int k = 0; k < 2; ++k) {
    code.load(kLocA, data);
    code.op(kLocA | kLocC, kLocA | kLocNZ | kLocC | kLocV, kLocA);
    code.store(kLocA, data);
  }
  for (int k = 0; k < 2; ++k) {
    code.load(kLocA, data);
    code.store(kLocA, stack);
  }
  for (int k = 0; k < 2; ++k) {
    code.load(kLocA, data);
    code.store(kLocA, data);
  }
  for (std::size_t k = 0; k < p.callee_saved_addrs.size(); ++k) {
    code.load(kLocA, data);
    code.store(kLocA, ir::Frame{.offset = 1});
  }
}

// `SED`, a `CLC` or `SEC`, an `LDA`, `ADC` or `SBC`, and `STA` per byte,
// and `CLD`. In decimal mode the NMOS 6502 sets N and Z from the binary
// sum, so N and Z don't hold the result in A.
void decimal(Code& code, const ir::DecimalArith& d) {
  code.op(0, kLocC, 0);
  for (std::size_t k = 0; k < d.dst.size(); ++k) {
    code.load(kLocA, d.left[k]);
    code.acc(d.right[k], kLocA | kLocC, kLocA | kLocNZ | kLocC | kLocV, 0);
    code.store(kLocA, d.dst[k]);
  }
}

}  // namespace

Effects effects(const ir::Type_instruction& instr) {
  Code code;
  using K = ir::Kind_instruction;
  switch (ir::kind(instr)) {
    case K::Mov: {
      const auto& m = std::get<ir::Mov>(instr);
      if (m.is_volatile && m.src == m.dst && !isa<ir::Reg>(m.src)) {
        // `asm_to_asm2` spells out `LDA v; STA v` for `v = v` on a
        // volatile `v`.
        const ir::Type_operand a = ir::Reg{.reg = ir::A{}};
        mov(code, m.src, a);
        mov(code, a, m.dst);
        break;
      }
      mov(code, m.src, m.dst);
      break;
    }
    case K::Add:
    case K::Sub: {
      const auto* add = as<ir::Add>(instr);
      const auto& src = add != nullptr ? add->src : std::get<ir::Sub>(instr).src;
      const auto& dst = add != nullptr ? add->dst : std::get<ir::Sub>(instr).dst;
      if (loc_of(dst) != kLocA) {
        code.invalid();
        break;
      }
      code.acc(src, kLocA | kLocC, kLocA | kLocNZ | kLocC | kLocV, kLocA);
      break;
    }
    case K::And:
    case K::Or: {
      const auto* a = as<ir::And>(instr);
      const auto& src = a != nullptr ? a->src : std::get<ir::Or>(instr).src;
      const auto& dst = a != nullptr ? a->dst : std::get<ir::Or>(instr).dst;
      if (loc_of(dst) != kLocA) {
        code.invalid();
        break;
      }
      code.acc(src, kLocA, kLocA | kLocNZ, kLocA);
      break;
    }
    case K::Xor: {
      const auto& x = std::get<ir::Xor>(instr);
      if (loc_of(x.dst) != kLocA || (loc_of(x.src1) != kLocA && loc_of(x.src2) != kLocA)) {
        code.invalid();
        break;
      }
      code.acc(loc_of(x.src1) == kLocA ? x.src2 : x.src1, kLocA, kLocA | kLocNZ, kLocA);
      break;
    }
    case K::Compare: {
      const auto& c = std::get<ir::Compare>(instr);
      compare(code, c.left, c.right);
      break;
    }
    case K::BitTest:
      if (is_absolute(std::get<ir::BitTest>(instr).src)) {
        code.op(kLocA, kLocNZ | kLocV, 0);
      } else {
        code.invalid();
      }
      break;
    case K::Inc:
      step(code, std::get<ir::Inc>(instr).dst);
      break;
    case K::Dec:
      step(code, std::get<ir::Dec>(instr).dst);
      break;
    case K::ArithmeticShiftLeft:
      shift(code, std::get<ir::ArithmeticShiftLeft>(instr).dst, false);
      break;
    case K::LogicalShiftRight:
      shift(code, std::get<ir::LogicalShiftRight>(instr).dst, false);
      break;
    case K::RotateLeft:
      shift(code, std::get<ir::RotateLeft>(instr).dst, true);
      break;
    case K::RotateRight:
      shift(code, std::get<ir::RotateRight>(instr).dst, true);
      break;
    case K::Push:
      if (loc_of(std::get<ir::Push>(instr).src) == kLocA) {
        code.op(kLocA, 0, 0);
      } else {
        code.invalid();
      }
      break;
    case K::Pop:
      if (loc_of(std::get<ir::Pop>(instr).dst) == kLocA) {
        code.op(0, kLocA | kLocNZ, kLocA);
      } else {
        code.invalid();
      }
      break;
    case K::ClearCarry:
    case K::SetCarry:
      code.op(0, kLocC, 0);
      break;
    case K::LoadAddress: {
      const auto& l = std::get<ir::LoadAddress>(instr);
      load_address(code, l.src, l.dst);
      break;
    }
    case K::Call: {
      const auto& c = std::get<ir::Call>(instr);
      Locs writes = kLocA | kLocNZ | kLocC | kLocV;
      if (std::find(c.preserves.begin(), c.preserves.end(), "X") == c.preserves.end()) {
        writes |= kLocX;
      }
      if (std::find(c.preserves.begin(), c.preserves.end(), "Y") == c.preserves.end()) {
        writes |= kLocY;
      }
      code.op(names_loc(c.reg_args), writes, 0);
      break;
    }
    case K::Jump:
      code.op(names_loc(std::get<ir::Jump>(instr).reg_args), 0, 0);
      break;
    case K::Return: {
      const auto& r = std::get<ir::Return>(instr);
      code.op((r.save_a ? kLocA : 0) | (r.save_x ? kLocX : 0) | (r.save_y ? kLocY : 0) |
                  (r.save_c ? kLocC : 0),
              0, 0);
      break;
    }
    case K::Ret: {
      const auto& r = std::get<ir::Ret>(instr);
      code.op((r.save_a ? kLocA : 0) | (r.save_x ? kLocX : 0) | (r.save_y ? kLocY : 0) |
                  (r.save_c ? kLocC : 0),
              0, 0);
      break;
    }
    case K::FunctionPrologue:
      prologue(code, std::get<ir::FunctionPrologue>(instr));
      break;
    case K::AllocateStack:
      if (std::get<ir::AllocateStack>(instr).bytes != 0) {
        code.op(0, kLocA | kLocNZ | kLocC | kLocV, kLocA);
      }
      break;
    case K::DecimalArith:
      decimal(code, std::get<ir::DecimalArith>(instr));
      break;
    case K::JumpTable: {
      // `ASL; TAY` (`TAX`), then loads of A pushed for the `RTS`.
      const Locs index = std::get<ir::JumpTable>(instr).index == "X" ? kLocX : kLocY;
      code.op(kLocA, kLocA | kLocNZ | kLocC, kLocA);
      code.transfer(kLocA, index);
      code.op(index, kLocA | kLocNZ, kLocA);
      break;
    }
    case K::Phi: {
      const auto& p = std::get<ir::Phi>(instr);
      Locs reads = 0;
      for (const auto& arg : p.args) {
        reads |= loc_of(std::get<ir::AsmPhiArg>(arg).source);
      }
      code.op(reads, loc_of(p.dst), 0);
      break;
    }
    case K::StackPointerToX:
      code.op(0, kLocX | kLocNZ, kLocX);
      break;
    case K::ResetStack:
      // `LDX #$FF; TXS`, and with `soft_stack` the stores of
      // `__ssp_init` into SSP through A.
      code.op(0, kLocX | kLocNZ, kLocX);
      if (std::get<ir::ResetStack>(instr).soft_stack) {
        load_address(code, ir::Data{.name = "__ssp_init", .offset = 0},
                     ir::Data{.name = "SSP", .offset = 0});
      }
      break;
    case K::Label:
    case K::Branch:
    case K::JumpIndirect:
    case K::SetDecimal:
    case K::ClearDecimal:
      break;
  }
  return code.done();
}

bool writes_a(const ir::Type_instruction& instr) { return (effects(instr).writes & kLocA) != 0; }
bool writes_x(const ir::Type_instruction& instr) { return (effects(instr).writes & kLocX) != 0; }
bool writes_y(const ir::Type_instruction& instr) { return (effects(instr).writes & kLocY) != 0; }

bool nz_from_after(const ir::Type_instruction& instr, Locs reg, bool before) {
  const Effects e = effects(instr);
  if ((e.writes & kLocNZ) == 0) {
    return before && (e.writes & reg) == 0;
  }
  return (e.nz & reg) != 0;
}

}  // namespace c6502::passes
