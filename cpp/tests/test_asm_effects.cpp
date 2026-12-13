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
#include <unordered_map>
#include <vector>

#include "asm_ast.h"
#include "doctest.h"
#include "emitted_forms.h"
#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"
#include "sim/cpu.h"
#include "symbolic_6502.h"

namespace ir = c6502::asm_ast;
namespace sym = c6502::symbolic;
using namespace c6502::passes;
using c6502::asdl::as;
using c6502::asdl::isa;
using c6502::sim::Cpu;
using namespace c6502::emitted_forms;

namespace {

const ir::Type_operand kA = ir::Reg{.reg = ir::A{}};
const ir::Type_operand kX = ir::Reg{.reg = ir::X{}};

constexpr std::size_t kState = 0x0800;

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

// Returns whether the write `w` on the way `o` lands, in every state of
// the way, on a byte that the code pushes and pulls back: SP ends where
// it started, and `w` is in page 1 at SP or one of the three bytes
// below it. Nothing after the code reads a byte there, so what it holds
// is no effect of the code. A `Ret`'s teardown pushes the registers
// and the status of the result there.
bool pulled_back(const sym::Machine& m, const sym::Outcome& o, const sym::Write& w) {
  sym::Bdd& d = sym::bdd();
  if (o.sp.b != m.start_sp().b) return false;
  sym::Node pushed = sym::kFalse;
  for (int k = 0; k < 4; ++k) {
    const sym::Word at =
        ((sym::Word(m.start_sp()) - sym::Word(k)) & sym::Word(0xFF)) | sym::Word(0x100);
    pushed = d.or_(pushed, (w.addr == at).n);
  }
  return d.and_(o.cond, d.not_(pushed)) == sym::kFalse;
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
      if (pulled_back(m, o, w)) continue;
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

bool is_return(const ir::Type_instruction& instr) { return isa<ir::Ret, ir::Return>(instr); }

std::vector<ir::Type_instruction> forms() {
  std::vector<ir::Type_instruction> out = instructions();
  for (auto& r : returns()) out.push_back(std::move(r));
  return out;
}

// Returns the bytes of `instr`'s code, or none when the emitter rejects
// it. The code of a return runs up to its `RTS`, which the symbolic
// machine can't follow to an address that differs between states.
std::optional<std::string> run_code(const ir::Type_instruction& instr) {
  std::optional<std::string> code = code_of(instr);
  if (code && is_return(instr)) {
    REQUIRE(code->back() == '\x60');
    code->pop_back();
  }
  return code;
}

// The registers and the carry that a return leaves for the caller, which
// reads them after the `RTS`, where no run of the code sees the read.
Locs result_of(const ir::Type_instruction& instr) {
  const auto locs = [](bool a, bool x, bool y, bool c) {
    return static_cast<Locs>((a ? kLocA : 0) | (x ? kLocX : 0) | (y ? kLocY : 0) | (c ? kLocC : 0));
  };
  if (const auto* r = as<ir::Ret>(instr)) return locs(r->save_a, r->save_x, r->save_y, r->save_c);
  if (const auto* r = as<ir::Return>(instr)) return locs(r->save_a, r->save_x, r->save_y, r->save_c);
  return 0;
}

// Returns `outcomes` in the states where FP's high byte is $05, the page
// `random_state` gives the frame. A frame teardown pushes the status and
// then reads the frame through `(FP),Y`, and with FP in page 1 the read
// could take the pushed status, which would make X and A depend on N,
// Z, and V. FP points at the soft stack, which lies above page 1.
std::vector<sym::Outcome> with_frame_in_page_5(sym::Machine& m, std::vector<sym::Outcome> outcomes) {
  sym::Bdd& d = sym::bdd();
  const sym::Byte fp_high = m.initial(sym::Word(static_cast<int>(kAddresses.at("FP") + 1)));
  std::vector<std::int8_t> values(static_cast<std::size_t>(d.var_count()), -1);
  for (int k = 0; k < 8; ++k) {
    values[static_cast<std::size_t>(d.var_of(fp_high.b[k]))] = static_cast<std::int8_t>((0x05 >> k) & 1);
  }
  std::unordered_map<sym::Node, sym::Node> memo;
  const auto fix = [&](auto& bits) {
    for (sym::Node& n : bits.b) n = d.restrict(n, values, memo);
  };
  for (sym::Outcome& o : outcomes) {
    o.cond = d.restrict(o.cond, values, memo);
    fix(o.a);
    fix(o.x);
    fix(o.y);
    fix(o.sp);
    fix(o.p);
    for (sym::Write& w : o.writes) {
      fix(w.addr);
      fix(w.value);
    }
  }
  return outcomes;
}

// Returns what the symbolic runs of the code of `instr` prove, or none
// when the emitter rejects `instr`. Throws `sym::Unsupported` when the
// symbolic machine can't follow the code.
std::optional<Proven> prove(const ir::Type_instruction& instr) {
  const std::optional<std::string> code = run_code(instr);
  if (!code) return std::nullopt;
  sym::Machine m(*code, kCode);
  std::vector<sym::Outcome> outcomes = m.run_all();
  if (is_return(instr)) outcomes = with_frame_in_page_5(m, std::move(outcomes));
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
  // the compiler writes runs, and with SP and memory unknown. The code of
  // a return is proven for the states with FP in page 5
  // (`with_frame_in_page_5`).
  int proven = 0;
  int rejected = 0;
  const std::vector<ir::Type_instruction> all = forms();
  for (const ir::Type_instruction& instr : all) {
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
      CHECK_FALSE(is_return(instr));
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
  CHECK(proven + rejected == static_cast<int>(all.size()));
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
      {.what = "a frame teardown that leaves X out of its writes",
       .instr = ir::Ret{.arg_bytes = 2},
       .drop_writes = kLocX},
      {.what = "a frame teardown of a byte in A that leaves Y out of its writes",
       .instr = ir::Ret{.arg_bytes = 2, .save_a = true},
       .drop_writes = kLocY},
      {.what = "a frame teardown of a byte in A that leaves C and V out of its writes",
       .instr = ir::Ret{.arg_bytes = 2, .save_a = true},
       .drop_writes = kLocC | kLocV},
      {.what = "a frame teardown of a carry that claims to write V",
       .instr = ir::Ret{.arg_bytes = 2, .save_c = true},
       .add_writes = kLocV},
      {.what = "a frame teardown that keeps X and leaves A out of its reads",
       .instr = ir::Ret{.arg_bytes = 2, .save_x = true},
       .drop_reads = kLocA},
      {.what = "a frame teardown of two bytes whose N and Z claim to reflect X",
       .instr = ir::Ret{.arg_bytes = 2, .save_a = true, .save_x = true},
       .nz = kLocX},
      {.what = "a return with no frame that claims to write X", .instr = ir::Ret{}, .add_writes = kLocX},
  };
  for (const Mutant& mutant : mutants) {
    const std::string what = mutant.what;
    CAPTURE(what);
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
  for (const ir::Type_instruction& instr : forms()) {
    CAPTURE(name_of(instr));
    const Effects e = effects(instr);
    const std::optional<std::string> code = run_code(instr);
    if (!code) continue;
    ++ran;
    const Observed o = observe(*code);
    CHECK((e.writes & ~o.writes) == 0);
    CHECK((e.reads & ~o.reads & ~result_of(instr)) == 0);
  }
  MESSAGE("forms run: " << ran);
  CHECK(ran > 0);
}
