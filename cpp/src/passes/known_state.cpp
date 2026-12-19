#include "passes/known_state.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <set>
#include <string>
#include <utility>

#include "errors.h"
#include "passes/asm_operands.h"
#include "passes/slot_prefix.h"

namespace c6502::passes {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

KnownByte StateNames::intern(const ir::Type_operand& op) {
  if (const KnownByte b = find(op); b != kUnknownByte) {
    return b;
  }
  ops_.push_back(op);
  return static_cast<KnownByte>(256 + ops_.size() - 1);
}

KnownByte StateNames::find(const ir::Type_operand& op) const {
  for (std::size_t i = 0; i < ops_.size(); ++i) {
    if (ops_[i] == op) {
      return static_cast<KnownByte>(256 + i);
    }
  }
  return kUnknownByte;
}

int reg_index(Locs reg) { return reg == kLocA ? 0 : reg == kLocX ? 1 : 2; }

bool Excluded::contains(int k) const {
  const std::uint8_t* end = values.data() + count;
  return std::find(values.data(), end, static_cast<std::uint8_t>(k)) != end;
}

void Excluded::add(int k) {
  const auto v = static_cast<std::uint8_t>(k);
  std::uint8_t* end = values.data() + count;
  std::uint8_t* at = std::lower_bound(values.data(), end, v);
  if (at != end && *at == v) {
    return;
  }
  if (count == kMaxExcluded) {
    if (at == end) {
      return;
    }
    --end;
  } else {
    ++count;
  }
  std::copy_backward(at, end, end + 1);
  *at = v;
}

void Excluded::add(const Excluded& other) {
  for (std::size_t i = 0; i < other.count; ++i) {
    add(other.values[i]);
  }
}

void Excluded::remove(int k) {
  std::uint8_t* end = values.data() + count;
  std::uint8_t* at = std::find(values.data(), end, static_cast<std::uint8_t>(k));
  if (at != end) {
    std::copy(at + 1, end, at);
    values[--count] = 0;
  }
}

void Excluded::keep_common(const Excluded& other) {
  Excluded out;
  for (std::size_t i = 0; i < count; ++i) {
    if (other.contains(values[i])) {
      out.values[out.count++] = values[i];
    }
  }
  *this = out;
}

namespace {

constexpr Locs kRegs[3] = {kLocA, kLocX, kLocY};
constexpr Locs kRegMask = kLocA | kLocX | kLocY;

// The pair bit of two different registers.
std::uint8_t pair(Locs r, Locs s) {
  const Locs both = r | s;
  return both == (kLocA | kLocX) ? kSameAX : both == (kLocA | kLocY) ? kSameAY : kSameXY;
}

bool is_constant(KnownByte b) { return b >= 0 && b < 256; }

// Returns the known byte of an immediate operand, or `kUnknownByte` for
// any other operand and for an `Imm` the emitter rejects as out of range.
KnownByte imm_value(const ir::Type_operand& op, StateNames& names) {
  if (const auto* imm = as<ir::Imm>(op)) {
    return imm->value >= 0 && imm->value <= 255 ? static_cast<KnownByte>(imm->value) : kUnknownByte;
  }
  if (isa<ir::ImmLabelLow, ir::ImmLabelHigh>(op)) {
    return names.intern(op);
  }
  return kUnknownByte;
}

KnownState unreached() { return KnownState{}; }

// Orders two operands of fact locations, for the order of
// `KnownState::mem`. Two operands of the kinds `fact_loc` takes are equal
// under it if and only if they are equal, which `StateNames` searches by.
int compare_ops(const ir::Type_operand& a, const ir::Type_operand& b) {
  if (a.index() != b.index()) {
    return a.index() < b.index() ? -1 : 1;
  }
  const auto num = [](asdl::Int x, asdl::Int y) { return x < y ? -1 : x > y ? 1 : 0; };
  const auto text = [](const std::string& x, const std::string& y) {
    const int c = x.compare(y);
    return c < 0 ? -1 : c > 0 ? 1 : 0;
  };
  switch (ir::kind(a)) {
    case ir::Kind_operand::Data: {
      const auto& x = std::get<ir::Data>(a);
      const auto& y = std::get<ir::Data>(b);
      const int c = text(x.name, y.name);
      return c != 0 ? c : num(x.offset, y.offset);
    }
    case ir::Kind_operand::ZP: {
      const auto& x = std::get<ir::ZP>(a);
      const auto& y = std::get<ir::ZP>(b);
      const int c = num(x.address, y.address);
      return c != 0 ? c : num(x.offset, y.offset);
    }
    case ir::Kind_operand::Frame:
      return num(std::get<ir::Frame>(a).offset, std::get<ir::Frame>(b).offset);
    case ir::Kind_operand::Stack:
      return num(std::get<ir::Stack>(a).offset, std::get<ir::Stack>(b).offset);
    case ir::Kind_operand::Indirect:
      return num(std::get<ir::Indirect>(a).offset, std::get<ir::Indirect>(b).offset);
    case ir::Kind_operand::IndirectZp: {
      const auto& x = std::get<ir::IndirectZp>(a);
      const auto& y = std::get<ir::IndirectZp>(b);
      const int c = num(x.address, y.address);
      return c != 0 ? c : num(x.offset, y.offset);
    }
    case ir::Kind_operand::IndirectZpY:
      return num(std::get<ir::IndirectZpY>(a).address, std::get<ir::IndirectZpY>(b).address);
    case ir::Kind_operand::IndexedData: {
      const auto& x = std::get<ir::IndexedData>(a);
      const auto& y = std::get<ir::IndexedData>(b);
      int c = text(x.name, y.name);
      if (c == 0) c = num(x.offset, y.offset);
      if (c == 0 && x.index.index() != y.index.index()) {
        c = x.index.index() < y.index.index() ? -1 : 1;
      }
      return c;
    }
    default:
      return 0;
  }
}

}  // namespace

LocId StateNames::intern_loc(const MemLoc& loc) {
  const auto at = std::lower_bound(sorted_.begin(), sorted_.end(), loc, [&](LocId id, const MemLoc& l) {
    return compare_ops(locs_[id].op, l.op) < 0;
  });
  if (at != sorted_.end() && locs_[*at] == loc) {
    return *at;
  }
  if (locs_.size() > std::numeric_limits<LocId>::max()) {
    throw InternalError("KnownStateAnalysis numbers more locations than a LocId holds");
  }
  const auto id = static_cast<LocId>(locs_.size());
  locs_.push_back(loc);
  rank_.push_back(0);
  const auto first = sorted_.insert(at, id) - sorted_.begin();
  for (auto i = first; i < static_cast<std::ptrdiff_t>(sorted_.size()); ++i) {
    rank_[sorted_[i]] = static_cast<std::uint16_t>(i);
  }
  return id;
}

std::optional<LocId> StateNames::find_loc(const MemLoc& loc) const {
  const auto at = std::lower_bound(sorted_.begin(), sorted_.end(), loc, [&](LocId id, const MemLoc& l) {
    return compare_ops(locs_[id].op, l.op) < 0;
  });
  if (at != sorted_.end() && locs_[*at] == loc) {
    return *at;
  }
  return std::nullopt;
}

namespace {

// The register an access of `op` indexes by, or 0.
Locs index_reg(const ir::Type_operand& op) {
  if (const auto* d = as<ir::IndexedData>(op)) {
    return loc_of(d->index);
  }
  return isa<ir::IndirectY, ir::IndirectZpY>(op) ? kLocY : 0;
}

// Returns whether code with the effects `e` and `me` may change which
// byte `op` names, by writing its index register or a byte its address
// is read from.
bool moves(const ir::Type_operand& op, const Effects& e, const MemEffects& me,
           const KnownStateOptions& o) {
  if ((e.writes & index_reg(op)) != 0) {
    return true;
  }
  for (const MemLoc& b : address_bytes(op)) {
    for (const MemLoc& w : me.writes) {
      if (may_alias(w, b.op, *o.ctx, o.alias)) {
        return true;
      }
    }
  }
  return false;
}

// Returns whether code with the effects `e` and `me` may change the
// byte `op` names, or which byte it names.
bool may_change(const ir::Type_operand& op, const Effects& e, const MemEffects& me,
                const KnownStateOptions& o) {
  for (const MemLoc& w : me.writes) {
    if (may_alias(w, op, *o.ctx, o.alias)) {
      return true;
    }
  }
  return moves(op, e, me, o);
}

void forget(KnownState& s, Locs w) {
  for (const Locs r : kRegs) {
    if ((w & r) == 0) {
      continue;
    }
    s.reg[reg_index(r)] = kUnknownByte;
    s.reg_ne[reg_index(r)] = Excluded{};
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
  if ((w & (kLocA | kLocC)) != 0) {
    s.a_ff_if_cc = false;
  }
  for (MemFact& f : s.mem) {
    f.regs &= static_cast<Locs>(~w);
    if ((w & kLocNZ) != 0) {
      f.nz = false;
    }
    if ((w & kLocC) != 0) {
      f.carry = 0;
      f.zero_if_cc = false;
    }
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

// Takes `b` into the value `into` of bytes known to be equal, and
// returns false when the two are different constants. A constant wins
// over a symbol's byte, since both hold.
bool merge_value(KnownByte& into, KnownByte b) {
  if (b == kUnknownByte || b == into) {
    return true;
  }
  if (into == kUnknownByte || (is_constant(b) && !is_constant(into))) {
    into = b;
    return true;
  }
  return !(is_constant(b) && is_constant(into));
}

// Adds the facts about the registers that follow from the others, such
// as the value of a register equal to one of known value, or the N and
// Z of a known value. Returns false when two facts contradict each
// other.
bool settle_registers(KnownState& s) {
  for (int round = 0; round < 2; ++round) {
    for (int i = 0; i < 3; ++i) {
      for (int j = i + 1; j < 3; ++j) {
        const std::uint8_t p = pair(kRegs[i], kRegs[j]);
        KnownByte& bi = s.reg[i];
        KnownByte& bj = s.reg[j];
        if ((s.same & p) != 0) {
          s.reg_ne[i].add(s.reg_ne[j]);
          s.reg_ne[j] = s.reg_ne[i];
          if (bi == kUnknownByte) {
            bi = bj;
          } else if (bj == kUnknownByte) {
            bj = bi;
          } else if (bi != bj && is_constant(bi) && is_constant(bj)) {
            return false;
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
  // Z tests a register that N and Z reflect for 0, and a compared
  // register for `cmp_k`. Z is clear when such a register differs from
  // the value Z tests it for, and when Z is clear, each such register
  // differs from that value.
  for (int i = 0; i < 3; ++i) {
    const Excluded& ne = s.reg_ne[i];
    if ((((s.nz & kRegs[i]) != 0 && ne.contains(0)) || ((s.cmp & kRegs[i]) != 0 && ne.contains(s.cmp_k))) &&
        !set_flag(s.z, 0)) {
      return false;
    }
  }
  if (s.z == 0) {
    for (int i = 0; i < 3; ++i) {
      if ((s.nz & kRegs[i]) != 0) {
        s.reg_ne[i].add(0);
      }
      if ((s.cmp & kRegs[i]) != 0) {
        s.reg_ne[i].add(s.cmp_k);
      }
    }
  }
  for (int i = 0; i < 3; ++i) {
    const KnownByte b = s.reg[i];
    if (!is_constant(b)) {
      continue;
    }
    if ((s.nz & kRegs[i]) != 0 && !(set_flag(s.n, b >> 7) && set_flag(s.z, b == 0))) {
      return false;
    }
    if ((s.cmp & kRegs[i]) != 0 && !set_flag(s.z, b == s.cmp_k)) {
      return false;
    }
  }
  if (s.a_ff_if_cc) {
    // A holds $FF if C is clear, so C is set if A holds anything else.
    KnownByte& a = s.reg[0];
    if (s.c == 0 && !merge_value(a, 0xFF)) {
      return false;
    }
    if (((is_constant(a) && a != 0xFF) || s.reg_ne[0].contains(0xFF)) && !set_flag(s.c, 1)) {
      return false;
    }
    if (s.c == 1 || a == 0xFF) {
      s.a_ff_if_cc = false;
    }
  }
  // A register that holds a constant differs from every other constant,
  // so its set is cleared, and a set that holds the constant itself
  // makes the state unreachable.
  for (int i = 0; i < 3; ++i) {
    if (is_constant(s.reg[i])) {
      if (s.reg_ne[i].contains(s.reg[i])) {
        return false;
      }
      s.reg_ne[i] = Excluded{};
    }
  }
  return true;
}

// What is known of the value of one class of bytes in `settle_memory`.
struct ClassValue {
  KnownByte value = kUnknownByte;
  Locs regs = 0;
  bool nz = false;
  std::uint8_t carry = 0;
  bool carry_mixed = false;
  bool zero_if_cc = false;
  Excluded ne;
  std::size_t size = 0;
};

// The working space of `settle_memory`, kept from one call to the next,
// so that a settle allocates nothing once the vectors have grown.
struct SettleSpace {
  std::vector<std::size_t> parent;
  std::vector<ClassValue> values;
  std::vector<std::pair<MemFact, std::size_t>> kept;
  std::vector<std::size_t> count;
  std::vector<std::uint8_t> number;
  std::vector<std::pair<KnownByte, std::size_t>> valued;
};

// Gathers the facts about memory into classes of bytes of one value,
// gives each fact of a class everything known about the value, and
// puts the facts in their order. Returns false when two facts
// contradict each other.
bool settle_memory(KnownState& s, const StateNames& names) {
  std::vector<MemFact>& mem = s.mem;
  const std::size_t n = mem.size();
  if (n == 0) {
    return true;
  }
  thread_local SettleSpace space;
  for (MemFact& f : mem) {
    for (int i = 0; i < 3; ++i) {
      for (int j = 0; j < 3; ++j) {
        if (i != j && (f.regs & kRegs[i]) != 0 && (s.same & pair(kRegs[i], kRegs[j])) != 0) {
          f.regs |= kRegs[j];
        }
      }
    }
  }
  std::vector<std::size_t>& parent = space.parent;
  parent.resize(n);
  std::iota(parent.begin(), parent.end(), std::size_t{0});
  const auto root = [&](std::size_t i) {
    while (parent[i] != i) {
      parent[i] = parent[parent[i]];
      i = parent[i];
    }
    return i;
  };
  // A class's root is its first fact, so that the classes are settled
  // in the order of their first facts.
  const auto unite = [&](std::size_t i, std::size_t j) {
    const std::size_t ri = root(i);
    const std::size_t rj = root(j);
    parent[std::max(ri, rj)] = std::min(ri, rj);
  };
  // Two facts are in one class when they share a class number, a
  // register, or a known value. Each fact is united with the first fact
  // of its class number and the first fact of each of its registers, and
  // the facts of one value are united after a sort by value.
  std::array<std::size_t, 256> first_of_cls;
  first_of_cls.fill(n);
  std::array<std::size_t, 3> first_of_reg{n, n, n};
  std::vector<std::pair<KnownByte, std::size_t>>& valued = space.valued;
  valued.clear();
  for (std::size_t i = 0; i < n; ++i) {
    const MemFact& f = mem[i];
    if (f.cls != 0) {
      if (first_of_cls[f.cls] == n) {
        first_of_cls[f.cls] = i;
      } else {
        unite(first_of_cls[f.cls], i);
      }
    }
    for (int r = 0; r < 3; ++r) {
      if ((f.regs & kRegs[r]) != 0) {
        if (first_of_reg[r] == n) {
          first_of_reg[r] = i;
        } else {
          unite(first_of_reg[r], i);
        }
      }
    }
    if (f.value != kUnknownByte) {
      valued.emplace_back(f.value, i);
    }
  }
  std::sort(valued.begin(), valued.end());
  for (std::size_t k = 1; k < valued.size(); ++k) {
    if (valued[k].first == valued[k - 1].first) {
      unite(valued[k - 1].second, valued[k].second);
    }
  }
  std::vector<ClassValue>& values = space.values;
  values.assign(n, ClassValue{});
  for (std::size_t i = 0; i < n; ++i) {
    ClassValue& v = values[root(i)];
    const MemFact& f = mem[i];
    ++v.size;
    if (!merge_value(v.value, f.value)) {
      return false;
    }
    v.regs |= f.regs;
    v.nz = v.nz || f.nz;
    v.zero_if_cc = v.zero_if_cc || f.zero_if_cc;
    v.ne.add(f.ne);
    if (f.carry != 0) {
      if (v.carry == 0) {
        v.carry = f.carry;
      } else if (v.carry != f.carry) {
        v.carry_mixed = true;
      }
    }
  }
  for (std::size_t i = 0; i < n; ++i) {
    if (root(i) != i) {
      continue;
    }
    ClassValue& v = values[i];
    for (int r = 0; r < 3; ++r) {
      if ((v.regs & kRegs[r]) != 0 && !merge_value(v.value, s.reg[r])) {
        return false;
      }
    }
    if (v.value != kUnknownByte) {
      for (int r = 0; r < 3; ++r) {
        if (s.reg[r] == v.value) {
          v.regs |= kRegs[r];
        }
      }
    }
    for (int r = 0; r < 3; ++r) {
      if ((v.regs & kRegs[r]) == 0) {
        continue;
      }
      if (s.reg[r] == kUnknownByte || (is_constant(v.value) && !is_constant(s.reg[r]))) {
        s.reg[r] = v.value;
      }
      for (int q = r + 1; q < 3; ++q) {
        if ((v.regs & kRegs[q]) != 0) {
          s.same |= pair(kRegs[r], kRegs[q]);
        }
      }
    }
    if ((v.regs & s.nz) != 0) {
      v.nz = true;
    }
    if (v.nz) {
      s.nz |= v.regs;
    }
    for (int r = 0; r < 3; ++r) {
      if ((v.regs & kRegs[r]) != 0) {
        v.ne.add(s.reg_ne[r]);
      }
    }
    if (v.carry_mixed) {
      v.carry = 0;
    }
    if (v.zero_if_cc) {
      // The value is 0 if C is clear, so C is set if it's anything else.
      if (s.c == 0 && !merge_value(v.value, 0)) {
        return false;
      }
      if (((is_constant(v.value) && v.value != 0) || v.ne.contains(0)) && !set_flag(s.c, 1)) {
        return false;
      }
      if (s.c == 1 || v.value == 0) {
        v.zero_if_cc = false;
      }
    }
    if (is_constant(v.value)) {
      if (v.ne.contains(v.value)) {
        return false;
      }
      v.ne = Excluded{};
    } else if (v.nz) {
      // Z is clear when a byte that N and Z reflect differs from 0, and
      // the byte differs from 0 when Z is clear, as for a register in
      // `settle_registers`.
      if (v.ne.contains(0) && !set_flag(s.z, 0)) {
        return false;
      }
      if (s.z == 0) {
        v.ne.add(0);
      }
    }
    for (int r = 0; r < 3; ++r) {
      if ((v.regs & kRegs[r]) != 0) {
        s.reg_ne[r].add(v.ne);
      }
    }
    if (is_constant(v.value)) {
      if (v.nz && !(set_flag(s.n, v.value >> 7) && set_flag(s.z, v.value == 0))) {
        return false;
      }
      if (v.carry != 0 && !set_flag(s.c, v.carry == kCarryBit7 ? v.value >> 7 : v.value & 1)) {
        return false;
      }
    }
  }
  std::vector<std::pair<MemFact, std::size_t>>& kept = space.kept;
  kept.clear();
  for (std::size_t i = 0; i < n; ++i) {
    const std::size_t r = root(i);
    const ClassValue& v = values[r];
    if (v.size == 1 && v.value == kUnknownByte && v.regs == 0 && !v.nz && v.carry == 0 && !v.zero_if_cc &&
        v.ne.empty()) {
      continue;
    }
    MemFact f = mem[i];
    f.value = v.value;
    f.regs = v.regs;
    f.nz = v.nz;
    f.carry = v.carry;
    f.zero_if_cc = v.zero_if_cc;
    f.ne = v.ne;
    kept.emplace_back(f, r);
  }
  std::sort(kept.begin(), kept.end(), [&](const auto& a, const auto& b) {
    return names.rank(a.first.loc) < names.rank(b.first.loc);
  });
  if (kept.size() > kMaxMemFacts) {
    kept.resize(kMaxMemFacts);
  }
  // Classes are numbered in the order of their first facts, and a class
  // with one fact has none.
  std::vector<std::size_t>& count = space.count;
  count.assign(n, 0);
  for (const auto& [f, r] : kept) {
    ++count[r];
  }
  std::vector<std::uint8_t>& number = space.number;
  number.assign(n, 0);
  std::uint8_t next = 1;
  mem.clear();
  for (auto& [f, r] : kept) {
    if (count[r] >= 2 && number[r] == 0) {
      number[r] = next++;
    }
    f.cls = number[r];
    mem.push_back(f);
  }
  return true;
}

// Adds the facts that follow from the others. Returns the state no path
// reaches when two facts contradict each other.
KnownState settle(KnownState s, const StateNames& names) {
  if (!s.reached) {
    return s;
  }
  // A round of the memory facts can add register facts, and the
  // registers' round after it can join two classes.
  for (int round = 0; round < 2; ++round) {
    if (!settle_registers(s) || !settle_memory(s, names)) {
      return unreached();
    }
  }
  if (!settle_registers(s)) {
    return unreached();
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

// Returns the fact of `s` at `loc`, adding an empty one when there is
// none. The facts are out of order until `settle`.
MemFact& fact_at(KnownState& s, LocId loc) {
  for (MemFact& f : s.mem) {
    if (f.loc == loc) {
      return f;
    }
  }
  s.mem.push_back(MemFact{.loc = loc});
  return s.mem.back();
}

const MemFact* fact_in(const KnownState& s, LocId loc) {
  for (const MemFact& f : s.mem) {
    if (f.loc == loc) {
      return &f;
    }
  }
  return nullptr;
}

// Adds what the code of a `Mov` writes, given the state `s` before it
// and the effects `e` of its code.
void add_mov(KnownState& out, const ir::Mov& m, const Effects& e, const KnownState& s,
             StateNames& names) {
  if (m.src == m.dst) {
    return;
  }
  const Locs d = loc_of(m.dst);
  const Locs from = loc_of(m.src);
  const KnownByte imm = imm_value(m.src, names);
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

// Returns whether `op` names a byte of a pseudo, of the frame or the
// soft stack, or of a zero-page slot, which hold the program's automatic
// objects and the compiler's temporaries and are never a device's
// register.
bool compiler_owned(const ir::Type_operand& op) {
  if (isa<ir::Pseudo, ir::Frame, ir::Stack>(op)) {
    return true;
  }
  const auto* d = as<ir::Data>(op);
  return d != nullptr && !slot_owner_prefix(d->name).empty();
}

// Returns whether `options.plain` lists the byte `op` names.
bool plain(const ir::Type_operand& op, const KnownStateOptions& options) {
  if (options.plain == nullptr) {
    return false;
  }
  const std::optional<MemLoc> loc = fact_loc(op);
  return loc && std::find(options.plain->begin(), options.plain->end(), *loc) != options.plain->end();
}

// Forgets the facts about every byte that the volatile `m` may reach
// through an operand that names no byte of `options.plain`.
void forget_volatile(KnownState& s, const ir::Mov& m, const StateNames& names,
                     const KnownStateOptions& options) {
  for (const ir::Type_operand* op : {&m.src, &m.dst}) {
    if (!plain(*op, options)) {
      std::erase_if(s.mem, [&](const MemFact& f) {
        return may_alias(names.loc(f.loc), *op, *options.ctx, options.alias);
      });
    }
  }
}

// Adds what the code of a `Mov` writes to memory or loads from it, after
// the facts it may change are gone from `out`. For a volatile `Mov`,
// `forget_volatile` then takes away the facts about the bytes the
// access may reach.
void add_mov_memory(KnownState& out, const ir::Mov& m, const Effects& e, const MemEffects& me,
                    StateNames& names, const KnownStateOptions& o) {
  if (m.src == m.dst) {
    return;
  }
  const Locs d = loc_of(m.dst);
  const Locs from = loc_of(m.src);
  const bool immediate = isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh>(m.src);
  const std::optional<MemLoc> src_loc = fact_loc(m.src);
  // A load into a register, `LDA m`, or the load of a memory-to-memory
  // move, `LDA m; STA n`, leaves the register holding the byte.
  const Locs loaded = d != 0 ? d : (src_loc && (e.writes & kLocA) != 0 ? kLocA : 0);
  if (src_loc && loaded != 0 && !may_change(m.src, e, me, o)) {
    fact_at(out, names.intern_loc(*src_loc)).regs |= loaded;
  }
  if (d != 0) {
    return;
  }
  const std::optional<MemLoc> dst_loc = fact_loc(m.dst);
  if (!dst_loc || moves(m.dst, e, me, o)) {
    return;
  }
  // The registers that hold the stored value after the code.
  Locs carriers = 0;
  if (immediate || src_loc) {
    carriers = e.writes & kLocA;
  } else if (from != 0) {
    carriers = static_cast<Locs>((from & ~e.writes) | (from != kLocA ? (e.writes & kLocA) : 0));
  }
  MemFact& f = fact_at(out, names.intern_loc(*dst_loc));
  f.regs |= carriers;
  if (immediate) {
    f.value = imm_value(m.src, names);
  }
}

// Returns the operand of the byte after the one `op` names, for the
// second byte of a `LoadAddress`, or none.
std::optional<ir::Type_operand> next_byte(const ir::Type_operand& op) {
  switch (ir::kind(op)) {
    case ir::Kind_operand::Data: {
      const auto& d = std::get<ir::Data>(op);
      return ir::Data{.name = d.name, .offset = d.offset + 1};
    }
    case ir::Kind_operand::ZP: {
      const auto& z = std::get<ir::ZP>(op);
      return ir::ZP{.address = z.address, .offset = z.offset + 1};
    }
    case ir::Kind_operand::Frame:
      return ir::Frame{.offset = std::get<ir::Frame>(op).offset + 1};
    case ir::Kind_operand::Stack:
      return ir::Stack{.offset = std::get<ir::Stack>(op).offset + 1};
    default:
      return std::nullopt;
  }
}

// `LDA #<(name+off); STA lo; LDA #>(name+off); STA hi`.
void add_load_address(KnownState& out, const ir::LoadAddress& l, const Effects& e,
                      const MemEffects& me, StateNames& names, const KnownStateOptions& o) {
  const auto* src = as<ir::Data>(l.src);
  if (src == nullptr) {
    return;
  }
  const KnownByte lo = names.intern(ir::ImmLabelLow{.name = src->name, .offset = src->offset});
  const KnownByte hi = names.intern(ir::ImmLabelHigh{.name = src->name, .offset = src->offset});
  set_reg(out, kLocA, hi);
  const std::optional<ir::Type_operand> dst_hi = next_byte(l.dst);
  if (!dst_hi) {
    return;
  }
  const std::optional<MemLoc> lo_loc = fact_loc(l.dst);
  const std::optional<MemLoc> hi_loc = fact_loc(*dst_hi);
  if (!lo_loc || !hi_loc || moves(l.dst, e, me, o) || moves(*dst_hi, e, me, o)) {
    return;
  }
  // The store of the high byte comes after that of the low byte, so the
  // low byte keeps its value unless the two are one byte.
  if (!(*lo_loc == *hi_loc) && !may_alias(*hi_loc, l.dst, *o.ctx, o.alias)) {
    fact_at(out, names.intern_loc(*lo_loc)).value = lo;
  }
  MemFact& f = fact_at(out, names.intern_loc(*hi_loc));
  f.value = hi;
  f.regs |= kLocA;
}

std::optional<int> imm_byte(const ir::Type_operand& op) {
  if (const auto* imm = as<ir::Imm>(op); imm != nullptr && imm->value >= 0 && imm->value <= 255) {
    return static_cast<int>(imm->value);
  }
  return std::nullopt;
}

// Returns the constant byte that the operand `op` of an ALU instruction
// reads in the state `s` before it: an immediate's, or that of a byte of
// memory that a fact of `s` gives as a constant.
std::optional<int> operand_byte(const ir::Type_operand& op, const KnownState& s,
                                const StateNames& names) {
  if (const std::optional<int> k = imm_byte(op)) {
    return k;
  }
  if (const MemFact* f = find_fact(s, op, names); f != nullptr && f->value >= 0 && f->value <= 255) {
    return static_cast<int>(f->value);
  }
  return std::nullopt;
}

// Adds the result of `ADC k` (or `SBC k`) when A, C, and the operand
// are known.
void add_arith(KnownState& out, const ir::Type_operand& src, bool subtract, const KnownState& s,
               const StateNames& names) {
  const std::optional<int> k = operand_byte(src, s, names);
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
               const KnownState& s, const StateNames& names) {
  const std::optional<int> k = operand_byte(src, s, names);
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

// Returns the result of a shift or rotate of `v`, and its carry out,
// when the carry in `c` is known or not needed.
std::optional<std::pair<int, int>> shifted_value(int v, ir::Kind_instruction kind, int c) {
  using K = ir::Kind_instruction;
  const bool rotate = kind == K::RotateLeft || kind == K::RotateRight;
  if (rotate && c < 0) {
    return std::nullopt;
  }
  const int in = rotate ? c : 0;
  if (kind == K::ArithmeticShiftLeft || kind == K::RotateLeft) {
    return std::pair{((v << 1) | in) & 0xFF, v >> 7};
  }
  return std::pair{(v >> 1) | (in << 7), v & 1};
}

void add_shift(KnownState& out, const ir::Type_operand& dst, ir::Kind_instruction kind,
               const KnownState& s, const Effects& e, const MemEffects& me,
               StateNames& names, const KnownStateOptions& o) {
  using K = ir::Kind_instruction;
  if (loc_of(dst) == kLocA) {
    if (const std::optional<int> a = constant_of(s, kLocA)) {
      if (const auto r = shifted_value(*a, kind, s.c)) {
        set_reg(out, kLocA, r->first);
        out.c = static_cast<std::int8_t>(r->second);
      }
    }
    // C holds a bit of the value A held, which the bytes of A's class
    // still hold.
    const std::uint8_t bit =
        kind == K::ArithmeticShiftLeft || kind == K::RotateLeft ? kCarryBit7 : kCarryBit0;
    for (const MemFact& g : s.mem) {
      if ((g.regs & kLocA) != 0) {
        for (MemFact& f : out.mem) {
          if (f.loc == g.loc) {
            f.carry = bit;
          }
        }
      }
    }
    return;
  }
  if (o.ctx == nullptr) {
    return;
  }
  const std::optional<MemLoc> loc = fact_loc(dst);
  if (!loc || moves(dst, e, me, o)) {
    return;
  }
  const LocId id = names.intern_loc(*loc);
  MemFact& f = fact_at(out, id);
  // A shift of a `Frame` or `Stack` byte goes through A, and the `LDY`
  // of the store sets N and Z after it.
  f.nz = !isa<ir::Frame, ir::Stack>(dst);
  const MemFact* old = fact_in(s, id);
  if (old != nullptr && is_constant(old->value)) {
    if (const auto r = shifted_value(old->value, kind, s.c)) {
      f.value = static_cast<KnownByte>(r->first);
      out.c = static_cast<std::int8_t>(r->second);
    }
  }
}

void add_step(KnownState& out, const ir::Type_operand& dst, int by, const KnownState& s,
              const Effects& e, const MemEffects& me, StateNames& names,
              const KnownStateOptions& o) {
  const Locs r = loc_of(dst);
  if (r == kLocX || r == kLocY) {
    if (const std::optional<int> v = constant_of(s, r)) {
      set_reg(out, r, *v + by);
    }
    return;
  }
  if (r != 0 || o.ctx == nullptr) {
    return;
  }
  const std::optional<MemLoc> loc = fact_loc(dst);
  if (!loc || moves(dst, e, me, o)) {
    return;
  }
  const LocId id = names.intern_loc(*loc);
  MemFact& f = fact_at(out, id);
  f.nz = true;
  const MemFact* old = fact_in(s, id);
  if (old != nullptr && is_constant(old->value)) {
    f.value = static_cast<KnownByte>((old->value + by) & 0xFF);
  }
}

void add_compare(KnownState& out, const ir::Compare& c, const KnownState& s,
                 const StateNames& names) {
  const Locs r = loc_of(c.left);
  const std::optional<int> k = operand_byte(c.right, s, names);
  if (r == 0 || !k) {
    return;
  }
  out.cmp = r;
  out.cmp_k = static_cast<std::uint8_t>(*k);
  if (const std::optional<int> v = constant_of(s, r)) {
    out.c = static_cast<std::int8_t>(*v >= *k);
    out.n = static_cast<std::int8_t>(((*v - *k) & 0x80) != 0);
  }
}

// Forgets every fact about a byte that code with the effects `e` and
// `me` may write, or whose address it may change.
void forget_memory(KnownState& out, const Effects& e, const MemEffects& me,
                   const StateNames& names, const KnownStateOptions& o) {
  if (me.writes.empty()) {
    // With no memory written, a fact goes only when the code writes the
    // register that the fact's operand indexes by, which moves the
    // operand to another byte.
    std::erase_if(out.mem, [&](const MemFact& f) { return (e.writes & index_reg(names.loc(f.loc).op)) != 0; });
    return;
  }
  // The address of every `Frame` byte comes from FP, of every `Stack`
  // byte from SSP, and of every `Indirect` or `IndirectY` byte from DPTR.
  // Whether the writes reach each of those three pointers is worked out
  // once, at the first fact whose operand uses it, and -1 marks a pointer
  // not yet worked out.
  std::array<std::int8_t, 3> pointer_written{-1, -1, -1};
  const auto moved = [&](const ir::Type_operand& op) {
    const int k = isa<ir::Frame>(op) ? 0 : isa<ir::Stack>(op) ? 1 : isa<ir::Indirect, ir::IndirectY>(op) ? 2 : -1;
    if (k < 0) {
      return moves(op, e, me, o);
    }
    if ((e.writes & index_reg(op)) != 0) {
      return true;
    }
    if (pointer_written[k] < 0) {
      pointer_written[k] = moves(op, Effects{}, me, o) ? 1 : 0;
    }
    return pointer_written[k] == 1;
  };
  std::erase_if(out.mem, [&](const MemFact& f) {
    const ir::Type_operand& op = names.loc(f.loc).op;
    return std::any_of(me.writes.begin(), me.writes.end(),
                       [&](const MemLoc& w) { return may_alias(w, op, *o.ctx, o.alias); }) ||
           moved(op);
  });
}

}  // namespace

std::optional<MemLoc> fact_loc(const ir::Type_operand& op) {
  if (!isa<ir::Data, ir::ZP, ir::Frame, ir::Stack, ir::Indirect, ir::IndirectY, ir::IndirectZp,
           ir::IndirectZpY, ir::IndexedData>(op)) {
    return std::nullopt;
  }
  return operand_loc(op);
}

const MemFact* find_fact(const KnownState& s, const ir::Type_operand& op,
                         const StateNames& names) {
  if (!s.reached || s.mem.empty()) {
    return nullptr;
  }
  const std::optional<MemLoc> loc = fact_loc(op);
  if (!loc) {
    return nullptr;
  }
  const std::optional<LocId> id = names.find_loc(*loc);
  return id ? fact_in(s, *id) : nullptr;
}

KnownState entry_state() { return KnownState{.reached = true}; }

KnownState transfer(const ir::Type_instruction& instr, const KnownState& s, StateNames& names,
                    const KnownStateOptions& options) {
  const MemEffects me = options.ctx != nullptr ? memory_effects(instr) : MemEffects{};
  return transfer(instr, effects(instr), me, s, names, options);
}

KnownState transfer(const ir::Type_instruction& instr, const Effects& e, const MemEffects& me,
                    const KnownState& s, StateNames& names, const KnownStateOptions& options) {
  if (!s.reached) {
    return s;
  }
  if (e.reads == kLocAll) {
    // A form the emitter rejects.
    return entry_state();
  }
  KnownState out = s;
  forget(out, e.writes);
  if (options.ctx == nullptr) {
    out.mem.clear();
  } else {
    forget_memory(out, e, me, names, options);
  }
  if ((e.writes & kLocNZ) != 0) {
    out.nz = e.nz;
  }
  using K = ir::Kind_instruction;
  const K kind = ir::kind(instr);
  switch (kind) {
    case K::Mov: {
      const auto& m = std::get<ir::Mov>(instr);
      if (options.ctx == nullptr) {
        add_mov(out, m, e, s, names);
        break;
      }
      if (!m.is_volatile) {
        add_mov(out, m, e, s, names);
        add_mov_memory(out, m, e, me, names, options);
        break;
      }
      // The facts about the bytes the access may reach go before the
      // move, so that the byte it reads has a value no fact gives, and
      // after it, since the byte can change again.
      KnownState fresh = s;
      forget_volatile(fresh, m, names, options);
      forget_volatile(out, m, names, options);
      add_mov(out, m, e, fresh, names);
      add_mov_memory(out, m, e, me, names, options);
      forget_volatile(out, m, names, options);
      break;
    }
    case K::LoadAddress:
      if (options.ctx != nullptr) {
        add_load_address(out, std::get<ir::LoadAddress>(instr), e, me, names, options);
      } else if (const auto* src = as<ir::Data>(std::get<ir::LoadAddress>(instr).src)) {
        set_reg(out, kLocA, names.intern(ir::ImmLabelHigh{.name = src->name, .offset = src->offset}));
      }
      break;
    case K::Add:
      add_arith(out, std::get<ir::Add>(instr).src, false, s, names);
      break;
    case K::Sub:
      add_arith(out, std::get<ir::Sub>(instr).src, true, s, names);
      if (imm_byte(std::get<ir::Sub>(instr).src) == 0) {
        // `SBC #0` clears C only when C was clear and A held 0, and A then
        // holds $FF.
        out.a_ff_if_cc = true;
        for (const MemFact& g : s.mem) {
          if ((g.regs & kLocA) != 0) {
            fact_at(out, g.loc).zero_if_cc = true;
          }
        }
      }
      break;
    case K::And: {
      const auto& a = std::get<ir::And>(instr);
      add_logic(out, loc_of(a.dst), a.src, kind, s, names);
      break;
    }
    case K::Or: {
      const auto& o = std::get<ir::Or>(instr);
      add_logic(out, loc_of(o.dst), o.src, kind, s, names);
      break;
    }
    case K::Xor: {
      const auto& x = std::get<ir::Xor>(instr);
      add_logic(out, loc_of(x.dst), loc_of(x.src1) == kLocA ? x.src2 : x.src1, kind, s, names);
      break;
    }
    case K::Compare:
      add_compare(out, std::get<ir::Compare>(instr), s, names);
      break;
    case K::Inc:
      add_step(out, std::get<ir::Inc>(instr).dst, 1, s, e, me, names, options);
      break;
    case K::Dec:
      add_step(out, std::get<ir::Dec>(instr).dst, -1, s, e, me, names, options);
      break;
    case K::ArithmeticShiftLeft:
      add_shift(out, std::get<ir::ArithmeticShiftLeft>(instr).dst, kind, s, e, me, names, options);
      break;
    case K::LogicalShiftRight:
      add_shift(out, std::get<ir::LogicalShiftRight>(instr).dst, kind, s, e, me, names, options);
      break;
    case K::RotateLeft:
      add_shift(out, std::get<ir::RotateLeft>(instr).dst, kind, s, e, me, names, options);
      break;
    case K::RotateRight:
      add_shift(out, std::get<ir::RotateRight>(instr).dst, kind, s, e, me, names, options);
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
  return settle(std::move(out), names);
}

KnownState refine(const KnownState& s, const ir::Type_condition& cond, bool taken,
                  const StateNames& names) {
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
    // So does every byte N and Z came from.
    for (MemFact& f : out.mem) {
      if (f.nz) {
        if (is_constant(f.value) && f.value != 0) {
          return unreached();
        }
        f.value = 0;
      }
    }
  }
  return settle(std::move(out), names);
}

namespace {

// Returns the constants a byte differs from on both ways into a join,
// where it holds `a` and differs from `a_ne` on one way, and holds `b`
// and differs from `b_ne` on the other. A constant differs from every
// other constant.
Excluded join_ne(KnownByte a, const Excluded& a_ne, KnownByte b, const Excluded& b_ne) {
  if (is_constant(a) && is_constant(b)) {
    return Excluded{};
  }
  Excluded out = is_constant(a) ? b_ne : a_ne;
  if (is_constant(a) || is_constant(b)) {
    out.remove(is_constant(a) ? a : b);
  } else {
    out.keep_common(b_ne);
  }
  return out;
}

}  // namespace

KnownState join(const KnownState& s, const KnownState& t, const StateNames& names) {
  if (!s.reached) {
    return t;
  }
  if (!t.reached) {
    return s;
  }
  KnownState out = entry_state();
  for (int i = 0; i < 3; ++i) {
    out.reg[i] = s.reg[i] == t.reg[i] ? s.reg[i] : kUnknownByte;
    out.reg_ne[i] = join_ne(s.reg[i], s.reg_ne[i], t.reg[i], t.reg_ne[i]);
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
  out.a_ff_if_cc = s.a_ff_if_cc && t.a_ff_if_cc;
  // Both lists are in the order of their locations. Two bytes are of one
  // class in the join when they are of one class in both states.
  std::vector<std::pair<std::uint8_t, std::uint8_t>> classes;
  std::size_t j = 0;
  for (const MemFact& f : s.mem) {
    while (j < t.mem.size() && names.rank(t.mem[j].loc) < names.rank(f.loc)) {
      ++j;
    }
    if (j == t.mem.size() || !(t.mem[j].loc == f.loc)) {
      continue;
    }
    const MemFact& g = t.mem[j];
    MemFact h{.loc = f.loc};
    h.value = f.value == g.value ? f.value : kUnknownByte;
    h.regs = f.regs & g.regs;
    h.nz = f.nz && g.nz;
    h.carry = f.carry == g.carry ? f.carry : 0;
    h.zero_if_cc = f.zero_if_cc && g.zero_if_cc;
    h.ne = join_ne(f.value, f.ne, g.value, g.ne);
    if (f.cls != 0 && g.cls != 0) {
      const std::pair<std::uint8_t, std::uint8_t> key{f.cls, g.cls};
      auto it = std::find(classes.begin(), classes.end(), key);
      if (it == classes.end()) {
        classes.push_back(key);
        it = classes.end() - 1;
      }
      h.cls = static_cast<std::uint8_t>(it - classes.begin() + 1);
    }
    out.mem.push_back(h);
  }
  return settle(std::move(out), names);
}

KnownStateAnalysis::KnownStateAnalysis(Instrs instrs, KnownStateOptions options)
    : instrs_(instrs), options_(options), before_(instrs.size()) {
  const std::size_t n = instrs.size();
  effects_.reserve(n);
  memory_.resize(n);
  for (std::size_t i = 0; i < n; ++i) {
    effects_.push_back(effects(instrs[i]));
    if (options_.ctx != nullptr) {
      memory_[i] = memory_effects(instrs[i]);
    }
  }
  const bool any_volatile = std::any_of(instrs.begin(), instrs.end(), [](const ir::Type_instruction& ins) {
    const auto* m = as<ir::Mov>(ins);
    return m != nullptr && m->is_volatile;
  });
  if (options_.ctx != nullptr && options_.plain == nullptr && any_volatile) {
    auto plain = std::make_shared<std::vector<MemLoc>>();
    for (std::size_t i = 0; i < n; ++i) {
      if (const auto* m = as<ir::Mov>(instrs[i]); m != nullptr && m->is_volatile) {
        continue;
      }
      for (const auto* locs : {&memory_[i].reads, &memory_[i].writes}) {
        for (const MemLoc& l : *locs) {
          if (l.kind != MemLoc::Kind::kOperand || !compiler_owned(l.op)) {
            continue;
          }
          if (const std::optional<MemLoc> loc = fact_loc(l.op);
              loc && std::find(plain->begin(), plain->end(), *loc) == plain->end()) {
            plain->push_back(*loc);
          }
        }
      }
    }
    plain_ = std::move(plain);
    options_.plain = plain_.get();
  }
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
  // holds, so the state at each label holds on every way into it. The
  // sweeps stop at a limit all the same, and the labels then start with
  // nothing known, which holds on every way into them.
  constexpr int kMaxSweeps = 64;
  bool changed = true;
  for (int sweep = 0; changed; ++sweep) {
    changed = false;
    if (sweep == kMaxSweeps) {
      for (std::size_t i = 0; i < n; ++i) {
        if (isa<ir::Label>(instrs[i])) {
          into[i] = entry_state();
        }
      }
    }
    const auto send = [&](long to, const KnownState& s) {
      if (to < 0) {
        return;
      }
      KnownState joined = join(into[to], s, names_);
      if (joined != into[to]) {
        into[to] = std::move(joined);
        changed = true;
      }
    };
    KnownState cur = entry_state();
    for (std::size_t i = 0; i < n; ++i) {
      const auto& ins = instrs[i];
      if (isa<ir::Label>(ins)) {
        cur = join(cur, into[i], names_);
      }
      before_[i] = cur;
      if (const auto* b = as<ir::Branch>(ins)) {
        send(target[i], refine(cur, b->cond, true, names_));
        cur = refine(cur, b->cond, false, names_);
      } else if (isa<ir::Jump>(ins)) {
        send(target[i], cur);
        cur = unreached();
      } else if (isa<ir::Return, ir::Ret, ir::JumpTable, ir::JumpIndirect>(ins)) {
        cur = unreached();
      } else {
        cur = transfer(ins, effects_[i], memory_[i], cur, names_, options_);
      }
    }
    if (sweep >= kMaxSweeps) {
      break;
    }
  }
}

KnownState KnownStateAnalysis::after(std::size_t i) const {
  const auto& ins = instrs_[i];
  const KnownState& s = before_.at(i);
  if (const auto* b = as<ir::Branch>(ins)) {
    return refine(s, b->cond, false, names_);
  }
  if (isa<ir::Jump, ir::Return, ir::Ret, ir::JumpTable, ir::JumpIndirect>(ins)) {
    return unreached();
  }
  return transfer(ins, effects_[i], memory_[i], s, names_, options_);
}

KnownState KnownStateAnalysis::taken(std::size_t i) const {
  const auto& ins = instrs_[i];
  if (const auto* b = as<ir::Branch>(ins)) {
    return refine(before_.at(i), b->cond, true, names_);
  }
  return before_.at(i);
}

KnownState KnownStateAnalysis::step(const ir::Type_instruction& instr, const KnownState& s) const {
  return transfer(instr, s, names_, options_);
}

KnownState KnownStateAnalysis::step_at(std::size_t i, const KnownState& s) const {
  return transfer(instrs_[i], effects_[i], memory_[i], s, names_, options_);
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
    return names_.operand(b);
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
    return b != kUnknownByte && b == names_.find(op);
  }
  const MemFact* f = find_fact(s, op, names_);
  return f != nullptr && (f->regs & reg) != 0;
}

std::optional<ir::Type_operand> KnownStateAnalysis::mem_value(const KnownState& s,
                                                              const ir::Type_operand& byte) const {
  const MemFact* f = find_fact(s, byte, names_);
  if (f == nullptr || f->value == kUnknownByte) {
    return std::nullopt;
  }
  if (is_constant(f->value)) {
    return ir::Imm{.value = f->value};
  }
  return names_.operand(f->value);
}

bool KnownStateAnalysis::mem_holds(const KnownState& s, const ir::Type_operand& byte,
                                   const ir::Type_operand& op) const {
  const MemFact* f = find_fact(s, byte, names_);
  if (f == nullptr) {
    return false;
  }
  if (const Locs r = loc_of(op); r != 0) {
    return (f->regs & r) != 0;
  }
  if (const std::optional<int> k = imm_byte(op)) {
    return f->value == *k;
  }
  if (isa<ir::ImmLabelLow, ir::ImmLabelHigh>(op)) {
    return f->value != kUnknownByte && f->value == names_.find(op);
  }
  const MemFact* g = find_fact(s, op, names_);
  if (g == nullptr) {
    return false;
  }
  return g == f || (f->cls != 0 && f->cls == g->cls);
}

std::vector<ir::Type_operand> KnownStateAnalysis::same_bytes(const KnownState& s,
                                                             const ir::Type_operand& byte) const {
  std::vector<ir::Type_operand> out;
  const MemFact* f = find_fact(s, byte, names_);
  if (f == nullptr || f->cls == 0) {
    return out;
  }
  for (const MemFact& g : s.mem) {
    if (&g != f && g.cls == f->cls) {
      out.push_back(names_.loc(g.loc).op);
    }
  }
  return out;
}

bool KnownStateAnalysis::nz_from(const KnownState& s, const ir::Type_operand& byte) const {
  const MemFact* f = find_fact(s, byte, names_);
  return f != nullptr && f->nz;
}

std::uint8_t KnownStateAnalysis::carry_bit(const KnownState& s, const ir::Type_operand& byte) const {
  const MemFact* f = find_fact(s, byte, names_);
  return f != nullptr ? f->carry : 0;
}

}  // namespace c6502::passes
