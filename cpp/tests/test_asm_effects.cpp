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

// Returns whether `o` ends with SP where it started and the write `w` on
// it lands, in every state of `assume` that takes `o`, in page 1 at SP
// or one of the three bytes below it. Those bytes are free stack once
// the code ends and nothing after it reads them, so what `w` leaves
// there is no effect of the code. A `Ret`'s teardown pushes the
// registers and the status of the result there, four bytes at most.
bool pulled_back(const sym::Machine& m, const sym::Outcome& o, const sym::Write& w,
                 sym::Node assume) {
  sym::Bdd& d = sym::bdd();
  if (o.sp.b != m.start_sp().b) return false;
  sym::Node pushed = sym::kFalse;
  for (int k = 0; k < 4; ++k) {
    const sym::Word at =
        ((sym::Word(m.start_sp()) - sym::Word(k)) & sym::Word(0xFF)) | sym::Word(0x100);
    pushed = d.or_(pushed, (w.addr == at).n);
  }
  return d.and_(assume, d.and_(o.cond, d.not_(pushed))) == sym::kFalse;
}

// Returns what `outcomes` prove in the states where `assume` is true.
// `assume` must name only bytes of memory. A register or flag is then a
// dependence of a bit `f` in those states exactly when it's in the
// support of `assume && f`, since `assume` doesn't name it.
Proven prove(const sym::Machine& m, const std::vector<sym::Outcome>& outcomes,
             sym::Node assume = sym::kTrue) {
  sym::Bdd& d = sym::bdd();
  Proven out;
  const auto depends = [&](const std::vector<sym::Node>& bits) {
    Locs locs = 0;
    for (const sym::Node n : bits) locs |= locs_of(m.depends_on(d.and_(assume, n)));
    return locs;
  };
  const auto assumed = [&](std::vector<sym::Node> bits) {
    for (sym::Node& n : bits) n = d.and_(assume, n);
    return bits;
  };
  // Each register's and flag's final bits as one function over every
  // way. In a state of `assume` a bit is the bit of the way taken there,
  // and outside `assume` it's 0.
  std::vector<sym::Node> merged[7];
  for (int i = 0; i < 7; ++i) {
    const Locs loc = kEach[i];
    const auto start = assumed(bits_of(m.start_a(), m.start_x(), m.start_y(), m.start_p(), loc));
    merged[i].assign(start.size(), sym::kFalse);
    for (const sym::Outcome& o : outcomes) {
      const auto bits = bits_of(o.a, o.x, o.y, o.p, loc);
      for (std::size_t k = 0; k < bits.size(); ++k) {
        merged[i][k] = d.or_(merged[i][k], d.and_(d.and_(assume, o.cond), bits[k]));
      }
    }
    if (merged[i] != start) out.changed |= loc;
    out.depends[i] = depends(merged[i]);
  }
  for (const sym::Outcome& o : outcomes) {
    for (const sym::Write& w : o.writes) {
      if (pulled_back(m, o, w, assume)) continue;
      out.write_depends |= depends({w.addr.b.begin(), w.addr.b.end()}) |
                           depends({w.value.b.begin(), w.value.b.end()}) | depends({o.cond});
    }
  }
  const std::vector<sym::Node>& n = merged[3];
  const std::vector<sym::Node>& z = merged[4];
  for (int r = 0; r < 3; ++r) {
    sym::Node zero = sym::kTrue;
    for (const sym::Node bit : merged[r]) zero = d.and_(zero, d.not_(bit));
    zero = d.and_(assume, zero);
    if (n[0] == merged[r][7] && z[0] == zero) out.nz |= kEach[r];
  }
  return out;
}

std::vector<ir::Type_instruction> forms() {
  std::vector<ir::Type_instruction> out = instructions();
  for (auto& r : returns()) out.push_back(std::move(r));
  return out;
}

// Returns the registers and the carry that hold a return's result. The
// caller reads them after the `RTS`, outside the code that a run covers.
Locs result_of(const ir::Type_instruction& instr) {
  const auto locs = [](bool a, bool x, bool y, bool c) {
    return static_cast<Locs>((a ? kLocA : 0) | (x ? kLocX : 0) | (y ? kLocY : 0) | (c ? kLocC : 0));
  };
  if (const auto* r = as<ir::Ret>(instr)) return locs(r->save_a, r->save_x, r->save_y, r->save_c);
  if (const auto* r = as<ir::Return>(instr)) return locs(r->save_a, r->save_x, r->save_y, r->save_c);
  return 0;
}

// Returns what the symbolic runs of the code of `instr` prove, or none
// when the emitter rejects `instr`. Throws `sym::Unsupported` when the
// symbolic machine can't follow the code.
std::optional<Proven> prove(const ir::Type_instruction& instr) {
  const std::optional<std::string> code = run_code(instr);
  if (!code) return std::nullopt;
  sym::Machine m(*code, kCode);
  const std::vector<sym::Outcome> outcomes = m.run_all();
  if (!is_return(instr)) return prove(m, outcomes);
  // The teardown of a carry return pushes the status and then reads the
  // frame through `(FP),Y`. With FP in page 1 a read could take the
  // pushed status and make the bytes it loads depend on N, Z, and V, so
  // the proof takes FP at $0800 or above (`kSoftStackAboveZeroPage`),
  // where a bit of FP's high byte from bit 3 up is set.
  sym::Bdd& d = sym::bdd();
  const sym::Byte fp_high = m.initial(sym::Word(static_cast<int>(kAddresses.at("FP") + 1)));
  sym::Node above = sym::kFalse;
  for (int k = 3; k < 8; ++k) above = d.or_(above, fp_high.b[k]);
  return prove(m, outcomes, above);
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

TEST_CASE("shard: effects: proven for every starting state of the emitted code") {
  // The symbolic machine starts with decimal mode clear, as the code
  // the compiler writes runs, and with SP and memory unknown. The code of
  // a return is proven for the states with FP at $0800 or above.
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

namespace {

// One coloring of a form before allocation, with the table's entry for
// its colored form and what the code of that form proves. A `Phi` has
// the colorings of the copy from each of its arguments, and `copy`
// numbers the argument.
struct ProvenColoring {
  std::size_t copy = 0;
  std::map<std::string, Homes> homes;
  Effects table;
  Locs kills = 0;
  // None when the emitter rejects the colored form.
  std::optional<Proven> proven;
};

// Returns the colorings of `instr` with their proofs. `cache` keeps the
// proof of each colored form by its dump, since forms share colored
// forms. Throws `sym::Unsupported` when the symbolic machine can't
// follow some code.
std::vector<ProvenColoring> proven_colorings(const ir::Type_instruction& instr,
                                             std::map<std::string, std::optional<Proven>>& cache) {
  std::vector<ir::Type_instruction> copies;
  if (const auto* phi = as<ir::Phi>(instr)) {
    for (const auto& a : phi->args) {
      copies.push_back(ir::Mov{.src = std::get<ir::AsmPhiArg>(a).source, .dst = phi->dst});
    }
  } else {
    copies.push_back(instr);
  }
  std::vector<ProvenColoring> out;
  for (std::size_t k = 0; k < copies.size(); ++k) {
    for (const Colored& c : colorings(copies[k])) {
      auto [it, fresh] = cache.try_emplace(name_of(c.instr));
      if (fresh) it->second = prove(c.instr);
      const Effects e = effects(c.instr);
      out.push_back({.copy = k, .homes = c.homes, .table = e, .kills = kills(c.instr, e), .proven = it->second});
    }
  }
  return out;
}

bool allowed(const ProvenColoring& c, const PseudoHomes& homes) {
  for (const auto& [name, home] : c.homes) {
    if ((home & homes.of(ir::Pseudo{.name = name, .offset = 0})) == 0) return false;
  }
  return true;
}

constexpr EffectsBeforeAllocation kEverything{.reads = kLocAll, .writes = kLocAll};

// Returns the effects before allocation that `colorings` define in
// `homes`. For each copy it's the union of the table's reads and writes over the
// colorings the emitter takes, with the intersection of their kills and
// N and Z. A `Phi` is then the union of its copies, with no kills and no
// N and Z. With no coloring the emitter takes, of some copy, it's
// everything.
EffectsBeforeAllocation defined(const ir::Type_instruction& instr,
                                const std::vector<ProvenColoring>& colorings,
                                const PseudoHomes& homes) {
  std::map<std::size_t, EffectsBeforeAllocation> per_copy;
  for (const ProvenColoring& c : colorings) {
    if (!allowed(c, homes) || !c.proven) continue;
    const auto [it, first] = per_copy.try_emplace(
        c.copy,
        EffectsBeforeAllocation{.reads = c.table.reads, .writes = c.table.writes, .kills = c.kills, .nz = c.table.nz});
    it->second.reads |= c.table.reads;
    it->second.writes |= c.table.writes;
    it->second.kills &= c.kills;
    it->second.nz &= c.table.nz;
  }
  const std::size_t copies = as<ir::Phi>(instr) ? as<ir::Phi>(instr)->args.size() : 1;
  if (per_copy.size() != copies) return kEverything;
  if (!as<ir::Phi>(instr)) return per_copy.at(0);
  EffectsBeforeAllocation out;
  for (const auto& [k, e] : per_copy) {
    out.reads |= e.reads;
    out.writes |= e.writes;
  }
  return out;
}

// Returns the claims of `s` that the proof of some coloring the emitter
// takes in `homes` refutes. In each, the locations the code changes must
// be among the writes, and the locations a changed location or a memory
// write depends on must be among the reads. No final value and no memory
// write may depend on the starting value of a kill, which also means the
// code overwrites each kill in every state. N and Z must reflect each
// register `s.nz` names.
std::vector<std::string> stage_refuted(const EffectsBeforeAllocation& s,
                                       const std::vector<ProvenColoring>& colorings,
                                       const PseudoHomes& homes) {
  std::vector<std::string> out;
  for (const ProvenColoring& c : colorings) {
    if (!allowed(c, homes) || !c.proven) continue;
    const Proven& p = *c.proven;
    Locs read = p.write_depends;
    Locs used = p.write_depends;
    for (int i = 0; i < 7; ++i) {
      if ((p.changed & kEach[i]) != 0) read |= p.depends[i];
      used |= p.depends[i];
    }
    std::string where;
    for (const auto& [name, home] : c.homes) where += " " + name + ":" + std::to_string(home);
    if ((p.changed & ~s.writes) != 0) out.push_back("a changed location isn't written, in" + where);
    if ((read & ~s.reads) != 0) out.push_back("a location read isn't among the reads, in" + where);
    if ((s.kills & used) != 0) out.push_back("a kill's start value is used, in" + where);
    if ((s.nz & ~p.nz) != 0) out.push_back("N and Z don't reflect a register named, in" + where);
  }
  return out;
}

}  // namespace

TEST_CASE("effects before allocation: proven for every coloring of every choice of homes") {
  // The colored forms come from `colorings`, which puts a pseudo in X,
  // in Y, or at a `ZP`, `Data`, or `Frame` address that no operand of the
  // form has. Each home the allocator gives is X, Y, or an address of one
  // of those kinds, and the code of each kind does the same thing at any
  // address.
  std::vector<ir::Type_instruction> all = instructions_before_allocation();
  for (auto& phi : phis()) all.push_back(std::move(phi));
  std::map<std::string, std::optional<Proven>> cache;
  int checked = 0;
  for (const ir::Type_instruction& instr : all) {
    CAPTURE(name_of(instr));
    std::vector<ProvenColoring> proven;
    try {
      proven = proven_colorings(instr, cache);
    } catch (const sym::Unsupported& u) {
      FAIL_CHECK(u.what());
      continue;
    }
    bool names_p = false;
    bool names_q = false;
    for (const ProvenColoring& c : proven) {
      names_p = names_p || c.homes.contains("p");
      names_q = names_q || c.homes.contains("q");
    }
    // `p` takes its homes from `named` and `q` from `others`.
    for (Homes hp = names_p ? 1 : kHomesAny; hp <= kHomesAny; ++hp) {
      for (Homes hq = names_q ? 1 : kHomesAny; hq <= kHomesAny; ++hq) {
        PseudoHomes homes{.others = hq};
        homes.named.insert_or_assign("p", hp);
        const int p_homes = hp;
        const int q_homes = hq;
        CAPTURE(p_homes);
        CAPTURE(q_homes);
        const EffectsBeforeAllocation s = effects(instr, homes);
        CHECK(s == defined(instr, proven, homes));
        const std::vector<std::string> wrong = stage_refuted(s, proven, homes);
        CHECK(wrong.empty());
        for (const std::string& w : wrong) MESSAGE(w);
        ++checked;
      }
    }
  }
  int rejected = 0;
  for (const auto& [name, p] : cache) rejected += p ? 0 : 1;
  MESSAGE("forms: " << all.size() << ", choices of homes checked: " << checked
                    << ", colored forms proven: " << cache.size() - rejected
                    << ", colored forms the emitter rejects: " << rejected);
}

TEST_CASE("effects before allocation: the proof refutes a stage that misses a write or a read, or claims a wrong kill or N and Z") {
  struct Mutant {
    const char* what;
    ir::Type_instruction instr;
    Locs drop_writes = 0;
    Locs drop_reads = 0;
    Locs add_kills = 0;
    Locs nz = 0;
  };
  const ir::Type_operand p = ir::Pseudo{.name = "p", .offset = 0};
  const ir::Type_operand q = ir::Pseudo{.name = "q", .offset = 0};
  const Mutant mutants[] = {
      {.what = "a store of A to a pseudo that leaves out the Y of a frame slot's `LDY #`",
       .instr = ir::Mov{.src = kA, .dst = p},
       .drop_writes = kLocY},
      {.what = "a copy of X to a pseudo that leaves out the A of `TXA; TAY`",
       .instr = ir::Mov{.src = kX, .dst = p},
       .drop_writes = kLocA},
      {.what = "a load of a pseudo into A that leaves X out of its reads",
       .instr = ir::Mov{.src = p, .dst = kA},
       .drop_reads = kLocX},
      {.what = "a store of a constant to a pseudo that claims to kill A",
       .instr = ir::Mov{.src = ir::Imm{.value = 5}, .dst = p},
       .add_kills = kLocA},
      {.what = "an increment of a pseudo that claims to kill X",
       .instr = ir::Inc{.dst = p},
       .add_kills = kLocX},
      {.what = "an address load into a pseudo that claims to kill C",
       .instr = ir::LoadAddress{.src = ir::Data{.name = "m", .offset = 2}, .dst = p},
       .add_kills = kLocC},
      {.what = "a copy between pseudos whose N and Z claim to reflect A",
       .instr = ir::Mov{.src = p, .dst = q},
       .nz = kLocA},
      {.what = "a Phi of A and 5 into a pseudo that leaves Y out of its writes",
       .instr = ir::Phi{.dst = p,
                        .args = {ir::AsmPhiArg{.pred_label = ".a", .source = kA},
                                 ir::AsmPhiArg{.pred_label = ".b", .source = ir::Imm{.value = 5}}}},
       .drop_writes = kLocY},
  };
  std::map<std::string, std::optional<Proven>> cache;
  const PseudoHomes homes{.others = kHomesAny};
  for (const Mutant& mutant : mutants) {
    const std::string what = mutant.what;
    CAPTURE(what);
    const std::vector<ProvenColoring> proven = proven_colorings(mutant.instr, cache);
    const EffectsBeforeAllocation stage = effects(mutant.instr, homes);
    EffectsBeforeAllocation s = stage;
    s.writes = static_cast<Locs>(s.writes & ~mutant.drop_writes);
    s.reads = static_cast<Locs>(s.reads & ~mutant.drop_reads);
    s.kills = static_cast<Locs>(s.kills | mutant.add_kills);
    s.nz = static_cast<Locs>(s.nz | mutant.nz);
    REQUIRE(s != stage);
    CHECK(stage_refuted(stage, proven, homes).empty());
    CHECK(!stage_refuted(s, proven, homes).empty());
  }
}
