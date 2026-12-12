#include "passes/known_state.h"

#include <functional>
#include <set>
#include <string>
#include <utility>

#include "passes/asm_operands.h"

namespace c6502::passes {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

KnownByte SymbolBytes::intern(const ir::Type_operand& op) {
  if (const KnownByte b = find(op); b != kUnknownByte) {
    return b;
  }
  ops_.push_back(op);
  return static_cast<KnownByte>(256 + ops_.size() - 1);
}

KnownByte SymbolBytes::find(const ir::Type_operand& op) const {
  for (std::size_t i = 0; i < ops_.size(); ++i) {
    if (ops_[i] == op) {
      return static_cast<KnownByte>(256 + i);
    }
  }
  return kUnknownByte;
}

int reg_index(Locs reg) { return reg == kLocA ? 0 : reg == kLocX ? 1 : 2; }

namespace {

constexpr Locs kRegs[3] = {kLocA, kLocX, kLocY};

// The pair bit of two different registers.
std::uint8_t pair(Locs r, Locs s) {
  const Locs both = r | s;
  return both == (kLocA | kLocX) ? kSameAX : both == (kLocA | kLocY) ? kSameAY : kSameXY;
}

bool is_constant(KnownByte b) { return b >= 0 && b < 256; }

// Returns the known byte of an immediate operand, or `kUnknownByte` for
// any other operand and for an `Imm` the emitter rejects as out of range.
KnownByte imm_value(const ir::Type_operand& op, SymbolBytes& symbols) {
  if (const auto* imm = as<ir::Imm>(op)) {
    return imm->value >= 0 && imm->value <= 255 ? static_cast<KnownByte>(imm->value) : kUnknownByte;
  }
  if (isa<ir::ImmLabelLow, ir::ImmLabelHigh>(op)) {
    return symbols.intern(op);
  }
  return kUnknownByte;
}

KnownState unreached() { return KnownState{}; }

// Forgets every fact about the registers and flags in `w`.
void forget(KnownState& s, Locs w) {
  for (const Locs r : kRegs) {
    if ((w & r) == 0) {
      continue;
    }
    s.reg[reg_index(r)] = kUnknownByte;
    for (const Locs o : kRegs) {
      if (o != r) {
        s.same &= static_cast<std::uint8_t>(~pair(r, o));
      }
    }
    s.nz &= static_cast<Locs>(~r);
    s.cmp &= static_cast<Locs>(~r);
  }
  if ((w & kLocN) != 0) {
    s.n = -1;
  }
  if ((w & kLocZ) != 0) {
    s.z = -1;
    s.cmp = 0;
  }
  if ((w & kLocNZ) != 0) {
    s.nz = 0;
  }
  if ((w & kLocC) != 0) {
    s.c = -1;
  }
  if ((w & kLocV) != 0) {
    s.v = -1;
  }
}

// Sets a flag to `value`, and returns false when the state already
// holds the other value.
bool set_flag(std::int8_t& flag, int value) {
  if (flag >= 0 && flag != value) {
    return false;
  }
  flag = static_cast<std::int8_t>(value);
  return true;
}

// Adds the facts that follow from the others, such as the value of a
// register equal to one of known value, or the N and Z of a known
// value. Returns the state no path reaches when two facts contradict
// each other.
KnownState settle(KnownState s) {
  if (!s.reached) {
    return s;
  }
  for (int round = 0; round < 2; ++round) {
    for (int i = 0; i < 3; ++i) {
      for (int j = i + 1; j < 3; ++j) {
        const std::uint8_t p = pair(kRegs[i], kRegs[j]);
        KnownByte& bi = s.reg[i];
        KnownByte& bj = s.reg[j];
        if ((s.same & p) != 0) {
          if (bi == kUnknownByte) {
            bi = bj;
          } else if (bj == kUnknownByte) {
            bj = bi;
          } else if (bi != bj && is_constant(bi) && is_constant(bj)) {
            return unreached();
          }
        } else if (bi != kUnknownByte && bi == bj) {
          s.same |= p;
        }
      }
    }
    // Equality is transitive.
    const auto both = [&](std::uint8_t p, std::uint8_t q) { return (s.same & p) && (s.same & q); };
    if (both(kSameAX, kSameAY) || both(kSameAX, kSameXY) || both(kSameAY, kSameXY)) {
      s.same = kSameAX | kSameAY | kSameXY;
    }
  }
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      if (i != j && (s.same & pair(kRegs[i], kRegs[j])) != 0) {
        if ((s.nz & kRegs[i]) != 0) {
          s.nz |= kRegs[j];
        }
        if ((s.cmp & kRegs[i]) != 0) {
          s.cmp |= kRegs[j];
        }
      }
    }
  }
  if (s.cmp == 0) {
    s.cmp_k = 0;
  }
  for (int i = 0; i < 3; ++i) {
    const KnownByte b = s.reg[i];
    if (!is_constant(b)) {
      continue;
    }
    if ((s.nz & kRegs[i]) != 0 && !(set_flag(s.n, b >> 7) && set_flag(s.z, b == 0))) {
      return unreached();
    }
    if ((s.cmp & kRegs[i]) != 0 && !set_flag(s.z, b == s.cmp_k)) {
      return unreached();
    }
  }
  return s;
}

std::optional<int> constant_of(const KnownState& s, Locs reg) {
  const KnownByte b = s.reg[reg_index(reg)];
  if (is_constant(b)) {
    return b;
  }
  return std::nullopt;
}

void set_reg(KnownState& s, Locs reg, KnownByte b) { s.reg[reg_index(reg)] = b; }

void set_reg(KnownState& s, Locs reg, int value) {
  s.reg[reg_index(reg)] = static_cast<KnownByte>(value & 0xFF);
}

// Adds what the code of a `Mov` writes, given the state `s` before it
// and the effects `e` of its code.
void add_mov(KnownState& out, const ir::Mov& m, const Effects& e, const KnownState& s,
             SymbolBytes& symbols) {
  if (m.src == m.dst) {
    return;
  }
  const Locs d = loc_of(m.dst);
  const Locs from = loc_of(m.src);
  const KnownByte imm = imm_value(m.src, symbols);
  const bool immediate = isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh>(m.src);
  if (d != 0) {
    if (immediate) {
      out.reg[reg_index(d)] = imm;
    } else if (from != 0) {
      const KnownByte b = s.reg[reg_index(from)];
      set_reg(out, d, b);
      out.same |= pair(from, d);
      if (from != kLocA && d != kLocA) {
        // `TXA; TAY` or `TYA; TAX`.
        set_reg(out, kLocA, b);
        out.same |= kSameAX | kSameAY | kSameXY;
      }
    }
    return;
  }
  if ((e.writes & kLocA) == 0) {
    return;
  }
  // A store that the code writes through A: `LDA #k; STA m`, or `TXA`
  // or `TYA` and a store of A.
  if (immediate) {
    out.reg[0] = imm;
  } else if (from != 0 && from != kLocA) {
    set_reg(out, kLocA, s.reg[reg_index(from)]);
    if ((e.writes & from) == 0) {
      out.same |= pair(kLocA, from);
    }
  }
}

// Returns the `Imm` byte of `op`.
std::optional<int> imm_byte(const ir::Type_operand& op) {
  if (const auto* imm = as<ir::Imm>(op); imm != nullptr && imm->value >= 0 && imm->value <= 255) {
    return static_cast<int>(imm->value);
  }
  return std::nullopt;
}

// Adds the result of `ADC #k` (or `SBC #k`) when A and C are known.
void add_arith(KnownState& out, const ir::Type_operand& src, bool subtract, const KnownState& s) {
  const std::optional<int> k = imm_byte(src);
  const std::optional<int> a = constant_of(s, kLocA);
  if (!k || !a || s.c < 0) {
    return;
  }
  // `SBC #k` is `ADC #~k`.
  const int operand = subtract ? (~*k & 0xFF) : *k;
  const int sum = *a + operand + s.c;
  set_reg(out, kLocA, sum);
  out.c = static_cast<std::int8_t>(sum > 0xFF);
  out.v = static_cast<std::int8_t>(((~(*a ^ operand)) & (*a ^ sum) & 0x80) != 0);
}

void add_logic(KnownState& out, Locs dst, const ir::Type_operand& src, ir::Kind_instruction kind,
               const KnownState& s) {
  const std::optional<int> k = imm_byte(src);
  if (dst != kLocA || !k) {
    return;
  }
  using K = ir::Kind_instruction;
  // AND #0 and ORA #$FF set A whatever it held.
  if (kind == K::And && *k == 0) {
    set_reg(out, kLocA, 0);
    return;
  }
  if (kind == K::Or && *k == 0xFF) {
    set_reg(out, kLocA, 0xFF);
    return;
  }
  const std::optional<int> a = constant_of(s, kLocA);
  if (!a) {
    return;
  }
  set_reg(out, kLocA, kind == K::And ? (*a & *k) : kind == K::Or ? (*a | *k) : (*a ^ *k));
}

void add_shift(KnownState& out, const ir::Type_operand& dst, ir::Kind_instruction kind,
               const KnownState& s) {
  using K = ir::Kind_instruction;
  const std::optional<int> a = constant_of(s, kLocA);
  if (loc_of(dst) != kLocA || !a) {
    return;
  }
  const bool rotate = kind == K::RotateLeft || kind == K::RotateRight;
  if (rotate && s.c < 0) {
    return;
  }
  const int in = rotate ? s.c : 0;
  if (kind == K::ArithmeticShiftLeft || kind == K::RotateLeft) {
    set_reg(out, kLocA, (*a << 1) | in);
    out.c = static_cast<std::int8_t>(*a >> 7);
  } else {
    set_reg(out, kLocA, (*a >> 1) | (in << 7));
    out.c = static_cast<std::int8_t>(*a & 1);
  }
}

void add_step(KnownState& out, const ir::Type_operand& dst, int by, const KnownState& s) {
  const Locs r = loc_of(dst);
  if (r != kLocX && r != kLocY) {
    return;
  }
  if (const std::optional<int> v = constant_of(s, r)) {
    set_reg(out, r, *v + by);
  }
}

void add_compare(KnownState& out, const ir::Compare& c, const KnownState& s) {
  const Locs r = loc_of(c.left);
  const std::optional<int> k = imm_byte(c.right);
  if (r == 0 || !k) {
    return;
  }
  out.cmp = r;
  out.cmp_k = static_cast<std::uint8_t>(*k);
  if (const std::optional<int> v = constant_of(s, r)) {
    out.c = static_cast<std::int8_t>(*v >= *k);
  }
}

}  // namespace

KnownState entry_state() { return KnownState{.reached = true}; }

KnownState transfer(const ir::Type_instruction& instr, const KnownState& s, SymbolBytes& symbols,
                    const KnownStateOptions& options) {
  if (!s.reached) {
    return s;
  }
  const Effects e = effects(instr);
  if (e.reads == kLocAll) {
    // A form the emitter rejects.
    return entry_state();
  }
  KnownState out = s;
  forget(out, e.writes);
  if ((e.writes & kLocNZ) != 0) {
    out.nz = e.nz;
  }
  using K = ir::Kind_instruction;
  const K kind = ir::kind(instr);
  switch (kind) {
    case K::Mov:
      add_mov(out, std::get<ir::Mov>(instr), e, s, symbols);
      break;
    case K::Add:
      add_arith(out, std::get<ir::Add>(instr).src, false, s);
      break;
    case K::Sub:
      add_arith(out, std::get<ir::Sub>(instr).src, true, s);
      break;
    case K::And: {
      const auto& a = std::get<ir::And>(instr);
      add_logic(out, loc_of(a.dst), a.src, kind, s);
      break;
    }
    case K::Or: {
      const auto& o = std::get<ir::Or>(instr);
      add_logic(out, loc_of(o.dst), o.src, kind, s);
      break;
    }
    case K::Xor: {
      const auto& x = std::get<ir::Xor>(instr);
      add_logic(out, loc_of(x.dst), loc_of(x.src1) == kLocA ? x.src2 : x.src1, kind, s);
      break;
    }
    case K::Compare:
      add_compare(out, std::get<ir::Compare>(instr), s);
      break;
    case K::Inc:
      add_step(out, std::get<ir::Inc>(instr).dst, 1, s);
      break;
    case K::Dec:
      add_step(out, std::get<ir::Dec>(instr).dst, -1, s);
      break;
    case K::ArithmeticShiftLeft:
      add_shift(out, std::get<ir::ArithmeticShiftLeft>(instr).dst, kind, s);
      break;
    case K::LogicalShiftRight:
      add_shift(out, std::get<ir::LogicalShiftRight>(instr).dst, kind, s);
      break;
    case K::RotateLeft:
      add_shift(out, std::get<ir::RotateLeft>(instr).dst, kind, s);
      break;
    case K::RotateRight:
      add_shift(out, std::get<ir::RotateRight>(instr).dst, kind, s);
      break;
    case K::SetCarry:
      out.c = 1;
      break;
    case K::ClearCarry:
      out.c = 0;
      break;
    case K::Call:
      if (options.nz_returns != nullptr &&
          options.nz_returns->contains(std::get<ir::Call>(instr).name)) {
        out.nz = kLocA;
      }
      break;
    default:
      break;
  }
  return settle(out);
}

KnownState refine(const KnownState& s, const ir::Type_condition& cond, bool taken) {
  if (!s.reached) {
    return s;
  }
  KnownState out = s;
  // The flag the branch tests, and the value it has on this way.
  std::int8_t* flag = nullptr;
  int value = 0;
  switch (ir::kind(cond)) {
    case ir::Kind_condition::EQ:
      flag = &out.z;
      value = taken ? 1 : 0;
      break;
    case ir::Kind_condition::NE:
      flag = &out.z;
      value = taken ? 0 : 1;
      break;
    case ir::Kind_condition::MI:
      flag = &out.n;
      value = taken ? 1 : 0;
      break;
    case ir::Kind_condition::PL:
      flag = &out.n;
      value = taken ? 0 : 1;
      break;
    case ir::Kind_condition::CS:
      flag = &out.c;
      value = taken ? 1 : 0;
      break;
    case ir::Kind_condition::CC:
      flag = &out.c;
      value = taken ? 0 : 1;
      break;
    case ir::Kind_condition::VS:
      flag = &out.v;
      value = taken ? 1 : 0;
      break;
    case ir::Kind_condition::VC:
      flag = &out.v;
      value = taken ? 0 : 1;
      break;
  }
  if (!set_flag(*flag, value)) {
    return unreached();
  }
  if (flag == &out.z && value == 1) {
    // Z is set: every register N and Z came from holds 0, and every
    // register a compare tested holds the compared value.
    for (const Locs r : kRegs) {
      KnownByte& b = out.reg[reg_index(r)];
      const bool zero = (out.nz & r) != 0;
      const bool compared = (out.cmp & r) != 0;
      if (zero && compared && out.cmp_k != 0) {
        return unreached();
      }
      if (zero || compared) {
        const KnownByte want = zero ? 0 : out.cmp_k;
        if (is_constant(b) && b != want) {
          return unreached();
        }
        b = want;
      }
    }
  }
  return settle(out);
}

KnownState join(const KnownState& s, const KnownState& t) {
  if (!s.reached) {
    return t;
  }
  if (!t.reached) {
    return s;
  }
  KnownState out = entry_state();
  for (int i = 0; i < 3; ++i) {
    out.reg[i] = s.reg[i] == t.reg[i] ? s.reg[i] : kUnknownByte;
  }
  out.same = s.same & t.same;
  const auto meet = [](std::int8_t a, std::int8_t b) { return a == b ? a : std::int8_t{-1}; };
  out.n = meet(s.n, t.n);
  out.z = meet(s.z, t.z);
  out.c = meet(s.c, t.c);
  out.v = meet(s.v, t.v);
  out.nz = s.nz & t.nz;
  if (s.cmp_k == t.cmp_k) {
    out.cmp = s.cmp & t.cmp;
    out.cmp_k = s.cmp_k;
  }
  return settle(out);
}

KnownStateAnalysis::KnownStateAnalysis(Instrs instrs, KnownStateOptions options)
    : instrs_(instrs), options_(options), before_(instrs.size()) {
  const std::size_t n = instrs.size();
  const LabelMap labels(instrs);
  // The labels that a jump table or an operand names, which control can
  // reach from anywhere.
  std::set<std::string, std::less<>> anywhere;
  for (const auto& ins : instrs) {
    if (const auto* t = as<ir::JumpTable>(ins)) {
      for (auto& name : table_labels(*t)) {
        anywhere.insert(std::move(name));
      }
    }
    for_each_operand<true>(ins, [&](const ir::Type_operand& op) {
      if (const auto* lo = as<ir::ImmLabelLow>(op)) {
        anywhere.insert(lo->name);
      } else if (const auto* hi = as<ir::ImmLabelHigh>(op)) {
        anywhere.insert(hi->name);
      }
    });
  }
  // The index of each jump's or branch's target, or -1 for a target
  // outside the function.
  std::vector<long> target(n, -1);
  // The facts on every way into a label by a jump or a branch.
  std::vector<KnownState> into(n);
  for (std::size_t i = 0; i < n; ++i) {
    if (const auto* b = as<ir::Branch>(instrs[i])) {
      target[i] = labels.find(b->target);
    } else if (const auto* j = as<ir::Jump>(instrs[i])) {
      target[i] = labels.find(j->target);
    } else if (const auto* l = as<ir::Label>(instrs[i]); l != nullptr && anywhere.contains(l->name)) {
      into[i] = entry_state();
    }
  }
  // `into` only loses facts from one sweep to the next, so the sweeps
  // end. In the last sweep no way into a label adds to what `into`
  // holds, so the state at each label holds on every way into it.
  bool changed = true;
  while (changed) {
    changed = false;
    const auto send = [&](long to, const KnownState& s) {
      if (to < 0) {
        return;
      }
      KnownState joined = join(into[to], s);
      if (joined != into[to]) {
        into[to] = std::move(joined);
        changed = true;
      }
    };
    KnownState cur = entry_state();
    for (std::size_t i = 0; i < n; ++i) {
      const auto& ins = instrs[i];
      if (isa<ir::Label>(ins)) {
        cur = join(cur, into[i]);
      }
      before_[i] = cur;
      if (const auto* b = as<ir::Branch>(ins)) {
        send(target[i], refine(cur, b->cond, true));
        cur = refine(cur, b->cond, false);
      } else if (isa<ir::Jump>(ins)) {
        send(target[i], cur);
        cur = unreached();
      } else if (isa<ir::Return, ir::Ret, ir::JumpTable, ir::JumpIndirect>(ins)) {
        cur = unreached();
      } else {
        cur = transfer(ins, cur, symbols_, options_);
      }
    }
  }
}

KnownState KnownStateAnalysis::after(std::size_t i) const {
  const auto& ins = instrs_[i];
  const KnownState& s = before_.at(i);
  if (const auto* b = as<ir::Branch>(ins)) {
    return refine(s, b->cond, false);
  }
  if (isa<ir::Jump, ir::Return, ir::Ret, ir::JumpTable, ir::JumpIndirect>(ins)) {
    return unreached();
  }
  return transfer(ins, s, symbols_, options_);
}

KnownState KnownStateAnalysis::taken(std::size_t i) const {
  const auto& ins = instrs_[i];
  if (const auto* b = as<ir::Branch>(ins)) {
    return refine(before_.at(i), b->cond, true);
  }
  return before_.at(i);
}

std::optional<int> KnownStateAnalysis::constant(const KnownState& s, Locs reg) const {
  if (!s.reached) {
    return std::nullopt;
  }
  return constant_of(s, reg);
}

std::optional<ir::Type_operand> KnownStateAnalysis::value(const KnownState& s, Locs reg) const {
  if (!s.reached) {
    return std::nullopt;
  }
  const KnownByte b = s.reg[reg_index(reg)];
  if (is_constant(b)) {
    return ir::Imm{.value = b};
  }
  if (b != kUnknownByte) {
    return symbols_.operand(b);
  }
  return std::nullopt;
}

bool KnownStateAnalysis::holds(const KnownState& s, Locs reg, const ir::Type_operand& op) const {
  if (!s.reached) {
    return false;
  }
  const KnownByte b = s.reg[reg_index(reg)];
  if (const Locs other = loc_of(op); other != 0) {
    return other == reg || (s.same & pair(reg, other)) != 0;
  }
  if (const std::optional<int> k = imm_byte(op)) {
    return b == *k;
  }
  if (isa<ir::ImmLabelLow, ir::ImmLabelHigh>(op)) {
    return b != kUnknownByte && b == symbols_.find(op);
  }
  return false;
}

}  // namespace c6502::passes
