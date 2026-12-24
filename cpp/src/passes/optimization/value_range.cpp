/* The range of values a TAC operand can hold.

`range` bounds an integer operand from its type and, for an SSA-renamed
Var, from the instruction that defines it and from the conditional
jumps that guard the place where it is read. A range is a pair of
values `[lo, hi]` read at the operand's own type, so a signed type's
range may hold negative values. A result that may wrap is bounded by
its type alone.

The rules for a definition are these, where `r(x)` is the range of the
operand `x` and `T` the destination's type.

- `ZeroExtend(x)`: `r(x)` when it holds no negative value, the one
  value a single negative value extends to, or else every unsigned
  value of x's width.
- `SignExtend(x)`: `r(x)` when x's bits read as signed give the same
  values, or else every signed value of x's width, when `T` holds them.
- `Copy(x)`, `Truncate(x)`: `r(x)`, when it fits `T`, since then the
  conversion keeps every value.
- `a + b`, `a - b`, `a * b`, `-a`: the sum, the difference, the
  product, or the negation of the ranges, when that fits `T`.
- `a & b`: from 0 to the smaller upper bound of a nonnegative operand,
  since the result has no bit that operand lacks. One is enough.
- `a | b`, `a ^ b`, for nonnegative operands: up to all ones below the
  higher bit of the two bounds, and for `|` from the larger lower
  bound.
- `a << k`: the shifted range of a nonnegative `a` and a constant `k`,
  when it fits `T`.
- `a >> k`: the shifted range for a constant `k`, or `[0, hi]` of a
  nonnegative `a` for a variable count. A signed value shifts
  arithmetically, which keeps the order of the values.
- `a / b`: the quotients of a nonnegative `a` by a positive constant
  `b`, or `[0, hi]` of `a` for a divisor known to be nonnegative.
- `a % b`: `r(a)` for a nonnegative `a` below a positive constant `b`,
  or from 0 to the smaller of `hi` and `b - 1`, or `[0, hi]` of `a` for
  a divisor known to be nonnegative.
- `a == b` and the other compares, `!a`: from 0 to 1.
- `Phi`: the smallest range that holds every argument's. With a `Site`,
  a byte Phi that counts down by one, on edges whose jumps keep it from
  stepping past its lowest value, is bounded by the values it starts
  from (`Walk::counter`).

The walk back through definitions stops at a depth of 12, and at a Var
it is already walking (a loop's Phi), where the type and the jumps are
all that's left.

With a `Site`, the jumps that guard the read narrow the range of every
SSA name the walk reaches above the first Phi. A definition dominates
every instruction that reads its result, so each such name still holds
at the site the value the walk's definitions were computed from. A
Phi's argument may not, since a loop can define it again after the Phi
took it. `Guards` gives the ranges, per SSA name per block.

A bound of an 8-byte type is below 2^64, so every sum and difference
fits an `asdl::Int`. A product does when both factors are below 2^63,
and a shift is tested against `T`'s largest value before it is made.

`possible_bits` walks the same definitions for the bits that may be one,
which an interval can't express. `(x & 7) << 7` may hold bits 7 to 9
only, where its range, 0 to 0x380, takes in bits 0 to 6 too. The mask of
each SSA name holds the bits that both its definition, by the functions
of `bits`, and its range allow. A Phi takes the bits of all its
arguments, and a name the walk is already in takes every bit its range
allows. */
#include "passes/optimization/value_range.h"

#include <algorithm>
#include <atomic>
#include <map>
#include <set>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include "bit_precise.h"
#include "passes/optimization/cfg.h"
#include "passes/optimization/framework.h"

namespace c6502::passes::value_range {

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using asdl::Int;
using Range = std::optional<Interval>;
using BK = ir::Kind_binary_operator;

constexpr int kMaxDepth = 12;
// The number of SSA names whose definitions the walks have read
// (`definition_walks`).
std::atomic<std::uint64_t> walks{0};
// How many extends and copies a guarded name's bound is carried back
// through to their sources.
constexpr int kMaxFactDepth = 4;

const c99::Type_data_type& strip(const c99::Type_data_type& t) {
  const c99::Type_data_type* p = &t;
  for (;;) {
    if (const auto* c = std::get_if<c99::Const>(p)) {
      p = &*c->referenced_type;
    } else if (const auto* v = std::get_if<c99::Volatile>(p)) {
      p = &*v->referenced_type;
    } else {
      return *p;
    }
  }
}

// Returns the byte width and signedness of an integer constant of the
// eight classes of the C types, or none for any other constant. The
// odd widths of the bit-precise types aren't among them.
std::optional<std::pair<int, bool>> const_class(const ir::Type_const& c) {
  switch (ir::kind(c)) {
    case ir::Kind_const::ConstChar:
      return std::pair{1, true};
    case ir::Kind_const::ConstUChar:
      return std::pair{1, false};
    case ir::Kind_const::ConstInt:
      return std::pair{2, true};
    case ir::Kind_const::ConstUInt:
      return std::pair{2, false};
    case ir::Kind_const::ConstLong:
      return std::pair{4, true};
    case ir::Kind_const::ConstULong:
      return std::pair{4, false};
    case ir::Kind_const::ConstLongLong:
      return std::pair{8, true};
    case ir::Kind_const::ConstULongLong:
      return std::pair{8, false};
    default:
      return std::nullopt;
  }
}

// Returns the value of an integer constant of the eight classes, read
// at its class's width and signedness. A signed constant holds its bit
// pattern (`ConstChar` 255 is -1).
std::optional<Int> int_const(const ir::Type_const& c) {
  if (!const_class(c)) {
    return std::nullopt;
  }
  return bit_precise::const_value(c);
}

Range exact(std::optional<Int> v) {
  if (!v) {
    return std::nullopt;
  }
  return Interval{*v, *v};
}

Interval width_range(int bytes, bool is_signed) {
  const auto [lo, hi] = bit_precise::value_range(8 * bytes, is_signed);
  return Interval{lo, hi};
}

Range type_range(const c99::Type_data_type& t) {
  const auto w = int_width(t);
  if (!w) {
    return std::nullopt;
  }
  return width_range(*w, !is_unsigned_type(t));
}

bool within(const Interval& r, const Interval& outer) {
  return r.lo >= outer.lo && r.hi <= outer.hi;
}

// Returns the values both ranges hold, or `a` when they share none,
// which happens only in code no run reaches.
Interval meet(const Interval& a, const Interval& b) {
  const Interval m{std::max(a.lo, b.lo), std::min(a.hi, b.hi)};
  return m.lo <= m.hi ? m : a;
}

// Returns the number of bits of a nonnegative `x`.
int bit_length(Int x) {
  int n = 0;
  while (x > 0) {
    x >>= 1;
    ++n;
  }
  return n;
}

const c99::Type_data_type* var_type(const ir::Var& v, const SymbolTable* symbols) {
  if (symbols == nullptr) {
    return nullptr;
  }
  const Symbol* sym = symbols->find(v.name);
  return sym == nullptr ? nullptr : &sym->type;
}

// Returns the byte width and signedness of the integer operand `v`.
std::optional<std::pair<int, bool>> operand_class(const ir::Type_val& v,
                                                  const SymbolTable* symbols) {
  if (const auto* c = std::get_if<ir::Constant>(&v)) {
    return const_class(c->const_);
  }
  const c99::Type_data_type* t = var_type(std::get<ir::Var>(v), symbols);
  if (t == nullptr) {
    return std::nullopt;
  }
  const auto w = int_width(*t);
  if (!w) {
    return std::nullopt;
  }
  return std::pair{*w, !is_unsigned_type(*t)};
}

// Returns `value` when the type `t` holds it, else none.
Range fits(Range value, const c99::Type_data_type& t) {
  const Range top = type_range(t);
  if (!value || !top || !within(*value, *top)) {
    return std::nullopt;
  }
  return value;
}

struct Walk {
  const DefOf& def_of;
  const SymbolTable* symbols;
  const NameSet& ssa;
  const Guards* guards;
  // The range of each SSA name walked so far, by name, block, and depth.
  // A walk that reaches a name being visited gets a result that depends
  // on the names visited on the way, and that result isn't kept, so a
  // kept result is the one any walk with the same key would get.
  mutable std::map<std::tuple<std::string, int, int>, Range> memo;
  mutable bool reached_visiting = false;

  Range range(const ir::Type_val& val, int block, int depth,
              const std::set<std::string>& visiting) const {
    if (const auto* c = std::get_if<ir::Constant>(&val)) {
      return exact(int_const(c->const_));
    }
    const auto& var = std::get<ir::Var>(val);
    const c99::Type_data_type* t = var_type(var, symbols);
    if (t == nullptr) {
      return std::nullopt;
    }
    const Range by_type = type_range(*t);
    if (!by_type || !ssa.contains(var.name)) {
      return by_type;
    }
    auto key = std::tuple{var.name, block, depth};
    if (const auto it = memo.find(key); it != memo.end()) {
      return it->second;
    }
    const bool outer = reached_visiting;
    reached_visiting = false;
    const Range r = ssa_range(var, *t, *by_type, block, depth, visiting);
    if (!reached_visiting) {
      memo.emplace(std::move(key), r);
    }
    reached_visiting = reached_visiting || outer;
    return r;
  }

  // Returns the range of the SSA name `var`, of type `t`, whose type
  // gives `by_type`.
  Range ssa_range(const ir::Var& var, const c99::Type_data_type& t, const Interval& by_type,
                  int block, int depth, const std::set<std::string>& visiting) const {
    Interval r = by_type;
    if (guards != nullptr && block >= 0) {
      if (const auto f = guards->fact(var.name, block)) {
        r = meet(r, *f);
      }
    }
    if (visiting.contains(var.name)) {
      reached_visiting = true;
      return r;
    }
    if (depth >= kMaxDepth) {
      return r;
    }
    const ir::Type_instruction* ins = def_of(var);
    if (ins == nullptr) {
      return r;
    }
    walks.fetch_add(1, std::memory_order_relaxed);
    std::set<std::string> inner = visiting;
    inner.insert(var.name);
    // A definition's range is read at the Var's type, so one the type
    // can't hold comes from a rule that missed a wrap, and is left out
    // rather than cut to the type.
    const Range by_def = of_def(*ins, t, block, depth + 1, inner);
    if (by_def && within(*by_def, by_type)) {
      r = meet(r, *by_def);
    }
    // A byte that counts down from at most 127 through 0 to 255 never
    // holds 128 to 254, so where the jumps show it at 128 or more, as
    // the test of bit 7 on its loop's way out does, it holds 255.
    if (r.lo >= 128 && r.lo < r.hi && by_type.hi == 255) {
      const Range c = countdown_def(var, *ins, block, depth + 1, inner);
      if (c && c->lo == -1 && c->hi <= 127) {
        r = Interval{255, 255};
      }
    }
    return r;
  }

  Range of_def(const ir::Type_instruction& ins, const c99::Type_data_type& t, int block, int depth,
               const std::set<std::string>& visiting) const {
    const auto m = [&](const ir::Type_val& v) { return range(v, block, depth, visiting); };
    switch (ir::kind(ins)) {
      case ir::Kind_instruction::ZeroExtend: {
        const auto& z = std::get<ir::ZeroExtend>(ins);
        const auto cls = operand_class(z.src, symbols);
        const Range inner = m(z.src);
        if (inner && inner->lo >= 0) {
          return inner;
        }
        if (!cls) {
          return std::nullopt;
        }
        if (inner && inner->lo == inner->hi) {
          return exact(bit_precise::wrap(inner->lo, 8 * cls->first, false));
        }
        return width_range(cls->first, false);
      }
      case ir::Kind_instruction::SignExtend: {
        const auto& s = std::get<ir::SignExtend>(ins);
        const auto cls = operand_class(s.src, symbols);
        if (!cls) {
          return std::nullopt;
        }
        const Interval signed_src = width_range(cls->first, true);
        const Range inner = m(s.src);
        // A negative value extended into an unsigned type is a large
        // one, which `fits` leaves to the type.
        if (inner && within(*inner, signed_src)) {
          return fits(inner, t);
        }
        return fits(signed_src, t);
      }
      case ir::Kind_instruction::Copy:
        return fits(m(std::get<ir::Copy>(ins).src), t);
      case ir::Kind_instruction::Truncate:
        return fits(m(std::get<ir::Truncate>(ins).src), t);
      case ir::Kind_instruction::Unary: {
        const auto& u = std::get<ir::Unary>(ins);
        if (std::holds_alternative<ir::LogicalNot>(u.op)) {
          return fits(Interval{0, 1}, t);
        }
        if (!std::holds_alternative<ir::Negate>(u.op)) {
          return std::nullopt;
        }
        const Range a = m(u.src);
        if (!a) {
          return std::nullopt;
        }
        return fits(Interval{-a->hi, -a->lo}, t);
      }
      case ir::Kind_instruction::Binary: {
        const auto& b = std::get<ir::Binary>(ins);
        return of_binary(b.op, b.src1, b.src2, t, m);
      }
      case ir::Kind_instruction::Phi: {
        const auto& phi = std::get<ir::Phi>(ins);
        if (phi.args.empty()) {
          return std::nullopt;
        }
        std::optional<Interval> hull;
        for (const auto& a : phi.args) {
          const Range x = range(std::get<ir::PhiArg>(a).source, -1, depth, visiting);
          if (!x) {
            hull.reset();
            break;
          }
          hull = hull ? Interval{std::min(hull->lo, x->lo), std::max(hull->hi, x->hi)} : *x;
        }
        const Range counted = counter(phi, t, depth, visiting);
        if (counted && (counted->lo >= 0 || !is_unsigned_type(t))) {
          return fits(hull ? meet(*hull, *counted) : *counted, t);
        }
        return fits(hull, t);
      }
      default:
        return std::nullopt;
    }
  }

  template <class M>
  static Range of_binary(const ir::Type_binary_operator& op, const ir::Type_val& a,
                         const ir::Type_val& b, const c99::Type_data_type& t, const M& m) {
    switch (ir::kind(op)) {
      case BK::BitwiseAnd: {
        const Range ra = m(a);
        const Range rb = m(b);
        const bool na = ra && ra->lo >= 0;
        const bool nb = rb && rb->lo >= 0;
        if (na && nb) {
          return Interval{0, std::min(ra->hi, rb->hi)};
        }
        if (na || nb) {
          return Interval{0, na ? ra->hi : rb->hi};
        }
        return std::nullopt;
      }
      case BK::BitwiseOr:
      case BK::BitwiseXor: {
        const Range ra = m(a);
        const Range rb = m(b);
        if (!ra || !rb || ra->lo < 0 || rb->lo < 0) {
          return std::nullopt;
        }
        const Int ones = (Int(1) << bit_length(std::max(ra->hi, rb->hi))) - 1;
        const Int lo = ir::kind(op) == BK::BitwiseOr ? std::max(ra->lo, rb->lo) : Int(0);
        return fits(Interval{lo, ones}, t);
      }
      case BK::Add:
      case BK::Subtract: {
        const Range ra = m(a);
        const Range rb = m(b);
        if (!ra || !rb) {
          return std::nullopt;
        }
        if (ir::kind(op) == BK::Add) {
          return fits(Interval{ra->lo + rb->lo, ra->hi + rb->hi}, t);
        }
        return fits(Interval{ra->lo - rb->hi, ra->hi - rb->lo}, t);
      }
      case BK::Multiply: {
        const Range ra = m(a);
        const Range rb = m(b);
        if (!ra || !rb) {
          return std::nullopt;
        }
        const Int limit = Int(1) << 63;
        for (const Int x : {ra->lo, ra->hi, rb->lo, rb->hi}) {
          if (x >= limit || x <= -limit) {
            return std::nullopt;
          }
        }
        const Int p[] = {ra->lo * rb->lo, ra->lo * rb->hi, ra->hi * rb->lo, ra->hi * rb->hi};
        return fits(Interval{*std::min_element(p, p + 4), *std::max_element(p, p + 4)}, t);
      }
      case BK::LeftShift: {
        const Range ra = m(a);
        const Range k = m(b);
        if (!ra || ra->lo < 0 || !k || k->lo != k->hi || k->lo < 0 || k->lo >= 64) {
          return std::nullopt;
        }
        const int n = static_cast<int>(k->lo);
        const Range top = type_range(t);
        if (!top || ra->hi > (top->hi >> n)) {
          return std::nullopt;
        }
        return fits(Interval{ra->lo << n, ra->hi << n}, t);
      }
      case BK::RightShift: {
        const Range ra = m(a);
        if (!ra) {
          return std::nullopt;
        }
        const Range k = std::holds_alternative<ir::Constant>(b) ? m(b) : std::nullopt;
        if (k && k->lo >= 0) {
          // Every bound is below 2^64 in size, so a shift by 126 gives
          // what any longer one would, and C++ leaves a shift by the
          // width of `Int` or more undefined.
          const int n = static_cast<int>(std::min<Int>(k->lo, 126));
          return Interval{ra->lo >> n, ra->hi >> n};
        }
        if (ra->lo >= 0) {
          return Interval{0, ra->hi};
        }
        return std::nullopt;
      }
      case BK::Divide:
      case BK::Modulo: {
        const Range ra = m(a);
        if (!ra || ra->lo < 0) {
          return std::nullopt;
        }
        const Range k = std::holds_alternative<ir::Constant>(b) ? m(b) : std::nullopt;
        if (k && k->lo > 0) {
          if (ir::kind(op) == BK::Divide) {
            return Interval{ra->lo / k->lo, ra->hi / k->lo};
          }
          if (ra->hi < k->lo) {
            return ra;
          }
          return Interval{0, std::min(ra->hi, k->lo - 1)};
        }
        const Range rb = m(b);
        if (rb && rb->lo >= 0) {
          return Interval{0, ra->hi};
        }
        return std::nullopt;
      }
      case BK::Equal:
      case BK::NotEqual:
      case BK::LessThan:
      case BK::LessOrEqual:
      case BK::GreaterThan:
      case BK::GreaterOrEqual:
        return fits(Interval{0, 1}, t);
      default:
        return std::nullopt;
    }
  }

  // Returns whether `d` is defined as `p - 1`.
  bool steps_down(const ir::Var& d, const std::string& p) const {
    const ir::Type_instruction* ins = def_of(d);
    const auto* b = ins != nullptr ? std::get_if<ir::Binary>(ins) : nullptr;
    if (b == nullptr || !std::holds_alternative<ir::Subtract>(b->op)) {
      return false;
    }
    const auto* src = std::get_if<ir::Var>(&b->src1);
    const auto* k = std::get_if<ir::Constant>(&b->src2);
    return src != nullptr && src->name == p && k != nullptr && int_const(k->const_) == 1;
  }

  // Returns the countdown reading of `r`, a range of an unsigned byte
  // read at its own type, or none when it has none.
  static Range unsigned_as_countdown(const Interval& r) {
    if (r.hi <= 254) {
      return r;
    }
    return r.lo == 255 ? Range(Interval{-1, -1}) : std::nullopt;
  }

  // Returns the values of `h`, in the countdown reading, that `fact`,
  // read at the byte's own type, allows, or none when it allows none.
  static Range allowed(const Interval& h, const Interval& fact, bool is_unsigned) {
    if (!is_unsigned) {
      const Interval m{std::max(h.lo, fact.lo), std::min(h.hi, fact.hi)};
      return m.lo <= m.hi ? Range(m) : std::nullopt;
    }
    const Int lo = std::max({h.lo, fact.lo, Int{0}});
    const Int hi = std::min(h.hi, fact.hi);
    if (h.lo < 0 && fact.hi == 255) {
      return Interval{-1, lo <= hi ? hi : -1};
    }
    return lo <= hi ? Range(Interval{lo, hi}) : std::nullopt;
  }

  /* Returns the values of the byte Phi `phi`, of type `t`, in the
  countdown reading (`countdown_range`), when it counts down by one: each
  argument is either a value from outside the loop, or a Var `d` defined
  as `phi - 1`, a step. The arguments from outside give the highest
  value `S`, and the result is `[L, S]` for the first `L`, from their
  lowest value, 1, 0, and -1, that the steps keep. The steps keep `L`
  when, on each step's edge, the values of `[L, S]` that the jumps allow
  there, less 1, and then those that the jumps allow `d`, lie in `[L, S]`
  too. By induction over the runs of the edges, the Phi then never holds
  a value outside `[L, S]`.

  So `for (i = 99; i != 255; i--)` gives -1 to 99, and `do ... while (i--
  != 0)` from 191 gives 0 to 191, since the step's edge is taken only
  while the old value is nonzero. A step that would take the value below
  -1, or a signed one below -128, wraps, and no `L` is kept. */
  Range counter(const ir::Phi& phi, const c99::Type_data_type& t, int depth,
                const std::set<std::string>& visiting) const {
    const auto* p = std::get_if<ir::Var>(&phi.dst);
    const auto w = int_width(t);
    if (guards == nullptr || p == nullptr || !w || *w != 1) {
      return std::nullopt;
    }
    const int into = guards->def_block(p->name);
    if (into < 0) {
      return std::nullopt;
    }
    const bool is_unsigned = is_unsigned_type(t);
    const Int floor = is_unsigned ? -1 : -128;
    struct Step {
      const std::string* pred;
      const std::string* name;
    };
    // The steps are found first, since most Phis have none, and the walk
    // of the other arguments is then wasted.
    std::vector<Step> steps;
    std::vector<bool> is_step;
    for (const auto& a : phi.args) {
      const auto& arg = std::get<ir::PhiArg>(a);
      const auto* d = std::get_if<ir::Var>(&arg.source);
      is_step.push_back(d != nullptr && ssa.contains(d->name) && steps_down(*d, p->name));
      if (is_step.back()) {
        steps.push_back(Step{&arg.pred_label, &d->name});
      }
    }
    if (steps.empty()) {
      return std::nullopt;
    }
    Range entry;
    for (std::size_t k = 0; k < phi.args.size(); ++k) {
      if (is_step[k]) {
        continue;
      }
      const auto& arg = std::get<ir::PhiArg>(phi.args[k]);
      const auto* d = std::get_if<ir::Var>(&arg.source);
      // A value from outside the loop is bounded by the jumps on its
      // edge into the Phi, such as a test before the loop.
      Range r = range(arg.source, -1, depth, visiting);
      if (r && d != nullptr) {
        if (const auto f = guards->edge_fact(d->name, arg.pred_label, into)) {
          r = meet(*r, *f);
        }
      }
      if (r && is_unsigned) {
        r = unsigned_as_countdown(*r);
      }
      if (!r) {
        return std::nullopt;
      }
      entry = entry ? Interval{std::min(entry->lo, r->lo), std::max(entry->hi, r->hi)} : *r;
    }
    if (!entry) {
      return std::nullopt;
    }
    std::vector<Int> lows{entry->lo};
    for (const Int lo : {Int{1}, Int{0}, Int{-1}}) {
      if (lo < lows.back()) {
        lows.push_back(lo);
      }
    }
    for (const Int lo : lows) {
      const Interval h{lo, entry->hi};
      bool kept = true;
      for (const Step& s : steps) {
        Range before = h;
        if (const auto f = guards->edge_fact(p->name, *s.pred, into)) {
          before = allowed(h, *f, is_unsigned);
        }
        if (!before) {
          continue;
        }
        Range after = Interval{before->lo - 1, before->hi - 1};
        if (after->lo < floor) {
          kept = false;
          break;
        }
        if (const auto f = guards->edge_fact(*s.name, *s.pred, into)) {
          after = allowed(*after, *f, is_unsigned);
        }
        if (after && !within(*after, h)) {
          kept = false;
          break;
        }
      }
      if (kept) {
        return h;
      }
    }
    return std::nullopt;
  }

  // Returns the values of the byte operand `val` in the countdown
  // reading.
  Range countdown(const ir::Type_val& val, int block, int depth,
                  const std::set<std::string>& visiting) const {
    const auto cls = operand_class(val, symbols);
    if (!cls || cls->first != 1) {
      return std::nullopt;
    }
    const Range r = range(val, block, depth, visiting);
    if (!r || cls->second) {
      return r;
    }
    if (const Range c = unsigned_as_countdown(*r)) {
      return c;
    }
    const auto* var = std::get_if<ir::Var>(&val);
    if (var == nullptr || !ssa.contains(var->name) || depth >= kMaxDepth) {
      return std::nullopt;
    }
    if (visiting.contains(var->name)) {
      reached_visiting = true;
      return std::nullopt;
    }
    const ir::Type_instruction* ins = def_of(*var);
    if (ins == nullptr) {
      return std::nullopt;
    }
    std::set<std::string> inner = visiting;
    inner.insert(var->name);
    return countdown_def(*var, *ins, block, depth + 1, inner);
  }

  // Returns the values of the unsigned byte `var`, which `ins` defines,
  // in the countdown reading, from that definition. `visiting` holds
  // `var`.
  Range countdown_def(const ir::Var& var, const ir::Type_instruction& ins, int block, int depth,
                      const std::set<std::string>& visiting) const {
    if (const auto* phi = std::get_if<ir::Phi>(&ins)) {
      return counter(*phi, *var_type(var, symbols), depth, visiting);
    }
    // `a - 1` of an unsigned `a` from 0 up is one less, with 0 giving
    // 255, which reads -1.
    const auto* b = std::get_if<ir::Binary>(&ins);
    if (b != nullptr && std::holds_alternative<ir::Subtract>(b->op)) {
      const auto* k = std::get_if<ir::Constant>(&b->src2);
      const auto src = operand_class(b->src1, symbols);
      if (k != nullptr && int_const(k->const_) == 1 && src && src->first == 1 && !src->second) {
        const Range a = countdown(b->src1, block, depth, visiting);
        if (a && a->lo >= 0) {
          return Interval{a->lo - 1, a->hi - 1};
        }
      }
    }
    return std::nullopt;
  }
};

// The walk of `possible_bits`, which reads each SSA name's range from
// `walk` and keeps the mask of each name and block it has computed.
struct BitsWalk {
  const Walk& walk;
  std::map<std::pair<std::string, int>, std::uint64_t> memo;

  std::uint64_t of(const ir::Type_val& val, int block, int depth, std::set<std::string>& visiting) {
    const auto cls = operand_class(val, walk.symbols);
    const int width = 8 * cls->first;
    const std::uint64_t top = bits::all(width);
    if (const auto* c = std::get_if<ir::Constant>(&val)) {
      const auto raw = bit_precise::raw_value(c->const_);
      return raw ? static_cast<std::uint64_t>(bit_precise::wrap(*raw, width, false)) : top;
    }
    const auto& var = std::get<ir::Var>(val);
    if (!walk.ssa.contains(var.name)) {
      return top;
    }
    const auto key = std::pair{var.name, block};
    if (const auto it = memo.find(key); it != memo.end()) {
      return it->second;
    }
    std::uint64_t m = top;
    if (const Range r = walk.range(val, block, 0, {})) {
      m &= bits::of_interval(*r, width);
    }
    const ir::Type_instruction* ins = walk.def_of(var);
    if (ins != nullptr && depth < kMaxDepth && !visiting.contains(var.name)) {
      visiting.insert(var.name);
      m &= of_def(*ins, width, cls->second, block, depth + 1, visiting);
      visiting.erase(var.name);
    }
    memo.emplace(key, m);
    return m;
  }

  // Returns the mask of an operand of a `width`-bit operation. A
  // constant of another class counts as its value when the width holds
  // it, and a Var of another width as every bit.
  std::uint64_t operand(const ir::Type_val& v, int width, int block, int depth,
                        std::set<std::string>& visiting) {
    const std::uint64_t top = bits::all(width);
    const auto cls = operand_class(v, walk.symbols);
    if (!cls) {
      return top;
    }
    if (8 * cls->first == width) {
      return of(v, block, depth, visiting);
    }
    const auto* c = std::get_if<ir::Constant>(&v);
    const auto value = c != nullptr ? int_const(c->const_) : std::nullopt;
    if (value && *value >= 0 && *value <= static_cast<Int>(top)) {
      return static_cast<std::uint64_t>(*value);
    }
    return top;
  }

  // Returns a constant shift count, or none.
  static std::optional<int> count(const ir::Type_val& v) {
    const auto* c = std::get_if<ir::Constant>(&v);
    const auto value = c != nullptr ? int_const(c->const_) : std::nullopt;
    if (!value || *value < 0 || *value > 64) {
      return std::nullopt;
    }
    return static_cast<int>(*value);
  }

  std::uint64_t of_def(const ir::Type_instruction& ins, int width, bool is_signed, int block,
                       int depth, std::set<std::string>& visiting) {
    const std::uint64_t top = bits::all(width);
    // The mask of a conversion's source at its own width, and that
    // width in bits, or none for a source that isn't an integer.
    const auto source = [&](const ir::Type_val& src) -> std::optional<std::pair<std::uint64_t, int>> {
      const auto cls = operand_class(src, walk.symbols);
      if (!cls) {
        return std::nullopt;
      }
      return std::pair{of(src, block, depth, visiting), 8 * cls->first};
    };
    switch (ir::kind(ins)) {
      case ir::Kind_instruction::ZeroExtend:
      case ir::Kind_instruction::SignExtend: {
        const bool sign = std::holds_alternative<ir::SignExtend>(ins);
        const auto& src = sign ? std::get<ir::SignExtend>(ins).src : std::get<ir::ZeroExtend>(ins).src;
        const auto s = source(src);
        if (!s || s->second > width) {
          return top;
        }
        return bits::extend(s->first, s->second, width, sign && operand_class(src, walk.symbols)->second);
      }
      case ir::Kind_instruction::Truncate: {
        const auto s = source(std::get<ir::Truncate>(ins).src);
        return s ? s->first & top : top;
      }
      case ir::Kind_instruction::Copy: {
        const auto s = source(std::get<ir::Copy>(ins).src);
        return s && s->second == width ? s->first : top;
      }
      case ir::Kind_instruction::Unary:
        return std::holds_alternative<ir::LogicalNot>(std::get<ir::Unary>(ins).op) ? 1 & top : top;
      case ir::Kind_instruction::Binary: {
        const auto& b = std::get<ir::Binary>(ins);
        const auto m = [&](const ir::Type_val& v) { return operand(v, width, block, depth, visiting); };
        switch (ir::kind(b.op)) {
          case BK::BitwiseAnd:
            return m(b.src1) & m(b.src2);
          case BK::BitwiseOr:
          case BK::BitwiseXor:
            return m(b.src1) | m(b.src2);
          case BK::Add:
            return bits::add(m(b.src1), m(b.src2), width);
          case BK::Subtract: {
            const auto* c = std::get_if<ir::Constant>(&b.src2);
            const auto k = c != nullptr ? bit_precise::raw_value(c->const_) : std::nullopt;
            if (!k) {
              return top;
            }
            return bits::add(m(b.src1), static_cast<std::uint64_t>(bit_precise::wrap(-*k, width, false)),
                             width);
          }
          case BK::Multiply:
            return bits::multiply(m(b.src1), m(b.src2), width);
          case BK::LeftShift:
          case BK::RightShift: {
            const auto k = count(b.src2);
            if (!k) {
              return top;
            }
            if (ir::kind(b.op) == BK::LeftShift) {
              return bits::shift_left(m(b.src1), *k, width);
            }
            const auto cls = operand_class(b.src1, walk.symbols);
            return bits::shift_right(m(b.src1), *k, width, cls ? cls->second : is_signed);
          }
          case BK::Equal:
          case BK::NotEqual:
          case BK::LessThan:
          case BK::LessOrEqual:
          case BK::GreaterThan:
          case BK::GreaterOrEqual:
            return 1 & top;
          default:
            return top;
        }
      }
      case ir::Kind_instruction::Phi: {
        std::uint64_t out = 0;
        for (const auto& a : std::get<ir::Phi>(ins).args) {
          out |= operand(std::get<ir::PhiArg>(a).source, width, -1, depth, visiting);
        }
        return out;
      }
      default:
        return top;
    }
  }
};

Walk make_walk(const DefOf& def_of, const SymbolTable* symbols, const NameSet* ssa_dsts,
               const Site* site) {
  static const NameSet kNone;
  return Walk{def_of, symbols, ssa_dsts != nullptr ? *ssa_dsts : kNone,
              site != nullptr ? site->guards : nullptr};
}

int site_block(const Site* site) {
  return site != nullptr && site->guards != nullptr ? site->guards->block_at(site->at) : -1;
}

bool is_compare(BK op) {
  switch (op) {
    case BK::Equal:
    case BK::NotEqual:
    case BK::LessThan:
    case BK::LessOrEqual:
    case BK::GreaterThan:
    case BK::GreaterOrEqual:
      return true;
    default:
      return false;
  }
}

BK negated(BK op) {
  switch (op) {
    case BK::Equal:
      return BK::NotEqual;
    case BK::NotEqual:
      return BK::Equal;
    case BK::LessThan:
      return BK::GreaterOrEqual;
    case BK::GreaterOrEqual:
      return BK::LessThan;
    case BK::GreaterThan:
      return BK::LessOrEqual;
    default:
      return BK::GreaterThan;
  }
}

// Returns the operator that gives the same test with its operands
// swapped.
BK mirrored(BK op) {
  switch (op) {
    case BK::LessThan:
      return BK::GreaterThan;
    case BK::GreaterThan:
      return BK::LessThan;
    case BK::LessOrEqual:
      return BK::GreaterOrEqual;
    case BK::GreaterOrEqual:
      return BK::LessOrEqual;
    default:
      return op;
  }
}

// Returns the values of a type ranging over `all` for which `x op k`
// holds, or none when they aren't one interval.
Range satisfying(BK op, Int k, const Interval& all) {
  switch (op) {
    case BK::LessThan:
      return k > all.lo ? Range(Interval{all.lo, k - 1}) : std::nullopt;
    case BK::LessOrEqual:
      return Interval{all.lo, k};
    case BK::GreaterThan:
      return k < all.hi ? Range(Interval{k + 1, all.hi}) : std::nullopt;
    case BK::GreaterOrEqual:
      return Interval{k, all.hi};
    case BK::Equal:
      return Interval{k, k};
    case BK::NotEqual:
      if (k == all.lo) {
        return Interval{all.lo + 1, all.hi};
      }
      if (k == all.hi) {
        return Interval{all.lo, all.hi - 1};
      }
      return std::nullopt;
    default:
      return std::nullopt;
  }
}

}  // namespace

Guards::Guards(std::size_t count, const At& at, const SymbolTable* symbols,
               const NameSet* ssa_dsts) {
  block_of_.assign(count, -1);
  auto& def_idx = def_idx_;
  auto& label_block = label_block_;
  // `taken` and `fall` are the blocks that the instruction at `last`
  // jumps to and falls into, or -1 for none.
  struct Block {
    std::size_t last = 0;
    int taken = -1;
    int fall = -1;
    std::vector<int> preds;
    int idom = -1;
  };
  std::vector<Block> blocks;
  bool open = false;
  for (std::size_t i = 0; i < count; ++i) {
    const ir::Type_instruction* ins = at(i);
    if (ins != nullptr && std::holds_alternative<ir::Label>(*ins)) {
      open = false;
    }
    if (!open) {
      blocks.push_back(Block{});
      open = true;
      if (ins != nullptr) {
        if (const auto* label = std::get_if<ir::Label>(ins)) {
          label_block.emplace(label->name, static_cast<int>(blocks.size()) - 1);
        }
      }
    }
    block_of_[i] = static_cast<int>(blocks.size()) - 1;
    blocks.back().last = i;
    if (ins == nullptr) {
      continue;
    }
    if (const auto dst = framework::dst_name(*ins)) {
      def_idx.insert_or_assign(std::string(*dst), i);
    }
    if (tac_cfg::is_terminator(*ins)) {
      open = false;
    }
  }
  const int n = static_cast<int>(blocks.size());
  for (int b = 0; b < n; ++b) {
    Block& blk = blocks[b];
    const ir::Type_instruction* last = at(blk.last);
    const int next = b + 1 < n ? b + 1 : -1;
    if (last == nullptr || !tac_cfg::is_terminator(*last)) {
      blk.fall = next;
    } else if (const std::string* target = tac_cfg::jump_target(*last)) {
      const auto it = label_block.find(*target);
      blk.taken = it == label_block.end() ? -1 : it->second;
      if (!std::holds_alternative<ir::Jump>(*last)) {
        blk.fall = next;
      }
    }
    for (const int s : {blk.taken, blk.fall}) {
      if (s >= 0) {
        blocks[s].preds.push_back(b);
      }
    }
  }

  // The immediate dominators, by Cooper, Harvey, and Kennedy's
  // iteration over a reverse postorder from block 0.
  std::vector<int> order;
  std::vector<int> rpo_index(n, -1);
  if (n > 0) {
    std::vector<char> seen(n, 0);
    std::vector<std::pair<int, int>> stack{{0, 0}};
    seen[0] = 1;
    while (!stack.empty()) {
      auto& [b, k] = stack.back();
      const int succ[] = {blocks[b].taken, blocks[b].fall};
      if (k < 2) {
        const int s = succ[k++];
        if (s >= 0 && !seen[s]) {
          seen[s] = 1;
          stack.emplace_back(s, 0);
        }
        continue;
      }
      order.push_back(b);
      stack.pop_back();
    }
    std::reverse(order.begin(), order.end());
    for (std::size_t i = 0; i < order.size(); ++i) {
      rpo_index[order[i]] = static_cast<int>(i);
    }
    blocks[0].idom = 0;
    const auto intersect = [&](int x, int y) {
      while (x != y) {
        while (rpo_index[x] > rpo_index[y]) {
          x = blocks[x].idom;
        }
        while (rpo_index[y] > rpo_index[x]) {
          y = blocks[y].idom;
        }
      }
      return x;
    };
    for (bool changed = true; changed;) {
      changed = false;
      for (std::size_t i = 1; i < order.size(); ++i) {
        Block& blk = blocks[order[i]];
        int d = -1;
        for (const int p : blk.preds) {
          if (rpo_index[p] < 0 || blocks[p].idom < 0) {
            continue;
          }
          d = d < 0 ? p : intersect(p, d);
        }
        if (d != blk.idom) {
          blk.idom = d;
          changed = true;
        }
      }
    }
  }

  static const NameSet kNone;
  const NameSet& ssa = ssa_dsts != nullptr ? *ssa_dsts : kNone;
  const auto def_of = [&](std::string_view name) -> const ir::Type_instruction* {
    const auto it = def_idx.find(name);
    return it == def_idx.end() ? nullptr : at(it->second);
  };
  // Adds `r` as the range of `name` to the list headed by `head`, and
  // to the source of the extend or copy that defines it.
  const auto add = [&](auto& self, const std::string& name, Interval r, int& head,
                       int depth) -> void {
    if (!ssa.contains(name)) {
      return;
    }
    const Symbol* sym = symbols != nullptr ? symbols->find(name) : nullptr;
    const Range own = sym != nullptr ? type_range(sym->type) : std::nullopt;
    if (!own || !within(r, *own)) {
      return;
    }
    facts_.push_back(Fact{name, r, head});
    head = static_cast<int>(facts_.size()) - 1;
    const ir::Type_instruction* def = depth < kMaxFactDepth ? def_of(name) : nullptr;
    if (def == nullptr) {
      return;
    }
    const ir::Type_val* src = nullptr;
    // Whether the conversion reads the source's bits as signed.
    bool reads_sign = false;
    if (const auto* z = std::get_if<ir::ZeroExtend>(def)) {
      src = &z->src;
    } else if (const auto* s = std::get_if<ir::SignExtend>(def)) {
      src = &s->src;
      reads_sign = true;
    } else if (const auto* c = std::get_if<ir::Copy>(def)) {
      src = &c->src;
      reads_sign = own->lo < 0;
    }
    const auto* sv = src != nullptr ? std::get_if<ir::Var>(src) : nullptr;
    if (sv == nullptr) {
      return;
    }
    const Symbol* src_sym = symbols->find(sv->name);
    const Range src_range = src_sym != nullptr ? type_range(src_sym->type) : std::nullopt;
    if (!src_range) {
      return;
    }
    // A conversion that reads the source at its own signedness into a
    // type that holds every value of the source's keeps every value, so
    // the source's range is the part of `r` its type holds. Any other
    // conversion keeps each value both types hold and maps every other
    // value of the source outside that set, so only a range inside the
    // set bounds the source. A sign extend of a signed byte into an
    // unsigned type is such a conversion, since it maps -1 to the type's
    // largest value.
    if ((src_range->lo < 0) == reads_sign && within(*src_range, *own)) {
      const Interval s{std::max(r.lo, src_range->lo), std::min(r.hi, src_range->hi)};
      if (s.lo <= s.hi) {
        self(self, sv->name, s, head, depth + 1);
      }
    } else if (within(r, *src_range)) {
      self(self, sv->name, r, head, depth + 1);
    }
  };
  // Adds the range that a true `a op b` gives its Var operand.
  const auto add_test = [&](BK op, const ir::Type_val* a, const ir::Type_val* b, int& head) {
    if (std::holds_alternative<ir::Constant>(*a)) {
      std::swap(a, b);
      op = mirrored(op);
    }
    const auto* var = std::get_if<ir::Var>(a);
    const auto* k = std::get_if<ir::Constant>(b);
    if (var == nullptr || k == nullptr) {
      return;
    }
    const auto vc = operand_class(*a, symbols);
    const auto kc = const_class(k->const_);
    const auto raw = bit_precise::raw_value(k->const_);
    if (!vc || !kc || !raw || vc->first != kc->first) {
      return;
    }
    const bool is_signed = vc->second && kc->second;
    const Interval all = width_range(vc->first, is_signed);
    const Range r = satisfying(op, bit_precise::wrap(*raw, 8 * vc->first, is_signed), all);
    if (!r) {
      return;
    }
    // An unsigned test of a signed Var bounds it only where the two
    // readings of its bits agree.
    if (vc->second && !is_signed && r->hi > width_range(vc->first, true).hi) {
      return;
    }
    add(add, var->name, *r, head, 0);
  };
  // Adds what the jump that ends `pred` proves on the edge it takes, or
  // with `taken` false on the edge it falls through, to the list headed
  // by `head`.
  const auto add_edge = [&](const Block& pred, bool taken, int& head) {
    const ir::Type_instruction* last = at(pred.last);
    if (last == nullptr) {
      return;
    }
    if (const auto* j = std::get_if<ir::JumpIfCmp>(last)) {
      const BK op = ir::kind(j->op);
      if (is_compare(op)) {
        add_test(taken ? op : negated(op), &j->src1, &j->src2, head);
      }
      return;
    }
    // A test of a byte's bit 7 is a test of its sign.
    if (const auto* m = std::get_if<ir::JumpIfMasked>(last)) {
      const auto* v = std::get_if<ir::Var>(&m->val);
      const auto cls = operand_class(m->val, symbols);
      if (m->mask == 0x80 && v != nullptr && cls && cls->first == 1) {
        const bool negative = taken == m->jump_when_nonzero;
        const Interval r = cls->second ? (negative ? Interval{-128, -1} : Interval{0, 127})
                                       : (negative ? Interval{128, 255} : Interval{0, 127});
        add(add, v->name, r, head, 0);
      }
      return;
    }
    const ir::Type_val* cond = nullptr;
    bool holds = taken;
    if (const auto* jt = std::get_if<ir::JumpIfTrue>(last)) {
      cond = &jt->condition;
    } else if (const auto* jf = std::get_if<ir::JumpIfFalse>(last)) {
      cond = &jf->condition;
      holds = !taken;
    }
    const auto* cv = cond != nullptr ? std::get_if<ir::Var>(cond) : nullptr;
    if (cv == nullptr || !ssa.contains(cv->name)) {
      return;
    }
    const auto cc = operand_class(*cond, symbols);
    if (cc && !cc->second) {
      const Interval r = holds ? Interval{1, width_range(cc->first, false).hi} : Interval{0, 0};
      add(add, cv->name, r, head, 0);
    }
    const ir::Type_instruction* def = def_of(cv->name);
    const auto* bin = def != nullptr ? std::get_if<ir::Binary>(def) : nullptr;
    if (bin != nullptr && is_compare(ir::kind(bin->op))) {
      const BK op = ir::kind(bin->op);
      add_test(holds ? op : negated(op), &bin->src1, &bin->src2, head);
    }
  };

  head_.assign(n, -1);
  for (const int b : order) {
    const Block& blk = blocks[b];
    // Block 0 is entered from the caller too, whatever jumps reach it.
    int head = b == 0 || blk.idom < 0 ? -1 : head_[blk.idom];
    if (b != 0 && blk.preds.size() == 1) {
      const Block& pred = blocks[blk.preds[0]];
      if (pred.taken >= 0 && pred.fall >= 0 && pred.taken != pred.fall) {
        add_edge(pred, pred.taken == b, head);
      }
    }
    head_[b] = head;
  }
  taken_.assign(n, -1);
  fall_.assign(n, -1);
  taken_head_.assign(n, -1);
  fall_head_.assign(n, -1);
  for (const int b : order) {
    const Block& blk = blocks[b];
    taken_[b] = blk.taken;
    fall_[b] = blk.fall;
    taken_head_[b] = head_[b];
    fall_head_[b] = head_[b];
    if (blk.taken >= 0 && blk.fall >= 0 && blk.taken != blk.fall) {
      add_edge(blk, true, taken_head_[b]);
      add_edge(blk, false, fall_head_[b]);
    }
  }
}

const Guards& guards_of(framework::RuleEnv& env, const framework::PassContext& ctx) {
  if (!env.guards) {
    const framework::Instrs* ins = env.instructions;
    env.guards = std::make_shared<Guards>(
        ins == nullptr ? 0 : ins->size(), [&](std::size_t i) { return &(*ins)[i]; }, ctx.symbols,
        ctx.ssa_dsts);
  }
  return *env.guards;
}

int Guards::block_at(std::size_t index) const {
  return index < block_of_.size() ? block_of_[index] : -1;
}

std::optional<Interval> Guards::fact(std::string_view name, int block) const {
  if (block < 0 || block >= static_cast<int>(head_.size())) {
    return std::nullopt;
  }
  return facts_from(name, head_[block]);
}

std::optional<Interval> Guards::facts_from(std::string_view name, int head) const {
  std::optional<Interval> r;
  for (int f = head; f >= 0; f = facts_[f].next) {
    if (facts_[f].name == name) {
      r = r ? meet(*r, facts_[f].range) : facts_[f].range;
    }
  }
  return r;
}

int Guards::def_block(std::string_view name) const {
  const auto it = def_idx_.find(name);
  return it == def_idx_.end() ? -1 : block_at(it->second);
}

std::optional<Interval> Guards::edge_fact(std::string_view name, std::string_view pred,
                                          int block) const {
  const auto it = label_block_.find(pred);
  if (it == label_block_.end() || block < 0) {
    return std::nullopt;
  }
  const int p = it->second;
  if (p >= static_cast<int>(taken_.size())) {
    return std::nullopt;
  }
  if (taken_[p] == block && fall_[p] == block) {
    return facts_from(name, head_[p]);
  }
  if (taken_[p] == block) {
    return facts_from(name, taken_head_[p]);
  }
  if (fall_[p] == block) {
    return facts_from(name, fall_head_[p]);
  }
  return std::nullopt;
}

std::optional<int> int_width(const c99::Type_data_type& t) {
  switch (c99::kind(strip(t))) {
    case c99::Kind_data_type::Char:
    case c99::Kind_data_type::SChar:
    case c99::Kind_data_type::UChar:
      return 1;
    case c99::Kind_data_type::Int:
    case c99::Kind_data_type::UInt:
      return 2;
    case c99::Kind_data_type::Long:
    case c99::Kind_data_type::ULong:
      return 4;
    case c99::Kind_data_type::LongLong:
    case c99::Kind_data_type::ULongLong:
      return 8;
    default:
      return std::nullopt;
  }
}

std::optional<Int> type_max(const c99::Type_data_type& t) {
  const auto w = int_width(t);
  if (!w) {
    return std::nullopt;
  }
  if (is_unsigned_type(t)) {
    return (Int(1) << (8 * *w)) - 1;
  }
  return (Int(1) << (8 * *w - 1)) - 1;
}

bool is_unsigned_type(const c99::Type_data_type& t) {
  switch (c99::kind(strip(t))) {
    case c99::Kind_data_type::Char:
    case c99::Kind_data_type::UChar:
    case c99::Kind_data_type::UInt:
    case c99::Kind_data_type::ULong:
    case c99::Kind_data_type::ULongLong:
      return true;
    default:
      return false;
  }
}

std::optional<Interval> range(const ir::Type_val& val, const DefOf& def_of,
                              const SymbolTable* symbols, const NameSet* ssa_dsts,
                              const Site* site) {
  return make_walk(def_of, symbols, ssa_dsts, site).range(val, site_block(site), 0, {});
}

std::optional<Interval> def_range(const ir::Type_instruction& ins, const c99::Type_data_type& t,
                                  const DefOf& def_of, const SymbolTable* symbols,
                                  const NameSet* ssa_dsts, const Site* site) {
  const Range by_def =
      make_walk(def_of, symbols, ssa_dsts, site).of_def(ins, t, site_block(site), 1, {});
  const Range by_type = type_range(t);
  if (!by_def || !by_type || !within(*by_def, *by_type)) {
    return by_type;
  }
  return by_def;
}

std::optional<Interval> countdown_range(const ir::Type_val& val, const DefOf& def_of,
                                        const SymbolTable* symbols, const NameSet* ssa_dsts,
                                        const Site* site) {
  return make_walk(def_of, symbols, ssa_dsts, site).countdown(val, site_block(site), 0, {});
}

std::uint64_t definition_walks() {
  return walks.load(std::memory_order_relaxed);
}

std::optional<Int> max_value(const ir::Type_val& val, const DefOf& def_of,
                             const SymbolTable* symbols, const NameSet* ssa_dsts,
                             const Site* site) {
  const Range r = range(val, def_of, symbols, ssa_dsts, site);
  if (!r || r->lo < 0) {
    return std::nullopt;
  }
  return r->hi;
}

std::optional<std::uint64_t> possible_bits(const ir::Type_val& val, const DefOf& def_of,
                                           const SymbolTable* symbols, const NameSet* ssa_dsts,
                                           const Site* site) {
  if (!operand_class(val, symbols)) {
    return std::nullopt;
  }
  const Walk walk = make_walk(def_of, symbols, ssa_dsts, site);
  BitsWalk bw{walk, {}};
  std::set<std::string> visiting;
  return bw.of(val, site_block(site), 0, visiting);
}

namespace bits {

std::uint64_t all(int width) { return width >= 64 ? ~std::uint64_t{0} : (std::uint64_t{1} << width) - 1; }

std::uint64_t add(std::uint64_t a, std::uint64_t b, int width) {
  std::uint64_t out = 0;
  // Whether a carry may come into bit `i`.
  std::uint64_t carry = 0;
  for (int i = 0; i < width; ++i) {
    const std::uint64_t x = (a >> i) & 1;
    const std::uint64_t y = (b >> i) & 1;
    out |= (x | y | carry) << i;
    carry = (x & y) | (x & carry) | (y & carry);
  }
  return out;
}

std::uint64_t multiply(std::uint64_t a, std::uint64_t b, int width) {
  std::uint64_t out = 0;
  for (int j = 0; j < width; ++j) {
    if (((b >> j) & 1) != 0) {
      out = add(out, shift_left(a, j, width), width);
    }
  }
  return out;
}

std::uint64_t shift_left(std::uint64_t a, int k, int width) {
  if (k < 0 || k >= width) {
    return all(width);
  }
  return (a << k) & all(width);
}

std::uint64_t shift_right(std::uint64_t a, int k, int width, bool is_signed) {
  if (k < 0 || k >= width) {
    return all(width);
  }
  const std::uint64_t top = all(width);
  a &= top;
  std::uint64_t out = a >> k;
  if (is_signed && ((a >> (width - 1)) & 1) != 0) {
    out |= top & ~(top >> k);
  }
  return out;
}

std::uint64_t extend(std::uint64_t a, int from, int to, bool is_signed) {
  a &= all(from);
  if (is_signed && from < to && ((a >> (from - 1)) & 1) != 0) {
    a |= all(to) & ~all(from);
  }
  return a;
}

std::uint64_t of_interval(const Interval& r, int width) {
  if (r.lo < 0 || r.hi > static_cast<Int>(all(width))) {
    return all(width);
  }
  return all(bit_length(r.hi));
}

}  // namespace bits

}  // namespace c6502::passes::value_range
