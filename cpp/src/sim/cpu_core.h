// The instruction semantics of the simulator's 6502, written once for
// any machine `M` that supplies the registers and the memory. `Cpu`
// instantiates it with bytes, and the symbolic 6502 of
// cpp/tests/symbolic_6502.h, which proves the effects table, with
// symbolic bytes. Both therefore execute each instruction by the same
// code.
//
// Each function follows the py65 method of the same purpose in
// py65/devices/mpu6502.py, read by read and write by write, since
// `Cpu` calls its read and write callbacks in that order. A flag set
// from data is set with `select`
// instead of an `if`, so that the symbolic machine computes it as a
// function of its inputs. Control flow that depends on data (a taken
// branch, decimal mode, an indirect jump) goes through `M::decide` or
// `M::jump_target`. The symbolic machine follows each way of a
// decision, and throws when a jump's target differs between states.
//
// `M` provides:
//   Byte, Addr               the types of a byte and an address
//   a, x, y, sp, p           Byte registers
//   pc                       std::uint16_t, always a known value
//   read(Addr), write(Addr, Byte)
//   fetch(std::uint16_t)     a byte of the instruction stream, as a
//                            std::uint8_t
//   decide(c)                the truth of a condition, as a bool
//   jump_target(Addr)        an address that PC takes, as a std::uint16_t
//   extra_cycle()            one cycle more for a taken branch
//   index_cycle(base, addr)  the cycle an indexed read adds when `addr`
//                            is on another page than `base`
//
// The intermediate values of the arithmetic are `int` in `Cpu`, from
// C++'s promotion of `std::uint8_t`. The symbolic machine's arithmetic
// on bytes gives a 16-bit value, which is wide enough for every
// intermediate here, since none exceeds 511 and only bit 7 is read of
// the ones that can be negative.
#pragma once

#include <cstdint>
#include <stdexcept>

namespace c6502::sim {

// A step that py65 can't take. py65 raises `IndexError` when it reads a
// word at $FFFF, since the word's high byte would be at $10000.
class CpuError : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;

  // When `run` throws it, the instructions the run executed before the
  // one that failed.
  std::uint64_t instructions = 0;
};

// The bits of the status register P.
struct StatusBits {
  static constexpr std::uint8_t kCarry = 0x01;
  static constexpr std::uint8_t kZero = 0x02;
  static constexpr std::uint8_t kInterrupt = 0x04;
  static constexpr std::uint8_t kDecimal = 0x08;
  static constexpr std::uint8_t kBreak = 0x10;
  static constexpr std::uint8_t kUnused = 0x20;
  static constexpr std::uint8_t kOverflow = 0x40;
  static constexpr std::uint8_t kNegative = 0x80;
};

// Returns `t` when `c` holds and `f` otherwise. The symbolic machine
// overloads it for its own condition type.
constexpr int select(bool c, int t, int f) { return c ? t : f; }

template <class M>
class Core : public StatusBits {
 public:
  using Byte = typename M::Byte;
  using Addr = typename M::Addr;

  // Executes the instruction whose opcode `op` the caller has fetched,
  // with PC at the byte after it.
  static void execute(M& m, std::uint8_t op);

 private:
  // `WordAt`, which py65 reads past the end of its memory at $FFFF.
  static std::uint16_t word_at(M& m, std::uint16_t addr) {
    const std::uint8_t lo = m.fetch(addr);
    if (addr == 0xFFFF) throw CpuError("py65 reads a word at $FFFF, whose high byte is past the end of memory");
    return static_cast<std::uint16_t>(lo | (m.fetch(static_cast<std::uint16_t>(addr + 1)) << 8));
  }

  // `WrapAt`: the high byte is in the same page.
  static Addr wrap_at(M& m, Addr addr) {
    const Byte lo = m.read(addr);
    const Byte hi = m.read(static_cast<Addr>((addr & 0xFF00) | ((addr + 1) & 0xFF)));
    return static_cast<Addr>(lo | (hi << 8));
  }

  static void push(M& m, Byte value) {
    m.write(static_cast<Addr>(0x100 + m.sp), value);
    m.sp = static_cast<Byte>(m.sp - 1);
  }

  static Byte pop(M& m) {
    m.sp = static_cast<Byte>(m.sp + 1);
    return m.read(static_cast<Addr>(0x100 + m.sp));
  }

  static void flags_nz(M& m, Byte value) {
    m.p &= static_cast<std::uint8_t>(~(kZero | kNegative));
    m.p |= select(value == 0, kZero, value & kNegative);
  }

  static Addr zp(M& m) { return static_cast<Addr>(m.fetch(m.pc)); }
  static Addr absolute(M& m) { return word_at(m, m.pc); }
  static Addr zero_page_x(M& m) { return static_cast<Addr>((m.x + m.fetch(m.pc)) & 0xFF); }
  static Addr zero_page_y(M& m) { return static_cast<Addr>((m.y + m.fetch(m.pc)) & 0xFF); }
  static Addr indirect_x(M& m) { return wrap_at(m, static_cast<Addr>((m.fetch(m.pc) + m.x) & 0xFF)); }

  static Addr indirect_y(M& m) {
    const Addr base = wrap_at(m, static_cast<Addr>(m.fetch(m.pc)));
    const auto addr = static_cast<Addr>(base + m.y);
    m.index_cycle(base, addr);
    return addr;
  }

  static Addr absolute_x(M& m) {
    const Addr base = word_at(m, m.pc);
    const auto addr = static_cast<Addr>(base + m.x);
    m.index_cycle(base, addr);
    return addr;
  }

  static Addr absolute_y(M& m) {
    const Addr base = word_at(m, m.pc);
    const auto addr = static_cast<Addr>(base + m.y);
    m.index_cycle(base, addr);
    return addr;
  }

  // `opBCL` and `opBST` with `BranchRelAddr`. py65 doesn't mask PC until
  // the end of the step, and a page compared after masking is the same.
  template <class Cond>
  static void branch(M& m, const Cond& taken) {
    if (!m.decide(taken)) {
      ++m.pc;
      return;
    }
    m.extra_cycle();
    const std::uint8_t offset = m.fetch(m.pc);
    ++m.pc;
    const auto target =
        static_cast<std::uint16_t>((offset & kNegative) != 0 ? m.pc - (offset ^ 0xFF) - 1 : m.pc + offset);
    if ((m.pc & 0xFF00) != (target & 0xFF00)) m.extra_cycle();
    m.pc = target;
  }

  static void adc(M& m, Byte data) {
    const auto carry = m.p & kCarry;
    if (m.decide((m.p & kDecimal) != 0)) {
      auto nibble0 = (data & 0xF) + (m.a & 0xF) + carry;
      const auto halfcarry = nibble0 > 9;
      const auto adjust0 = select(halfcarry, 6, 0);
      auto nibble1 = ((data >> 4) & 0xF) + ((m.a >> 4) & 0xF) + select(halfcarry, 1, 0);
      const auto decimalcarry = nibble1 > 9;
      const auto adjust1 = select(decimalcarry, 6, 0);
      // The flags come from the ALU's output before the adjustment.
      nibble0 = nibble0 & 0xF;
      nibble1 = nibble1 & 0xF;
      const auto aluresult = (nibble1 << 4) + nibble0;
      nibble0 = (nibble0 + adjust0) & 0xF;
      nibble1 = (nibble1 + adjust1) & 0xF;
      m.p &= static_cast<std::uint8_t>(~(kCarry | kOverflow | kNegative | kZero));
      m.p |= select(aluresult == 0, kZero, aluresult & kNegative);
      m.p |= select(decimalcarry, kCarry, 0);
      m.p |= select((~(m.a ^ data) & (m.a ^ aluresult) & kNegative) != 0, kOverflow, 0);
      m.a = static_cast<Byte>((nibble1 << 4) + nibble0);
      return;
    }
    const auto result = data + m.a + carry;
    m.p &= static_cast<std::uint8_t>(~(kCarry | kOverflow | kNegative | kZero));
    m.p |= select((~(m.a ^ data) & (m.a ^ result) & kNegative) != 0, kOverflow, 0);
    m.p |= select(result > 0xFF, kCarry, 0);
    const auto value = static_cast<Byte>(result);
    m.p |= select(value == 0, kZero, value & kNegative);
    m.a = value;
  }

  static void sbc(M& m, Byte data) {
    const auto carry = m.p & kCarry;
    const auto inverted = ~data & 0xFF;
    if (m.decide((m.p & kDecimal) != 0)) {
      const auto nibble0 = (m.a & 0xF) + (inverted & 0xF) + carry;
      const auto borrow0 = nibble0 <= 0xF;
      const auto adjust0 = select(borrow0, 10, 0);
      const auto nibble1 = ((m.a >> 4) & 0xF) + ((inverted >> 4) & 0xF) + select(borrow0, 0, 1);
      const auto adjust1 = select(nibble1 <= 0xF, 10 << 4, 0);
      // The flags come from the ALU's output before the adjustment.
      const auto sum = m.a + inverted + carry;
      const auto decimalcarry = sum > 0xFF;
      const auto aluresult = sum & 0xFF;
      const auto low = (aluresult + adjust0) & 0xF;
      const auto high = ((aluresult + adjust1) >> 4) & 0xF;
      m.p &= static_cast<std::uint8_t>(~(kCarry | kZero | kNegative | kOverflow));
      m.p |= select(aluresult == 0, kZero, aluresult & kNegative);
      m.p |= select(decimalcarry, kCarry, 0);
      m.p |= select(((m.a ^ data) & (m.a ^ aluresult) & kNegative) != 0, kOverflow, 0);
      m.a = static_cast<Byte>((high << 4) + low);
      return;
    }
    const auto result = m.a + inverted + carry;
    m.p &= static_cast<std::uint8_t>(~(kCarry | kZero | kOverflow | kNegative));
    m.p |= select(((m.a ^ data) & (m.a ^ result) & kNegative) != 0, kOverflow, 0);
    const auto value = static_cast<Byte>(result);
    m.p |= select(value == 0, kZero, 0);
    m.p |= select(result > 0xFF, kCarry, 0);
    m.p |= value & kNegative;
    m.a = value;
  }

  static void compare(M& m, Addr addr, Byte reg) {
    const Byte value = m.read(addr);
    m.p &= static_cast<std::uint8_t>(~(kCarry | kZero | kNegative));
    m.p |= select(reg == value, kCarry | kZero, select(reg > value, kCarry, 0));
    m.p |= (reg - value) & kNegative;
  }

  static Byte asl(M& m, Byte v) {
    m.p &= static_cast<std::uint8_t>(~(kCarry | kNegative | kZero));
    m.p |= select((v & kNegative) != 0, kCarry, 0);
    v = static_cast<Byte>(v << 1);
    m.p |= select(v != 0, v & kNegative, kZero);
    return v;
  }

  static Byte lsr(M& m, Byte v) {
    m.p &= static_cast<std::uint8_t>(~(kCarry | kNegative | kZero));
    m.p |= v & 1;
    v = static_cast<Byte>(v >> 1);
    m.p |= select(v == 0, kZero, 0);
    return v;
  }

  // py65 clears or sets C in one of two ways, by the C it starts with,
  // and either way C ends as bit 7 of `v`.
  static Byte rol(M& m, Byte v) {
    const auto carry = m.p & kCarry;
    m.p &= static_cast<std::uint8_t>(~kCarry);
    m.p |= select((v & kNegative) != 0, kCarry, 0);
    const auto out = static_cast<Byte>((v << 1) | carry);
    flags_nz(m, out);
    return out;
  }

  static Byte ror(M& m, Byte v) {
    const auto carry = m.p & kCarry;
    m.p &= static_cast<std::uint8_t>(~kCarry);
    m.p |= v & 1;
    const auto out = static_cast<Byte>((v >> 1) | (carry << 7));
    flags_nz(m, out);
    return out;
  }

  static Byte inc(M& m, Byte v) {
    v = static_cast<Byte>(v + 1);
    flags_nz(m, v);
    return v;
  }

  static Byte dec(M& m, Byte v) {
    v = static_cast<Byte>(v - 1);
    flags_nz(m, v);
    return v;
  }

  template <Byte (*F)(M&, Byte)>
  static void rmw(M& m, Addr addr) {
    m.write(addr, F(m, m.read(addr)));
  }

  static void load(M& m, Byte& reg, Addr addr) {
    reg = m.read(addr);
    flags_nz(m, reg);
  }

  static void ora(M& m, Addr addr) {
    m.a |= m.read(addr);
    flags_nz(m, m.a);
  }

  static void and_(M& m, Addr addr) {
    m.a &= m.read(addr);
    flags_nz(m, m.a);
  }

  static void eor(M& m, Addr addr) {
    m.a ^= m.read(addr);
    flags_nz(m, m.a);
  }

  static void bit(M& m, Addr addr) {
    const Byte v = m.read(addr);
    m.p &= static_cast<std::uint8_t>(~(kZero | kNegative | kOverflow));
    m.p |= select((m.a & v) == 0, kZero, 0);
    m.p |= v & (kNegative | kOverflow);
  }

  // Pushes the return address of BRK or JSR, high byte first.
  static void push_return(M& m, std::uint16_t ret) {
    push(m, static_cast<Byte>(ret >> 8));
    push(m, static_cast<Byte>(ret & 0xFF));
  }
};

template <class M>
void Core<M>::execute(M& m, std::uint8_t op) {
  switch (op) {
    case 0x00:
      push_return(m, static_cast<std::uint16_t>(m.pc + 1));
      m.p |= kBreak;
      push(m, static_cast<Byte>(m.p | kBreak | kUnused));
      m.p |= kInterrupt;
      m.pc = word_at(m, 0xFFFE);
      break;
    case 0x01: ora(m, indirect_x(m)); ++m.pc; break;
    case 0x05: ora(m, zp(m)); ++m.pc; break;
    case 0x06: rmw<asl>(m, zp(m)); ++m.pc; break;
    case 0x08: push(m, static_cast<Byte>(m.p | kBreak | kUnused)); break;
    case 0x09: ora(m, m.pc); ++m.pc; break;
    case 0x0A: m.a = asl(m, m.a); break;
    case 0x0D: ora(m, absolute(m)); m.pc += 2; break;
    case 0x0E: rmw<asl>(m, absolute(m)); m.pc += 2; break;
    case 0x10: branch(m, (m.p & kNegative) == 0); break;
    case 0x11: ora(m, indirect_y(m)); ++m.pc; break;
    case 0x15: ora(m, zero_page_x(m)); ++m.pc; break;
    case 0x16: rmw<asl>(m, zero_page_x(m)); ++m.pc; break;
    case 0x18: m.p &= static_cast<std::uint8_t>(~kCarry); break;
    case 0x19: ora(m, absolute_y(m)); m.pc += 2; break;
    case 0x1D: ora(m, absolute_x(m)); m.pc += 2; break;
    case 0x1E: rmw<asl>(m, absolute_x(m)); m.pc += 2; break;
    case 0x20:
      push_return(m, static_cast<std::uint16_t>(m.pc + 1));
      m.pc = word_at(m, m.pc);
      break;
    case 0x21: and_(m, indirect_x(m)); ++m.pc; break;
    case 0x24: bit(m, zp(m)); ++m.pc; break;
    case 0x25: and_(m, zp(m)); ++m.pc; break;
    case 0x26: rmw<rol>(m, zp(m)); ++m.pc; break;
    case 0x28: m.p = static_cast<Byte>(pop(m) | kBreak | kUnused); break;
    case 0x29: and_(m, m.pc); ++m.pc; break;
    case 0x2A: m.a = rol(m, m.a); break;
    case 0x2C: bit(m, absolute(m)); m.pc += 2; break;
    case 0x2D: and_(m, absolute(m)); m.pc += 2; break;
    case 0x2E: rmw<rol>(m, absolute(m)); m.pc += 2; break;
    case 0x30: branch(m, (m.p & kNegative) != 0); break;
    case 0x31: and_(m, indirect_y(m)); ++m.pc; break;
    case 0x35: and_(m, zero_page_x(m)); ++m.pc; break;
    case 0x36: rmw<rol>(m, zero_page_x(m)); ++m.pc; break;
    case 0x38: m.p |= kCarry; break;
    case 0x39: and_(m, absolute_y(m)); m.pc += 2; break;
    case 0x3D: and_(m, absolute_x(m)); m.pc += 2; break;
    case 0x3E: rmw<rol>(m, absolute_x(m)); m.pc += 2; break;
    case 0x40: {
      m.p = static_cast<Byte>(pop(m) | kBreak | kUnused);
      const Byte lo = pop(m);
      m.pc = m.jump_target(static_cast<Addr>(lo | (pop(m) << 8)));
      break;
    }
    case 0x41: eor(m, indirect_x(m)); ++m.pc; break;
    case 0x45: eor(m, zp(m)); ++m.pc; break;
    case 0x46: rmw<lsr>(m, zp(m)); ++m.pc; break;
    case 0x48: push(m, m.a); break;
    case 0x49: eor(m, m.pc); ++m.pc; break;
    case 0x4A: m.a = lsr(m, m.a); break;
    case 0x4C: m.pc = word_at(m, m.pc); break;
    case 0x4D: eor(m, absolute(m)); m.pc += 2; break;
    case 0x4E: rmw<lsr>(m, absolute(m)); m.pc += 2; break;
    case 0x50: branch(m, (m.p & kOverflow) == 0); break;
    case 0x51: eor(m, indirect_y(m)); ++m.pc; break;
    case 0x55: eor(m, zero_page_x(m)); ++m.pc; break;
    case 0x56: rmw<lsr>(m, zero_page_x(m)); ++m.pc; break;
    case 0x58: m.p &= static_cast<std::uint8_t>(~kInterrupt); break;
    case 0x59: eor(m, absolute_y(m)); m.pc += 2; break;
    case 0x5D: eor(m, absolute_x(m)); m.pc += 2; break;
    case 0x5E: rmw<lsr>(m, absolute_x(m)); m.pc += 2; break;
    case 0x60: {
      const Byte lo = pop(m);
      m.pc = m.jump_target(static_cast<Addr>((lo | (pop(m) << 8)) + 1));
      break;
    }
    case 0x61: adc(m, m.read(indirect_x(m))); ++m.pc; break;
    case 0x65: adc(m, m.read(zp(m))); ++m.pc; break;
    case 0x66: rmw<ror>(m, zp(m)); ++m.pc; break;
    case 0x68: m.a = pop(m); flags_nz(m, m.a); break;
    case 0x69: adc(m, m.read(m.pc)); ++m.pc; break;
    case 0x6A: m.a = ror(m, m.a); break;
    case 0x6C: m.pc = m.jump_target(wrap_at(m, absolute(m))); break;
    case 0x6D: adc(m, m.read(absolute(m))); m.pc += 2; break;
    case 0x6E: rmw<ror>(m, absolute(m)); m.pc += 2; break;
    case 0x70: branch(m, (m.p & kOverflow) != 0); break;
    case 0x71: adc(m, m.read(indirect_y(m))); ++m.pc; break;
    case 0x75: adc(m, m.read(zero_page_x(m))); ++m.pc; break;
    case 0x76: rmw<ror>(m, zero_page_x(m)); ++m.pc; break;
    case 0x78: m.p |= kInterrupt; break;
    case 0x79: adc(m, m.read(absolute_y(m))); m.pc += 2; break;
    case 0x7D: adc(m, m.read(absolute_x(m))); m.pc += 2; break;
    case 0x7E: rmw<ror>(m, absolute_x(m)); m.pc += 2; break;
    case 0x81: m.write(indirect_x(m), m.a); ++m.pc; break;
    case 0x84: m.write(zp(m), m.y); ++m.pc; break;
    case 0x85: m.write(zp(m), m.a); ++m.pc; break;
    case 0x86: m.write(zp(m), m.x); ++m.pc; break;
    case 0x88: m.y = static_cast<Byte>(m.y - 1); flags_nz(m, m.y); break;
    case 0x8A: m.a = m.x; flags_nz(m, m.a); break;
    case 0x8C: m.write(absolute(m), m.y); m.pc += 2; break;
    case 0x8D: m.write(absolute(m), m.a); m.pc += 2; break;
    case 0x8E: m.write(absolute(m), m.x); m.pc += 2; break;
    case 0x90: branch(m, (m.p & kCarry) == 0); break;
    case 0x91: m.write(indirect_y(m), m.a); ++m.pc; break;
    case 0x94: m.write(zero_page_x(m), m.y); ++m.pc; break;
    case 0x95: m.write(zero_page_x(m), m.a); ++m.pc; break;
    case 0x96: m.write(zero_page_y(m), m.x); ++m.pc; break;
    case 0x98: m.a = m.y; flags_nz(m, m.a); break;
    case 0x99: m.write(absolute_y(m), m.a); m.pc += 2; break;
    case 0x9A: m.sp = m.x; break;
    case 0x9D: m.write(absolute_x(m), m.a); m.pc += 2; break;
    case 0xA0: load(m, m.y, m.pc); ++m.pc; break;
    case 0xA1: load(m, m.a, indirect_x(m)); ++m.pc; break;
    case 0xA2: load(m, m.x, m.pc); ++m.pc; break;
    case 0xA4: load(m, m.y, zp(m)); ++m.pc; break;
    case 0xA5: load(m, m.a, zp(m)); ++m.pc; break;
    case 0xA6: load(m, m.x, zp(m)); ++m.pc; break;
    case 0xA8: m.y = m.a; flags_nz(m, m.y); break;
    case 0xA9: load(m, m.a, m.pc); ++m.pc; break;
    case 0xAA: m.x = m.a; flags_nz(m, m.x); break;
    case 0xAC: load(m, m.y, absolute(m)); m.pc += 2; break;
    case 0xAD: load(m, m.a, absolute(m)); m.pc += 2; break;
    case 0xAE: load(m, m.x, absolute(m)); m.pc += 2; break;
    case 0xB0: branch(m, (m.p & kCarry) != 0); break;
    case 0xB1: load(m, m.a, indirect_y(m)); ++m.pc; break;
    case 0xB4: load(m, m.y, zero_page_x(m)); ++m.pc; break;
    case 0xB5: load(m, m.a, zero_page_x(m)); ++m.pc; break;
    case 0xB6: load(m, m.x, zero_page_y(m)); ++m.pc; break;
    case 0xB8: m.p &= static_cast<std::uint8_t>(~kOverflow); break;
    case 0xB9: load(m, m.a, absolute_y(m)); m.pc += 2; break;
    case 0xBA: m.x = m.sp; flags_nz(m, m.x); break;
    case 0xBC: load(m, m.y, absolute_x(m)); m.pc += 2; break;
    case 0xBD: load(m, m.a, absolute_x(m)); m.pc += 2; break;
    case 0xBE: load(m, m.x, absolute_y(m)); m.pc += 2; break;
    case 0xC0: compare(m, m.pc, m.y); ++m.pc; break;
    case 0xC1: compare(m, indirect_x(m), m.a); ++m.pc; break;
    case 0xC4: compare(m, zp(m), m.y); ++m.pc; break;
    case 0xC5: compare(m, zp(m), m.a); ++m.pc; break;
    case 0xC6: rmw<dec>(m, zp(m)); ++m.pc; break;
    case 0xC8: m.y = static_cast<Byte>(m.y + 1); flags_nz(m, m.y); break;
    case 0xC9: compare(m, m.pc, m.a); ++m.pc; break;
    case 0xCA: m.x = static_cast<Byte>(m.x - 1); flags_nz(m, m.x); break;
    case 0xCC: compare(m, absolute(m), m.y); m.pc += 2; break;
    case 0xCD: compare(m, absolute(m), m.a); m.pc += 2; break;
    case 0xCE: rmw<dec>(m, absolute(m)); m.pc += 2; break;
    case 0xD0: branch(m, (m.p & kZero) == 0); break;
    case 0xD1: compare(m, indirect_y(m), m.a); ++m.pc; break;
    case 0xD5: compare(m, zero_page_x(m), m.a); ++m.pc; break;
    case 0xD6: rmw<dec>(m, zero_page_x(m)); ++m.pc; break;
    case 0xD8: m.p &= static_cast<std::uint8_t>(~kDecimal); break;
    case 0xD9: compare(m, absolute_y(m), m.a); m.pc += 2; break;
    case 0xDD: compare(m, absolute_x(m), m.a); m.pc += 2; break;
    case 0xDE: rmw<dec>(m, absolute_x(m)); m.pc += 2; break;
    case 0xE0: compare(m, m.pc, m.x); ++m.pc; break;
    case 0xE1: sbc(m, m.read(indirect_x(m))); ++m.pc; break;
    case 0xE4: compare(m, zp(m), m.x); ++m.pc; break;
    case 0xE5: sbc(m, m.read(zp(m))); ++m.pc; break;
    case 0xE6: rmw<inc>(m, zp(m)); ++m.pc; break;
    case 0xE8: m.x = static_cast<Byte>(m.x + 1); flags_nz(m, m.x); break;
    case 0xE9: sbc(m, m.read(m.pc)); ++m.pc; break;
    case 0xEA: break;
    case 0xEC: compare(m, absolute(m), m.x); m.pc += 2; break;
    case 0xED: sbc(m, m.read(absolute(m))); m.pc += 2; break;
    case 0xEE: rmw<inc>(m, absolute(m)); m.pc += 2; break;
    case 0xF0: branch(m, (m.p & kZero) != 0); break;
    case 0xF1: sbc(m, m.read(indirect_y(m))); ++m.pc; break;
    case 0xF5: sbc(m, m.read(zero_page_x(m))); ++m.pc; break;
    case 0xF6: rmw<inc>(m, zero_page_x(m)); ++m.pc; break;
    case 0xF8: m.p |= kDecimal; break;
    case 0xF9: sbc(m, m.read(absolute_y(m))); m.pc += 2; break;
    case 0xFD: sbc(m, m.read(absolute_x(m))); m.pc += 2; break;
    case 0xFE: rmw<inc>(m, absolute_x(m)); m.pc += 2; break;
    default:
      // `inst_not_implemented`.
      ++m.pc;
      break;
  }
}

}  // namespace c6502::sim
