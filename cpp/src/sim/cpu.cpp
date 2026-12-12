#include "sim/cpu.h"

namespace c6502::sim {

const std::uint8_t kCycleTime[256] = {
    7, 6, 0, 0, 0, 3, 5, 0, 3, 2, 2, 0, 0, 4, 6, 0,
    2, 5, 0, 0, 0, 4, 6, 0, 2, 4, 0, 0, 0, 4, 7, 0,
    6, 6, 0, 0, 3, 3, 5, 0, 4, 2, 2, 0, 4, 4, 6, 0,
    2, 5, 0, 0, 0, 4, 6, 0, 2, 4, 0, 0, 0, 4, 7, 0,
    6, 6, 0, 0, 0, 3, 5, 0, 3, 2, 2, 0, 3, 4, 6, 0,
    2, 5, 0, 0, 0, 4, 6, 0, 2, 4, 0, 0, 0, 4, 7, 0,
    6, 6, 0, 0, 0, 3, 5, 0, 4, 2, 2, 0, 5, 4, 6, 0,
    2, 5, 0, 0, 0, 4, 6, 0, 2, 4, 0, 0, 0, 4, 7, 0,
    0, 6, 0, 0, 3, 3, 3, 0, 2, 0, 2, 0, 4, 4, 4, 0,
    2, 6, 0, 0, 4, 4, 4, 0, 2, 5, 2, 0, 0, 5, 0, 0,
    2, 6, 2, 0, 3, 3, 3, 0, 2, 2, 2, 0, 4, 4, 4, 0,
    2, 5, 0, 0, 4, 4, 4, 0, 2, 4, 2, 0, 4, 4, 4, 0,
    2, 6, 0, 0, 3, 3, 5, 0, 2, 2, 2, 0, 4, 4, 3, 0,
    2, 5, 0, 0, 0, 4, 6, 0, 2, 4, 0, 0, 0, 4, 7, 0,
    2, 6, 0, 0, 3, 3, 5, 0, 2, 2, 2, 0, 4, 4, 6, 0,
    2, 5, 0, 0, 0, 4, 6, 0, 2, 4, 0, 0, 0, 4, 7, 0,
};

const std::uint8_t kExtraCycles[256] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
};

void Cpu::reset(std::uint16_t start) {
  pc = start;
  sp = 0xFF;
  a = 0;
  x = 0;
  y = 0;
  p = kBreak | kUnused;
  cycles = 0;
}

void Cpu::set_io(std::uint16_t first, std::uint16_t last, std::function<std::uint8_t(std::uint16_t)> read,
                 std::function<void(std::uint16_t, std::uint8_t)> write) {
  io_first_ = first;
  io_span_ = static_cast<std::uint16_t>(last - first);
  io_read_ = std::move(read);
  io_write_ = std::move(write);
}

void Cpu::set_trap(std::uint16_t addr, Callback trap) {
  traps_[addr] = std::move(trap);
  trap_set_[addr] = true;
}

void Cpu::clear_trap(std::uint16_t addr) {
  traps_.erase(addr);
  trap_set_[addr] = false;
}

void Cpu::rts() {
  const std::uint8_t lo = memory[0x100 + ((sp + 1) & 0xFF)];
  const std::uint8_t hi = memory[0x100 + ((sp + 2) & 0xFF)];
  sp = static_cast<std::uint8_t>(sp + 2);
  pc = static_cast<std::uint16_t>(((hi << 8) | lo) + 1);
}

Cpu::RunResult Cpu::run(const Limits& limits) {
  std::uint64_t n = 0;
  for (;;) {
    if (cycles >= limits.max_cycles) return {Stop::kCycles, n};
    if (n >= limits.max_instructions) return {Stop::kInstructions, n};
    if (trap_set_[pc]) {
      const Action action = traps_.at(pc)(*this);
      if (action == Action::kStop) return {Stop::kTrap, n};
      if (action == Action::kRts) {
        rts();
        continue;
      }
      if (action == Action::kContinue) continue;
    }
    if (limits.stop_at_brk && memory[pc] == 0x00) return {Stop::kBrk, n};
    if (before_instruction) {
      const Action action = before_instruction(*this);
      if (action == Action::kStop) return {Stop::kCallback, n};
      if (action == Action::kContinue) continue;
    }
    try {
      step();
    } catch (CpuError& e) {
      e.instructions = n;
      throw;
    }
    ++n;
    if (after_instruction) after_instruction(*this);
  }
}

void Cpu::step() {
  const std::uint8_t op = read(pc);
  ++pc;
  excycles_ = 0;
  addcycles_ = kExtraCycles[op] != 0;
  Core<Cpu>::execute(*this, op);
  cycles += kCycleTime[op] + static_cast<std::uint64_t>(excycles_);
}

}  // namespace c6502::sim
