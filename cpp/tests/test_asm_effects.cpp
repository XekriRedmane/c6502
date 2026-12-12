// Checks `passes::effects` and the predicates built on it against the
// code `asm_to_asm2` and `asm_emit` write. Each instruction is lowered,
// emitted, and assembled. The code then runs on the symbolic 6502 of
// symbolic_6502.h, which proves what it writes, what it reads, and
// which register N and Z reflect, for every starting state, and in
// `sim::Cpu` from random states, which shows that each write and read
// the table claims happens.
#include <cstdint>
#include <map>
#include <optional>
#include <random>
#include <string>
#include <vector>

#include "asm_ast.h"
#include "asm_emit.h"
#include "binutils/assembler.h"
#include "binutils/elf.h"
#include "doctest.h"
#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"
#include "passes/asm_to_asm2.h"
#include "sim/cpu.h"
#include "symbolic_6502.h"

namespace ir = c6502::asm_ast;
namespace sym = c6502::symbolic;
using namespace c6502::passes;
using c6502::sim::Cpu;

namespace {

const ir::Type_operand kA = ir::Reg{.reg = ir::A{}};
const ir::Type_operand kX = ir::Reg{.reg = ir::X{}};
const ir::Type_operand kY = ir::Reg{.reg = ir::Y{}};

// The addresses the text gives its symbols. FP, SSP, DPTR, and the
// pointer at $80 point into $0500-$07FF, so every access of the
// operands below stays under the code at $0800.
const std::map<std::string, std::int64_t> kAddresses = {
    {"SSP", 0x00}, {"FP", 0x02},    {"HARGS", 0x04}, {"DPTR", 0x24},
    {"m", 0x0300}, {"o", 0x0310}, {"tab", 0x0400}};

std::string symbol_text() {
  std::string out;
  for (const auto& [name, address] : kAddresses) {
    out += name + "\tEQU\t" + std::to_string(address) + "\n";
  }
  return out;
}
constexpr std::uint16_t kCode = 0x0800;
constexpr std::size_t kState = 0x0800;

// One operand of each form the IR has, apart from `Pseudo`, which
// `effects` takes as a `Data` byte and the emitter rejects.
std::vector<ir::Type_operand> operands() {
  return {ir::Imm{.value = 5},
          ir::Imm{.value = 0},
          ir::Imm{.value = 0x80},
          kA,
          kX,
          kY,
          ir::Frame{.offset = 3},
          ir::Stack{.offset = 3},
          ir::Data{.name = "m", .offset = 1},
          ir::ZP{.address = 0x82, .offset = 1},
          ir::Indirect{.offset = 2},
          ir::IndirectY{},
          ir::IndirectZp{.address = 0x80, .offset = 2},
          ir::IndirectZpY{.address = 0x80},
          ir::ImmLabelLow{.name = "o", .offset = 1},
          ir::ImmLabelHigh{.name = "o", .offset = 0},
          ir::IndexedData{.name = "tab", .offset = 1, .index = ir::X{}},
          ir::IndexedData{.name = "tab", .offset = 1, .index = ir::Y{}}};
}

// Every instruction kind that runs straight through, with every operand
// form in each operand position.
std::vector<ir::Type_instruction> instructions() {
  std::vector<ir::Type_instruction> out;
  const auto ops = operands();
  const ir::Type_operand o = ir::Data{.name = "o", .offset = 0};
  for (const auto& s : ops) {
    for (const auto& d : ops) {
      out.push_back(ir::Mov{.src = s, .dst = d});
      if (s == d) {
        out.push_back(ir::Mov{.src = s, .dst = d, .is_volatile = true});
      }
    }
    out.push_back(ir::Add{.src = s, .dst = kA});
    out.push_back(ir::Sub{.src = s, .dst = kA});
    // `AND #0`, `ORA #0`, and `EOR #0` give a result that doesn't show
    // whether they read or wrote A.
    if (s != ir::Type_operand{ir::Imm{.value = 0}}) {
      out.push_back(ir::And{.src = s, .dst = kA});
      out.push_back(ir::Or{.src = s, .dst = kA});
      out.push_back(ir::Xor{.src1 = kA, .src2 = s, .dst = kA});
      out.push_back(ir::Xor{.src1 = s, .src2 = kA, .dst = kA});
    }
    out.push_back(ir::Add{.src = s, .dst = kX});
    out.push_back(ir::And{.src = s, .dst = o});
    for (const auto& left : {kA, kX, kY}) {
      out.push_back(ir::Compare{.left = left, .right = s});
    }
    out.push_back(ir::BitTest{.src = s});
    out.push_back(ir::Inc{.dst = s});
    out.push_back(ir::Dec{.dst = s});
    out.push_back(ir::ArithmeticShiftLeft{.dst = s});
    out.push_back(ir::LogicalShiftRight{.dst = s});
    out.push_back(ir::RotateLeft{.dst = s});
    out.push_back(ir::RotateRight{.dst = s});
    out.push_back(ir::Push{.src = s});
    out.push_back(ir::Pop{.dst = s});
    out.push_back(ir::LoadAddress{.src = ir::Data{.name = "m", .offset = 2}, .dst = s});
    out.push_back(ir::LoadAddress{.src = ir::Frame{.offset = 4}, .dst = s});
  }
  out.push_back(ir::ClearCarry{});
  out.push_back(ir::SetCarry{});
  out.push_back(ir::StackPointerToX{});
  out.push_back(ir::AllocateStack{.bytes = 0});
  out.push_back(ir::AllocateStack{.bytes = 0x123});
  out.push_back(ir::FunctionPrologue{.arg_bytes = 0, .local_bytes = 0});
  out.push_back(ir::FunctionPrologue{.arg_bytes = 2, .local_bytes = 4});
  out.push_back(ir::FunctionPrologue{
      .arg_bytes = 0, .local_bytes = 3, .callee_saved_addrs = {0x90, 0x91}});
  for (const bool subtract : {false, true}) {
    out.push_back(ir::DecimalArith{
        .subtract = subtract,
        .left = {ir::Data{.name = "m", .offset = 0}, ir::Frame{.offset = 5}},
        .right = {ir::ZP{.address = 0x84, .offset = 0}, ir::Data{.name = "m", .offset = 3}},
        .dst = {o, ir::Stack{.offset = 6}}});
  }
  return out;
}

// Returns the bytes `asm_emit` writes for `instr`, or none when the
// lowering, the emitter, or the assembler rejects it.
std::optional<std::string> code_of(const ir::Type_instruction& instr) {
  try {
    const ir::Program prog{.top_level = {ir::Function{
                               .name = "f", .is_global = true, .instructions = {instr}}}};
    const auto lowered = lower_to_asm2(prog);
    std::string text = symbol_text();
    text += "f:\n";
    for (const auto& i : std::get<c6502::asm2_ast::Function>(lowered.top_level.at(0)).instructions) {
      for (const std::string& line : c6502::asm_emit::emit_instruction(i)) {
        text += line + "\n";
      }
    }
    const auto obj = c6502::binutils::assembler::assemble(text, "effects.s");
    std::string code = obj.sections.at(0)->data;
    // The assembler leaves some references to the linker even when the
    // symbol has an `EQU`.
    namespace elf = c6502::binutils::elf;
    for (const auto& r : obj.sections.at(0)->relocs) {
      std::int64_t value = r.addend;
      if (r.symbol) {
        const auto it = kAddresses.find(r.symbol->name);
        REQUIRE(it != kAddresses.end());
        value += it->second;
      }
      switch (r.type) {
        case elf::R_MOS_ADDR8:
        case elf::R_MOS_ADDR16_LO:
          code.at(r.offset) = static_cast<char>(value & 0xFF);
          break;
        case elf::R_MOS_ADDR16_HI:
          code.at(r.offset) = static_cast<char>(value >> 8);
          break;
        case elf::R_MOS_ADDR16:
          code.at(r.offset) = static_cast<char>(value & 0xFF);
          code.at(r.offset + 1) = static_cast<char>(value >> 8);
          break;
        default:
          FAIL("relocation of type " << int{r.type});
      }
    }
    return code;
  } catch (const std::exception&) {
    return std::nullopt;
  }
}

struct State {
  std::uint8_t a = 0;
  std::uint8_t x = 0;
  std::uint8_t y = 0;
  std::uint8_t p = 0;
  std::uint8_t sp = 0xFF;
  std::vector<std::uint8_t> memory;
  bool operator==(const State&) const = default;
};

constexpr std::uint8_t kFlags = Cpu::kNegative | Cpu::kZero | Cpu::kCarry | Cpu::kOverflow;

State random_state(std::mt19937& rng) {
  std::uniform_int_distribution<int> byte(0, 255);
  State s;
  s.a = static_cast<std::uint8_t>(byte(rng));
  s.x = static_cast<std::uint8_t>(byte(rng));
  s.y = static_cast<std::uint8_t>(byte(rng));
  s.p = static_cast<std::uint8_t>(byte(rng)) & kFlags;
  s.memory.resize(kState);
  for (auto& b : s.memory) {
    b = static_cast<std::uint8_t>(byte(rng));
  }
  const auto point = [&](std::size_t at, std::uint16_t to) {
    s.memory[at] = to & 0xFF;
    s.memory[at + 1] = to >> 8;
  };
  point(0x00, 0x0580);  // SSP
  point(0x02, 0x0500);  // FP
  point(0x24, 0x0600);  // DPTR
  point(0x80, 0x0680);
  return s;
}

State run(Cpu& cpu, const std::string& code, const State& s) {
  std::copy(s.memory.begin(), s.memory.end(), cpu.memory.begin());
  for (std::size_t i = 0; i < code.size(); ++i) {
    cpu.memory[kCode + i] = static_cast<std::uint8_t>(code[i]);
  }
  cpu.memory[kCode + code.size()] = 0;  // BRK
  cpu.pc = kCode;
  cpu.a = s.a;
  cpu.x = s.x;
  cpu.y = s.y;
  cpu.sp = s.sp;
  cpu.p = static_cast<std::uint8_t>(s.p | Cpu::kBreak | Cpu::kUnused);
  const auto result = cpu.run(Cpu::Limits{.max_instructions = 1000});
  REQUIRE(result.stop == Cpu::Stop::kBrk);
  State out{.a = cpu.a, .x = cpu.x, .y = cpu.y, .p = static_cast<std::uint8_t>(cpu.p & kFlags),
            .sp = cpu.sp};
  out.memory.assign(cpu.memory.begin(), cpu.memory.begin() + kState);
  return out;
}

const Locs kEach[] = {kLocA, kLocX, kLocY, kLocN, kLocZ, kLocC, kLocV};

std::uint8_t flag_bit(Locs loc) {
  switch (loc) {
    case kLocN:
      return Cpu::kNegative;
    case kLocZ:
      return Cpu::kZero;
    case kLocC:
      return Cpu::kCarry;
    default:
      return Cpu::kOverflow;
  }
}

std::uint8_t* reg(State& s, Locs loc) {
  return loc == kLocA ? &s.a : loc == kLocX ? &s.x : loc == kLocY ? &s.y : nullptr;
}

std::uint8_t reg_value(const State& s, Locs loc) {
  return loc == kLocA ? s.a : loc == kLocX ? s.x : s.y;
}

Locs changed(const State& s, const State& t) {
  Locs out = 0;
  for (const Locs loc : {kLocA, kLocX, kLocY}) {
    if (reg_value(s, loc) != reg_value(t, loc)) {
      out |= loc;
    }
  }
  for (const Locs loc : {kLocN, kLocZ, kLocC, kLocV}) {
    if ((s.p & flag_bit(loc)) != (t.p & flag_bit(loc))) {
      out |= loc;
    }
  }
  return out;
}

State flipped(State s, Locs loc, std::mt19937& rng) {
  if (std::uint8_t* r = reg(s, loc)) {
    *r ^= static_cast<std::uint8_t>(std::uniform_int_distribution<int>(1, 255)(rng));
  } else {
    s.p ^= flag_bit(loc);
  }
  return s;
}

State with_loc(State t, Locs loc, const State& from) {
  if (std::uint8_t* r = reg(t, loc)) {
    *r = reg_value(from, loc);
  } else {
    t.p = static_cast<std::uint8_t>((t.p & ~flag_bit(loc)) | (from.p & flag_bit(loc)));
  }
  return t;
}

// What the runs of an instruction show.
struct Observed {
  Locs reads = 0;
  Locs writes = 0;
};

Observed observe(const std::string& code) {
  std::mt19937 rng(6502);
  Cpu cpu;
  Observed o;
  for (int trial = 0; trial < 48; ++trial) {
    const State s = random_state(rng);
    const State f = run(cpu, code, s);
    o.writes |= changed(s, f);
    for (const Locs loc : kEach) {
      const State s2 = flipped(s, loc, rng);
      State f2 = run(cpu, code, s2);
      // A location that neither run changes keeps the value it started
      // with, which differs between the runs without being read.
      if ((changed(s, f) & loc) == 0 && (changed(s2, f2) & loc) == 0) {
        f2 = with_loc(f2, loc, f);
      }
      if (!(f == f2)) {
        o.reads |= loc;
      }
    }
  }
  return o;
}

std::string name_of(const ir::Type_instruction& instr) { return c6502::asdl::dump(instr); }

// What the symbolic runs of an instruction's code prove about it, for
// every starting state.
struct Proven {
  // The registers and flags whose final value differs from their
  // starting value in some state.
  Locs changed = 0;
  // For each of `kEach`, the registers and flags its final value
  // depends on.
  Locs depends[7] = {};
  // The registers and flags the address or value of some memory write
  // depends on, or the choice of the way that makes it.
  Locs write_depends = 0;
  // The registers whose final value N and Z reflect in every state.
  Locs nz = 0;
};

std::vector<sym::Node> bits_of(const sym::Byte& a, const sym::Byte& x, const sym::Byte& y,
                               const sym::Byte& p, Locs loc) {
  const auto all = [](const sym::Byte& r) { return std::vector<sym::Node>(r.b.begin(), r.b.end()); };
  switch (loc) {
    case kLocA:
      return all(a);
    case kLocX:
      return all(x);
    case kLocY:
      return all(y);
    case kLocN:
      return {p.b[7]};
    case kLocZ:
      return {p.b[1]};
    case kLocC:
      return {p.b[0]};
    default:
      return {p.b[6]};
  }
}

Locs locs_of(const std::vector<bool>& sources) {
  Locs out = 0;
  for (int i = 0; i < 7; ++i) {
    if (sources[i]) out |= kEach[i];
  }
  return out;
}

Proven prove(const sym::Machine& m, const std::vector<sym::Outcome>& outcomes) {
  sym::Bdd& d = sym::bdd();
  Proven out;
  const auto depends = [&](const std::vector<sym::Node>& bits) {
    Locs locs = 0;
    for (const sym::Node n : bits) locs |= locs_of(m.depends_on(n));
    return locs;
  };
  // Each register's and flag's final bits as one function over every
  // way: the bit of the way whose condition holds.
  std::vector<sym::Node> merged[7];
  for (int i = 0; i < 7; ++i) {
    const Locs loc = kEach[i];
    const auto start = bits_of(m.start_a(), m.start_x(), m.start_y(), m.start_p(), loc);
    merged[i].assign(start.size(), sym::kFalse);
    for (const sym::Outcome& o : outcomes) {
      const auto bits = bits_of(o.a, o.x, o.y, o.p, loc);
      for (std::size_t k = 0; k < bits.size(); ++k) {
        merged[i][k] = d.or_(merged[i][k], d.and_(o.cond, bits[k]));
      }
    }
    if (merged[i] != start) out.changed |= loc;
    out.depends[i] = depends(merged[i]);
  }
  for (const sym::Outcome& o : outcomes) {
    for (const sym::Write& w : o.writes) {
      out.write_depends |= depends({w.addr.b.begin(), w.addr.b.end()}) |
                           depends({w.value.b.begin(), w.value.b.end()}) | depends({o.cond});
    }
  }
  const std::vector<sym::Node>& n = merged[3];
  const std::vector<sym::Node>& z = merged[4];
  for (int r = 0; r < 3; ++r) {
    sym::Node zero = sym::kTrue;
    for (const sym::Node bit : merged[r]) zero = d.and_(zero, d.not_(bit));
    if (n[0] == merged[r][7] && z[0] == zero) out.nz |= kEach[r];
  }
  return out;
}

// Returns what the symbolic runs of the code of `instr` prove, or none
// when the emitter rejects `instr`. Throws `sym::Unsupported` when the
// symbolic machine can't follow the code.
std::optional<Proven> prove(const ir::Type_instruction& instr) {
  const std::optional<std::string> code = code_of(instr);
  if (!code) return std::nullopt;
  sym::Machine m(*code, kCode);
  const std::vector<sym::Outcome> outcomes = m.run_all();
  return prove(m, outcomes);
}

// Returns the claims of `e` that `p` refutes. SP and memory aren't
// registers or flags the table names, so a value may depend on them
// whatever the table says.
std::vector<std::string> refuted(const Effects& e, const Proven& p) {
  std::vector<std::string> out;
  if ((p.changed & ~e.writes) != 0) {
    out.push_back("a register or flag the table doesn't list as written changes");
  }
  // A location the table lists as written that the code leaves alone
  // depends on itself, so this also refutes a wrong `kills_a` and the
  // other kills.
  Locs written_depend = p.write_depends;
  for (int i = 0; i < 7; ++i) {
    if ((e.writes & kEach[i]) != 0) written_depend |= p.depends[i];
  }
  if ((written_depend & ~e.reads) != 0) {
    out.push_back("a written location or a memory write depends on a location the table doesn't list as read");
  }
  if ((e.nz & ~p.nz) != 0) {
    out.push_back("N and Z don't reflect a register the table says they do");
  }
  return out;
}

}  // namespace

TEST_CASE("effects: proven for every starting state of the emitted code") {
  // The symbolic machine starts with decimal mode clear, as the code
  // the compiler writes runs, and with SP and memory unknown.
  int proven = 0;
  int rejected = 0;
  for (const ir::Type_instruction& instr : instructions()) {
    CAPTURE(name_of(instr));
    const Effects e = effects(instr);
    std::optional<Proven> p;
    try {
      p = prove(instr);
    } catch (const sym::Unsupported& u) {
      FAIL_CHECK(u.what());
      continue;
    }
    if (!p) {
      // The emitter has no code for the form, and `effects` takes it as
      // reading and writing everything.
      ++rejected;
      CHECK(e.reads == kLocAll);
      CHECK(e.writes == kLocAll);
      continue;
    }
    bool ok = true;
    const auto claim = [&](bool holds) {
      ok = ok && holds;
      return holds;
    };
    const std::vector<std::string> wrong = refuted(e, *p);
    CHECK(claim(wrong.empty()));
    for (const std::string& w : wrong) MESSAGE(w);
    // `reads_a`, `reads_x`, and `reads_y` may err only the way that
    // makes a register look live longer.
    Locs read = p->write_depends;
    for (int i = 0; i < 7; ++i) {
      if ((p->changed & kEach[i]) != 0) read |= p->depends[i];
    }
    CHECK(claim(!(read & kLocA) || reads_a(instr)));
    CHECK(claim(!(read & kLocX) || reads_x(instr)));
    CHECK(claim(!(read & kLocY) || reads_y(instr)));
    for (const Locs r : {kLocA, kLocX, kLocY}) {
      for (const bool before : {false, true}) {
        if (nz_from_after(instr, r, before)) {
          // A claim that rests on the state before holds only where the
          // code leaves N, Z, and the register alone.
          CHECK(claim((p->nz & r) != 0 || (before && (p->changed & (kLocNZ | r)) == 0)));
        }
      }
    }
    if (ok) ++proven;
  }
  MESSAGE("forms proven: " << proven << ", forms the emitter rejects: " << rejected);
  CHECK(proven + rejected == static_cast<int>(instructions().size()));
  CHECK(rejected > 0);
}

TEST_CASE("effects: the proof refutes a table that misses a write or a read, or names the wrong N and Z") {
  struct Mutant {
    const char* what;
    ir::Type_instruction instr;
    Locs drop_writes = 0;
    Locs add_writes = 0;
    Locs drop_reads = 0;
    Locs nz = 0;
  };
  const ir::Type_operand m = ir::Data{.name = "m", .offset = 1};
  const ir::Type_operand tab_x = ir::IndexedData{.name = "tab", .offset = 1, .index = ir::X{}};
  const Mutant mutants[] = {
      // The table `known_constant` in carry_return.cpp worked from before
      // commit e4aaeebd, which took the `LDA #0; STA m` of this `Mov`
      // for a store that leaves A alone.
      {.what = "a store of a constant that leaves A out of its writes",
       .instr = ir::Mov{.src = ir::Imm{.value = 0}, .dst = m},
       .drop_writes = kLocA},
      {.what = "an ADC that leaves C out of its reads", .instr = ir::Add{.src = m, .dst = kA}, .drop_reads = kLocC},
      {.what = "a load through abs,X that leaves X out of its reads",
       .instr = ir::Mov{.src = tab_x, .dst = kA},
       .drop_reads = kLocX},
      {.what = "a store through abs,X that leaves X out of its reads",
       .instr = ir::Mov{.src = kA, .dst = tab_x},
       .drop_reads = kLocX},
      {.what = "an LDX that claims to kill A",
       .instr = ir::Mov{.src = ir::Imm{.value = 5}, .dst = kX},
       .add_writes = kLocA},
      {.what = "a compare with 5 whose N and Z claim to reflect A",
       .instr = ir::Compare{.left = kA, .right = ir::Imm{.value = 5}},
       .nz = kLocA},
      {.what = "a BIT whose N and Z claim to reflect A", .instr = ir::BitTest{.src = m}, .nz = kLocA},
  };
  for (const Mutant& mutant : mutants) {
    CAPTURE(mutant.what);
    const Effects table = effects(mutant.instr);
    Effects e = table;
    e.writes = static_cast<Locs>((e.writes & ~mutant.drop_writes) | mutant.add_writes);
    e.reads = static_cast<Locs>(e.reads & ~mutant.drop_reads);
    e.nz = static_cast<Locs>(e.nz | mutant.nz);
    REQUIRE((e.writes != table.writes || e.reads != table.reads || e.nz != table.nz));
    const std::optional<Proven> p = prove(mutant.instr);
    REQUIRE(p.has_value());
    CHECK(refuted(effects(mutant.instr), *p).empty());
    CHECK(!refuted(e, *p).empty());
  }
}

// The proof shows that the table lists every write and read the code
// makes. These runs show that every write and read the table lists
// happens in a run of the emitted code from a state of the simulator.
// The proof can't show that, since the symbolic machine's memory has
// states that no 6502 has, and a write or read that happens only in
// those states shows in the diagrams all the same.
TEST_CASE("effects: every write and read the table claims happens in a run of the emitted code") {
  int ran = 0;
  for (const ir::Type_instruction& instr : instructions()) {
    CAPTURE(name_of(instr));
    const Effects e = effects(instr);
    const std::optional<std::string> code = code_of(instr);
    if (!code) continue;
    ++ran;
    const Observed o = observe(*code);
    CHECK((e.writes & ~o.writes) == 0);
    CHECK((e.reads & ~o.reads) == 0);
  }
  MESSAGE("forms run: " << ran);
  CHECK(ran > 0);
}
