#include "passes/asm_effects.h"

#include <algorithm>
#include <bit>
#include <optional>
#include <string>
#include <vector>

#include "passes/asm_operands.h"
#include "passes/operand_rewrite.h"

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

bool is_memory_operand(const ir::Type_operand& op) {
  return is_memory(op) || isa<ir::IndexedData>(op);
}

ir::Type_operand data(const char* name, asdl::Int offset) {
  return ir::Data{.name = name, .offset = offset};
}

// Returns the operand of the byte `k` bytes after the one `op` names,
// as `shift_offset` in asm_emit.cpp does.
ir::Type_operand shifted(const ir::Type_operand& op, asdl::Int k) {
  switch (ir::kind(op)) {
    case ir::Kind_operand::Frame:
      return ir::Frame{.offset = std::get<ir::Frame>(op).offset + k};
    case ir::Kind_operand::Stack:
      return ir::Stack{.offset = std::get<ir::Stack>(op).offset + k};
    case ir::Kind_operand::Data: {
      const auto& d = std::get<ir::Data>(op);
      return ir::Data{.name = d.name, .offset = d.offset + k};
    }
    case ir::Kind_operand::ZP: {
      const auto& z = std::get<ir::ZP>(op);
      return ir::ZP{.address = z.address, .offset = z.offset + k};
    }
    case ir::Kind_operand::Pseudo: {
      const auto& p = std::get<ir::Pseudo>(op);
      return ir::Pseudo{.name = p.name, .offset = p.offset + k};
    }
    default:
      return op;
  }
}

MemLoc hardware_stack() { return MemLoc{.kind = MemLoc::Kind::kHardwareStack}; }

// The effects of a run of 6502 instructions, one added at a time in the
// order the emitter writes them. The memory it reads and writes is
// recorded in `mem` when that isn't null.
class Code {
 public:
  explicit Code(MemEffects* mem = nullptr) : mem_(mem) {}

  // Records a read or a write of the memory operand `op` and the read of
  // the bytes its address comes from. Does nothing for a register or an
  // immediate.
  void read_mem(const ir::Type_operand& op) {
    if (mem_ != nullptr && is_memory_operand(op)) {
      for (MemLoc& l : address_bytes(op)) {
        add(mem_->reads, std::move(l));
      }
      add(mem_->reads, operand_loc(op));
    }
  }
  void write_mem(const ir::Type_operand& op) {
    if (mem_ != nullptr && is_memory_operand(op)) {
      for (MemLoc& l : address_bytes(op)) {
        add(mem_->reads, std::move(l));
      }
      add(mem_->writes, operand_loc(op));
    }
  }
  void read_loc(MemLoc l) {
    if (mem_ != nullptr) add(mem_->reads, std::move(l));
  }
  void write_loc(MemLoc l) {
    if (mem_ != nullptr) add(mem_->writes, std::move(l));
  }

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
    read_mem(src);
  }
  void store(Locs reg, const ir::Type_operand& dst) {
    setup(dst);
    op(reg | index_of(dst), 0, 0);
    write_mem(dst);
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
    read_mem(src);
  }
  void invalid() { invalid_ = true; }
  bool rejected() const { return invalid_; }
  Effects done() const {
    if (invalid_) {
      return Effects{.reads = kLocAll, .writes = kLocAll, .nz = 0};
    }
    return e_;
  }
  void done_memory() {
    if (invalid_ && mem_ != nullptr) {
      *mem_ = MemEffects{.reads = {MemLoc{}}, .writes = {MemLoc{}}};
    }
  }

 private:
  static void add(std::vector<MemLoc>& out, MemLoc l) {
    if (std::find(out.begin(), out.end(), l) == out.end()) {
      out.push_back(std::move(l));
    }
  }

  Effects e_;
  bool invalid_ = false;
  MemEffects* mem_;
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
    // `Emitter::mov` rejects these.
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
    code.read_mem(dst);
    code.write_mem(dst);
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
    code.read_mem(dst);
    code.write_mem(dst);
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
      code.read_mem(right);
      return;
    }
    code.acc(right, kLocA, kLocNZ | kLocC, nz);
    return;
  }
  code.op(r, kLocNZ | kLocC, nz);
  code.read_mem(right);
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
      code.store(kLocA, shifted(dst, k));
    }
    return;
  }
  if (isa<ir::Frame, ir::Pseudo>(src)) {
    code.op(0, kLocC, 0);
    for (int k = 0; k < 2; ++k) {
      // `LDA FP+k`. A `Pseudo` whose address is taken becomes a frame
      // slot.
      code.op(0, kLocA | kLocNZ, kLocA);
      code.read_loc(operand_loc(data("FP", k)));
      code.op(kLocA | kLocC, kLocA | kLocNZ | kLocC | kLocV, kLocA);
      code.store(kLocA, shifted(dst, k));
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
  // The code lowers SSP by `drop` and makes FP equal to it, so a byte it
  // stores through either is the byte `drop` below that offset from SSP
  // on entry.
  const asdl::Int drop = p.local_bytes + 2;
  code.op(0, kLocC, 0);
  for (int k = 0; k < 2; ++k) {
    code.load(kLocA, data("SSP", k));
    code.op(kLocA | kLocC, kLocA | kLocNZ | kLocC | kLocV, kLocA);
    code.store(kLocA, data("SSP", k));
  }
  for (int k = 0; k < 2; ++k) {
    code.load(kLocA, data("FP", k));
    code.store(kLocA, ir::Stack{.offset = p.local_bytes + 1 + k - drop});
  }
  for (int k = 0; k < 2; ++k) {
    code.load(kLocA, data("SSP", k));
    code.store(kLocA, data("FP", k));
  }
  for (std::size_t i = 0; i < p.callee_saved_addrs.size(); ++i) {
    code.load(kLocA, ir::ZP{.address = p.callee_saved_addrs[i], .offset = 0});
    code.store(kLocA, ir::Stack{.offset = static_cast<asdl::Int>(i) + 1 - drop});
  }
}

// The registers and flags of `Ret`'s teardown (`ret` in asm_to_asm2.cpp)
// and its `RTS`, given as one operation. `Code` follows no values, so
// a teardown described one instruction at a time would count a register
// that it pushes and pulls back as written.
//
// The teardown pushes the registers and the carry that hold the result
// (`save_a`, `save_x`, `save_y`, `save_c`) and pulls them back after its
// arithmetic on SSP and FP, so they hold at the `RTS` what they held at
// the start. A `save_x` pushes A too. The `CLC; ADC` writes C and V, and
// the `PHP` and `PLP` around it restore both for a carry return. The
// `(FP),Y` reads leave Y holding the slot's offset, and X carries FP's
// low byte. N and Z come from the last `PLA` when A is kept, from the
// `PLA; TAY` when Y is kept and A isn't, and otherwise from the `TXA`
// that copies FP's low byte, except in a carry return that keeps no
// register, whose last `PLP` restores N and Z.
void ret(Code& code, const ir::Ret& r) {
  const Locs result = (r.save_a ? kLocA : 0) | (r.save_x ? kLocX : 0) |
                      (r.save_y ? kLocY : 0) | (r.save_c ? kLocC : 0);
  if (r.arg_bytes + r.local_bytes == 0) {
    code.op(result, 0, 0);
    return;
  }
  const bool keeps_a = r.save_a || r.save_x;
  Locs writes = kLocAll & ~result & ~(keeps_a ? kLocA : 0) & ~(r.save_c ? kLocV : 0);
  Locs nz = kLocA | kLocX;
  if (keeps_a) {
    nz = kLocA;
  } else if (r.save_y) {
    nz = kLocA | kLocY;
  } else if (r.save_c) {
    writes &= ~kLocNZ;
    nz = 0;
  }
  code.op(result | (keeps_a ? kLocA : 0), writes, nz);
}

// The memory of `Ret`'s teardown (`ret` in asm_to_asm2.cpp) and its
// `RTS`.
void ret_memory(Code& code, const ir::Ret& r) {
  const auto rts = [&] { code.read_loc(hardware_stack()); };
  if (r.arg_bytes + r.local_bytes == 0) {
    rts();
    return;
  }
  if (r.save_a || r.save_x || r.save_y || r.save_c) {
    code.write_loc(hardware_stack());
    code.read_loc(hardware_stack());
  }
  for (std::size_t i = 0; i < r.callee_saved_addrs.size(); ++i) {
    code.read_mem(ir::Frame{.offset = static_cast<asdl::Int>(i) + 1});
    code.write_mem(ir::ZP{.address = r.callee_saved_addrs[i], .offset = 0});
  }
  for (int k = 0; k < 2; ++k) {
    code.read_mem(data("FP", k));
    code.write_mem(data("SSP", k));
  }
  for (int k = 0; k < 2; ++k) {
    code.read_mem(ir::Frame{.offset = r.local_bytes + 1 + k});
  }
  code.write_mem(data("FP", 1));
  code.write_mem(data("FP", 0));
  rts();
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

// Adds the code of `instr` to `code`, in the order the emitter writes
// it.
void describe(const ir::Type_instruction& instr, Code& code) {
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
        code.read_mem(std::get<ir::BitTest>(instr).src);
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
        code.write_loc(hardware_stack());
      } else {
        code.invalid();
      }
      break;
    case K::Pop:
      if (loc_of(std::get<ir::Pop>(instr).dst) == kLocA) {
        code.op(0, kLocA | kLocNZ, kLocA);
        code.read_loc(hardware_stack());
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
      // The `JSR` and the function it calls.
      const ir::Type_operand callee = ir::Data{.name = c.name, .offset = 0};
      code.read_loc(MemLoc{.kind = MemLoc::Kind::kCallRead, .op = callee});
      code.write_loc(MemLoc{.kind = MemLoc::Kind::kCallWrite, .op = callee});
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
      code.read_loc(hardware_stack());
      break;
    }
    case K::Ret: {
      const auto& r = std::get<ir::Ret>(instr);
      ret(code, r);
      ret_memory(code, r);
      break;
    }
    case K::FunctionPrologue:
      prologue(code, std::get<ir::FunctionPrologue>(instr));
      break;
    case K::AllocateStack:
      if (std::get<ir::AllocateStack>(instr).bytes != 0) {
        code.op(0, kLocA | kLocNZ | kLocC | kLocV, kLocA);
        for (int k = 0; k < 2; ++k) {
          code.read_mem(data("SSP", k));
          code.write_mem(data("SSP", k));
        }
      }
      break;
    case K::DecimalArith:
      decimal(code, std::get<ir::DecimalArith>(instr));
      break;
    case K::JumpTable: {
      // `ASL; TAY` (`TAX`), then loads of A pushed for the `RTS`.
      const auto& t = std::get<ir::JumpTable>(instr);
      const Locs index = t.index == "X" ? kLocX : kLocY;
      code.op(kLocA, kLocA | kLocNZ | kLocC, kLocA);
      code.transfer(kLocA, index);
      code.op(index, kLocA | kLocNZ, kLocA);
      code.read_loc(MemLoc{.kind = MemLoc::Kind::kObject, .op = data(t.table.c_str(), 0)});
      code.write_loc(hardware_stack());
      code.read_loc(hardware_stack());
      break;
    }
    case K::Phi: {
      const auto& p = std::get<ir::Phi>(instr);
      Locs reads = 0;
      for (const auto& arg : p.args) {
        reads |= loc_of(std::get<ir::AsmPhiArg>(arg).source);
        code.read_mem(std::get<ir::AsmPhiArg>(arg).source);
      }
      code.op(reads, loc_of(p.dst), 0);
      code.write_mem(p.dst);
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
    case K::JumpIndirect: {
      // `JMP (src)` reads the target's address from `src` and the byte
      // after it.
      const auto& src = std::get<ir::JumpIndirect>(instr).src;
      code.read_mem(src);
      code.read_mem(shifted(src, 1));
      break;
    }
    case K::Label:
    case K::Branch:
    case K::SetDecimal:
    case K::ClearDecimal:
      break;
  }
}

}  // namespace

Effects effects(const ir::Type_instruction& instr) {
  Code code;
  describe(instr, code);
  return code.done();
}

MemEffects memory_effects(const ir::Type_instruction& instr) {
  MemEffects out;
  Code code(&out);
  describe(instr, code);
  code.done_memory();
  return out;
}

MemLoc operand_loc(const ir::Type_operand& op) {
  if (const auto* z = as<ir::ZP>(op)) {
    return MemLoc{.kind = MemLoc::Kind::kOperand,
                  .op = ir::ZP{.address = z->address + z->offset, .offset = 0}};
  }
  if (const auto* d = as<ir::Data>(op); d != nullptr && d->offset != 0) {
    return MemLoc{.kind = MemLoc::Kind::kOperand, .op = slot_byte_data(d->name, d->offset)};
  }
  return MemLoc{.kind = MemLoc::Kind::kOperand, .op = op};
}

std::vector<MemLoc> address_bytes(const ir::Type_operand& op) {
  const auto pair = [](const char* name) {
    return std::vector<MemLoc>{operand_loc(data(name, 0)), operand_loc(data(name, 1))};
  };
  switch (ir::kind(op)) {
    case ir::Kind_operand::Frame:
      return pair("FP");
    case ir::Kind_operand::Stack:
      return pair("SSP");
    case ir::Kind_operand::Indirect:
    case ir::Kind_operand::IndirectY:
      return pair("DPTR");
    case ir::Kind_operand::IndirectZp:
    case ir::Kind_operand::IndirectZpY: {
      const auto* p = as<ir::IndirectZp>(op);
      const asdl::Int a = p != nullptr ? p->address : std::get<ir::IndirectZpY>(op).address;
      // `(zp),Y` reads the pointer's high byte from `zp+1` in page 0.
      return {operand_loc(ir::ZP{.address = a, .offset = 0}),
              operand_loc(ir::ZP{.address = (a + 1) & 0xFF, .offset = 0})};
    }
    default:
      return {};
  }
}

Locs kills(const ir::Type_instruction& instr, const Effects& e) {
  return isa<ir::Call>(instr) ? e.writes : static_cast<Locs>(e.writes & ~e.reads);
}

Homes PseudoHomes::of(const ir::Pseudo& p) const {
  const Homes* h = named.find(p.name);
  const Homes out = h != nullptr ? *h : others;
  return p.offset == 0 ? out : static_cast<Homes>(out & kHomesInMemory);
}

namespace {

// The most colorings `effects` with homes takes apart. With more, it
// returns that the instruction reads and writes everything. A BCD chain
// on bytes of six pseudos in memory has 64.
constexpr std::size_t kMaxColorings = 256;

// Returns the names of the pseudos `instr` names, each once, in the
// order of its operands.
std::vector<std::string> pseudo_names(const ir::Type_instruction& instr) {
  std::vector<std::string> out;
  auto note = [&](const ir::Type_operand& op) {
    if (const auto* p = as<ir::Pseudo>(op)) {
      if (std::find(out.begin(), out.end(), p->name) == out.end()) out.push_back(p->name);
    }
  };
  for_each_operand<true>(instr, note);
  return out;
}

// The effects over every coloring of `instr` that the emitter takes, or
// none when the emitter takes none or there are more than
// `kMaxColorings`. Each pseudo takes a home of `homes`, the same
// for every operand that names it. A byte of memory is a `Data` byte of
// a name no operand has, which `effects` treats as `ZP` treats it, and a
// frame slot is a `Frame` byte apart from every other pseudo's.
std::optional<EffectsBeforeAllocation> colored_effects(const ir::Type_instruction& instr,
                                                       const PseudoHomes& homes) {
  const std::vector<std::string> names = pseudo_names(instr);
  std::vector<Homes> choices(names.size());
  std::size_t count = 1;
  for (std::size_t k = 0; k < names.size(); ++k) {
    choices[k] = kHomesAny;
    auto narrow = [&](const ir::Type_operand& op) {
      if (const auto* p = as<ir::Pseudo>(op); p != nullptr && p->name == names[k]) {
        choices[k] &= homes.of(*p);
      }
    };
    for_each_operand<true>(instr, narrow);
    count *= static_cast<std::size_t>(std::popcount(static_cast<unsigned>(choices[k])));
  }
  if (count == 0 || count > kMaxColorings) {
    return std::nullopt;
  }
  std::vector<std::vector<Homes>> options(names.size());
  for (std::size_t k = 0; k < names.size(); ++k) {
    for (const Homes h : {kHomeAbsolute, kHomeFrame, kHomeX, kHomeY}) {
      if ((choices[k] & h) != 0) options[k].push_back(h);
    }
  }
  std::optional<EffectsBeforeAllocation> out;
  std::vector<std::size_t> at(names.size(), 0);
  while (true) {
    ir::Type_instruction colored = instr;
    for_each_operand_mut(colored, [&](ir::Type_operand& op) {
      const auto* p = as<ir::Pseudo>(op);
      if (p == nullptr) return;
      const auto k = static_cast<std::size_t>(
          std::find(names.begin(), names.end(), p->name) - names.begin());
      switch (options[k][at[k]]) {
        case kHomeAbsolute:
          op = ir::Data{.name = "%" + p->name, .offset = p->offset};
          break;
        case kHomeFrame:
          op = ir::Frame{.offset = static_cast<asdl::Int>(16 * k) + p->offset};
          break;
        case kHomeX:
          op = ir::Reg{.reg = ir::X{}};
          break;
        default:
          op = ir::Reg{.reg = ir::Y{}};
      }
    });
    Code code;
    describe(colored, code);
    if (!code.rejected()) {
      const Effects e = code.done();
      const Locs k = kills(colored, e);
      if (!out) {
        out = EffectsBeforeAllocation{.reads = e.reads, .writes = e.writes, .kills = k, .nz = e.nz};
      } else {
        out->reads |= e.reads;
        out->writes |= e.writes;
        out->kills &= k;
        out->nz &= e.nz;
      }
    }
    std::size_t k = 0;
    for (; k < names.size(); ++k) {
      if (++at[k] < options[k].size()) break;
      at[k] = 0;
    }
    if (k == names.size()) break;
  }
  return out;
}

}  // namespace

EffectsBeforeAllocation effects(const ir::Type_instruction& instr, const PseudoHomes& homes) {
  constexpr EffectsBeforeAllocation kAll{.reads = kLocAll, .writes = kLocAll};
  if (const auto* phi = as<ir::Phi>(instr)) {
    EffectsBeforeAllocation out;
    for (const auto& a : phi->args) {
      const ir::Type_instruction copy = ir::Mov{.src = std::get<ir::AsmPhiArg>(a).source, .dst = phi->dst};
      const std::optional<EffectsBeforeAllocation> e = colored_effects(copy, homes);
      if (!e) return kAll;
      out.reads |= e->reads;
      out.writes |= e->writes;
    }
    return out;
  }
  return colored_effects(instr, homes).value_or(kAll);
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
