#include "symbolic_6502.h"

#include <algorithm>
#include <climits>
#include <format>

namespace c6502::symbolic {

namespace {

thread_local Bdd* current = nullptr;

// The variables any bit of `w` depends on, in order.
std::vector<int> support_of(const Word& w) {
  std::vector<bool> seen(bdd().var_count());
  for (const Node n : w.b) {
    bdd().support(n, seen);
  }
  std::vector<int> out;
  for (int v = 0; v < static_cast<int>(seen.size()); ++v) {
    if (seen[v]) out.push_back(v);
  }
  return out;
}

Node constant(bool v) { return v ? kTrue : kFalse; }

}  // namespace

Bdd& bdd() { return *current; }

Bdd::Bdd() {
  nodes_.push_back({INT_MAX, kFalse, kFalse});
  nodes_.push_back({INT_MAX, kTrue, kTrue});
}

std::size_t Bdd::Table::index(const Key& k) const {
  const std::size_t h = (static_cast<std::size_t>(k.a) * 0x9E3779B97F4A7C15u) ^
                        (static_cast<std::size_t>(k.b) * 0xC2B2AE3D27D4EB4Fu) ^
                        (static_cast<std::size_t>(k.c) * 0x165667B19E3779F9u);
  return (h ^ (h >> 29)) & (slots_.size() - 1);
}

Node Bdd::Table::find(const Key& k) const {
  for (std::size_t i = index(k);; i = (i + 1) & (slots_.size() - 1)) {
    const Slot& s = slots_[i];
    if (s.key.a == -1) return -1;
    if (s.key == k) return s.node;
  }
}

void Bdd::Table::insert(const Key& k, Node n) {
  if (2 * (count_ + 1) > slots_.size()) {
    // Keep the table at most half full, so that a probe stays short.
    std::vector<Slot> old(slots_.size() * 2);
    old.swap(slots_);
    count_ = 0;
    for (const Slot& s : old) {
      if (s.key.a != -1) insert(s.key, s.node);
    }
  }
  std::size_t i = index(k);
  while (slots_[i].key.a != -1) i = (i + 1) & (slots_.size() - 1);
  slots_[i] = {k, n};
  ++count_;
}

Node Bdd::new_var() { return make(vars_++, kFalse, kTrue); }

Node Bdd::make(int var, Node lo, Node hi) {
  if (lo == hi) return lo;
  const Key key{var, lo, hi};
  if (const Node found = unique_.find(key); found >= 0) return found;
  const Node n = static_cast<Node>(nodes_.size());
  nodes_.push_back({var, lo, hi});
  unique_.insert(key, n);
  return n;
}

Node Bdd::cofactor(Node f, int var, bool value) const {
  const Entry& e = nodes_[f];
  if (e.var != var) return f;
  return value ? e.hi : e.lo;
}

Node Bdd::ite(Node f, Node g, Node h) {
  if (f == kTrue) return g;
  if (f == kFalse) return h;
  if (g == h) return g;
  if (g == kTrue && h == kFalse) return f;
  const Key key{f, g, h};
  if (const Node found = ite_cache_.find(key); found >= 0) return found;
  const int v = std::min({nodes_[f].var, nodes_[g].var, nodes_[h].var});
  const Node f0 = cofactor(f, v, false);
  const Node g0 = cofactor(g, v, false);
  const Node h0 = cofactor(h, v, false);
  const Node f1 = cofactor(f, v, true);
  const Node g1 = cofactor(g, v, true);
  const Node h1 = cofactor(h, v, true);
  const Node lo = ite(f0, g0, h0);
  const Node hi = ite(f1, g1, h1);
  const Node r = make(v, lo, hi);
  ite_cache_.insert(key, r);
  return r;
}

Node Bdd::restrict(Node f, const std::vector<std::int8_t>& values, std::unordered_map<Node, Node>& memo) {
  if (f == kFalse || f == kTrue) return f;
  const int v = nodes_[f].var;
  // No variable at or below `v` in the order is set.
  if (v >= static_cast<int>(values.size())) return f;
  if (const auto it = memo.find(f); it != memo.end()) return it->second;
  const Node lo = nodes_[f].lo;
  const Node hi = nodes_[f].hi;
  Node r;
  if (values[v] < 0) {
    const Node rlo = restrict(lo, values, memo);
    const Node rhi = restrict(hi, values, memo);
    r = make(v, rlo, rhi);
  } else {
    r = restrict(values[v] != 0 ? hi : lo, values, memo);
  }
  memo.emplace(f, r);
  return r;
}

void Bdd::support(Node f, std::vector<bool>& out) const {
  std::vector<Node> stack = {f};
  std::vector<bool> visited(nodes_.size());
  while (!stack.empty()) {
    const Node n = stack.back();
    stack.pop_back();
    if (n == kFalse || n == kTrue || visited[n]) continue;
    visited[n] = true;
    out[nodes_[n].var] = true;
    stack.push_back(nodes_[n].lo);
    stack.push_back(nodes_[n].hi);
  }
}

bool Bdd::value(Node f, const std::vector<bool>& vars) const {
  while (f != kFalse && f != kTrue) {
    f = vars[nodes_[f].var] ? nodes_[f].hi : nodes_[f].lo;
  }
  return f == kTrue;
}

Byte::Byte(int value) {
  for (int i = 0; i < 8; ++i) b[i] = constant(((value >> i) & 1) != 0);
}

Byte::Byte(const Word& w) { std::copy_n(w.b.begin(), 8, b.begin()); }

Byte& Byte::operator&=(const Word& w) {
  for (int i = 0; i < 8; ++i) b[i] = bdd().and_(b[i], w.b[i]);
  return *this;
}

Byte& Byte::operator|=(const Word& w) {
  for (int i = 0; i < 8; ++i) b[i] = bdd().or_(b[i], w.b[i]);
  return *this;
}

Byte& Byte::operator^=(const Word& w) {
  for (int i = 0; i < 8; ++i) b[i] = bdd().xor_(b[i], w.b[i]);
  return *this;
}

Word::Word(int value) {
  for (int i = 0; i < 16; ++i) b[i] = constant(((value >> i) & 1) != 0);
}

Word::Word(const Byte& byte) {
  std::copy(byte.b.begin(), byte.b.end(), b.begin());
  std::fill(b.begin() + 8, b.end(), kFalse);
}

bool Word::known(std::uint16_t& value) const {
  value = 0;
  for (int i = 0; i < 16; ++i) {
    if (b[i] == kTrue) {
      value = static_cast<std::uint16_t>(value | (1 << i));
    } else if (b[i] != kFalse) {
      return false;
    }
  }
  return true;
}

namespace {

// Returns `l + r + carry`, cut to 16 bits.
Word add(const Word& l, const Word& r, Node carry) {
  Bdd& d = bdd();
  Word out(0);
  for (int i = 0; i < 16; ++i) {
    const Node half = d.xor_(l.b[i], r.b[i]);
    out.b[i] = d.xor_(half, carry);
    carry = d.or_(d.and_(l.b[i], r.b[i]), d.and_(carry, half));
  }
  return out;
}

// Returns whether `l < r` as unsigned values: the borrow out of `l - r`.
Bit below(const Word& l, const Word& r) {
  Bdd& d = bdd();
  Node borrow = kFalse;
  for (int i = 0; i < 16; ++i) {
    const Node differ = d.xor_(l.b[i], r.b[i]);
    borrow = d.or_(d.and_(d.not_(l.b[i]), r.b[i]), d.and_(d.not_(differ), borrow));
  }
  return Bit{borrow};
}

template <class F>
Word bitwise(const Word& l, const Word& r, F f) {
  Word out(0);
  for (int i = 0; i < 16; ++i) out.b[i] = f(l.b[i], r.b[i]);
  return out;
}

}  // namespace

Word operator+(const Word& l, const Word& r) { return add(l, r, kFalse); }
Word operator-(const Word& l, const Word& r) { return add(l, ~r, kTrue); }
Word operator&(const Word& l, const Word& r) {
  return bitwise(l, r, [](Node x, Node y) { return bdd().and_(x, y); });
}
Word operator|(const Word& l, const Word& r) {
  return bitwise(l, r, [](Node x, Node y) { return bdd().or_(x, y); });
}
Word operator^(const Word& l, const Word& r) {
  return bitwise(l, r, [](Node x, Node y) { return bdd().xor_(x, y); });
}

Word operator~(const Word& w) {
  Word out(0);
  for (int i = 0; i < 16; ++i) out.b[i] = bdd().not_(w.b[i]);
  return out;
}

Word operator<<(const Word& w, int k) {
  Word out(0);
  for (int i = k; i < 16; ++i) out.b[i] = w.b[i - k];
  return out;
}

Word operator>>(const Word& w, int k) {
  Word out(0);
  for (int i = 0; i + k < 16; ++i) out.b[i] = w.b[i + k];
  return out;
}

Bit operator==(const Word& l, const Word& r) {
  Bdd& d = bdd();
  Node same = kTrue;
  for (int i = 0; i < 16; ++i) same = d.and_(same, d.not_(d.xor_(l.b[i], r.b[i])));
  return Bit{same};
}

Bit operator!=(const Word& l, const Word& r) { return Bit{bdd().not_((l == r).n)}; }
Bit operator<(const Word& l, const Word& r) { return below(l, r); }
Bit operator>(const Word& l, const Word& r) { return below(r, l); }
Bit operator<=(const Word& l, const Word& r) { return Bit{bdd().not_(below(r, l).n)}; }

Word select(const Bit& c, const Word& t, const Word& f) {
  Word out(0);
  for (int i = 0; i < 16; ++i) out.b[i] = bdd().ite(c.n, t.b[i], f.b[i]);
  return out;
}

Machine::Machine(std::string code, std::uint16_t origin, bool fixed_code)
    : previous_(current), code_(std::move(code)), origin_(origin), fixed_code_(fixed_code) {
  current = &bdd_;
  start();
}

Machine::~Machine() { current = previous_; }

Byte Machine::fresh(Source source, const std::vector<int>& addr_vars) {
  Byte out;
  for (Node& n : out.b) {
    n = bdd_.new_var();
    sources_.push_back(source);
    addr_vars_.push_back(addr_vars);
  }
  return out;
}

void Machine::start() {
  a0_ = fresh(Source::kA, {});
  x0_ = fresh(Source::kX, {});
  y0_ = fresh(Source::kY, {});
  const auto flag = [&](Source s) {
    sources_.push_back(s);
    addr_vars_.emplace_back();
    return bdd_.new_var();
  };
  using S = sim::StatusBits;
  p0_ = Byte(S::kBreak | S::kUnused);
  p0_.b[7] = flag(Source::kN);
  p0_.b[1] = flag(Source::kZ);
  p0_.b[0] = flag(Source::kC);
  p0_.b[6] = flag(Source::kV);
  sp0_ = fresh(Source::kSp, {});
}

std::uint8_t Machine::fetch(std::uint16_t addr) const {
  if (addr < origin_ || addr - origin_ >= code_.size()) {
    throw Unsupported(std::format("executes outside its code, at ${:04X}", addr));
  }
  return static_cast<std::uint8_t>(code_[addr - origin_]);
}

Byte Machine::read(const Word& addr) {
  Byte value;
  std::uint16_t k = 0;
  if (addr.known(k) && k >= origin_ && k - origin_ < code_.size()) {
    value = Byte(static_cast<std::uint8_t>(code_[k - origin_]));
    if (fixed_code_) return value;
  } else {
    value = initial(addr);
    reads_.push_back(addr);
  }
  for (const Write& w : writes_) {
    const Bit same = addr == w.addr;
    if (same.n != kFalse) value = Byte(select(same, w.value, value));
  }
  return value;
}

Byte Machine::initial(const Word& addr) {
  const auto it =
      std::find_if(loads_.begin(), loads_.end(), [&](const auto& l) { return l.first.b == addr.b; });
  if (it != loads_.end()) return it->second;
  const Byte value = fresh(Source::kMemory, support_of(addr));
  loads_.emplace_back(addr, value);
  return value;
}

void Machine::write(const Word& addr, const Byte& value) {
  std::uint16_t k = 0;
  if (addr.known(k) && k >= origin_ && k - origin_ < code_.size()) {
    throw Unsupported(std::format("writes its own code, at ${:04X}", k));
  }
  writes_.push_back({addr, value});
}

bool Machine::decide(const Bit& c) {
  if (c.n == kTrue) return true;
  if (c.n == kFalse) return false;
  const Node taken = bdd_.and_(cond_, c.n);
  const Node not_taken = bdd_.and_(cond_, bdd_.not_(c.n));
  if (taken == kFalse) return false;
  if (not_taken == kFalse) return true;
  if (next_choice_ == choices_.size()) {
    // A new fork: take the first way now and the other later.
    std::vector<bool> other = choices_;
    other.push_back(true);
    pending_.push_back(std::move(other));
    choices_.push_back(false);
  }
  const bool choice = choices_[next_choice_++];
  cond_ = choice ? taken : not_taken;
  return choice;
}

std::uint16_t Machine::jump_target(const Word& addr) const {
  std::uint16_t k = 0;
  if (!addr.known(k)) throw Unsupported("jumps to an address that differs between states");
  return k;
}

std::vector<Outcome> Machine::run_all(int step_limit) {
  std::vector<Outcome> out;
  pending_ = {{}};
  const auto end = static_cast<std::uint16_t>(origin_ + code_.size());
  while (!pending_.empty()) {
    choices_ = std::move(pending_.back());
    pending_.pop_back();
    next_choice_ = 0;
    cond_ = kTrue;
    writes_.clear();
    reads_.clear();
    a = a0_;
    x = x0_;
    y = y0_;
    sp = sp0_;
    p = p0_;
    pc = origin_;
    for (int steps = 0; pc != end; ++steps) {
      if (steps == step_limit) throw Unsupported("runs past the step limit");
      const std::uint8_t op = fetch(pc);
      ++pc;
      sim::Core<Machine>::execute(*this, op);
    }
    out.push_back({cond_, a, x, y, sp, p, writes_, reads_});
  }
  return out;
}

std::vector<bool> Machine::assignment(std::uint8_t a_value, std::uint8_t x_value, std::uint8_t y_value,
                                      std::uint8_t p_value, std::uint8_t sp_value,
                                      const std::vector<std::uint8_t>& memory) const {
  std::vector<bool> vars(bdd_.var_count());
  const auto set = [&](const Byte& byte, std::uint8_t v) {
    for (int i = 0; i < 8; ++i) {
      if (byte.b[i] != kFalse && byte.b[i] != kTrue) vars[bdd_.var_of(byte.b[i])] = ((v >> i) & 1) != 0;
    }
  };
  set(a0_, a_value);
  set(x0_, x_value);
  set(y0_, y_value);
  set(p0_, p_value);
  set(sp0_, sp_value);
  // A load's address depends only on variables made before the load's,
  // so the loads take their values in the order they were made.
  for (const auto& [addr, byte] : loads_) {
    set(byte, memory.at(value(addr, vars)));
  }
  return vars;
}

std::uint8_t Machine::value(const Byte& byte, const std::vector<bool>& vars) const {
  std::uint8_t out = 0;
  for (int i = 0; i < 8; ++i) {
    if (bdd_.value(byte.b[i], vars)) out = static_cast<std::uint8_t>(out | (1 << i));
  }
  return out;
}

std::uint16_t Machine::value(const Word& word, const std::vector<bool>& vars) const {
  std::uint16_t out = 0;
  for (int i = 0; i < 16; ++i) {
    if (bdd_.value(word.b[i], vars)) out = static_cast<std::uint16_t>(out | (1 << i));
  }
  return out;
}

std::vector<bool> Machine::depends_on(Node n) const {
  std::vector<bool> vars(bdd_.var_count());
  bdd_.support(n, vars);
  std::vector<bool> out(static_cast<std::size_t>(Source::kMemory) + 1);
  std::vector<int> work;
  for (int v = 0; v < static_cast<int>(vars.size()); ++v) {
    if (vars[v]) work.push_back(v);
  }
  while (!work.empty()) {
    const int v = work.back();
    work.pop_back();
    out[static_cast<std::size_t>(sources_[v])] = true;
    for (const int av : addr_vars_[v]) {
      if (!vars[av]) {
        vars[av] = true;
        work.push_back(av);
      }
    }
  }
  return out;
}

}  // namespace c6502::symbolic
