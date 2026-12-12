// Checks the symbolic 6502 of symbolic_6502.h against `sim::Cpu`. The
// two run the same `sim::Core`, so these cases check what the symbolic
// machine adds: the arithmetic of its bits, its memory, and the
// following of each way through a branch.
#include <cstdint>
#include <random>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "doctest.h"
#include "sim/cpu.h"
#include "symbolic_6502.h"

namespace sym = c6502::symbolic;
using c6502::sim::Cpu;

namespace {

// A machine with no code, whose diagrams the operators build in.
struct Vars {
  sym::Machine machine{"", 0x0800};
  // A byte of fresh variables, after every variable made before it.
  sym::Byte byte() {
    sym::Byte out;
    for (sym::Node& n : out.b) n = sym::bdd().new_var();
    return out;
  }
};

std::vector<bool> assign(const sym::Byte& l, int lv, const sym::Byte& r, int rv) {
  std::vector<bool> vars(sym::bdd().var_count());
  for (int i = 0; i < 8; ++i) {
    vars[sym::bdd().var_of(l.b[i])] = ((lv >> i) & 1) != 0;
    vars[sym::bdd().var_of(r.b[i])] = ((rv >> i) & 1) != 0;
  }
  return vars;
}

std::uint16_t word_value(const sym::Word& w, const std::vector<bool>& vars) {
  std::uint16_t out = 0;
  for (int i = 0; i < 16; ++i) {
    if (sym::bdd().value(w.b[i], vars)) out = static_cast<std::uint16_t>(out | (1 << i));
  }
  return out;
}

// The opcodes whose symbolic run leaves the code or jumps to an address
// read from memory: BRK, JSR, RTI, RTS, and JMP ($nnnn).
const std::set<int> kLeaves = {0x00, 0x20, 0x40, 0x60, 0x6C};

}  // namespace

TEST_CASE("symbolic 6502: the operators give C++'s value on every pair of bytes") {
  Vars v;
  const sym::Byte l = v.byte();
  const sym::Byte r = v.byte();
  const sym::Word sum = l + r;
  const sym::Word difference = l - r;
  const sym::Word ands = l & r;
  const sym::Word ors = l | r;
  const sym::Word xors = l ^ r;
  const sym::Word inverted = ~sym::Word(l);
  const sym::Word left = sym::Word(l) << 3;
  const sym::Word right = sym::Word(l) >> 3;
  const sym::Bit eq = l == r;
  const sym::Bit ne = l != r;
  const sym::Bit lt = l < r;
  const sym::Bit gt = l > r;
  const sym::Bit le = l <= r;
  const sym::Word chosen = select(lt, l, r + 0x100);
  int mismatches = 0;
  for (int a = 0; a < 256; ++a) {
    for (int b = 0; b < 256; ++b) {
      const auto vars = assign(l, a, r, b);
      const auto bit = [&](const sym::Bit& c) { return sym::bdd().value(c.n, vars); };
      const bool ok = word_value(sum, vars) == a + b && word_value(difference, vars) == ((a - b) & 0xFFFF) &&
                      word_value(ands, vars) == (a & b) && word_value(ors, vars) == (a | b) &&
                      word_value(xors, vars) == (a ^ b) && word_value(inverted, vars) == (~a & 0xFFFF) &&
                      word_value(left, vars) == a << 3 && word_value(right, vars) == a >> 3 &&
                      bit(eq) == (a == b) && bit(ne) == (a != b) && bit(lt) == (a < b) &&
                      bit(gt) == (a > b) && bit(le) == (a <= b) &&
                      word_value(chosen, vars) == (a < b ? a : b + 0x100);
      if (!ok) {
        ++mismatches;
        CAPTURE(a);
        CAPTURE(b);
        CHECK(ok);
      }
    }
  }
  CHECK(mismatches == 0);
}

TEST_CASE("symbolic 6502: every opcode gives sim::Cpu's registers, flags, and writes") {
  constexpr std::uint16_t kOrigin = 0x0800;
  std::mt19937 rng(6502);
  std::uniform_int_distribution<int> byte(0, 255);
  // Memory outside the zero page and the stack stays the same between
  // states, since filling 64K bytes for each run would dominate the
  // case's time.
  std::vector<std::uint8_t> image(0x10000);
  for (auto& b : image) b = static_cast<std::uint8_t>(byte(rng));
  int runs = 0;
  std::set<int> left;
  for (const bool decimal : {false, true}) {
    for (int op = 0; op < 256; ++op) {
      CAPTURE(op);
      CAPTURE(decimal);
      for (int variant = 0; variant < 4; ++variant) {
        std::uint8_t operand[2] = {static_cast<std::uint8_t>(byte(rng)), static_cast<std::uint8_t>(byte(rng))};
        // A taken branch goes to the next instruction, the end of the code.
        if ((op & 0x1F) == 0x10) operand[0] = 0;
        // The instruction's length, from where `Cpu` leaves PC.
        Cpu probe;
        probe.memory[kOrigin] = static_cast<std::uint8_t>(op);
        probe.memory[kOrigin + 1] = operand[0];
        probe.memory[kOrigin + 2] = operand[1];
        probe.pc = kOrigin;
        if (kLeaves.count(op) == 0 && op != 0x4C) probe.step();
        int length = op == 0x4C ? 3 : probe.pc - kOrigin;
        if (op == 0x4C) {
          // JMP to the end of the code.
          const int end = kOrigin + (decimal ? 4 : 3);
          operand[0] = static_cast<std::uint8_t>(end & 0xFF);
          operand[1] = static_cast<std::uint8_t>(end >> 8);
        }
        if (kLeaves.count(op) != 0) length = 3;
        std::string code = decimal ? "\xF8" : "";
        code += static_cast<char>(op);
        for (int i = 1; i < length; ++i) code += static_cast<char>(operand[i - 1]);
        sym::Machine m(code, kOrigin);
        std::vector<sym::Outcome> outcomes;
        try {
          outcomes = m.run_all();
        } catch (const sym::Unsupported& e) {
          CAPTURE(e.what());
          // A constant address in the code takes the write of a store.
          const bool expected = kLeaves.count(op) != 0 || std::string(e.what()).starts_with("writes its own code");
          CHECK(expected);
          if (kLeaves.count(op) != 0) left.insert(op);
          continue;
        }
        for (int trial = 0; trial < 16; ++trial) {
          Cpu cpu;
          cpu.memory = image;
          for (int i = 0; i < 0x200; ++i) cpu.memory[i] = static_cast<std::uint8_t>(byte(rng));
          for (std::size_t i = 0; i < code.size(); ++i) {
            cpu.memory[kOrigin + i] = static_cast<std::uint8_t>(code[i]);
          }
          cpu.pc = kOrigin;
          cpu.a = static_cast<std::uint8_t>(byte(rng));
          cpu.x = static_cast<std::uint8_t>(byte(rng));
          cpu.y = static_cast<std::uint8_t>(byte(rng));
          cpu.sp = static_cast<std::uint8_t>(byte(rng));
          cpu.p = static_cast<std::uint8_t>((byte(rng) & (Cpu::kNegative | Cpu::kZero | Cpu::kCarry | Cpu::kOverflow)) |
                                            Cpu::kBreak | Cpu::kUnused);
          const auto vars = m.assignment(cpu.a, cpu.x, cpu.y, cpu.p, cpu.sp, cpu.memory);
          std::vector<std::pair<std::uint16_t, std::uint8_t>> log;
          cpu.write_log = &log;
          while (cpu.pc != kOrigin + code.size()) cpu.step();
          int taken = 0;
          for (const sym::Outcome& o : outcomes) {
            if (!m.value(o.cond, vars)) continue;
            ++taken;
            CHECK(m.value(o.a, vars) == cpu.a);
            CHECK(m.value(o.x, vars) == cpu.x);
            CHECK(m.value(o.y, vars) == cpu.y);
            CHECK(m.value(o.sp, vars) == cpu.sp);
            CHECK(m.value(o.p, vars) == cpu.p);
            std::vector<std::pair<std::uint16_t, std::uint8_t>> writes;
            for (const sym::Write& w : o.writes) writes.emplace_back(m.value(w.addr, vars), m.value(w.value, vars));
            CHECK(writes == log);
          }
          CHECK(taken == 1);
          ++runs;
        }
      }
    }
  }
  CHECK(left == kLeaves);
  MESSAGE("runs compared: " << runs);
}
