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
// registers N and Z reflect, the symbols' bytes, and random states
// that combine those facts.
//
// The refinement is proven the same way, with the branch's condition
// on the starting flags added to the input condition, and the join by
// checking that each of its two inputs implies each fact it gives.
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <functional>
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
#include "passes/asm_effects.h"
#include "passes/known_state.h"
#include "symbolic_6502.h"

namespace ir = c6502::asm_ast;
namespace sym = c6502::symbolic;
using namespace c6502::passes;
using namespace c6502::emitted_forms;

namespace {

const ir::Type_operand kA = ir::Reg{.reg = ir::A{}};
const ir::Type_operand kX = ir::Reg{.reg = ir::X{}};
const ir::Type_operand kY = ir::Reg{.reg = ir::Y{}};
const ir::Type_operand kSymLow = ir::ImmLabelLow{.name = "o", .offset = 1};
const ir::Type_operand kSymHigh = ir::ImmLabelHigh{.name = "o", .offset = 0};
constexpr Locs kRegLocs[3] = {kLocA, kLocX, kLocY};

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
  enum Kind { kUnreached, kReg, kSame, kFlag, kNz, kCmp } kind;
  int which = 0;
  int other = 0;
  int value = 0;
  sym::Node holds = sym::kFalse;
};

std::string fact_name(const Fact& f) {
  const char* regs[3] = {"A", "X", "Y"};
  const char* flags[4] = {"N", "Z", "C", "V"};
  switch (f.kind) {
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
std::vector<Fact> facts(const KnownState& s, const Bits& b, const SymbolBytes& symbols) {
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
std::vector<std::int8_t> constants(const KnownState& s, const Bits& start, const SymbolBytes& symbols) {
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
  return facts(s, start, SymbolBytes{});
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

std::string describe(const KnownState& s, const SymbolBytes& symbols) {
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
KnownState random_facts(std::mt19937& rng, const SymbolBytes& symbols) {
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
  return s;
}

// The input states of the proof, each a state of facts that hold
// together in some machine state.
//
// The compare constants are every k when `every_cmp_k` is set, and a
// sample of them otherwise. The transfer function only keeps or drops a
// compare's fact, and makes a new one from the instruction's own
// constant, so it never reads the k of its input. The refinement reads
// it, and its proof takes every k.
std::vector<KnownState> family(const SymbolBytes& symbols, int random_count, bool every_cmp_k) {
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
  std::mt19937 rng(6502);
  for (int i = 0; i < random_count; ++i) out.push_back(random_facts(rng, symbols));
  return out;
}

// A table of the symbols' bytes, with the two bytes the family names.
SymbolBytes symbol_table() {
  SymbolBytes symbols;
  REQUIRE(symbols.intern(kSymLow) == 256);
  REQUIRE(symbols.intern(kSymHigh) == 257);
  return symbols;
}

using Transfer = std::function<KnownState(const ir::Type_instruction&, const KnownState&, SymbolBytes&)>;

KnownState real_transfer(const ir::Type_instruction& instr, const KnownState& s, SymbolBytes& symbols) {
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
};

FormResult prove_code(const ir::Type_instruction& instr, const std::optional<std::string>& code,
                      const Transfer& fn, const std::vector<KnownState>& inputs) {
  FormResult out;
  if (!code) return out;
  out.emitted = true;
  sym::Machine m(*code, kCode);
  const std::vector<sym::Outcome> outcomes = m.run_all();
  const Bits start = start_bits(m);
  const Bits end = final_bits(outcomes);
  SymbolBytes symbols = symbol_table();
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

// Proves each of `forms` on threads of its own, since each symbolic
// machine has its BDD to itself.
std::vector<FormResult> prove_forms(const std::vector<ir::Type_instruction>& forms, const Transfer& fn,
                                    const std::vector<KnownState>& inputs) {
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
          results[i] = prove_code(forms[i], codes[i], fn, inputs);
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
  SymbolBytes symbols = symbol_table();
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
std::vector<std::pair<KnownState, KnownState>> join_pairs(const SymbolBytes& symbols, int count) {
  std::vector<std::pair<KnownState, KnownState>> out;
  std::mt19937 rng(6510);
  std::uniform_int_distribution<int> coin(0, 1);
  for (int i = 0; i < count; ++i) {
    const KnownState s = random_facts(rng, symbols);
    KnownState t = random_facts(rng, symbols);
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
  SymbolBytes symbols = symbol_table();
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

// The forms a mutant is checked on, from the instruction forms.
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
  SymbolBytes symbols = symbol_table();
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
  SymbolBytes symbols = symbol_table();
  int checked = 0;
  const std::vector<std::string> refine_failures = prove_refine(refine, family(symbols, 800, true), &checked);
  for (const std::string& f : refine_failures) MESSAGE(f);
  CHECK(refine_failures.empty());
  const auto pairs = join_pairs(symbols, 3000);
  const std::vector<std::string> join_failures = prove_join(join, pairs);
  for (const std::string& f : join_failures) MESSAGE(f);
  CHECK(join_failures.empty());
  MESSAGE("refinements proven: " << checked << ", joins proven: " << pairs.size());
}

TEST_CASE("known_state: the proof refutes wrong transfer functions, refinements, and joins") {
  SymbolBytes table = symbol_table();
  const std::vector<KnownState> inputs = family(table, 100, false);
  struct Mutant {
    const char* what;
    std::function<bool(const ir::Type_instruction&)> forms;
    Transfer fn;
  };
  const Mutant mutants[] = {
      {"keeps A's value across a store of a constant, as `known_constant` did across `LDA #0; STA i`",
       [](const auto& i) { return is_mov(i, [](const ir::Mov& m) { return is_imm_operand(m.src) && loc_of(m.dst) == 0; }); },
       [](const auto& i, const KnownState& s, SymbolBytes& sy) {
         KnownState t = transfer(i, s, sy);
         t.reg[0] = s.reg[0];
         return t;
       }},
      {"keeps A's value across a move from X to Y, which goes through A",
       [](const auto& i) { return is_mov(i, [](const ir::Mov& m) { return m.src == kX && m.dst == kY; }); },
       [](const auto& i, const KnownState& s, SymbolBytes& sy) {
         KnownState t = transfer(i, s, sy);
         t.reg[0] = s.reg[0];
         return t;
       }},
      {"takes A to equal Y after a store of Y to the soft stack, whose `LDY #off` overwrites Y",
       [](const auto& i) {
         return is_mov(i, [](const ir::Mov& m) { return m.src == kY && c6502::asdl::isa<ir::Frame, ir::Stack>(m.dst); });
       },
       [](const auto& i, const KnownState& s, SymbolBytes& sy) {
         KnownState t = transfer(i, s, sy);
         t.same |= kSameAY;
         return t;
       }},
      {"keeps N and Z from X across a store of Y through (zp),Y, whose `TYA` sets them",
       [](const auto& i) {
         return is_mov(i, [](const ir::Mov& m) { return m.src == kY && c6502::asdl::isa<ir::IndirectZpY>(m.dst); });
       },
       [](const auto& i, const KnownState& s, SymbolBytes& sy) {
         KnownState t = transfer(i, s, sy);
         t.nz |= s.nz & kLocX;
         return t;
       }},
      {"adds one for a decrement of X",
       [](const auto& i) {
         const auto* d = c6502::asdl::as<ir::Dec>(i);
         return d != nullptr && d->dst == kX;
       },
       [](const auto& i, const KnownState& s, SymbolBytes& sy) {
         KnownState t = transfer(i, s, sy);
         if (s.reg[1] >= 0 && s.reg[1] < 256) t.reg[1] = static_cast<KnownByte>((s.reg[1] + 1) & 0xFF);
         return t;
       }},
      {"leaves the carry out of an ADC of a constant",
       [](const auto& i) {
         const auto* a = c6502::asdl::as<ir::Add>(i);
         return a != nullptr && a->dst == kA && c6502::asdl::isa<ir::Imm>(a->src);
       },
       [](const auto& i, const KnownState& s, SymbolBytes& sy) {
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
       [](const auto& i, const KnownState& s, SymbolBytes& sy) {
         KnownState t = transfer(i, s, sy);
         if (s.reg[0] >= 0 && s.reg[0] < 256) {
           t.c = static_cast<std::int8_t>(s.reg[0] > std::get<ir::Imm>(std::get<ir::Compare>(i).right).value);
         }
         return t;
       }},
      {"takes the carry out of LSR A from bit 7",
       [](const auto& i) {
         const auto* l = c6502::asdl::as<ir::LogicalShiftRight>(i);
         return l != nullptr && l->dst == kA;
       },
       [](const auto& i, const KnownState& s, SymbolBytes& sy) {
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
             [](const KnownState& s, const ir::Type_condition& cond, bool taken) {
               // Takes the registers N and Z came from to hold 0 on the
               // way where Z is clear.
               KnownState t = refine(s, cond, taken);
               if (t.reached && c6502::asdl::isa<ir::NE>(cond) && taken) {
                 for (int r = 0; r < 3; ++r) {
                   if ((s.nz & kRegLocs[r]) != 0) t.reg[r] = 0;
                 }
               }
               return t;
             },
             inputs, &checked)
             .empty());
  CHECK(!prove_join(
             [](const KnownState& s, const KnownState& t) {
               // Keeps the first state's A.
               KnownState j = join(s, t);
               if (j.reached && s.reached) j.reg[0] = s.reg[0];
               return j;
             },
             join_pairs(table, 300))
             .empty());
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
  CHECK(join(a.before(6), a.after(5)) == a.before(6));
  CHECK(join(a.before(6), a.taken(3)) == a.before(6));
  CHECK(join(a.before(4), a.taken(1)) == a.before(4));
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
  CHECK(join(a.before(2), a.taken(5)) == a.before(2));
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
