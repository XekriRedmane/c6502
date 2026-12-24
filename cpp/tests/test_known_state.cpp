// Proves the transfer function, the branch refinement, and the join of
// known_state.h against the code `asm_to_asm2` and `asm_emit` write.
//
// A state's facts are a condition on the registers and flags, written
// here as a BDD over the bits of the symbolic 6502 of symbolic_6502.h.
// For each instruction form of emitted_forms.h, the form's code runs
// once on the symbolic machine from a fully symbolic starting state.
// Then, for each input state of a family, the proof checks that the
// condition of the input state on the starting bits implies each fact
// that `transfer` gives on the final bits. A BDD is canonical, so the
// implication holds in every starting state when `pre and not fact` is
// the constant false. The family holds every constant in each register,
// every constant in A with each value of C, every compare constant for
// each register, each flag value, each set of equal registers and of
// registers N and Z reflect, the symbols' bytes, each constant a
// register differs from, alone and with Z testing the register for that
// constant, and random states that combine those facts.
//
// The refinement is proven the same way, with the branch's condition
// on the starting flags added to the input condition, and the join by
// checking that each of its two inputs implies each fact it gives.
//
// The memory facts are proven the same way, with a fact about a byte
// imposed on the symbolic memory. Their proof assumes what
// test_memory_effects.cpp assumes, from memory_addresses.h. FP, SSP,
// DPTR, and the pointer at $80 hold an address from $0100 to $FEFF
// (`sane_pointers`), and two bytes are apart only by a proven address
// or by one of the conventions named there, such as
// `kSoftStackAboveZeroPage`. The memory proof runs with no pointer
// proof installed, so it doesn't cover the alias rules that rest on one.
//
// A call of a function with a summary of the bytes it may write
// (call_writes.h) is proven by running a callee's code in place of the
// `JSR`, with each form that writes memory as the callee's body. That
// proof takes the conventions at the top of call_writes.h, such as that
// a call comes back through the callee's return, and checks that the
// summary is the same whether the form is in `g` itself or in a
// function that `g` calls or tail-calls.
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <random>
#include <string>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>

#include "asm_ast.h"
#include "doctest.h"
#include "emitted_forms.h"
#include "memory_addresses.h"
#include "passes/asm_aliasing.h"
#include "passes/asm_effects.h"
#include "passes/call_writes.h"
#include "passes/known_state.h"
#include "symbolic_6502.h"

namespace ir = c6502::asm_ast;
namespace sym = c6502::symbolic;
using namespace c6502::passes;
using namespace c6502::emitted_forms;
namespace addr = c6502::memory_addresses;

namespace {

const ir::Type_operand kA = ir::Reg{.reg = ir::A{}};
const ir::Type_operand kX = ir::Reg{.reg = ir::X{}};
const ir::Type_operand kY = ir::Reg{.reg = ir::Y{}};
const ir::Type_operand kSymLow = ir::ImmLabelLow{.name = "o", .offset = 1};
const ir::Type_operand kSymHigh = ir::ImmLabelHigh{.name = "o", .offset = 0};
constexpr Locs kRegLocs[3] = {kLocA, kLocX, kLocY};

// Returns the bit of `KnownState::same` for registers `r` and `s`,
// numbered as `reg_index` numbers them.
std::uint8_t pair_bit(int r, int s) {
  const int both = (1 << r) | (1 << s);
  return both == 3 ? kSameAX : both == 5 ? kSameAY : kSameXY;
}

// The registers and flags of one state of the symbolic machine.
struct Bits {
  sym::Byte reg[3];
  sym::Node n = sym::kFalse;
  sym::Node z = sym::kFalse;
  sym::Node c = sym::kFalse;
  sym::Node v = sym::kFalse;
};

Bits start_bits(const sym::Machine& m) {
  Bits b;
  b.reg[0] = m.start_a();
  b.reg[1] = m.start_x();
  b.reg[2] = m.start_y();
  b.n = m.start_p().b[7];
  b.z = m.start_p().b[1];
  b.c = m.start_p().b[0];
  b.v = m.start_p().b[6];
  return b;
}

// The final registers and flags over every way through the code: each
// bit is the bit of the way whose condition holds.
Bits final_bits(const std::vector<sym::Outcome>& outcomes) {
  sym::Bdd& d = sym::bdd();
  Bits b;
  const auto merge = [&](sym::Node& into, sym::Node cond, sym::Node bit) {
    into = d.or_(into, d.and_(cond, bit));
  };
  for (const sym::Outcome& o : outcomes) {
    const sym::Byte* regs[3] = {&o.a, &o.x, &o.y};
    for (int r = 0; r < 3; ++r) {
      for (int i = 0; i < 8; ++i) merge(b.reg[r].b[i], o.cond, regs[r]->b[i]);
    }
    merge(b.n, o.cond, o.p.b[7]);
    merge(b.z, o.cond, o.p.b[1]);
    merge(b.c, o.cond, o.p.b[0]);
    merge(b.v, o.cond, o.p.b[6]);
  }
  return b;
}

sym::Node iff(sym::Node f, sym::Node g) { return sym::bdd().not_(sym::bdd().xor_(f, g)); }

sym::Node byte_is(const sym::Byte& byte, int value) {
  sym::Node out = sym::kTrue;
  for (int i = 0; i < 8; ++i) {
    const sym::Node bit = byte.b[i];
    out = sym::bdd().and_(out, ((value >> i) & 1) != 0 ? bit : sym::bdd().not_(bit));
  }
  return out;
}

sym::Node bytes_equal(const sym::Byte& l, const sym::Byte& r) {
  sym::Node out = sym::kTrue;
  for (int i = 0; i < 8; ++i) out = sym::bdd().and_(out, iff(l.b[i], r.b[i]));
  return out;
}

// The byte a symbol's operand stands for, at the addresses of
// emitted_forms.h.
int symbol_value(const ir::Type_operand& op) {
  if (const auto* lo = c6502::asdl::as<ir::ImmLabelLow>(op)) {
    return static_cast<int>((kAddresses.at(lo->name) + lo->offset) & 0xFF);
  }
  const auto& hi = std::get<ir::ImmLabelHigh>(op);
  return static_cast<int>(((kAddresses.at(hi.name) + hi.offset) >> 8) & 0xFF);
}

// One fact, named by its kind, its registers or flag (0 to 3 for A, X,
// Y, and N, Z, C, V), and its value. The names are made only for a
// fact that fails.
struct Fact {
  enum Kind {
    kUnreached,
    kReg,
    kSame,
    kFlag,
    kNz,
    kCmp,
    kAFfIfCc,
    kMemValue,
    kMemReg,
    kMemNz,
    kMemCarry,
    kMemZeroIfCc,
    kMemSame,
    kRegNe,
    kMemNe
  } kind;
  int which = 0;
  int other = 0;
  int value = 0;
  sym::Node holds = sym::kFalse;
  // The bytes of a fact about memory.
  const ir::Type_operand* byte = nullptr;
  const ir::Type_operand* other_byte = nullptr;
};

std::string fact_name(const Fact& f) {
  const char* regs[3] = {"A", "X", "Y"};
  const char* flags[4] = {"N", "Z", "C", "V"};
  const auto byte = [](const ir::Type_operand* op) { return c6502::asdl::dump(*op); };
  switch (f.kind) {
    case Fact::kMemValue:
      return byte(f.byte) + " = " + std::to_string(f.value);
    case Fact::kMemReg:
      return byte(f.byte) + " == " + regs[f.which];
    case Fact::kMemNz:
      return "N and Z from " + byte(f.byte);
    case Fact::kMemCarry:
      return std::string("C = bit ") + (f.value == kCarryBit7 ? "7" : "0") + " of " + byte(f.byte);
    case Fact::kMemZeroIfCc:
      return byte(f.byte) + " = 0 if C is clear";
    case Fact::kAFfIfCc:
      return "A = $FF if C is clear";
    case Fact::kMemSame:
      return byte(f.byte) + " == " + byte(f.other_byte);
    case Fact::kMemNe:
      return byte(f.byte) + " != " + std::to_string(f.value);
    case Fact::kRegNe:
      return std::string(regs[f.which]) + " != " + std::to_string(f.value);
    case Fact::kUnreached:
      return "unreached";
    case Fact::kReg:
      return std::string(regs[f.which]) + " = " + std::to_string(f.value);
    case Fact::kSame:
      return std::string(regs[f.which]) + " == " + regs[f.other];
    case Fact::kFlag:
      return std::string(flags[f.which]) + " = " + std::to_string(f.value);
    case Fact::kNz:
      return std::string("N and Z from ") + regs[f.which];
    case Fact::kCmp:
      return std::string("Z = (") + regs[f.which] + " == " + std::to_string(f.value) + ")";
  }
  return "";
}

// Returns each fact of `s` as a condition on `b`. A state no path
// reaches gives the one fact false.
std::vector<Fact> facts(const KnownState& s, const Bits& b, const StateNames& symbols) {
  if (!s.reached) {
    return {Fact{.kind = Fact::kUnreached}};
  }
  sym::Bdd& d = sym::bdd();
  std::vector<Fact> out;
  for (int r = 0; r < 3; ++r) {
    const KnownByte k = s.reg[r];
    if (k == kUnknownByte) continue;
    const int value = k < 256 ? k : symbol_value(symbols.operand(k));
    out.push_back({.kind = Fact::kReg, .which = r, .value = value, .holds = byte_is(b.reg[r], value)});
  }
  for (int r = 0; r < 3; ++r) {
    const Excluded& ne = s.reg_ne[r];
    for (std::size_t i = 0; i < ne.count; ++i) {
      out.push_back(
          {.kind = Fact::kRegNe, .which = r, .value = ne.values[i], .holds = d.not_(byte_is(b.reg[r], ne.values[i]))});
    }
  }
  const struct {
    std::uint8_t bit;
    int l, r;
  } pairs[] = {{kSameAX, 0, 1}, {kSameAY, 0, 2}, {kSameXY, 1, 2}};
  for (const auto& p : pairs) {
    if ((s.same & p.bit) != 0) {
      out.push_back(
          {.kind = Fact::kSame, .which = p.l, .other = p.r, .holds = bytes_equal(b.reg[p.l], b.reg[p.r])});
    }
  }
  const std::pair<std::int8_t, sym::Node> flags[] = {{s.n, b.n}, {s.z, b.z}, {s.c, b.c}, {s.v, b.v}};
  for (int f = 0; f < 4; ++f) {
    const auto [value, bit] = flags[f];
    if (value >= 0) {
      out.push_back({.kind = Fact::kFlag, .which = f, .value = value, .holds = value != 0 ? bit : d.not_(bit)});
    }
  }
  for (int r = 0; r < 3; ++r) {
    if ((s.nz & kRegLocs[r]) != 0) {
      out.push_back({.kind = Fact::kNz,
                     .which = r,
                     .holds = d.and_(iff(b.n, b.reg[r].b[7]), iff(b.z, byte_is(b.reg[r], 0)))});
    }
    if ((s.cmp & kRegLocs[r]) != 0) {
      out.push_back(
          {.kind = Fact::kCmp, .which = r, .value = s.cmp_k, .holds = iff(b.z, byte_is(b.reg[r], s.cmp_k))});
    }
  }
  if (s.a_ff_if_cc) {
    out.push_back({.kind = Fact::kAFfIfCc, .holds = d.or_(b.c, byte_is(b.reg[0], 0xFF))});
  }
  return out;
}

sym::Node all_of(const std::vector<Fact>& fs) {
  sym::Node out = sym::kTrue;
  for (const Fact& f : fs) out = sym::bdd().and_(out, f.holds);
  return out;
}

// Returns the facts of `post` that `pre` doesn't imply.
std::vector<std::string> unproven(sym::Node pre, const std::vector<Fact>& post) {
  std::vector<std::string> out;
  for (const Fact& f : post) {
    if (sym::bdd().and_(pre, sym::bdd().not_(f.holds)) != sym::kFalse) out.push_back(fact_name(f));
  }
  return out;
}

// Returns the value of each starting variable that a constant of `s`
// sets, and -1 for the others, up to the last variable set.
std::vector<std::int8_t> constants(const KnownState& s, const Bits& start, const StateNames& symbols) {
  std::vector<std::int8_t> values;
  const auto set = [&](sym::Node bit, int value) {
    const int var = sym::bdd().var_of(bit);
    if (var >= static_cast<int>(values.size())) values.resize(var + 1, -1);
    values[var] = static_cast<std::int8_t>(value);
  };
  for (int r = 0; r < 3; ++r) {
    const KnownByte k = s.reg[r];
    if (k == kUnknownByte) continue;
    const int value = k < 256 ? k : symbol_value(symbols.operand(k));
    for (int i = 0; i < 8; ++i) set(start.reg[r].b[i], (value >> i) & 1);
  }
  const std::pair<std::int8_t, sym::Node> flags[] = {{s.n, start.n}, {s.z, start.z}, {s.c, start.c}, {s.v, start.v}};
  for (const auto& [value, bit] : flags) {
    if (value >= 0) set(bit, value);
  }
  return values;
}

// The facts of `s` other than the constants of `constants`.
std::vector<Fact> relations(KnownState s, const Bits& start) {
  s.reg = {kUnknownByte, kUnknownByte, kUnknownByte};
  s.n = s.z = s.c = s.v = -1;
  return facts(s, start, StateNames{});
}

Bits restricted(const Bits& b, const std::vector<std::int8_t>& values, std::unordered_map<sym::Node, sym::Node>& memo) {
  sym::Bdd& d = sym::bdd();
  Bits out;
  for (int r = 0; r < 3; ++r) {
    for (int i = 0; i < 8; ++i) out.reg[r].b[i] = d.restrict(b.reg[r].b[i], values, memo);
  }
  out.n = d.restrict(b.n, values, memo);
  out.z = d.restrict(b.z, values, memo);
  out.c = d.restrict(b.c, values, memo);
  out.v = d.restrict(b.v, values, memo);
  return out;
}

std::string describe(const KnownState& s, const StateNames& symbols) {
  if (!s.reached) return "unreached";
  std::string out;
  const char* names[3] = {"A", "X", "Y"};
  for (int r = 0; r < 3; ++r) {
    if (s.reg[r] == kUnknownByte) continue;
    out += std::string(names[r]) + "=" +
           (s.reg[r] < 256 ? std::to_string(s.reg[r]) : c6502::asdl::dump(symbols.operand(s.reg[r]))) + " ";
  }
  out += "same=" + std::to_string(s.same) + " n=" + std::to_string(s.n) + " z=" + std::to_string(s.z) +
         " c=" + std::to_string(s.c) + " v=" + std::to_string(s.v) + " nz=" + std::to_string(s.nz) +
         " cmp=" + std::to_string(s.cmp) + "/" + std::to_string(s.cmp_k);
  if (s.a_ff_if_cc) out += " A=$FF if C clear";
  const auto differs = [](const Excluded& ne) {
    std::string text;
    for (std::size_t i = 0; i < ne.count; ++i) text += " !=" + std::to_string(ne.values[i]);
    return text;
  };
  for (int r = 0; r < 3; ++r) {
    if (!s.reg_ne[r].empty()) out += std::string(" ") + names[r] + differs(s.reg_ne[r]);
  }
  for (const MemFact& f : s.mem) {
    out += " [" + c6502::asdl::dump(symbols.loc(f.loc).op) + " v=" + std::to_string(f.value) +
           " regs=" + std::to_string(f.regs) +
           " nz=" + std::to_string(f.nz) + " carry=" + std::to_string(f.carry) +
           " zcc=" + std::to_string(f.zero_if_cc) + " cls=" + std::to_string(f.cls) + differs(f.ne) + "]";
  }
  return out;
}

// A machine state, from which a random state of facts is drawn.
struct Concrete {
  int reg[3] = {0, 0, 0};
  int n = 0, z = 0, c = 0, v = 0;
};

// Returns a state of facts that hold in a random machine state, with
// each fact kept or left out at random. The registers are often equal,
// and N and Z often come from a register or from a compare, so that the
// relations between them appear.
KnownState random_facts(std::mt19937& rng, const StateNames& symbols, Concrete* drawn = nullptr) {
  std::uniform_int_distribution<int> byte(0, 255);
  std::uniform_int_distribution<int> coin(0, 1);
  std::uniform_int_distribution<int> small(0, 3);
  const auto pick = [&](int choices) { return std::uniform_int_distribution<int>(0, choices - 1)(rng); };
  Concrete m;
  const int special[] = {0, 1, 0x7F, 0x80, 0xFF};
  for (int r = 0; r < 3; ++r) {
    m.reg[r] = coin(rng) ? byte(rng) : special[pick(5)];
  }
  if (small(rng) == 0) m.reg[1] = m.reg[0];
  if (small(rng) == 0) m.reg[2] = m.reg[pick(2)];
  // A register holds a symbol's byte sometimes.
  KnownByte sym_byte = kUnknownByte;
  int sym_reg = -1;
  if (small(rng) == 0) {
    sym_byte = static_cast<KnownByte>(256 + pick(2));
    sym_reg = pick(3);
    m.reg[sym_reg] = symbol_value(symbols.operand(sym_byte));
  }
  int cmp_k = byte(rng);
  const int from = pick(4);
  if (from < 3) {
    m.n = m.reg[from] >> 7;
    m.z = m.reg[from] == 0;
  } else {
    m.n = coin(rng);
    m.z = coin(rng);
  }
  const int cmp_reg = pick(3);
  if (m.z == 1) {
    cmp_k = m.reg[cmp_reg];
  } else if (cmp_k == m.reg[cmp_reg]) {
    cmp_k = (cmp_k + 1) & 0xFF;
  }
  m.c = coin(rng);
  m.v = coin(rng);
  KnownState s = entry_state();
  for (int r = 0; r < 3; ++r) {
    if (coin(rng)) s.reg[r] = r == sym_reg && coin(rng) ? sym_byte : static_cast<KnownByte>(m.reg[r]);
  }
  const struct {
    std::uint8_t bit;
    int l, r;
  } pairs[] = {{kSameAX, 0, 1}, {kSameAY, 0, 2}, {kSameXY, 1, 2}};
  for (const auto& p : pairs) {
    if (m.reg[p.l] == m.reg[p.r] && coin(rng)) s.same |= p.bit;
  }
  if (coin(rng)) s.n = static_cast<std::int8_t>(m.n);
  if (coin(rng)) s.z = static_cast<std::int8_t>(m.z);
  if (coin(rng)) s.c = static_cast<std::int8_t>(m.c);
  if (coin(rng)) s.v = static_cast<std::int8_t>(m.v);
  for (int r = 0; r < 3; ++r) {
    if ((m.reg[r] >> 7) == m.n && (m.reg[r] == 0) == (m.z == 1) && coin(rng)) s.nz |= kRegLocs[r];
    if ((m.reg[r] == cmp_k) == (m.z == 1) && coin(rng)) s.cmp |= kRegLocs[r];
  }
  s.cmp_k = s.cmp != 0 ? static_cast<std::uint8_t>(cmp_k) : 0;
  if ((m.c == 1 || m.reg[0] == 0xFF) && small(rng) == 0) s.a_ff_if_cc = true;
  // A register sometimes differs from a few constants. Each is 0, the
  // compare's constant, $FF, or a random byte, since `settle` tests the
  // set for the first three, and the constants sometimes number more
  // than `Excluded` holds.
  for (int r = 0; r < 3; ++r) {
    if (small(rng) != 0) continue;
    const int count = 1 + pick(static_cast<int>(kMaxExcluded) + 2);
    for (int i = 0; i < count; ++i) {
      const int choice = pick(4);
      const int k = choice == 0 ? 0 : choice == 1 ? cmp_k : choice == 2 ? 0xFF : byte(rng);
      if (k != m.reg[r]) s.reg_ne[r].add(k);
    }
  }
  if (drawn != nullptr) *drawn = m;
  return s;
}

// The input states of the proof, each a state of facts that hold
// together in some machine state.
//
// The compare constants, and the constants a register differs from, are
// every k when `every_cmp_k` is set, and a sample of them otherwise. The
// transfer function makes a new compare fact from the instruction's own
// constant. It uses the k of its input only to test it for equality
// with a register's constant or with a constant the register differs
// from, and to add it to the constants a register differs from, so the
// sample serves its proof. The sample holds 0 and $FF,
// which `settle` tests a register's set for. The refinement reads k in
// more ways, and its proof takes every k.
std::vector<KnownState> family(const StateNames& symbols, int random_count, bool every_cmp_k) {
  std::vector<KnownState> out;
  const KnownState top = entry_state();
  out.push_back(top);
  for (int r = 0; r < 3; ++r) {
    for (int k = 0; k < 256; ++k) {
      KnownState s = top;
      s.reg[r] = static_cast<KnownByte>(k);
      out.push_back(s);
      if (every_cmp_k || k % 37 == 0 || k == 1 || k == 0x7F || k == 0x80 || k == 0xFF) {
        s = top;
        s.cmp = kRegLocs[r];
        s.cmp_k = static_cast<std::uint8_t>(k);
        out.push_back(s);
      }
    }
    for (const KnownByte b : {KnownByte{256}, KnownByte{257}}) {
      KnownState s = top;
      s.reg[r] = b;
      out.push_back(s);
    }
  }
  for (int k = 0; k < 256; ++k) {
    for (std::int8_t c = 0; c < 2; ++c) {
      KnownState s = top;
      s.reg[0] = static_cast<KnownByte>(k);
      s.c = c;
      out.push_back(s);
    }
  }
  for (std::int8_t value = 0; value < 2; ++value) {
    for (std::int8_t KnownState::*flag : {&KnownState::n, &KnownState::z, &KnownState::c, &KnownState::v}) {
      KnownState s = top;
      s.*flag = value;
      out.push_back(s);
    }
  }
  for (std::uint8_t mask = 1; mask < 8; ++mask) {
    KnownState s = top;
    s.same = mask;
    out.push_back(s);
    s = top;
    s.nz = mask;
    out.push_back(s);
  }
  KnownState ff = top;
  ff.a_ff_if_cc = true;
  out.push_back(ff);
  ff.reg_ne[0].add(0xFF);
  out.push_back(ff);
  // Each register differs from k alone, and with Z testing it for k, as
  // a `CMP #k` leaves it. It differs from 0 with N and Z reflecting it,
  // as a load leaves it. Its last state fills its set and ties it to the
  // next register, which differs from $40, so that merging the two sets
  // overflows `Excluded`.
  for (int r = 0; r < 3; ++r) {
    for (int k = 0; k < 256; ++k) {
      if (!every_cmp_k && !(k % 37 == 0 || k == 1 || k == 0x7F || k == 0x80 || k == 0xFF)) continue;
      KnownState s = top;
      s.reg_ne[r].add(k);
      out.push_back(s);
      s.cmp = kRegLocs[r];
      s.cmp_k = static_cast<std::uint8_t>(k);
      out.push_back(s);
    }
    KnownState s = top;
    s.reg_ne[r].add(0);
    s.nz = kRegLocs[r];
    out.push_back(s);
    s = top;
    for (int k = 1; k <= static_cast<int>(kMaxExcluded); ++k) s.reg_ne[r].add(k);
    s.reg_ne[(r + 1) % 3].add(0x40);
    s.same = pair_bit(r, (r + 1) % 3);
    out.push_back(s);
  }
  std::mt19937 rng(6502);
  for (int i = 0; i < random_count; ++i) out.push_back(random_facts(rng, symbols));
  return out;
}

std::vector<ir::Type_operand> fact_bytes();

// A table of the symbols' bytes, with the two bytes the family names,
// and of the locations, with those of `fact_bytes`. Every table it makes
// numbers them alike, so a state made with one is read with another.
StateNames symbol_table() {
  StateNames symbols;
  REQUIRE(symbols.intern(kSymLow) == 256);
  REQUIRE(symbols.intern(kSymHigh) == 257);
  for (const ir::Type_operand& op : fact_bytes()) symbols.intern_loc(*fact_loc(op));
  return symbols;
}

// Returns the number of the location of `op`, one of `fact_bytes`, in a
// table that `symbol_table` made.
LocId fact_id(const StateNames& names, const ir::Type_operand& op) {
  const std::optional<LocId> id = names.find_loc(*fact_loc(op));
  REQUIRE(id);
  return *id;
}

using Transfer = std::function<KnownState(const ir::Type_instruction&, const KnownState&, StateNames&)>;

KnownState real_transfer(const ir::Type_instruction& instr, const KnownState& s, StateNames& symbols) {
  return transfer(instr, s, symbols);
}

// What the proof of one form found.
struct FormResult {
  bool emitted = false;
  int states = 0;
  int facts = 0;
  std::vector<std::string> failures;
  // Why the symbolic machine couldn't follow the code, if it couldn't.
  std::string unsupported;
  // The number of writes that each convention of the alias query kept
  // apart from a byte of a fact.
  std::map<std::string, int> assumed;
};

FormResult prove_code(const ir::Type_instruction& instr, const std::optional<std::string>& code,
                      const Transfer& fn, const std::vector<KnownState>& inputs) {
  FormResult out;
  if (!code) return out;
  out.emitted = true;
  // No store lands in the code, as in test_memory_effects.cpp. Without
  // that, the store through SSP that a `LoadAddress` into a `Stack` byte
  // makes could change the operand of the `LDA #>` after it.
  sym::Machine m(*code, kCode, true);
  const std::vector<sym::Outcome> outcomes = m.run_all();
  const Bits start = start_bits(m);
  const Bits end = final_bits(outcomes);
  StateNames symbols = symbol_table();
  std::unordered_map<sym::Node, sym::Node> memo;
  for (const KnownState& s : inputs) {
    // The constants of `s` set the starting variables they name, in the
    // final bits as well, and only its other facts stay as a condition.
    const std::vector<std::int8_t> values = constants(s, start, symbols);
    memo.clear();
    const sym::Node pre = sym::bdd().restrict(all_of(relations(s, start)), values, memo);
    if (pre == sym::kFalse) continue;
    ++out.states;
    const KnownState t = fn(instr, s, symbols);
    const std::vector<Fact> post = facts(t, restricted(end, values, memo), symbols);
    out.facts += static_cast<int>(post.size());
    for (const std::string& f : unproven(pre, post)) {
      if (out.failures.size() < 4) {
        out.failures.push_back(f + " after " + describe(s, symbols) + " gives " + describe(t, symbols));
      }
    }
  }
  return out;
}

using Prover = std::function<FormResult(const ir::Type_instruction&, const std::optional<std::string>&,
                                         const Transfer&, const std::vector<KnownState>&)>;

// Proves each of `forms` on threads of its own, since each symbolic
// machine has its BDD to itself.
std::vector<FormResult> prove_forms(const std::vector<ir::Type_instruction>& forms, const Transfer& fn,
                                    const std::vector<KnownState>& inputs, const Prover& prover = prove_code) {
  std::vector<std::optional<std::string>> codes;
  for (const auto& instr : forms) codes.push_back(code_of(instr));
  std::vector<FormResult> results(forms.size());
  std::atomic<std::size_t> next = 0;
  const unsigned threads = std::clamp(std::thread::hardware_concurrency(), 1u, 8u);
  std::vector<std::thread> pool;
  for (unsigned t = 0; t < threads; ++t) {
    pool.emplace_back([&] {
      for (std::size_t i = next++; i < forms.size(); i = next++) {
        try {
          results[i] = prover(forms[i], codes[i], fn, inputs);
        } catch (const sym::Unsupported& u) {
          results[i].emitted = true;
          results[i].unsupported = u.what();
        }
      }
    });
  }
  for (std::thread& t : pool) t.join();
  return results;
}

std::string name_of(const ir::Type_instruction& instr) { return c6502::asdl::dump(instr); }

const ir::Type_condition kConditions[] = {ir::CC{}, ir::CS{}, ir::EQ{}, ir::NE{},
                                          ir::MI{}, ir::PL{}, ir::VC{}, ir::VS{}};

// The condition under which a branch on `cond` takes the way `taken`.
sym::Node takes(const ir::Type_condition& cond, bool taken, const Bits& b) {
  sym::Node flag = sym::kFalse;
  bool when_set = true;
  switch (ir::kind(cond)) {
    case ir::Kind_condition::CS:
      flag = b.c;
      break;
    case ir::Kind_condition::CC:
      flag = b.c;
      when_set = false;
      break;
    case ir::Kind_condition::EQ:
      flag = b.z;
      break;
    case ir::Kind_condition::NE:
      flag = b.z;
      when_set = false;
      break;
    case ir::Kind_condition::MI:
      flag = b.n;
      break;
    case ir::Kind_condition::PL:
      flag = b.n;
      when_set = false;
      break;
    case ir::Kind_condition::VS:
      flag = b.v;
      break;
    case ir::Kind_condition::VC:
      flag = b.v;
      when_set = false;
      break;
  }
  return when_set == taken ? flag : sym::bdd().not_(flag);
}

using Refine = std::function<KnownState(const KnownState&, const ir::Type_condition&, bool)>;
using Join = std::function<KnownState(const KnownState&, const KnownState&)>;

// Returns the failures of `fn` over the family, at most four.
std::vector<std::string> prove_refine(const Refine& fn, const std::vector<KnownState>& inputs, int* checked) {
  sym::Machine m("", kCode);
  const Bits b = start_bits(m);
  StateNames symbols = symbol_table();
  std::vector<std::string> out;
  for (const KnownState& s : inputs) {
    const sym::Node pre = all_of(facts(s, b, symbols));
    for (const ir::Type_condition& cond : kConditions) {
      for (const bool taken : {false, true}) {
        const KnownState t = fn(s, cond, taken);
        ++*checked;
        for (const std::string& f : unproven(sym::bdd().and_(pre, takes(cond, taken, b)), facts(t, b, symbols))) {
          if (out.size() < 4) {
            out.push_back(f + " on the way " + (taken ? "taken" : "not taken") + " of " + c6502::asdl::dump(cond) +
                          " after " + describe(s, symbols));
          }
        }
      }
    }
  }
  return out;
}

// Pairs of states for the join. The second of each pair shares some
// facts with the first, so that the join keeps some.
std::vector<std::pair<KnownState, KnownState>> join_pairs(const StateNames& symbols, int count) {
  std::vector<std::pair<KnownState, KnownState>> out;
  std::mt19937 rng(6510);
  std::uniform_int_distribution<int> coin(0, 1);
  for (int i = 0; i < count; ++i) {
    const KnownState s = random_facts(rng, symbols);
    Concrete drawn;
    KnownState t = random_facts(rng, symbols, &drawn);
    // In some registers, the second state differs from the constant the
    // first gives the register and from the constants the register
    // differs from in the first, except a constant that the second
    // state's drawn machine holds in the register.
    for (int r = 0; r < 3; ++r) {
      if (!coin(rng)) continue;
      Excluded from = s.reg_ne[r];
      if (s.reg[r] >= 0 && s.reg[r] < 256) from.add(s.reg[r]);
      for (std::size_t v = 0; v < from.count; ++v) {
        if (from.values[v] != drawn.reg[r]) t.reg_ne[r].add(from.values[v]);
      }
    }
    if (coin(rng)) t.reg = s.reg;
    if (coin(rng)) t.same = s.same;
    if (coin(rng)) {
      t.n = s.n;
      t.z = s.z;
    }
    if (coin(rng)) t.c = s.c;
    if (coin(rng)) {
      t.nz = s.nz;
      t.cmp = s.cmp;
      t.cmp_k = s.cmp_k;
    }
    out.emplace_back(s, t);
    out.emplace_back(s, KnownState{});
    out.emplace_back(s, s);
  }
  return out;
}

std::vector<std::string> prove_join(const Join& fn, const std::vector<std::pair<KnownState, KnownState>>& pairs) {
  sym::Machine m("", kCode);
  const Bits b = start_bits(m);
  StateNames symbols = symbol_table();
  std::vector<std::string> out;
  for (const auto& [s, t] : pairs) {
    const KnownState j = fn(s, t);
    const std::vector<Fact> post = facts(j, b, symbols);
    for (const KnownState* in : {&s, &t}) {
      for (const std::string& f : unproven(all_of(facts(*in, b, symbols)), post)) {
        if (out.size() < 4) {
          out.push_back(f + " in the join of " + describe(s, symbols) + " and " + describe(t, symbols));
        }
      }
    }
  }
  return out;
}

std::vector<ir::Type_instruction> forms_where(const std::function<bool(const ir::Type_instruction&)>& pred) {
  std::vector<ir::Type_instruction> out;
  for (const auto& instr : instructions()) {
    if (pred(instr)) out.push_back(instr);
  }
  return out;
}

bool is_mov(const ir::Type_instruction& instr, const std::function<bool(const ir::Mov&)>& pred) {
  const auto* m = c6502::asdl::as<ir::Mov>(instr);
  return m != nullptr && pred(*m);
}

bool is_imm_operand(const ir::Type_operand& op) {
  return c6502::asdl::isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh>(op);
}

}  // namespace

TEST_CASE("known_state: the transfer function is proven on the emitted code of every form") {
  StateNames symbols = symbol_table();
  const std::vector<KnownState> inputs = family(symbols, 150, false);
  int proven = 0;
  int rejected = 0;
  long long states = 0;
  long long fact_count = 0;
  const std::vector<ir::Type_instruction> forms = instructions();
  const std::vector<FormResult> results = prove_forms(forms, real_transfer, inputs);
  for (std::size_t i = 0; i < forms.size(); ++i) {
    CAPTURE(name_of(forms[i]));
    const FormResult& r = results[i];
    if (!r.unsupported.empty()) {
      FAIL_CHECK(r.unsupported);
      continue;
    }
    if (!r.emitted) {
      ++rejected;
      continue;
    }
    for (const std::string& f : r.failures) MESSAGE(f);
    CHECK(r.failures.empty());
    if (r.failures.empty()) ++proven;
    states += r.states;
    fact_count += r.facts;
  }
  MESSAGE("forms proven: " << proven << ", forms the emitter rejects: " << rejected << ", input states: " << states
                           << ", facts proven: " << fact_count);
  CHECK(proven + rejected == static_cast<int>(instructions().size()));
}

TEST_CASE("known_state: the branch refinement and the join are proven") {
  StateNames symbols = symbol_table();
  int checked = 0;
  const std::vector<std::string> refine_failures = prove_refine(
      [&](const KnownState& s, const ir::Type_condition& cond, bool taken) { return refine(s, cond, taken, symbols); },
      family(symbols, 800, true), &checked);
  for (const std::string& f : refine_failures) MESSAGE(f);
  CHECK(refine_failures.empty());
  const auto pairs = join_pairs(symbols, 3000);
  const std::vector<std::string> join_failures =
      prove_join([&](const KnownState& s, const KnownState& t) { return join(s, t, symbols); }, pairs);
  for (const std::string& f : join_failures) MESSAGE(f);
  CHECK(join_failures.empty());
  MESSAGE("refinements proven: " << checked << ", joins proven: " << pairs.size());
}

TEST_CASE("known_state: the proof refutes wrong transfer functions, refinements, and joins") {
  StateNames table = symbol_table();
  const std::vector<KnownState> inputs = family(table, 100, false);
  struct Mutant {
    const char* what;
    std::function<bool(const ir::Type_instruction&)> forms;
    Transfer fn;
  };
  const Mutant mutants[] = {
      {"keeps A's value across a store of a constant, as `known_constant` did across `LDA #0; STA i`",
       [](const auto& i) { return is_mov(i, [](const ir::Mov& m) { return is_imm_operand(m.src) && loc_of(m.dst) == 0; }); },
       [](const auto& i, const KnownState& s, StateNames& sy) {
         KnownState t = transfer(i, s, sy);
         t.reg[0] = s.reg[0];
         return t;
       }},
      {"keeps A's value across a move from X to Y, which goes through A",
       [](const auto& i) { return is_mov(i, [](const ir::Mov& m) { return m.src == kX && m.dst == kY; }); },
       [](const auto& i, const KnownState& s, StateNames& sy) {
         KnownState t = transfer(i, s, sy);
         t.reg[0] = s.reg[0];
         return t;
       }},
      {"takes A to equal Y after a store of Y to the soft stack, whose `LDY #off` overwrites Y",
       [](const auto& i) {
         return is_mov(i, [](const ir::Mov& m) { return m.src == kY && c6502::asdl::isa<ir::Frame, ir::Stack>(m.dst); });
       },
       [](const auto& i, const KnownState& s, StateNames& sy) {
         KnownState t = transfer(i, s, sy);
         t.same |= kSameAY;
         return t;
       }},
      {"keeps N and Z from X across a store of Y through (zp),Y, whose `TYA` sets them",
       [](const auto& i) {
         return is_mov(i, [](const ir::Mov& m) { return m.src == kY && c6502::asdl::isa<ir::IndirectZpY>(m.dst); });
       },
       [](const auto& i, const KnownState& s, StateNames& sy) {
         KnownState t = transfer(i, s, sy);
         t.nz |= s.nz & kLocX;
         return t;
       }},
      {"adds one for a decrement of X",
       [](const auto& i) {
         const auto* d = c6502::asdl::as<ir::Dec>(i);
         return d != nullptr && d->dst == kX;
       },
       [](const auto& i, const KnownState& s, StateNames& sy) {
         KnownState t = transfer(i, s, sy);
         if (s.reg[1] >= 0 && s.reg[1] < 256) t.reg[1] = static_cast<KnownByte>((s.reg[1] + 1) & 0xFF);
         return t;
       }},
      {"leaves the carry out of an ADC of a constant",
       [](const auto& i) {
         const auto* a = c6502::asdl::as<ir::Add>(i);
         return a != nullptr && a->dst == kA && c6502::asdl::isa<ir::Imm>(a->src);
       },
       [](const auto& i, const KnownState& s, StateNames& sy) {
         KnownState t = transfer(i, s, sy);
         if (s.reg[0] >= 0 && s.reg[0] < 256 && s.c >= 0) {
           t.reg[0] = static_cast<KnownByte>((s.reg[0] + std::get<ir::Imm>(std::get<ir::Add>(i).src).value) & 0xFF);
         }
         return t;
       }},
      {"sets C to A > k for a CMP #k",
       [](const auto& i) {
         const auto* c = c6502::asdl::as<ir::Compare>(i);
         return c != nullptr && c->left == kA && c6502::asdl::isa<ir::Imm>(c->right);
       },
       [](const auto& i, const KnownState& s, StateNames& sy) {
         KnownState t = transfer(i, s, sy);
         if (s.reg[0] >= 0 && s.reg[0] < 256) {
           t.c = static_cast<std::int8_t>(s.reg[0] > std::get<ir::Imm>(std::get<ir::Compare>(i).right).value);
         }
         return t;
       }},
      {"takes N to be A < k for a CMP #k, where N is bit 7 of A - k",
       [](const auto& i) {
         const auto* c = c6502::asdl::as<ir::Compare>(i);
         return c != nullptr && c->left == kA && c6502::asdl::isa<ir::Imm>(c->right);
       },
       [](const auto& i, const KnownState& s, StateNames& sy) {
         KnownState t = transfer(i, s, sy);
         if (s.reg[0] >= 0 && s.reg[0] < 256) {
           t.n = static_cast<std::int8_t>(s.reg[0] < std::get<ir::Imm>(std::get<ir::Compare>(i).right).value);
         }
         return t;
       }},
      {"keeps the constants X differs from across an INX",
       [](const auto& i) {
         const auto* inc = c6502::asdl::as<ir::Inc>(i);
         return inc != nullptr && inc->dst == kX;
       },
       [](const auto& i, const KnownState& s, StateNames& sy) {
         KnownState t = transfer(i, s, sy);
         if (t.reached) t.reg_ne[1] = s.reg_ne[1];
         return t;
       }},
      {"keeps the constants A differs from across a load of A",
       [](const auto& i) { return is_mov(i, [](const ir::Mov& m) { return m.dst == kA && loc_of(m.src) == 0; }); },
       [](const auto& i, const KnownState& s, StateNames& sy) {
         KnownState t = transfer(i, s, sy);
         if (t.reached) t.reg_ne[0] = s.reg_ne[0];
         return t;
       }},
      {"takes the carry out of LSR A from bit 7",
       [](const auto& i) {
         const auto* l = c6502::asdl::as<ir::LogicalShiftRight>(i);
         return l != nullptr && l->dst == kA;
       },
       [](const auto& i, const KnownState& s, StateNames& sy) {
         KnownState t = transfer(i, s, sy);
         if (s.reg[0] >= 0 && s.reg[0] < 256) t.c = static_cast<std::int8_t>(s.reg[0] >> 7);
         return t;
       }},
  };
  for (const Mutant& mutant : mutants) {
    CAPTURE(mutant.what);
    const std::vector<ir::Type_instruction> forms = forms_where(mutant.forms);
    REQUIRE(!forms.empty());
    int refuted = 0;
    for (const FormResult& r : prove_forms(forms, real_transfer, inputs)) {
      CHECK((r.failures.empty() && r.unsupported.empty()));
    }
    for (const FormResult& r : prove_forms(forms, mutant.fn, inputs)) {
      if (!r.failures.empty()) ++refuted;
    }
    CHECK(refuted > 0);
  }

  int checked = 0;
  CHECK(!prove_refine(
             [&](const KnownState& s, const ir::Type_condition& cond, bool taken) {
               // Takes the registers N and Z came from to hold 0 on the
               // way where Z is clear.
               KnownState t = refine(s, cond, taken, table);
               if (t.reached && c6502::asdl::isa<ir::NE>(cond) && taken) {
                 for (int r = 0; r < 3; ++r) {
                   if ((s.nz & kRegLocs[r]) != 0) t.reg[r] = 0;
                 }
               }
               return t;
             },
             inputs, &checked)
             .empty());
  CHECK(!prove_refine(
             [&](const KnownState& s, const ir::Type_condition& cond, bool taken) {
               // Takes a register a compare tested to differ from the
               // compared value on the way where Z is set.
               KnownState t = refine(s, cond, taken, table);
               if (t.reached && c6502::asdl::isa<ir::EQ>(cond) && taken) {
                 for (int r = 0; r < 3; ++r) {
                   if ((s.cmp & kRegLocs[r]) != 0) t.reg_ne[r].add(s.cmp_k);
                 }
               }
               return t;
             },
             inputs, &checked)
             .empty());
  CHECK(!prove_join(
             [&](const KnownState& s, const KnownState& t) {
               // Keeps the first state's A.
               KnownState j = join(s, t, table);
               if (j.reached && s.reached) j.reg[0] = s.reg[0];
               return j;
             },
             join_pairs(table, 300))
             .empty());
  CHECK(!prove_join(
             [&](const KnownState& s, const KnownState& t) {
               // Keeps the constants the second way's register differs
               // from, which can include the one the first way's register
               // holds.
               KnownState j = join(s, t, table);
               if (j.reached && s.reached && t.reached) {
                 for (int r = 0; r < 3; ++r) {
                   if (j.reg[r] == kUnknownByte) j.reg_ne[r] = t.reg_ne[r];
                 }
               }
               return j;
             },
             join_pairs(table, 300))
             .empty());
}

namespace {

const AsmContext kContext;

KnownStateOptions memory_options() { return KnownStateOptions{.ctx = &kContext}; }

KnownState memory_transfer(const ir::Type_instruction& instr, const KnownState& s, StateNames& symbols) {
  return transfer(instr, s, symbols, memory_options());
}

// Returns `s` with its facts settled and in order, which `join` takes.
KnownState settled(const KnownState& s) {
  StateNames symbols = symbol_table();
  return transfer(ir::Label{.name = "here"}, s, symbols, memory_options());
}

// The bytes the memory facts of the proof are about: every byte operand
// of the forms, the second bytes that a `LoadAddress` writes, another
// byte of an object, a byte of FP, a byte of the pointer at $80, and
// both bytes of DPTR, which memory_value_propagation finds a copy of.
std::vector<ir::Type_operand> fact_bytes() {
  std::vector<ir::Type_operand> out;
  for (const ir::Type_operand& op : operands()) {
    if (fact_loc(op)) out.push_back(op);
  }
  for (ir::Type_operand op :
       {ir::Type_operand{ir::Data{.name = "m", .offset = 2}}, ir::Type_operand{ir::ZP{.address = 0x82, .offset = 2}},
        ir::Type_operand{ir::Frame{.offset = 4}}, ir::Type_operand{ir::Stack{.offset = 4}},
        ir::Type_operand{ir::Data{.name = "o", .offset = 0}}, ir::Type_operand{ir::Data{.name = "FP", .offset = 0}},
        ir::Type_operand{ir::ZP{.address = 0x80, .offset = 0}}, ir::Type_operand{ir::Data{.name = "DPTR", .offset = 0}},
        ir::Type_operand{ir::Data{.name = "DPTR", .offset = 1}}}) {
    out.push_back(std::move(op));
  }
  return out;
}

// The bytes of memory in the starting state and at the end of a run,
// as the symbolic machine `m` gives them.
class Memory {
 public:
  // Matches each write of `outcomes` to the location of `listed` whose
  // address is the same wherever `sane` holds. The address of the second
  // byte a `LoadAddress` stores through FP reads FP again after the first
  // store, which changes FP when FP holds $FFFF, so the two addresses are
  // equal only under `sane`.
  Memory(sym::Machine& m, const std::vector<sym::Outcome>& outcomes, const MemEffects& listed, sym::Node sane)
      : m_(m), outcomes_(outcomes) {
    sym::Bdd& d = sym::bdd();
    const addr::Reader start = [this](const sym::Word& a) { return m_.initial(a); };
    for (const sym::Outcome& o : outcomes_) {
      std::vector<std::optional<MemLoc>> locs;
      for (const sym::Write& w : o.writes) {
        std::optional<MemLoc> found;
        for (const MemLoc& l : listed.writes) {
          if (l.kind == MemLoc::Kind::kOperand) {
            const std::optional<sym::Word> a = addr::address_of(l.op, start, m_.start_x(), m_.start_y());
            if (a && (a->b == w.addr.b || d.and_(d.and_(sane, o.cond), d.not_((*a == w.addr).n)) == sym::kFalse)) {
              found = l;
            }
          } else if (l.kind == MemLoc::Kind::kHardwareStack && ((w.addr >> 8) == sym::Word(1)).n == sym::kTrue) {
            found = l;
          }
          if (found) break;
        }
        locs.push_back(found);
      }
      write_locs_.push_back(std::move(locs));
    }
  }

  // The byte `op` names in the starting state.
  const sym::Byte& start(const ir::Type_operand& op) {
    const std::string key = c6502::asdl::dump(op);
    if (const auto it = starts_.find(key); it != starts_.end()) return it->second;
    const addr::Reader start = [this](const sym::Word& a) { return m_.initial(a); };
    return starts_.emplace(key, m_.initial(*addr::address_of(op, start, m_.start_x(), m_.start_y())))
        .first->second;
  }

  // The byte `op` names at the end, on whichever way the run took.
  const sym::Byte& end(const ir::Type_operand& op) {
    const std::string key = c6502::asdl::dump(op);
    if (const auto it = ends_.find(key); it != ends_.end()) return it->second;
    sym::Bdd& d = sym::bdd();
    sym::Byte out(0);
    for (std::size_t o = 0; o < outcomes_.size(); ++o) {
      const sym::Byte v = end_in(o, op);
      for (int i = 0; i < 8; ++i) out.b[i] = d.or_(out.b[i], d.and_(outcomes_[o].cond, v.b[i]));
    }
    return ends_.emplace(key, out).first->second;
  }

  std::map<std::string, int> assumed;

 private:
  // The operand of the zero-page byte at `a`, by its runtime name where
  // it has one.
  static ir::Type_operand byte_at(int a) {
    for (const char* name : {"SSP", "FP", "DPTR"}) {
      const auto base = static_cast<int>(kAddresses.at(name));
      if (a == base || a == base + 1) return ir::Data{.name = name, .offset = a - base};
    }
    const auto hargs = static_cast<int>(kAddresses.at("HARGS"));
    if (a >= hargs && a < hargs + 32) return ir::Data{.name = "HARGS", .offset = a - hargs};
    return ir::ZP{.address = a, .offset = 0};
  }

  // The byte `op` names at the end of the way `o`. A write that a
  // convention of the alias query keeps apart from `op` is taken not to
  // reach it, which is that convention's claim.
  sym::Byte end_in(std::size_t o, const ir::Type_operand& op) {
    const sym::Outcome& out = outcomes_[o];
    const addr::Reader read = [&](const sym::Word& a) {
      std::uint16_t k = 0;
      if (a.known(k) && k < 0x100) return end_in(o, byte_at(k));
      return m_.initial(a);
    };
    const sym::Word a = *addr::address_of(op, read, out.x, out.y);
    sym::Byte v = m_.initial(a);
    for (std::size_t j = 0; j < out.writes.size(); ++j) {
      const std::optional<MemLoc>& l = write_locs_[o][j];
      if (l && !may_alias(*l, op, kContext)) {
        if (const char* why = addr::assumption(*l, op)) {
          ++assumed[why];
          continue;
        }
      }
      const sym::Bit same = a == out.writes[j].addr;
      if (same.n != sym::kFalse) v = sym::Byte(sym::select(same, out.writes[j].value, v));
    }
    return v;
  }

  sym::Machine& m_;
  const std::vector<sym::Outcome>& outcomes_;
  std::vector<std::vector<std::optional<MemLoc>>> write_locs_;
  // The bytes by operand, since `Machine::initial` walks the whole BDD
  // for each new byte.
  std::map<std::string, sym::Byte> starts_;
  std::map<std::string, sym::Byte> ends_;
};

using ByteOf = std::function<sym::Byte(const ir::Type_operand&)>;

// Returns each memory fact of `s` as a condition on the registers and
// flags `b` and the bytes `byte` gives.
std::vector<Fact> memory_facts(const KnownState& s, const Bits& b, const ByteOf& byte, const StateNames& symbols) {
  std::vector<Fact> out;
  if (!s.reached) return out;
  sym::Bdd& d = sym::bdd();
  for (std::size_t i = 0; i < s.mem.size(); ++i) {
    const MemFact& f = s.mem[i];
    const ir::Type_operand* op = &symbols.loc(f.loc).op;
    const sym::Byte v = byte(*op);
    if (f.value != kUnknownByte) {
      const int value = f.value < 256 ? f.value : symbol_value(symbols.operand(f.value));
      out.push_back({.kind = Fact::kMemValue, .value = value, .holds = byte_is(v, value), .byte = op});
    }
    for (int r = 0; r < 3; ++r) {
      if ((f.regs & kRegLocs[r]) != 0) {
        out.push_back({.kind = Fact::kMemReg, .which = r, .holds = bytes_equal(v, b.reg[r]), .byte = op});
      }
    }
    if (f.nz) {
      out.push_back({.kind = Fact::kMemNz, .holds = d.and_(iff(b.n, v.b[7]), iff(b.z, byte_is(v, 0))), .byte = op});
    }
    if (f.carry != 0) {
      out.push_back({.kind = Fact::kMemCarry,
                     .value = f.carry,
                     .holds = iff(b.c, f.carry == kCarryBit7 ? v.b[7] : v.b[0]),
                     .byte = op});
    }
    if (f.zero_if_cc) {
      out.push_back({.kind = Fact::kMemZeroIfCc, .holds = d.or_(b.c, byte_is(v, 0)), .byte = op});
    }
    for (std::size_t k = 0; k < f.ne.count; ++k) {
      out.push_back(
          {.kind = Fact::kMemNe, .value = f.ne.values[k], .holds = d.not_(byte_is(v, f.ne.values[k])), .byte = op});
    }
    for (std::size_t j = i + 1; j < s.mem.size(); ++j) {
      const MemFact& g = s.mem[j];
      if (f.cls != 0 && g.cls == f.cls) {
        const ir::Type_operand* other = &symbols.loc(g.loc).op;
        out.push_back({.kind = Fact::kMemSame, .holds = bytes_equal(v, byte(*other)), .byte = op, .other_byte = other});
      }
    }
  }
  return out;
}

sym::Byte restrict_byte(const sym::Byte& v, const std::vector<std::int8_t>& values,
                        std::unordered_map<sym::Node, sym::Node>& memo) {
  sym::Byte out;
  for (int i = 0; i < 8; ++i) out.b[i] = sym::bdd().restrict(v.b[i], values, memo);
  return out;
}

// Returns the condition that the facts of `s` and `assumed` put on the
// starting state, with the constants `values` of `s` set. Each fact is
// restricted before the conjunction. The variables of every memory byte
// come after those of the registers, so the conjunction of "m == A" and
// "o == X" before the restriction carries A and X down to m and o and
// grows to millions of nodes.
sym::Node precondition(const KnownState& s, const Bits& start, Memory& memory, const StateNames& symbols,
                       sym::Node assumed, const std::vector<std::int8_t>& values,
                       std::unordered_map<sym::Node, sym::Node>& memo) {
  sym::Bdd& d = sym::bdd();
  sym::Node out = d.restrict(assumed, values, memo);
  std::vector<Fact> all = relations(s, start);
  const std::vector<Fact> mem = memory_facts(s, start, [&](const auto& op) { return memory.start(op); }, symbols);
  all.insert(all.end(), mem.begin(), mem.end());
  for (const Fact& f : all) {
    if (out == sym::kFalse) break;
    out = d.and_(out, d.restrict(f.holds, values, memo));
  }
  return out;
}

// Proves `fn` on the code of `instr` for each input, with the facts
// about memory. `extra` adds a condition on the starting state. The
// code's writes are matched against `listed`, or against the memory
// effects of `instr` when `listed` is null. `given` gives the facts the
// starting state satisfies for an input, when they're fewer than the
// input's, as for a byte a volatile access reads, which can change
// after the input's facts were made.
FormResult prove_memory_code(const ir::Type_instruction& instr, const std::optional<std::string>& code,
                             const Transfer& fn, const std::vector<KnownState>& inputs,
                             const std::function<sym::Node(sym::Machine&, Memory&)>& extra,
                             const MemEffects* listed = nullptr,
                             const std::function<KnownState(const KnownState&)>& given = nullptr) {
  FormResult out;
  if (!code) return out;
  out.emitted = true;
  sym::Machine m(*code, kCode, true);
  const std::vector<sym::Outcome> outcomes = m.run_all();
  const Bits start = start_bits(m);
  const Bits end = final_bits(outcomes);
  const sym::Node sane = addr::sane_pointers([&](const sym::Word& a) { return m.initial(a); });
  Memory memory(m, outcomes, listed != nullptr ? *listed : memory_effects(instr), sane);
  const sym::Node assumed = sym::bdd().and_(sane, extra ? extra(m, memory) : sym::kTrue);
  StateNames symbols = symbol_table();
  std::unordered_map<sym::Node, sym::Node> memo;
  for (const KnownState& s : inputs) {
    const KnownState held = given ? given(s) : s;
    const std::vector<std::int8_t> values = constants(held, start, symbols);
    memo.clear();
    const sym::Node pre = precondition(held, start, memory, symbols, assumed, values, memo);
    if (pre == sym::kFalse) continue;
    ++out.states;
    const KnownState t = fn(instr, s, symbols);
    const Bits post_bits = restricted(end, values, memo);
    std::vector<Fact> post = facts(t, post_bits, symbols);
    const std::vector<Fact> mem_post =
        memory_facts(t, post_bits, [&](const auto& op) { return restrict_byte(memory.end(op), values, memo); }, symbols);
    post.insert(post.end(), mem_post.begin(), mem_post.end());
    out.facts += static_cast<int>(post.size());
    for (const std::string& f : unproven(pre, post)) {
      if (out.failures.size() < 4) {
        out.failures.push_back(f + " after " + describe(s, symbols) + " gives " + describe(t, symbols));
      }
    }
  }
  out.assumed = memory.assumed;
  return out;
}

FormResult prove_memory_form(const ir::Type_instruction& instr, const std::optional<std::string>& code,
                             const Transfer& fn, const std::vector<KnownState>& inputs) {
  return prove_memory_code(instr, code, fn, inputs, nullptr);
}

// A state of facts that hold in one random machine state, with facts
// about a few of `bytes` besides those of `random_facts`.
KnownState random_memory_facts(std::mt19937& rng, const StateNames& symbols, const std::vector<ir::Type_operand>& bytes) {
  std::uniform_int_distribution<int> coin(0, 1);
  const auto pick = [&](int choices) { return std::uniform_int_distribution<int>(0, choices - 1)(rng); };
  Concrete c;
  KnownState s = random_facts(rng, symbols, &c);
  const int count = 1 + pick(4);
  std::vector<int> chosen;
  std::vector<int> values;
  for (int k = 0; k < count; ++k) {
    const int i = pick(static_cast<int>(bytes.size()));
    if (std::find(chosen.begin(), chosen.end(), i) != chosen.end()) continue;
    chosen.push_back(i);
    // Often equal to a register or to another chosen byte, so that the
    // relations between them appear.
    const int special[] = {0, 1, 0x7F, 0x80, 0xFF};
    int v = 0;
    switch (pick(4)) {
      case 0:
        v = c.reg[pick(3)];
        break;
      case 1:
        v = values.empty() ? special[pick(5)] : values[pick(static_cast<int>(values.size()))];
        break;
      case 2:
        v = special[pick(5)];
        break;
      default:
        v = pick(256);
    }
    values.push_back(v);
  }
  std::vector<int> distinct;
  // Bytes are tied to at most one register whose value `s` doesn't give,
  // which keeps the proof's conditions small, as `precondition` says.
  int unknown_tied = -1;
  for (std::size_t k = 0; k < chosen.size(); ++k) {
    const int v = values[k];
    MemFact f{.loc = fact_id(symbols, bytes[chosen[k]])};
    if (coin(rng)) f.value = static_cast<KnownByte>(v);
    for (int r = 0; r < 3; ++r) {
      if (c.reg[r] != v || !coin(rng)) continue;
      if (s.reg[r] == kUnknownByte) {
        if (unknown_tied >= 0 && unknown_tied != r) continue;
        unknown_tied = r;
      }
      f.regs |= kRegLocs[r];
    }
    if ((v >> 7) == c.n && (v == 0) == (c.z == 1) && coin(rng)) f.nz = true;
    if (coin(rng)) {
      if ((v >> 7) == c.c) {
        f.carry = kCarryBit7;
      } else if ((v & 1) == c.c) {
        f.carry = kCarryBit0;
      }
    }
    if ((c.c == 1 || v == 0) && coin(rng)) f.zero_if_cc = true;
    if (pick(3) == 0) {
      const int ne_count = 1 + pick(3);
      for (int n = 0; n < ne_count; ++n) {
        const int choice = pick(3);
        const int other = choice == 0 ? 0 : choice == 1 ? c.reg[pick(3)] : pick(256);
        if (other != v) f.ne.add(other);
      }
    }
    if (coin(rng)) {
      auto it = std::find(distinct.begin(), distinct.end(), v);
      if (it == distinct.end()) {
        distinct.push_back(v);
        it = distinct.end() - 1;
      }
      f.cls = static_cast<std::uint8_t>(it - distinct.begin() + 1);
    }
    s.mem.push_back(f);
  }
  return s;
}

// The input states of the memory proof: each fact alone about each of
// `fact_bytes`, each pair of the bytes equal, and random states.
std::vector<KnownState> memory_family(const StateNames& symbols, int random_count) {
  std::vector<KnownState> out;
  const std::vector<ir::Type_operand> bytes = fact_bytes();
  const KnownState top = entry_state();
  for (const ir::Type_operand& op : bytes) {
    const LocId loc = fact_id(symbols, op);
    for (const KnownByte v : {KnownByte{0}, KnownByte{1}, KnownByte{5}, KnownByte{0x7F}, KnownByte{0x80},
                              KnownByte{0xFF}, KnownByte{256}, KnownByte{257}}) {
      KnownState s = top;
      s.mem.push_back(MemFact{.loc = loc, .value = v});
      out.push_back(std::move(s));
    }
    for (const Locs r : kRegLocs) {
      KnownState s = top;
      s.mem.push_back(MemFact{.loc = loc, .regs = r});
      out.push_back(std::move(s));
    }
    for (const std::uint8_t carry : {kCarryBit0, kCarryBit7}) {
      KnownState s = top;
      s.mem.push_back(MemFact{.loc = loc, .carry = carry});
      out.push_back(std::move(s));
    }
    KnownState s = top;
    s.mem.push_back(MemFact{.loc = loc, .nz = true});
    out.push_back(std::move(s));
    s = top;
    s.mem.push_back(MemFact{.loc = loc, .zero_if_cc = true});
    out.push_back(s);
    s.mem.back().ne.add(0);
    out.push_back(s);
    for (const int k : {0, 1, 0x80, 0xFF}) {
      s = top;
      s.mem.push_back(MemFact{.loc = loc});
      s.mem.back().ne.add(k);
      out.push_back(s);
    }
    s.mem.back().ne = Excluded{};
    s.mem.back().ne.add(0);
    s.mem.back().nz = true;
    out.push_back(std::move(s));
  }
  for (std::size_t i = 0; i < bytes.size(); ++i) {
    for (std::size_t j = i + 1; j < bytes.size(); ++j) {
      KnownState s = top;
      s.mem.push_back(MemFact{.loc = fact_id(symbols, bytes[i]), .cls = 1});
      s.mem.push_back(MemFact{.loc = fact_id(symbols, bytes[j]), .cls = 1});
      out.push_back(std::move(s));
    }
  }
  std::mt19937 rng(6800);
  for (int i = 0; i < random_count; ++i) out.push_back(random_memory_facts(rng, symbols, bytes));
  return out;
}

}  // namespace

TEST_CASE("shard: known_state: the facts about memory are proven on the emitted code of every form") {
  StateNames symbols = symbol_table();
  const std::vector<KnownState> inputs = memory_family(symbols, 250);
  const std::vector<ir::Type_instruction> forms = instructions();
  const std::vector<FormResult> results = prove_forms(forms, memory_transfer, inputs, prove_memory_form);
  int proven = 0;
  int rejected = 0;
  long long states = 0;
  long long fact_count = 0;
  std::map<std::string, int> assumed;
  for (std::size_t i = 0; i < forms.size(); ++i) {
    CAPTURE(name_of(forms[i]));
    const FormResult& r = results[i];
    if (!r.unsupported.empty()) {
      FAIL_CHECK(r.unsupported);
      continue;
    }
    if (!r.emitted) {
      ++rejected;
      continue;
    }
    for (const std::string& f : r.failures) MESSAGE(f);
    CHECK(r.failures.empty());
    if (r.failures.empty()) ++proven;
    states += r.states;
    fact_count += r.facts;
    for (const auto& [why, n] : r.assumed) assumed[why] += n;
  }
  MESSAGE("forms proven: " << proven << ", forms the emitter rejects: " << rejected << ", input states: " << states
                           << ", facts proven: " << fact_count);
  for (const auto& [why, n] : assumed) MESSAGE("writes kept apart from a fact's byte, " << n << ": " << why);
  CHECK(proven + rejected == static_cast<int>(forms.size()));
}

namespace {

// Returns the failures of the refinement over the memory family.
std::vector<std::string> prove_memory_refine(const Refine& fn, const std::vector<KnownState>& inputs) {
  sym::Machine m("", kCode, true);
  const Bits b = start_bits(m);
  const std::vector<sym::Outcome> none;
  Memory memory(m, none, MemEffects{}, sym::kTrue);
  const sym::Node sane = addr::sane_pointers([&](const sym::Word& a) { return m.initial(a); });
  StateNames symbols = symbol_table();
  std::unordered_map<sym::Node, sym::Node> memo;
  std::vector<std::string> out;
  for (const KnownState& s : inputs) {
    const std::vector<std::int8_t> values = constants(s, b, symbols);
    memo.clear();
    const sym::Node pre = precondition(s, b, memory, symbols, sane, values, memo);
    if (pre == sym::kFalse) continue;
    const Bits rb = restricted(b, values, memo);
    const ByteOf byte = [&](const ir::Type_operand& op) { return restrict_byte(memory.start(op), values, memo); };
    for (const ir::Type_condition& cond : kConditions) {
      for (const bool taken : {false, true}) {
        const KnownState t = fn(s, cond, taken);
        std::vector<Fact> post = facts(t, rb, symbols);
        const std::vector<Fact> mem_post = memory_facts(t, rb, byte, symbols);
        post.insert(post.end(), mem_post.begin(), mem_post.end());
        for (const std::string& f : unproven(sym::bdd().and_(pre, takes(cond, taken, rb)), post)) {
          if (out.size() < 4) {
            out.push_back(f + " on the way " + (taken ? "taken" : "not taken") + " of " + c6502::asdl::dump(cond) +
                          " after " + describe(s, symbols));
          }
        }
      }
    }
  }
  return out;
}

// Pairs of settled states for the join, the second sharing some facts
// about memory with the first.
std::vector<std::pair<KnownState, KnownState>> memory_join_pairs(const StateNames& symbols, int count) {
  std::vector<std::pair<KnownState, KnownState>> out;
  std::mt19937 rng(6809);
  std::uniform_int_distribution<int> coin(0, 1);
  const std::vector<ir::Type_operand> bytes = fact_bytes();
  while (static_cast<int>(out.size()) < count) {
    const KnownState s = settled(random_memory_facts(rng, symbols, bytes));
    KnownState t = random_memory_facts(rng, symbols, bytes);
    if (coin(rng)) t.reg = s.reg;
    for (const MemFact& f : s.mem) {
      if (coin(rng)) {
        std::erase_if(t.mem, [&](const MemFact& g) { return g.loc == f.loc; });
        t.mem.push_back(f);
      } else if (f.value >= 0 && f.value < 256 && coin(rng)) {
        // The byte differs from the constant the first state gives it.
        std::erase_if(t.mem, [&](const MemFact& g) { return g.loc == f.loc; });
        t.mem.push_back(MemFact{.loc = f.loc});
        t.mem.back().ne.add(f.value);
      }
    }
    t = settled(t);
    if (!s.reached || !t.reached) continue;
    out.emplace_back(s, t);
  }
  return out;
}

std::vector<std::string> prove_memory_join(const Join& fn, const std::vector<std::pair<KnownState, KnownState>>& pairs) {
  sym::Machine m("", kCode, true);
  const Bits b = start_bits(m);
  const std::vector<sym::Outcome> none;
  Memory memory(m, none, MemEffects{}, sym::kTrue);
  const sym::Node sane = addr::sane_pointers([&](const sym::Word& a) { return m.initial(a); });
  StateNames symbols = symbol_table();
  std::unordered_map<sym::Node, sym::Node> memo;
  std::vector<std::string> out;
  for (const auto& [s, t] : pairs) {
    const KnownState j = fn(s, t);
    for (const KnownState* in : {&s, &t}) {
      const std::vector<std::int8_t> values = constants(*in, b, symbols);
      memo.clear();
      const sym::Node pre = precondition(*in, b, memory, symbols, sane, values, memo);
      if (pre == sym::kFalse) continue;
      const ByteOf byte = [&](const ir::Type_operand& op) { return restrict_byte(memory.start(op), values, memo); };
      const Bits rb = restricted(b, values, memo);
      std::vector<Fact> post = facts(j, rb, symbols);
      const std::vector<Fact> mem_post = memory_facts(j, rb, byte, symbols);
      post.insert(post.end(), mem_post.begin(), mem_post.end());
      for (const std::string& f : unproven(pre, post)) {
        if (out.size() < 4) out.push_back(f + " in the join of " + describe(s, symbols) + " and " + describe(t, symbols));
      }
    }
  }
  return out;
}

}  // namespace

TEST_CASE("shard: known_state: the branch refinement and the join are proven with facts about memory") {
  StateNames symbols = symbol_table();
  const std::vector<std::string> refine_failures = prove_memory_refine(
      [&](const KnownState& s, const ir::Type_condition& cond, bool taken) { return refine(s, cond, taken, symbols); },
      memory_family(symbols, 400));
  for (const std::string& f : refine_failures) MESSAGE(f);
  CHECK(refine_failures.empty());
  const std::vector<std::string> join_failures = prove_memory_join(
      [&](const KnownState& s, const KnownState& t) { return join(s, t, symbols); }, memory_join_pairs(symbols, 1500));
  for (const std::string& f : join_failures) MESSAGE(f);
  CHECK(join_failures.empty());
}

TEST_CASE("shard: known_state: the proof refutes wrong facts about memory") {
  StateNames table = symbol_table();
  const std::vector<KnownState> inputs = memory_family(table, 60);
  const ir::Type_operand m1 = ir::Data{.name = "m", .offset = 1};
  const ir::Type_operand frame3 = ir::Frame{.offset = 3};
  const ir::Type_operand pointed = ir::IndirectZpY{.address = 0x80};
  // The byte that a store through the pointer at $80 with Y set to 2
  // writes. The proof checks its address against tab+1,X in about a
  // second, and the address of a store whose Y is unknown in minutes.
  const ir::Type_operand pointed_2 = ir::IndirectZp{.address = 0x80, .offset = 2};
  // Returns a transfer that, after the real one, puts back the facts of
  // the input about `byte` that `keep` selects.
  const auto keeping = [](ir::Type_operand byte, std::function<void(const MemFact&, MemFact&)> keep) {
    return [byte, keep](const ir::Type_instruction& i, const KnownState& s, StateNames& sy) {
      KnownState t = memory_transfer(i, s, sy);
      const MemFact* old = find_fact(s, byte, sy);
      if (old == nullptr || !t.reached) return t;
      for (MemFact& f : t.mem) {
        if (f.loc == old->loc) {
          keep(*old, f);
          return t;
        }
      }
      MemFact f{.loc = old->loc};
      keep(*old, f);
      t.mem.push_back(f);
      return t;
    };
  };
  // Returns a transfer that, after the real one, puts back the bytes of
  // the input that hold the same value as `byte`, as one class.
  const auto keeping_class = [](ir::Type_operand byte) {
    return [byte](const ir::Type_instruction& i, const KnownState& s, StateNames& sy) {
      KnownState t = memory_transfer(i, s, sy);
      const MemFact* old = find_fact(s, byte, sy);
      if (old == nullptr || old->cls == 0 || !t.reached) return t;
      for (const MemFact& f : s.mem) {
        if (f.cls != old->cls) continue;
        std::erase_if(t.mem, [&](const MemFact& g) { return g.loc == f.loc; });
        t.mem.push_back(MemFact{.loc = f.loc, .cls = 99});
      }
      return t;
    };
  };
  // A copy of the element tab+1,X in m+1. A fact about an element whose
  // address moves with X is costly to check against the whole family,
  // and this one state is enough to refute the mutants about it.
  const ir::Type_operand tab_x = ir::IndexedData{.name = "tab", .offset = 1, .index = ir::X{}};
  KnownState copied = entry_state();
  copied.mem.push_back(MemFact{.loc = fact_id(table, tab_x), .cls = 1});
  copied.mem.push_back(MemFact{.loc = fact_id(table, m1), .cls = 1});
  const std::vector<KnownState> copy_inputs = {copied};
  struct Mutant {
    const char* what;
    std::function<bool(const ir::Type_instruction&)> forms;
    Transfer fn;
    const std::vector<KnownState>* inputs = nullptr;
  };
  const Mutant mutants[] = {
      {"keeps a copy of tab,X across an INX, which moves the element",
       [](const auto& i) {
         const auto* inc = c6502::asdl::as<ir::Inc>(i);
         return inc != nullptr && inc->dst == kX;
       },
       keeping_class(tab_x), &copy_inputs},
      {"keeps a copy of tab,X across a store through (zp),Y with Y = 2, which may point into tab",
       [&](const auto& i) { return is_mov(i, [&](const ir::Mov& m) { return m.dst == pointed_2; }); },
       keeping_class(tab_x), &copy_inputs},
      {"keeps m = k across a store through (zp),Y, which may point at m",
       [&](const auto& i) { return is_mov(i, [&](const ir::Mov& m) { return m.dst == pointed; }); },
       keeping(m1, [](const MemFact& old, MemFact& f) { f.value = old.value; })},
      {"keeps A == m across a store of X to m",
       [&](const auto& i) { return is_mov(i, [&](const ir::Mov& m) { return m.src == kX && m.dst == m1; }); },
       keeping(m1, [](const MemFact& old, MemFact& f) { f.regs |= old.regs & kLocA; })},
      {"keeps A == (zp),Y across an INY, which moves the byte",
       [](const auto& i) {
         const auto* inc = c6502::asdl::as<ir::Inc>(i);
         return inc != nullptr && inc->dst == kY;
       },
       keeping(pointed, [](const MemFact& old, MemFact& f) { f.regs |= old.regs & kLocA; })},
      {"keeps a fact about a frame byte across a prologue, which moves FP",
       [](const auto& i) {
         const auto* p = c6502::asdl::as<ir::FunctionPrologue>(i);
         return p != nullptr && p->local_bytes != 0;
       },
       keeping(frame3, [](const MemFact& old, MemFact& f) { f.value = old.value; })},
      {"takes N and Z from a frame byte after a shift of it, whose store's LDY sets them",
       [&](const auto& i) {
         const auto* a = c6502::asdl::as<ir::ArithmeticShiftLeft>(i);
         return a != nullptr && a->dst == frame3;
       },
       [&](const ir::Type_instruction& i, const KnownState& s, StateNames& sy) {
         KnownState t = memory_transfer(i, s, sy);
         if (t.reached) t.mem.push_back(MemFact{.loc = fact_id(sy, frame3), .nz = true});
         return t;
       }},
      {"keeps m != k across a store of X to m",
       [&](const auto& i) { return is_mov(i, [&](const ir::Mov& m) { return m.src == kX && m.dst == m1; }); },
       keeping(m1, [](const MemFact& old, MemFact& f) { f.ne = old.ne; })},
      {"keeps m != k across a store through (zp),Y, which may point at m",
       [&](const auto& i) { return is_mov(i, [&](const ir::Mov& m) { return m.dst == pointed; }); },
       keeping(m1, [](const MemFact& old, MemFact& f) { f.ne = old.ne; })},
      {"keeps m != k across an INC m",
       [&](const auto& i) {
         const auto* inc = c6502::asdl::as<ir::Inc>(i);
         return inc != nullptr && inc->dst == m1;
       },
       keeping(m1, [](const MemFact& old, MemFact& f) { f.ne = old.ne; })},
      {"keeps m = 0 if C is clear across a CLC",
       [](const auto& i) { return c6502::asdl::isa<ir::ClearCarry>(i); },
       keeping(m1, [](const MemFact& old, MemFact& f) { f.zero_if_cc = old.zero_if_cc; })},
      {"keeps A = $FF if C is clear across a CLC",
       [](const auto& i) { return c6502::asdl::isa<ir::ClearCarry>(i); },
       [](const ir::Type_instruction& i, const KnownState& s, StateNames& sy) {
         KnownState t = memory_transfer(i, s, sy);
         if (t.reached && s.a_ff_if_cc) t.a_ff_if_cc = true;
         return t;
       }},
  };
  for (const Mutant& mutant : mutants) {
    CAPTURE(mutant.what);
    const std::vector<ir::Type_instruction> forms = forms_where(mutant.forms);
    REQUIRE(!forms.empty());
    const std::vector<KnownState>& given = mutant.inputs != nullptr ? *mutant.inputs : inputs;
    int refuted = 0;
    for (const FormResult& r : prove_forms(forms, memory_transfer, given, prove_memory_form)) {
      for (const std::string& f : r.failures) MESSAGE(f);
      CHECK((r.failures.empty() && r.unsupported.empty()));
    }
    for (const FormResult& r : prove_forms(forms, mutant.fn, given, prove_memory_form)) {
      if (!r.failures.empty()) ++refuted;
    }
    CHECK(refuted > 0);
  }

  // A call whose callee stores 0 through the pointer at $80, which the
  // caller set to the address of its frame byte. The symbolic machine
  // can't follow the `RTS` after a store that may reach the return
  // address, so the callee's body runs in place of the `JSR`.
  const ir::Type_instruction call = ir::Call{.name = "g"};
  const std::string body = {'\xA0', '\x00', '\xA9', '\x00', '\x91', '\x80'};
  KnownState frame_known = entry_state();
  frame_known.mem.push_back(MemFact{.loc = fact_id(table, frame3), .value = 5});
  const auto given_frame = [&](sym::Machine& m, Memory&) {
    const addr::Reader start = [&](const sym::Word& a) { return m.initial(a); };
    const sym::Word p = *addr::address_of(ir::IndirectZp{.address = 0x80, .offset = 0}, start, m.start_x(), m.start_y());
    const sym::Word f = *addr::address_of(frame3, start, m.start_x(), m.start_y());
    return (p == f).n;
  };
  const FormResult kept = prove_memory_code(
      call, body,
      [&](const ir::Type_instruction& i, const KnownState& s, StateNames& sy) {
        KnownState t = memory_transfer(i, s, sy);
        t.mem = s.mem;
        return t;
      },
      {frame_known}, given_frame);
  CHECK(kept.states == 1);
  CHECK(!kept.failures.empty());
  const FormResult forgot = prove_memory_code(call, body, memory_transfer, {frame_known}, given_frame);
  CHECK(forgot.states == 1);
  CHECK(forgot.failures.empty());
  CHECK(find_fact(memory_transfer(call, frame_known, table), frame3, table) == nullptr);

  CHECK(!prove_memory_refine(
             [&](const KnownState& s, const ir::Type_condition& cond, bool taken) {
               // Takes the bytes N and Z came from to hold 0 on the way
               // where Z is clear.
               KnownState t = refine(s, cond, taken, table);
               if (t.reached && c6502::asdl::isa<ir::NE>(cond) && taken) {
                 for (MemFact& f : t.mem) {
                   if (f.nz) f.value = 0;
                 }
               }
               return t;
             },
             inputs)
             .empty());
  CHECK(!prove_memory_refine(
             [&](const KnownState& s, const ir::Type_condition& cond, bool taken) {
               // Takes the bytes N and Z came from to differ from 0 on the
               // way where Z is set.
               KnownState t = refine(s, cond, taken, table);
               if (t.reached && c6502::asdl::isa<ir::EQ>(cond) && taken) {
                 for (MemFact& f : t.mem) {
                   if (f.nz) f.ne.add(0);
                 }
               }
               return t;
             },
             inputs)
             .empty());
  CHECK(!prove_memory_join(
             [&](const KnownState& s, const KnownState& t) {
               // Keeps the first state's facts about memory.
               KnownState j = join(s, t, table);
               if (j.reached) j.mem = s.mem;
               return j;
             },
             memory_join_pairs(table, 300))
             .empty());
  CHECK(!prove_memory_join(
             [&](const KnownState& s, const KnownState& t) {
               // Keeps the constants a byte differs from on the second
               // way, which can include the one the byte holds on the
               // first.
               KnownState j = join(s, t, table);
               if (!j.reached) return j;
               for (MemFact& h : j.mem) {
                 for (const MemFact& g : t.mem) {
                   if (g.loc == h.loc && h.value == kUnknownByte) h.ne = g.ne;
                 }
               }
               return j;
             },
             memory_join_pairs(table, 300))
             .empty());
}

namespace {

ir::Type_top_level function_of(std::string name, std::vector<ir::Type_instruction> body) {
  return ir::Function{.name = std::move(name), .is_global = true, .instructions = std::move(body)};
}

// The units in which a call of `g` runs `body` and returns: `g` holds
// `body`, `g` calls `h`, which holds it, and `g` tail-calls `h`.
std::vector<ir::Program> units_running(const ir::Type_instruction& body) {
  const ir::Type_instruction ret = ir::Return{};
  return {
      ir::Program{.top_level = {function_of("g", {body, ret})}},
      ir::Program{.top_level = {function_of("g", {ir::Call{.name = "h"}, ret}), function_of("h", {body, ret})}},
      ir::Program{.top_level = {function_of("g", {ir::Jump{.target = "h"}}), function_of("h", {body, ret})}},
  };
}

bool same_locs(const std::vector<MemLoc>& a, const std::vector<MemLoc>& b) {
  const auto within = [](const std::vector<MemLoc>& x, const std::vector<MemLoc>& y) {
    return std::all_of(x.begin(), x.end(), [&](const MemLoc& l) { return std::find(y.begin(), y.end(), l) != y.end(); });
  };
  return within(a, b) && within(b, a);
}

// A call of a function whose code is that of a form, and the unit's
// summaries.
struct SummaryCase {
  ir::Type_instruction form;
  CallWrites writes;
};

// Proves the transfer of `Call g` with each case's summaries, running
// the form's code in place of the `JSR`, on threads of their own. The
// code's writes are matched against the summary's locations, so that
// the conventions of the alias query apply where the summary keeps a
// write apart from a byte.
std::vector<FormResult> prove_calls(const std::vector<SummaryCase>& cases, const std::vector<KnownState>& inputs) {
  const ir::Type_instruction call = ir::Call{.name = "g"};
  std::vector<FormResult> results(cases.size());
  std::atomic<std::size_t> next = 0;
  const unsigned threads = std::clamp(std::thread::hardware_concurrency(), 1u, 8u);
  std::vector<std::thread> pool;
  for (unsigned t = 0; t < threads; ++t) {
    pool.emplace_back([&] {
      for (std::size_t i = next++; i < cases.size(); i = next++) {
        const CallWrites& w = cases[i].writes;
        const Transfer fn = [&w](const ir::Type_instruction& instr, const KnownState& s, StateNames& sy) {
          return transfer(instr, s, sy,
                          KnownStateOptions{.ctx = &kContext, .alias = MayAliasOptions{.call_writes = &w}});
        };
        const MemEffects listed{.writes = w.at("g")};
        try {
          results[i] = prove_memory_code(call, code_of(cases[i].form), fn, inputs, nullptr, &listed);
        } catch (const sym::Unsupported& u) {
          results[i].emitted = true;
          results[i].unsupported = u.what();
        }
      }
    });
  }
  for (std::thread& t : pool) t.join();
  return results;
}

}  // namespace

// A call of a function with a summary (call_writes.h) keeps the facts
// about the bytes the summary leaves out. The `JSR` and the `RTS` that
// the proof leaves out move only S and page 1, which no fact here is
// about. A form whose callee has no summary, such as a store through a
// pointer, is skipped, since a call of that callee may write any byte.
TEST_CASE("known_state: the facts about memory are proven across a call of a function with a summary") {
  StateNames symbols = symbol_table();
  const std::vector<KnownState> inputs = memory_family(symbols, 0);
  std::vector<SummaryCase> cases;
  int without = 0;
  for (const ir::Type_instruction& form : instructions()) {
    if (memory_effects(form).writes.empty() || !code_of(form)) continue;
    const std::vector<ir::Program> units = units_running(form);
    CallWrites w = call_writes(units[0], {});
    if (!w.contains("g")) {
      ++without;
      continue;
    }
    // A summary takes in what the functions `g` calls and tail-calls
    // write, so one proof covers the three units.
    CAPTURE(name_of(form));
    for (std::size_t u = 1; u < units.size(); ++u) {
      const CallWrites wu = call_writes(units[u], {});
      REQUIRE(wu.contains("g"));
      CHECK(same_locs(wu.at("g"), w.at("g")));
    }
    cases.push_back({form, std::move(w)});
  }
  int proven = 0;
  const std::vector<FormResult> results = prove_calls(cases, inputs);
  for (std::size_t i = 0; i < cases.size(); ++i) {
    CAPTURE(name_of(cases[i].form));
    const FormResult& r = results[i];
    CHECK(r.unsupported.empty());
    for (const std::string& f : r.failures) MESSAGE(f);
    CHECK(r.failures.empty());
    if (r.failures.empty() && r.unsupported.empty()) ++proven;
  }
  MESSAGE("callee bodies proven: " << proven << ", without a summary: " << without);
  CHECK(proven == static_cast<int>(cases.size()));
  CHECK(proven > 50);

  // Wrong summaries, for a callee that stores A into m.
  const ir::Type_operand m1 = ir::Data{.name = "m", .offset = 1};
  const ir::Type_instruction store_m = ir::Mov{.src = kA, .dst = m1};
  const CallWrites right = call_writes(units_running(store_m)[0], {});
  REQUIRE(right.contains("g"));
  CallWrites without_m = right;
  std::erase(without_m.at("g"), MemLoc{.kind = MemLoc::Kind::kOperand, .op = m1});
  REQUIRE(without_m.at("g").size() + 1 == right.at("g").size());
  // The summary of `g: JSR h; RTS` from `g`'s own writes alone.
  const CallWrites own_only = {{"g", {MemLoc{.kind = MemLoc::Kind::kHardwareStack}}}};
  for (const CallWrites* wrong : std::vector<const CallWrites*>{&without_m, &own_only}) {
    const std::vector<FormResult> refuted = prove_calls({{store_m, *wrong}}, inputs);
    CHECK(!refuted[0].failures.empty());
  }
}

namespace {

std::vector<ir::Type_instruction> parse_body(std::initializer_list<ir::Type_instruction> body) { return body; }

}  // namespace

TEST_CASE("known_state: the analysis follows values across labels and branches") {
  const ir::Type_operand m = ir::Data{.name = "m", .offset = 0};
  // A is 0 where `LDA m; BNE` falls through, and on the way into `.join`
  // from both sides. X is 5 only on one side.
  const std::vector<ir::Type_instruction> body = parse_body({
      ir::Mov{.src = m, .dst = kA},                                // 0
      ir::Branch{.cond = ir::NE{}, .target = "other"},             // 1
      ir::Mov{.src = ir::Imm{.value = 5}, .dst = kX},              // 2
      ir::Jump{.target = "join"},                                  // 3
      ir::Label{.name = "other"},                                  // 4
      ir::Mov{.src = ir::Imm{.value = 0}, .dst = kA},              // 5
      ir::Label{.name = "join"},                                   // 6
      ir::Mov{.src = kA, .dst = kX},                               // 7
      ir::Compare{.left = kX, .right = ir::Imm{.value = 3}},       // 8
      ir::Return{.save_a = true},                                  // 9
  });
  const KnownStateAnalysis a(body);
  CHECK(a.constant(a.before(2), kLocA) == 0);
  CHECK(a.constant(a.before(3), kLocX) == 5);
  CHECK(!a.constant(a.before(5), kLocA));
  CHECK(a.constant(a.before(6), kLocA) == 0);
  CHECK(!a.constant(a.before(6), kLocX));
  CHECK(a.holds(a.before(8), kLocX, kA));
  CHECK(a.constant(a.before(8), kLocX) == 0);
  CHECK(a.after(8).c == 0);
  // The fixed point: the state at each label is implied by every way
  // into it.
  CHECK(join(a.before(6), a.after(5), a.names()) == a.before(6));
  CHECK(join(a.before(6), a.taken(3), a.names()) == a.before(6));
  CHECK(join(a.before(4), a.taken(1), a.names()) == a.before(4));
}

TEST_CASE("known_state: the analysis follows bytes of memory across stores, branches, and labels") {
  const ir::Type_operand m = ir::Data{.name = "m", .offset = 0};
  const ir::Type_operand o = ir::Data{.name = "o", .offset = 0};
  const ir::Type_operand pointed = ir::IndirectZpY{.address = 0x80};
  // o gets the value of m through A. On the way where Z is set, all
  // three are 0. One way into `.zero` then stores 7 in m through X, so
  // only o == A is known at the label. The store through ($80),Y may
  // reach m and o.
  const std::vector<ir::Type_instruction> body = parse_body({
      ir::Mov{.src = m, .dst = kA},                         // 0
      ir::Mov{.src = kA, .dst = o},                         // 1
      ir::Branch{.cond = ir::EQ{}, .target = "zero"},       // 2
      ir::Mov{.src = ir::Imm{.value = 7}, .dst = kX},       // 3
      ir::Mov{.src = kX, .dst = m},                         // 4
      ir::Label{.name = "zero"},                            // 5
      ir::Mov{.src = kA, .dst = pointed},                   // 6
      ir::Return{.save_a = true},                           // 7
  });
  const KnownStateAnalysis a(body, memory_options());
  CHECK(a.mem_holds(a.before(2), o, m));
  CHECK(a.holds(a.before(2), kLocA, o));
  CHECK(a.same_bytes(a.before(2), o) == std::vector<ir::Type_operand>{m});
  CHECK(a.nz_from(a.before(2), o));
  CHECK(a.mem_value(a.taken(2), m) == ir::Type_operand{ir::Imm{.value = 0}});
  CHECK(a.mem_value(a.taken(2), o) == ir::Type_operand{ir::Imm{.value = 0}});
  CHECK(!a.mem_value(a.before(3), o));
  CHECK(a.mem_value(a.after(4), m) == ir::Type_operand{ir::Imm{.value = 7}});
  CHECK(a.mem_holds(a.after(4), m, kX));
  CHECK(!a.mem_holds(a.after(4), m, kA));
  CHECK(a.mem_holds(a.after(4), o, kA));
  CHECK(a.mem_holds(a.before(5), o, kA));
  CHECK(!a.mem_value(a.before(5), m));
  CHECK(!a.mem_holds(a.after(6), o, kA));
  CHECK(!a.mem_holds(a.after(6), m, kA));
  CHECK(a.mem_holds(a.after(6), pointed, kA));
  CHECK(join(a.before(5), a.after(4), a.names()) == a.before(5));
  CHECK(join(a.before(5), a.taken(2), a.names()) == a.before(5));
  // Without a context, memory isn't followed.
  const KnownStateAnalysis plain(body);
  CHECK(!plain.mem_holds(plain.before(2), o, m));
  CHECK(!plain.holds(plain.before(2), kLocA, o));
}

TEST_CASE("known_state: the way where SBC #0 clears C has the byte A held at 0") {
  const ir::Type_operand m = ir::Data{.name = "m", .offset = 0};
  const ir::Type_operand o = ir::Data{.name = "o", .offset = 0};
  const std::vector<ir::Type_instruction> body = parse_body({
      ir::Mov{.src = m, .dst = kA},                             // 0
      ir::Sub{.src = ir::Imm{.value = 0}, .dst = kA},           // 1
      ir::Branch{.cond = ir::CS{}, .target = "done"},           // 2
      ir::Mov{.src = kA, .dst = o},                             // 3
      ir::Label{.name = "done"},                                // 4
      ir::Return{},                                             // 5
  });
  const KnownStateAnalysis a(body, memory_options());
  CHECK(a.mem_value(a.before(3), m) == ir::Type_operand{ir::Imm{.value = 0}});
  CHECK(a.constant(a.before(3), kLocA) == 0xFF);
  CHECK(!a.mem_value(a.taken(2), m));
  CHECK(!a.constant(a.taken(2), kLocA));
}

TEST_CASE("known_state: a chain of compares that falls through leaves the byte differing from each constant") {
  const ir::Type_operand m = ir::Data{.name = "m", .offset = 0};
  const std::vector<ir::Type_instruction> body = parse_body({
      ir::Mov{.src = m, .dst = kA},                              // 0
      ir::Compare{.left = kA, .right = ir::Imm{.value = 1}},     // 1
      ir::Branch{.cond = ir::EQ{}, .target = "one"},             // 2
      ir::Compare{.left = kA, .right = ir::Imm{.value = 2}},     // 3
      ir::Branch{.cond = ir::EQ{}, .target = "two"},             // 4
      ir::Mov{.src = ir::Imm{.value = 9}, .dst = kX},            // 5
      ir::Label{.name = "one"},                                  // 6
      ir::Mov{.src = m, .dst = kA},                              // 7
      ir::Compare{.left = kA, .right = ir::Imm{.value = 2}},     // 8
      ir::Branch{.cond = ir::EQ{}, .target = "two"},             // 9
      ir::Label{.name = "two"},                                  // 10
      ir::Return{},                                              // 11
  });
  const KnownStateAnalysis a(body, memory_options());
  const KnownState& s = a.before(5);
  CHECK(s.reg_ne[0].contains(1));
  CHECK(s.reg_ne[0].contains(2));
  REQUIRE(find_fact(s, m, a.names()) != nullptr);
  CHECK(find_fact(s, m, a.names())->ne.contains(1));
  CHECK(find_fact(s, m, a.names())->ne.contains(2));
  // A compare with 1 again leaves Z clear.
  const KnownState again = a.step(ir::Compare{.left = kA, .right = ir::Imm{.value = 1}}, s);
  CHECK(again.z == 0);
  CHECK(!refine(again, ir::EQ{}, true, a.names()).reached);
  // At `one`, m is 1 on the way from the branch and differs from 1 and
  // 2 on the way that falls in, so only m != 2 is known.
  const MemFact* at_one = find_fact(a.before(7), m, a.names());
  REQUIRE(at_one != nullptr);
  CHECK(at_one->ne.contains(2));
  CHECK(!at_one->ne.contains(1));
  // The compare with 2 there leaves Z clear, which decides the branch.
  CHECK(a.after(8).z == 0);
  CHECK(!a.taken(9).reached);
}

namespace {

bool is_memory_operand(const ir::Type_operand& op) {
  return !c6502::asdl::isa<ir::Reg, ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh>(op);
}

// The operand of a volatile `Mov` that the proof takes to be volatile.
enum class VolatileSide { kSrc, kDst };

const ir::Type_operand& volatile_operand(const ir::Type_instruction& instr, VolatileSide side) {
  const auto& m = std::get<ir::Mov>(instr);
  return side == VolatileSide::kSrc ? m.src : m.dst;
}

const ir::Type_operand& plain_operand(const ir::Type_instruction& instr, VolatileSide side) {
  const auto& m = std::get<ir::Mov>(instr);
  return side == VolatileSide::kSrc ? m.dst : m.src;
}

// The volatile `Mov`s between two operands, whose `side` is a byte of
// memory. The pointers that `(zp),Y` and the indexed operands follow
// make the proof take minutes, and `IndirectZp` stands for them.
std::vector<ir::Type_instruction> volatile_moves(VolatileSide side) {
  const std::vector<ir::Type_operand> ops = {
      ir::Imm{.value = 5}, kA, kX, kY, ir::Frame{.offset = 3}, ir::Stack{.offset = 3}, ir::Data{.name = "m", .offset = 1},
      ir::ZP{.address = 0x82, .offset = 1}, ir::IndirectZp{.address = 0x80, .offset = 2}};
  std::vector<ir::Type_instruction> out;
  for (const auto& s : ops) {
    for (const auto& d : ops) {
      if (s == d || c6502::asdl::isa<ir::Imm>(d)) continue;
      const ir::Type_instruction instr = ir::Mov{.src = s, .dst = d, .is_volatile = true};
      if (is_memory_operand(volatile_operand(instr, side)) && code_of(instr)) out.push_back(instr);
    }
  }
  return out;
}

// The transfer of a volatile `Mov` whose operand on `side` is volatile
// and whose other operand a non-volatile access of the function names.
Transfer volatile_transfer(VolatileSide side) {
  return [side](const ir::Type_instruction& instr, const KnownState& s, StateNames& symbols) {
    std::vector<MemLoc> plain;
    if (const auto loc = fact_loc(plain_operand(instr, side))) plain.push_back(*loc);
    KnownStateOptions options = memory_options();
    options.plain = &plain;
    return transfer(instr, s, symbols, options);
  };
}

// Proves `fn` on the volatile `Mov`s of `side`. The byte the volatile
// operand names has a value no fact of the input gives, since it may
// have changed since the facts were made, and no fact may be about it
// after the move, since it may change again.
std::vector<std::string> prove_volatile(VolatileSide side, const Transfer& fn, const std::vector<KnownState>& inputs) {
  const std::vector<ir::Type_instruction> forms = volatile_moves(side);
  const Prover prover = [side](const ir::Type_instruction& instr, const std::optional<std::string>& code,
                               const Transfer& f, const std::vector<KnownState>& given) {
    const ir::Type_operand& v = volatile_operand(instr, side);
    const auto fresh = [&](const KnownState& s) {
      const StateNames symbols = symbol_table();
      KnownState out = s;
      std::erase_if(out.mem, [&](const MemFact& g) { return may_alias(symbols.loc(g.loc), v, kContext); });
      return out;
    };
    FormResult r = prove_memory_code(instr, code, f, given, nullptr, nullptr, fresh);
    StateNames symbols = symbol_table();
    for (const KnownState& s : given) {
      const KnownState t = f(instr, s, symbols);
      for (const MemFact& g : t.mem) {
        if (may_alias(symbols.loc(g.loc), v, kContext) && r.failures.size() < 4) {
          r.failures.push_back("a fact about " + c6502::asdl::dump(symbols.loc(g.loc).op) +
                               ", which the volatile operand may reach, after " + describe(s, symbols));
        }
      }
    }
    return r;
  };
  std::vector<std::string> out;
  const std::vector<FormResult> results = prove_forms(forms, fn, inputs, prover);
  for (std::size_t i = 0; i < forms.size(); ++i) {
    if (!results[i].unsupported.empty()) out.push_back(name_of(forms[i]) + ": " + results[i].unsupported);
    for (const std::string& f : results[i].failures) out.push_back(name_of(forms[i]) + ": " + f);
  }
  return out;
}

}  // namespace

TEST_CASE("known_state: a volatile move keeps the facts about its ordinary operand, as proven") {
  MESSAGE("assumed: " << std::string(addr::kNamedPlainIsOrdinary));
  StateNames table = symbol_table();
  const std::vector<KnownState> inputs = memory_family(table, 60);
  for (const VolatileSide side : {VolatileSide::kSrc, VolatileSide::kDst}) {
    const std::string which = side == VolatileSide::kSrc ? "the source is volatile" : "the destination is volatile";
    CAPTURE(which);
    REQUIRE(!volatile_moves(side).empty());
    const std::vector<std::string> failures = prove_volatile(side, volatile_transfer(side), inputs);
    for (const std::string& f : failures) MESSAGE(f);
    CHECK(failures.empty());
    // Taking both operands to be ordinary keeps facts about the
    // volatile byte after the move.
    const Transfer both_plain = [](const ir::Type_instruction& instr, const KnownState& s, StateNames& symbols) {
      const auto& m = std::get<ir::Mov>(instr);
      std::vector<MemLoc> plain;
      for (const ir::Type_operand* op : {&m.src, &m.dst}) {
        if (const auto loc = fact_loc(*op)) plain.push_back(*loc);
      }
      KnownStateOptions options = memory_options();
      options.plain = &plain;
      return transfer(instr, s, symbols, options);
    };
    CHECK(!prove_volatile(side, both_plain, inputs).empty());
    if (side == VolatileSide::kDst) continue;
    // Forgetting the volatile byte only after the move takes the value
    // it read from a fact made before it. A volatile destination is
    // written by the move, so no fact about it outlasts the move.
    const Transfer forgets_after = [side](const ir::Type_instruction& instr, const KnownState& s, StateNames& symbols) {
      ir::Mov m = std::get<ir::Mov>(instr);
      m.is_volatile = false;
      KnownState t = memory_transfer(m, s, symbols);
      const ir::Type_operand& v = volatile_operand(instr, side);
      std::erase_if(t.mem, [&](const MemFact& g) { return may_alias(symbols.loc(g.loc), v, kContext); });
      return t;
    };
    CHECK(!prove_volatile(side, forgets_after, inputs).empty());
  }
}

TEST_CASE("known_state: a volatile access keeps facts only about the compiler's bytes that plain accesses name") {
  // `m` is a slot of f's, which a non-volatile access names, so the
  // volatile moves take it to be ordinary memory. `g` is a static that
  // a non-volatile access names too, which may be a device's register.
  // `k` and `n` only volatile accesses name.
  const ir::Type_operand m = ir::Data{.name = "__local_f__m", .offset = 0};
  const ir::Type_operand g = ir::Data{.name = "g", .offset = 0};
  const ir::Type_operand k = ir::Data{.name = "k", .offset = 0};
  const ir::Type_operand n = ir::Data{.name = "n", .offset = 0};
  const ir::Type_operand o = ir::Data{.name = "o", .offset = 0};
  const std::vector<ir::Type_instruction> body = parse_body({
      ir::Mov{.src = ir::Imm{.value = 5}, .dst = m},                       // 0
      ir::Mov{.src = k, .dst = kA, .is_volatile = true},                   // 1
      ir::Mov{.src = kA, .dst = o},                                        // 2
      ir::Mov{.src = m, .dst = n, .is_volatile = true},                    // 3
      ir::Mov{.src = m, .dst = kY, .is_volatile = true},                   // 4
      ir::Mov{.src = ir::Imm{.value = 3}, .dst = k, .is_volatile = true},  // 5
      ir::Mov{.src = ir::Imm{.value = 7}, .dst = g},                       // 6
      ir::Mov{.src = g, .dst = kA, .is_volatile = true},                   // 7
      ir::Return{.save_a = true},                                          // 8
  });
  const KnownStateAnalysis a(body, memory_options());
  CHECK(!a.constant(a.after(1), kLocA));
  CHECK(!a.holds(a.after(1), kLocA, k));
  CHECK(a.mem_holds(a.after(2), o, kA));
  // The move between two bytes reads m as ordinary memory, and n is the
  // volatile byte.
  CHECK(a.constant(a.after(3), kLocA) == 5);
  CHECK(a.mem_value(a.after(3), m) == ir::Type_operand{ir::Imm{.value = 5}});
  CHECK(!a.mem_value(a.after(3), n));
  // A `register volatile` variable in Y takes m's value.
  CHECK(a.constant(a.after(4), kLocY) == 5);
  CHECK(a.mem_value(a.after(4), m) == ir::Type_operand{ir::Imm{.value = 5}});
  CHECK(!a.mem_value(a.after(5), k));
  CHECK(a.constant(a.after(5), kLocA) == 3);
  CHECK(a.mem_value(a.after(6), g) == ir::Type_operand{ir::Imm{.value = 7}});
  CHECK(!a.constant(a.after(7), kLocA));
  CHECK(!a.mem_value(a.after(7), g));
}

TEST_CASE("known_state: a loop's back edge takes away what the loop changes") {
  // X counts up from 0, so X is unknown at the loop's head, while Y,
  // which the loop leaves alone, keeps its value.
  const std::vector<ir::Type_instruction> body = parse_body({
      ir::Mov{.src = ir::Imm{.value = 0}, .dst = kX},                // 0
      ir::Mov{.src = ir::Imm{.value = 7}, .dst = kY},                // 1
      ir::Label{.name = "loop"},                                     // 2
      ir::Inc{.dst = kX},                                            // 3
      ir::Compare{.left = kX, .right = ir::Imm{.value = 10}},        // 4
      ir::Branch{.cond = ir::NE{}, .target = "loop"},                // 5
      ir::Return{},                                                  // 6
  });
  const KnownStateAnalysis a(body);
  CHECK(!a.constant(a.before(3), kLocX));
  CHECK(a.constant(a.before(3), kLocY) == 7);
  // The loop exits only when X is 10.
  CHECK(a.constant(a.before(6), kLocX) == 10);
  CHECK(join(a.before(2), a.taken(5), a.names()) == a.before(2));
}

TEST_CASE("known_state: a label that a jump table names starts with nothing known") {
  const std::vector<ir::Type_instruction> body = parse_body({
      ir::Mov{.src = ir::Imm{.value = 1}, .dst = kA},
      ir::Mov{.src = ir::ImmLabelLow{.name = "there", .offset = 0}, .dst = kY},
      ir::Label{.name = "there"},
      ir::Return{.save_a = true},
  });
  const KnownStateAnalysis a(body);
  CHECK(a.constant(a.before(1), kLocA) == 1);
  CHECK(!a.constant(a.before(3), kLocA));
}
