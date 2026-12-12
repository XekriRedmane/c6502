// Keeps a carry in the flag between the instruction that sets it and
// the instruction that reads it, where the code turns it into a byte in
// between.
//
// C has no carry, so a C program that needs one computes it, as a
// compare `a >= k` added into a sum, or as the high byte of a 16-bit
// sum. The lowering turns each such carry into the byte 0 or 1 with
// `LDA #0; ROL` (`carry_to_value` in tac_to_asm.cpp), or with
// `LDA #0; ADC #0` for the high byte of a sum, and adds the byte back
// with `CLC; ADC`. Each rewrite below leaves the carry in the flag.
//
//   LDA #0; ROL; STA t ... CLC; ADC t   =>   ... ADC #0
//   LDA #0; ROL ... CLC; ADC m          =>   ... LDA m; ADC #0
//   LDA #0; ROL; EOR #1; STA t ... SEC; SBC t   =>   ... SBC #0
//
// `SBC` subtracts the complement of the carry, so the byte it subtracts
// this way holds the complement (the `EOR #1` form). A constant k added
// to the byte goes into the consumer's operand, so `y - (k + !c)` is
// `SBC #k` and `y + (k + c)` is `ADC #k`, as in `ckd_sub(&top, py, 4 +
// !carry)`:
//
//   LDA #0; ROL; EOR #1; CLC; ADC #4; STA t; LDA py; SEC; SBC t
//     =>  LDA py; SBC #4
//
// A byte that holds the carry itself is subtracted the same way after
// its compare is turned around to set the complement, as in `x - (9 +
// (gy >= 10))`, or with `EOR #$FF` around an `ADC` (`feed`).
//
//   LDA gy; SEC; SBC #10; LDA #0; ROL; ...; LDA x; SEC; SBC t
//     =>  LDA #9; SEC; SBC gy; ...; LDA x; SBC #9
//
// An `ADC` or `SBC` of another operand may sit just before the
// consumer, when the carry and overflow it leaves are dead (`CLC;
// ADC m; CLC; ADC t` => `ADC m`), and an add or subtract of a constant
// after the consumer goes into its operand under the same condition
// (`fold_constants`). A test that sets the carry from the byte again,
// `LDA t; LSR` or the 16-bit `> 255` compare
// `CLC; SBC #$FF; LDA t; SBC #0` or `SEC; SBC #0; LDA t; SBC #1`, is
// dropped. Every byte the carry was
// copied to must be dead after the consumer, and nothing between the
// two may read or write the carry. The walk stays in one block, apart
// from a forward branch over code that keeps the carry to a label that
// only the branch reaches.
//
// A byte plus the carry, widened to two bytes, plus another byte is one
// `ADC` with the carry in, since the sum is at most 511 and its high
// byte is the carry out.
//
//   ADC #0; STA lo; LDA #0; ADC #0; STA hi; LDA lo; CLC; ADC y
//   STA lo2; LDA hi; ADC #0; STA hi2
//     =>  ADC y; STA lo2; LDA #0; ROL; STA hi2
//
// and the same with the high byte's add as `carry_inc`'s `BCC L;
// INC hi; L:`. A sum of two bytes and a slot that holds 0 or 1 is one
// `ADC` too, with the slot shifted into the carry (`zero_one_add`).
// When a loop carries such a slot from one pass to the next,
// `loop_carry` keeps the slot's value in the flag across the branch
// back. A 16-bit compare of such a sum with a byte branches on the
// carry before the low byte's compare (`nine_bit_compare`).
#include "passes/carry_feed.h"

#include <algorithm>
#include <cstddef>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "passes/asm_dead_store.h"
#include "passes/asm_liveness.h"
#include "passes/asm_operands.h"
#include "passes/label_numbers.h"
#include "passes/slot_prefix.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

const ir::Type_operand kA = ir::Reg{.reg = ir::A{}};
const ir::Type_operand kZero = ir::Imm{.value = 0};

// The most instructions that `feed` walks from a carry turned into a
// byte to its consumer.
constexpr std::size_t kMaxWalk = 40;

bool is_imm(const ir::Type_operand& op, long long value) {
  const auto* imm = as<ir::Imm>(op);
  return imm != nullptr && imm->value == value;
}

// Returns the add into A of an operand other than A at `i`, or null.
const ir::Add* add_at(const std::vector<ir::Type_instruction>& v, std::size_t i) {
  if (i >= v.size()) return nullptr;
  const auto* a = as<ir::Add>(v[i]);
  return a != nullptr && a->dst == kA && a->src != kA ? a : nullptr;
}

const ir::Sub* sub_at(const std::vector<ir::Type_instruction>& v, std::size_t i) {
  if (i >= v.size()) return nullptr;
  const auto* s = as<ir::Sub>(v[i]);
  return s != nullptr && s->dst == kA && s->src != kA ? s : nullptr;
}

const ir::Mov* mov_at(const std::vector<ir::Type_instruction>& v, std::size_t i) {
  if (i >= v.size()) return nullptr;
  const auto* m = as<ir::Mov>(v[i]);
  return m != nullptr && !m->is_volatile ? m : nullptr;
}

bool clc_at(const std::vector<ir::Type_instruction>& v, std::size_t i) {
  return i < v.size() && isa<ir::ClearCarry>(v[i]);
}

bool sec_at(const std::vector<ir::Type_instruction>& v, std::size_t i) {
  return i < v.size() && isa<ir::SetCarry>(v[i]);
}

// Returns the index after the `LDA #0; ROL` or `LDA #0; ADC #0` at `i`,
// which leaves the carry in A as the byte 0 or 1, or none.
std::optional<std::size_t> carry_byte(const std::vector<ir::Type_instruction>& v, std::size_t i) {
  const auto* m = mov_at(v, i);
  if (m == nullptr || m->dst != kA || !is_imm(m->src, 0) || i + 1 >= v.size()) {
    return std::nullopt;
  }
  if (const auto* r = as<ir::RotateLeft>(v[i + 1]); r != nullptr && r->dst == kA) {
    return i + 2;
  }
  if (const auto* a = add_at(v, i + 1); a != nullptr && is_imm(a->src, 0)) {
    return i + 2;
  }
  return std::nullopt;
}

bool is_eor_1(const ir::Type_instruction& ins) {
  const auto* x = as<ir::Xor>(ins);
  return x != nullptr && x->dst == kA &&
         ((x->src1 == kA && is_imm(x->src2, 1)) || (x->src2 == kA && is_imm(x->src1, 1)));
}

// Returns whether `op` is an access through a pointer, the one operand
// other than the slot itself that can name a slot of the function.
bool through_pointer(const ir::Type_operand& op) {
  return isa<ir::Indirect, ir::IndirectY, ir::IndirectZp, ir::IndirectZpY>(op);
}

struct Rewrite {
  std::size_t first = 0;  // the first instruction replaced
  std::size_t last = 0;   // one past the last one replaced
  std::vector<ir::Type_instruction> with;
};

class FunctionRewriter {
 public:
  FunctionRewriter(ir::Function& fn, const AsmContext& ctx, const SymbolAddrs* slots)
      : v_(fn.instructions),
        fn_(fn),
        ctx_(ctx),
        slots_(slots),
        prefix_(local_slot_prefix(fn.name)) {}

  // Applies every rewrite it finds in one walk of the function, trying
  // each index again after a rewrite there, and returns whether there
  // was one.
  bool step() {
    bool changed = false;
    for (std::size_t i = 0; i < v_.size();) {
      if (feed(i) || widened_add(i) || zero_one_add(i) || loop_carry(i) || fold_adc0(i) ||
          fold_constants(i)) {
        changed = true;
      } else {
        ++i;
      }
    }
    return changed;
  }

 private:
  std::vector<ir::Type_instruction>& v_;
  ir::Function& fn_;
  const AsmContext& ctx_;
  const SymbolAddrs* slots_;
  std::string prefix_;

  // The compare before a carry byte, rewritten to set the complement of
  // its carry. `first` is the index of its first instruction, `with` the
  // instructions that replace it one for one.
  struct Reversal {
    std::size_t first = 0;
    std::vector<ir::Type_instruction> with;
    // Whether the compare loads A with a copy of X or Y, which later
    // passes make a `CPX` or `CPY` that leaves A alone.
    bool takes_a = false;
  };

  // The compare that `finish` turns around with the rewrite, while
  // `feed` walks from the complement of its carry.
  std::optional<Reversal> reversal_;
  // Whether `consume` may spell a subtract of a constant plus the carry
  // with `EOR #$FF` (`feed`).
  bool complement_sbc_ = false;
  // Whether `walk` may stop at the add of a constant to a copy, which
  // leaves the sum as a byte, when nothing after it consumes the sum.
  bool partial_ = true;

  bool is_slot(const ir::Type_operand& op) const {
    const auto* d = as<ir::Data>(op);
    return d != nullptr && d->name.starts_with(prefix_);
  }

  bool dead_after(std::size_t idx, const ir::Type_operand& slot) const {
    return asm_dead_store::mem_dead_after(v_, idx, slot, ctx_, fn_.name, slots_);
  }

  // Removes the instructions at `drops`, and replaces those from
  // `r.first` up to `r.last` with `r.with`. No index in `drops` may lie
  // in that run.
  void apply(std::vector<std::size_t> drops, const Rewrite& r) {
    std::sort(drops.begin(), drops.end());
    std::vector<ir::Type_instruction> out;
    out.reserve(v_.size());
    std::size_t d = 0;
    for (std::size_t i = 0; i < v_.size(); ++i) {
      if (i == r.first) {
        out.insert(out.end(), r.with.begin(), r.with.end());
      }
      if (i >= r.first && i < r.last) continue;
      if (d < drops.size() && drops[d] == i) {
        ++d;
        continue;
      }
      out.push_back(std::move(v_[i]));
    }
    v_ = std::move(out);
  }

  // A byte that holds k plus the carry c (`carry`) or plus its
  // complement !c, mod 256.
  struct Held {
    bool carry = true;
    int k = 0;
    bool operator==(const Held&) const = default;
  };

  // The byte locations that hold the carry, or a constant plus the carry
  // or its complement, during the walk of `feed`. `a` is none when A
  // holds anything else.
  struct Copies {
    std::optional<Held> a;
    std::vector<std::pair<ir::Type_operand, Held>> slots;

    const Held* find(const ir::Type_operand& op) const {
      for (const auto& s : slots) {
        if (s.first == op) return &s.second;
      }
      return nullptr;
    }
    void erase(const ir::Type_operand& op) {
      std::erase_if(slots, [&](const auto& s) { return s.first == op; });
    }
    void set(const ir::Type_operand& op, Held h) {
      erase(op);
      slots.emplace_back(op, h);
    }
    bool holds(const ir::Type_operand& op) const { return find(op) != nullptr; }
  };

  static constexpr Held kCarry{.carry = true, .k = 0};
  static constexpr Held kNotCarry{.carry = false, .k = 0};

  // Returns whether an `ADC #k` or `SBC #k` with the carry in leaves the
  // flags that the add or subtract of the byte k + c (or k + !c) left
  // in their place, where they're read at `at`. They give the same A, N,
  // and Z. C differs only when that byte wraps to 0, from k = $FF, and V
  // only when it wraps from $7F to $80, from k = $7F.
  bool keeps_flags(std::size_t at, int k) const {
    return (k != 0xFF || c_dead_at(v_, at)) && (k != 0x7F || v_dead_at(v_, at));
  }

  // Returns whether the instruction reads a byte in `c.slots` in a way
  // the walk doesn't follow.
  static bool reads_copy(const ir::Type_instruction& ins, const Copies& c) {
    switch (ir::kind(ins)) {
      case ir::Kind_instruction::And:
        return c.holds(std::get<ir::And>(ins).src);
      case ir::Kind_instruction::Or:
        return c.holds(std::get<ir::Or>(ins).src);
      case ir::Kind_instruction::Xor: {
        const auto& x = std::get<ir::Xor>(ins);
        return c.holds(x.src1) || c.holds(x.src2);
      }
      case ir::Kind_instruction::BitTest:
        return c.holds(std::get<ir::BitTest>(ins).src);
      case ir::Kind_instruction::Inc:
        return c.holds(std::get<ir::Inc>(ins).dst);
      case ir::Kind_instruction::Dec:
        return c.holds(std::get<ir::Dec>(ins).dst);
      default:
        return false;
    }
  }

  // Follows the carry byte made at `i` to the instruction that reads it
  // back, and rewrites the two when it can.
  //
  // `SBC #k` subtracts k and the complement of the carry, so `y - (k +
  // c)` with c the carry folds only when c's compare is turned around to
  // set the complement. Where that would cost the compare A, as with a
  // copy of X that would otherwise become `CPX #n`, the subtract is
  // spelled `EOR #$FF; ADC #k; EOR #$FF` instead, which is ~(~y + k + c)
  // = y - k - c. That form leaves the same A, N, Z, and V as `SBC #k`
  // with the complement in, and the borrow in C where `SBC` leaves its
  // complement, so the carry has to be dead after it.
  bool feed(std::size_t i) {
    const auto start = carry_byte(v_, i);
    if (!start) return false;
    const auto from = [&](Held held) {
      Copies c;
      c.a = held;
      return walk(*start, *start + kMaxWalk, c, {i, i + 1});
    };
    // Each of these removes the carry byte up to its last reader, so
    // they come before the fold into only the add of a constant.
    partial_ = false;
    bool done = from(kCarry);
    std::optional<Reversal> rev;
    if (!done) rev = reversed_compare(i);
    const auto reversed = [&] {
      reversal_ = rev;
      const bool ok = from(kNotCarry);
      reversal_.reset();
      return ok;
    };
    if (!done && rev && !rev->takes_a) done = reversed();
    if (!done) {
      complement_sbc_ = true;
      done = from(kCarry);
      complement_sbc_ = false;
    }
    if (!done && rev && rev->takes_a) done = reversed();
    partial_ = true;
    return done || from(kCarry);
  }

  // Returns the reversal of the unsigned compare of a byte in memory and
  // a constant whose carry the carry byte at `i` turns into a byte. The
  // compare is `LDA a; SEC; SBC b` (C = a >= b), `LDA a; CLC; SBC b`
  // (C = a > b), or `LDA a; CMP b`, and its complement swaps a and b and
  // moves the constant by one where needed to keep the `SEC` form:
  //
  //   m >= n  =>  n-1 >= m      m > n  =>  n >= m
  //   n >= m  =>  m >= n+1      n > m  =>  m >= n
  //
  // Where n-1 or n+1 leaves the byte, the compare's carry doesn't depend
  // on m, and there's no reversal.
  std::optional<Reversal> reversed_compare(std::size_t i) const {
    if (i < 2 || !v_dead_at(v_, i)) return std::nullopt;
    std::size_t first = 0;
    bool strict = false;
    bool cmp = false;
    const ir::Type_operand* b = nullptr;
    if (const auto* s = sub_at(v_, i - 1); s != nullptr && i >= 3 &&
                                           (sec_at(v_, i - 2) || clc_at(v_, i - 2))) {
      first = i - 3;
      strict = clc_at(v_, i - 2);
      b = &s->src;
    } else if (const auto* k = as<ir::Compare>(v_[i - 1]); k != nullptr && k->left == kA) {
      first = i - 2;
      cmp = true;
      b = &k->right;
    } else {
      return std::nullopt;
    }
    const auto* ld = mov_at(v_, first);
    if (ld == nullptr || ld->dst != kA) return std::nullopt;
    const ir::Type_operand& a = ld->src;
    const auto memory = [](const ir::Type_operand& op) {
      return isa<ir::Data, ir::ZP, ir::IndexedData, ir::Frame, ir::Stack>(op);
    };
    const auto* na = as<ir::Imm>(a);
    const auto* nb = as<ir::Imm>(*b);
    long long n = 0;
    ir::Type_operand m;
    bool m_loaded = false;
    if (nb != nullptr && memory(a)) {
      n = static_cast<long long>(nb->value & 0xFF) - (strict ? 0 : 1);
      m = a;
      m_loaded = true;
    } else if (na != nullptr && memory(*b)) {
      n = static_cast<long long>(na->value & 0xFF) + (strict ? 0 : 1);
      m = *b;
    } else {
      return std::nullopt;
    }
    if (n < 0 || n > 0xFF) return std::nullopt;
    Reversal r{.first = first};
    const ir::Type_operand left = m_loaded ? ir::Type_operand{ir::Imm{.value = n}} : m;
    const ir::Type_operand right = m_loaded ? m : ir::Type_operand{ir::Imm{.value = n}};
    r.with.push_back(ir::Mov{.src = left, .dst = kA, .is_volatile = false});
    if (cmp) {
      r.with.push_back(ir::Compare{.left = kA, .right = right});
    } else {
      r.with.push_back(ir::SetCarry{});
      r.with.push_back(ir::Sub{.src = right, .dst = kA});
    }
    r.takes_a = m_loaded && copies_index(first, m);
    return r;
  }

  // Returns whether the byte `m` holds a copy of X or Y at `at`, stored
  // by an `STX m` or `STY m` that only stores of A into other bytes, and
  // arithmetic in A on constants and plain bytes, separate from `at`.
  bool copies_index(std::size_t at, const ir::Type_operand& m) const {
    const auto plain = [&](const ir::Type_operand& op) {
      return op != m && (isa<ir::Imm, ir::Data, ir::ZP>(op) || op == kA);
    };
    for (std::size_t k = at; k-- > 0;) {
      const auto& ins = v_[k];
      if (const auto* st = mov_at(v_, k)) {
        if (st->dst == m) return isa<ir::Reg>(st->src) && st->src != kA;
        if (st->src != kA && st->dst != kA) return false;
        if (!plain(st->src) || !plain(st->dst)) return false;
      } else if (const auto* a = add_at(v_, k)) {
        if (!plain(a->src)) return false;
      } else if (const auto* s = sub_at(v_, k)) {
        if (!plain(s->src)) return false;
      } else if (!isa<ir::SetCarry, ir::ClearCarry>(ins)) {
        return false;
      }
    }
    return false;
  }

  // Walks from `from` up to `end` with the copies `c`, the instructions
  // at `drops` to be removed when a consumer is found.
  bool walk(std::size_t from, std::size_t end, Copies c, std::vector<std::size_t> drops) {
    for (std::size_t j = from; j < v_.size() && j < end; ++j) {
      const auto& ins = v_[j];
      switch (ir::kind(ins)) {
        case ir::Kind_instruction::ClearCarry:
        case ir::Kind_instruction::SetCarry: {
          // An add of a constant goes on as a copy with a new k, unless
          // no consumer follows, and the add is then a consumer itself.
          Copies next = c;
          auto more = drops;
          const auto at = add_constant(j, next, more);
          if (at && walk(*at, end, next, more)) return true;
          if (at && !partial_) return false;
          return consume(j, c, drops);
        }
        case ir::Kind_instruction::LogicalShiftRight: {
          // With A holding the carry, as after `LDA t`, `LSR` sets C to
          // the carry again and leaves 0 in A.
          if (std::get<ir::LogicalShiftRight>(ins).dst != kA || c.a != kCarry ||
              !a_dead_at(v_, j + 1) || !flags_dead_at(v_, j + 1) || !v_dead_at(v_, j + 1)) {
            return false;
          }
          return finish(c, drops, Rewrite{.first = j, .last = j + 1, .with = {}});
        }
        case ir::Kind_instruction::Branch: {
          const auto label = branch_over(j, end, c, drops);
          if (!label) return false;
          j = *label;
          break;
        }
        default:
          if (!track(j, c, drops)) return false;
      }
    }
    return false;
  }

  // Follows the forward branch at `j` over code that keeps the carry, as
  // in `if (top < 0) top = 0;`, to a label that only the branch reaches.
  // Returns the label's index, with `c` the copies that both ways into
  // it leave, or none. The branch must read N or Z from an instruction
  // that stays, since a dropped one sets them from the carry's byte.
  std::optional<std::size_t> branch_over(std::size_t j, std::size_t end, Copies& c,
                                         std::vector<std::size_t>& drops) const {
    const auto& br = std::get<ir::Branch>(v_[j]);
    if (!isa<ir::EQ, ir::NE, ir::MI, ir::PL>(br.cond) || j == 0) return std::nullopt;
    const auto* test = as<ir::Mov>(v_[j - 1]);
    if (test == nullptr || !isa<ir::Reg>(test->dst) ||
        std::find(drops.begin(), drops.end(), j - 1) != drops.end()) {
      return std::nullopt;
    }
    Copies skipped = c;
    std::size_t p = j + 1;
    for (; p < v_.size() && p < end && !isa<ir::Label>(v_[p]); ++p) {
      if (!track(p, skipped, drops)) return std::nullopt;
    }
    if (p >= v_.size() || p >= end || std::get<ir::Label>(v_[p]).name != br.target ||
        label_uses(br.target) != 1 || skipped.slots.size() != c.slots.size()) {
      return std::nullopt;
    }
    // A slot whose copy the two ways leave differently would hold the
    // wrong byte on one of them, since its store is dropped.
    for (const auto& [slot, held] : c.slots) {
      const auto* s = skipped.find(slot);
      if (s == nullptr || *s != held) return std::nullopt;
    }
    if (skipped.a != c.a) {
      if (!a_dead_at(v_, p + 1)) return std::nullopt;
      c.a.reset();
    }
    return p;
  }

  // Follows an instruction that neither reads nor writes the carry
  // through the copies `c`, or returns false when it reads a copy in a
  // way the walk doesn't follow, or isn't such an instruction.
  bool track(std::size_t j, Copies& c, std::vector<std::size_t>& drops) const {
    const auto& ins = v_[j];
    switch (ir::kind(ins)) {
      case ir::Kind_instruction::Mov: {
        const auto& m = std::get<ir::Mov>(ins);
        if (m.is_volatile) {
          if (c.holds(m.src) || c.holds(m.dst) || (m.src == kA && c.a)) return false;
          if (kills_a(ins)) c.a.reset();
          return true;
        }
        if (m.src == kA) {
          if (is_slot(m.dst)) {
            if (c.a) {
              c.set(m.dst, *c.a);
              drops.push_back(j);
            } else {
              c.erase(m.dst);
            }
            return true;
          }
          if (c.a) return false;
          return !through_pointer(m.dst) || c.slots.empty();
        }
        if (m.dst == kA) {
          if (const auto* s = c.find(m.src)) {
            c.a = *s;
            drops.push_back(j);
          } else {
            c.a.reset();
          }
          return true;
        }
        if (c.holds(m.src)) return false;
        if (through_pointer(m.dst) && !c.slots.empty()) return false;
        c.erase(m.dst);
        if (kills_a(ins)) c.a.reset();
        return true;
      }
      case ir::Kind_instruction::Xor:
        if (c.a && c.a->k == 0 && is_eor_1(ins)) {
          c.a->carry = !c.a->carry;
          drops.push_back(j);
          return true;
        }
        [[fallthrough]];
      case ir::Kind_instruction::And:
      case ir::Kind_instruction::Or:
      case ir::Kind_instruction::Inc:
      case ir::Kind_instruction::Dec:
      case ir::Kind_instruction::BitTest:
        if (reads_copy(ins, c) || (c.a && reads_a(ins))) return false;
        if (kills_a(ins) || isa<ir::And, ir::Or, ir::Xor>(ins)) c.a.reset();
        return true;
      default:
        return false;
    }
  }

  // Returns the index after the add of a constant to a copy at the `CLC`
  // at `j`, `CLC; ADC #n` with A a copy or `LDA #n; CLC; ADC t` with `t`
  // a copy, which leaves A a copy with k + n, or none. The add's flags
  // are dropped, and nothing in the walk reads them.
  std::optional<std::size_t> add_constant(std::size_t j, Copies& c,
                                          std::vector<std::size_t>& drops) const {
    if (!clc_at(v_, j)) return std::nullopt;
    const auto* a = add_at(v_, j + 1);
    if (a == nullptr) return std::nullopt;
    const auto plus = [](int k, const ir::Imm& n) {
      return (k + static_cast<int>(static_cast<long long>(n.value & 0xFF))) & 0xFF;
    };
    if (const auto* n = as<ir::Imm>(a->src); n != nullptr && c.a) {
      c.a->k = plus(c.a->k, *n);
      drops.insert(drops.end(), {j, j + 1});
      return j + 2;
    }
    const auto* s = c.find(a->src);
    const auto* ld = j > 0 ? mov_at(v_, j - 1) : nullptr;
    const auto* n = ld != nullptr && ld->dst == kA ? as<ir::Imm>(ld->src) : nullptr;
    if (s == nullptr || c.a || n == nullptr) return std::nullopt;
    c.a = Held{.carry = s->carry, .k = plus(s->k, *n)};
    drops.insert(drops.end(), {j - 1, j, j + 1});
    return j + 2;
  }

  // Tries the consumers that start with the `CLC` or `SEC` at `j`.
  bool consume(std::size_t j, const Copies& c, const std::vector<std::size_t>& drops) {
    const bool clc = isa<ir::ClearCarry>(v_[j]);
    if (clc) {
      if (const auto* a = add_at(v_, j + 1)) {
        const auto* s = c.find(a->src);
        if (s != nullptr && s->carry && !c.a && keeps_flags(j + 2, s->k)) {
          return finish(c, drops,
                        Rewrite{j, j + 2, {ir::Add{.src = ir::Imm{.value = s->k}, .dst = kA}}});
        }
        if (s == nullptr && c.a && c.a->carry && !isa<ir::Reg>(a->src) &&
            keeps_flags(j + 2, c.a->k)) {
          return finish(c, drops,
                        Rewrite{j,
                                j + 2,
                                {ir::Mov{.src = a->src, .dst = kA, .is_volatile = false},
                                 ir::Add{.src = ir::Imm{.value = c.a->k}, .dst = kA}}});
        }
        if (s == nullptr && !c.a && clc_at(v_, j + 2)) {
          if (const auto* a2 = add_at(v_, j + 3)) {
            const auto* s2 = c.find(a2->src);
            if (s2 != nullptr && *s2 == kCarry && c_dead_at(v_, j + 4) && v_dead_at(v_, j + 4)) {
              return finish(c, drops, Rewrite{j, j + 4, {ir::Add{.src = a->src, .dst = kA}}});
            }
          }
        }
      }
      // The `> 255` compare of a 16-bit value whose high byte is the
      // carry. `CLC; SBC #$FF` always borrows, and `LDA t; SBC #0` then
      // leaves C = (t != 0), which is the carry.
      if (const auto* s1 = sub_at(v_, j + 1); s1 != nullptr && is_imm(s1->src, 0xFF)) {
        const auto* m = mov_at(v_, j + 2);
        const auto* s2 = sub_at(v_, j + 3);
        if (m != nullptr && m->dst == kA && s2 != nullptr && is_imm(s2->src, 0)) {
          const auto* s = c.find(m->src);
          if (s != nullptr && *s == kCarry && a_dead_at(v_, j + 4) && v_dead_at(v_, j + 4) &&
              flags_dead_at(v_, j + 4)) {
            return finish(c, drops, Rewrite{j, j + 4, {}});
          }
        }
      }
      return false;
    }
    const auto* sb = sub_at(v_, j + 1);
    if (sb == nullptr) return false;
    // The same compare as `>= 256`: `SEC; SBC #0` never borrows, and
    // `LDA t; SBC #1` then leaves C = (t != 0).
    if (is_imm(sb->src, 0)) {
      const auto* m = mov_at(v_, j + 2);
      const auto* s2 = sub_at(v_, j + 3);
      if (m != nullptr && m->dst == kA && s2 != nullptr && is_imm(s2->src, 1)) {
        const auto* t = c.find(m->src);
        if (t != nullptr && *t == kCarry && a_dead_at(v_, j + 4) && v_dead_at(v_, j + 4) &&
            flags_dead_at(v_, j + 4)) {
          return finish(c, drops, Rewrite{j, j + 4, {}});
        }
      }
    }
    const auto* s = c.find(sb->src);
    if (s != nullptr && !s->carry && !c.a && keeps_flags(j + 2, s->k)) {
      return finish(c, drops,
                    Rewrite{j, j + 2, {ir::Sub{.src = ir::Imm{.value = s->k}, .dst = kA}}});
    }
    if (complement_sbc_ && s != nullptr && s->carry && !c.a && c_dead_at(v_, j + 2) &&
        keeps_flags(j + 2, s->k)) {
      const ir::Type_operand ff = ir::Imm{.value = 0xFF};
      return finish(c, drops,
                    Rewrite{j,
                            j + 2,
                            {ir::Xor{.src1 = kA, .src2 = ff, .dst = kA},
                             ir::Add{.src = ir::Imm{.value = s->k}, .dst = kA},
                             ir::Xor{.src1 = kA, .src2 = ff, .dst = kA}}});
    }
    if (s == nullptr && !c.a && sec_at(v_, j + 2)) {
      if (const auto* sb2 = sub_at(v_, j + 3)) {
        const auto* s2 = c.find(sb2->src);
        if (s2 != nullptr && *s2 == kNotCarry && c_dead_at(v_, j + 4) && v_dead_at(v_, j + 4)) {
          return finish(c, drops, Rewrite{j, j + 4, {ir::Sub{.src = sb->src, .dst = kA}}});
        }
      }
    }
    return false;
  }

  // Applies the rewrite when every byte the carry was copied to is dead
  // after the consumer.
  bool finish(const Copies& c, const std::vector<std::size_t>& drops, const Rewrite& r) {
    for (const auto& [slot, carry] : c.slots) {
      if (!dead_after(r.last - 1, slot)) return false;
    }
    if (reversal_) {
      std::copy(reversal_->with.begin(), reversal_->with.end(),
                v_.begin() + static_cast<long>(reversal_->first));
    }
    apply(drops, r);
    return true;
  }

  // Folds the `ADC #0` at `i`, the byte plus the carry widened to
  // (lo, hi), and the add of y into one `ADC y`.
  bool widened_add(std::size_t i) {
    const auto* a0 = add_at(v_, i);
    if (a0 == nullptr || !is_imm(a0->src, 0)) return false;
    const auto* st_lo = mov_at(v_, i + 1);
    if (st_lo == nullptr || st_lo->src != kA || !is_slot(st_lo->dst)) return false;
    const auto& lo = st_lo->dst;
    if (carry_byte(v_, i + 2) != i + 4) return false;
    const auto* st_hi = mov_at(v_, i + 4);
    if (st_hi == nullptr || st_hi->src != kA || !is_slot(st_hi->dst) || st_hi->dst == lo) {
      return false;
    }
    const auto& hi = st_hi->dst;
    const auto* ld_lo = mov_at(v_, i + 5);
    if (ld_lo == nullptr || ld_lo->src != lo || ld_lo->dst != kA) return false;
    if (!clc_at(v_, i + 6)) return false;
    const auto* ay = add_at(v_, i + 7);
    if (ay == nullptr || ay->src == lo || ay->src == hi || isa<ir::Reg>(ay->src)) return false;
    const ir::Type_operand y = ay->src;
    if (!dead_after(i + 5, lo)) return false;
    // The high byte's add as `STA lo2; LDA hi; ADC #0; STA hi2`.
    if (const auto* st2 = mov_at(v_, i + 8);
        st2 != nullptr && st2->src == kA && st2->dst != hi && st2->dst != kA) {
      const auto* ld_hi = mov_at(v_, i + 9);
      const auto* a1 = add_at(v_, i + 10);
      const auto* st_hi2 = mov_at(v_, i + 11);
      if (ld_hi == nullptr || ld_hi->src != hi || ld_hi->dst != kA || a1 == nullptr ||
          !is_imm(a1->src, 0) || st_hi2 == nullptr || st_hi2->src != kA || !dead_after(i + 9, hi) ||
          !v_dead_at(v_, i + 12)) {
        return false;
      }
      const ir::Type_operand lo2 = st2->dst;
      const ir::Type_operand hi2 = st_hi2->dst;
      apply({},
            Rewrite{
                i,
                i + 12,
                {ir::Add{.src = y, .dst = kA}, ir::Mov{.src = kA, .dst = lo2, .is_volatile = false},
                 ir::Mov{.src = kZero, .dst = kA, .is_volatile = false}, ir::RotateLeft{.dst = kA},
                 ir::Mov{.src = kA, .dst = hi2, .is_volatile = false}}});
      return true;
    }
    // The high byte's add as `BCC L; INC hi; L:`.
    const auto* br = i + 8 < v_.size() ? as<ir::Branch>(v_[i + 8]) : nullptr;
    const auto* inc = i + 9 < v_.size() ? as<ir::Inc>(v_[i + 9]) : nullptr;
    const auto* lbl = i + 10 < v_.size() ? as<ir::Label>(v_[i + 10]) : nullptr;
    if (br == nullptr || !isa<ir::CC>(br->cond) || inc == nullptr || inc->dst != hi ||
        lbl == nullptr || lbl->name != br->target || label_uses(lbl->name) != 1 ||
        !c_dead_at(v_, i + 11) || !v_dead_at(v_, i + 11) || !flags_dead_at(v_, i + 11)) {
      return false;
    }
    apply(
        {},
        Rewrite{i,
                i + 11,
                {ir::Add{.src = y, .dst = kA}, ir::Mov{.src = kA, .dst = lo, .is_volatile = false},
                 ir::Mov{.src = kZero, .dst = kA, .is_volatile = false}, ir::RotateLeft{.dst = kA},
                 ir::Mov{.src = kA, .dst = hi, .is_volatile = false},
                 ir::Mov{.src = lo, .dst = kA, .is_volatile = false}}});
    return true;
  }

  // Returns how many branches and jumps go to the label `name`.
  int label_uses(const std::string& name) const {
    int n = 0;
    for (const auto& ins : v_) {
      if (const auto* b = as<ir::Branch>(ins); b != nullptr && b->target == name) ++n;
      if (const auto* j = as<ir::Jump>(ins); j != nullptr && j->target == name) ++n;
      if (const auto* t = as<ir::JumpTable>(ins)) {
        n += static_cast<int>(std::count(t->targets.begin(), t->targets.end(), name));
      }
    }
    return n;
  }

  // `ADC #0; CLC; ADC m` => `ADC m`, and `SBC #0; SEC; SBC m` => `SBC m`.
  // The two give the same A, N, and Z. The carry and overflow out of
  // `ADC m` differ only when `ADC #0` carries or overflows, so they must
  // be dead after unless an `LDA #k` just before rules that out. `ADC #0`
  // carries only from k = $FF and overflows only from $7F, and `SBC #0`
  // borrows only from 0 and overflows only from $80.
  bool fold_adc0(std::size_t i) {
    std::optional<long long> k;
    if (const auto* ld = i > 0 ? mov_at(v_, i - 1) : nullptr; ld != nullptr && ld->dst == kA) {
      if (const auto* imm = as<ir::Imm>(ld->src)) k = static_cast<long long>(imm->value & 0xFF);
    }
    const auto folds = [&](long long carry_from, long long overflow_from) {
      const bool c_kept = k && *k != carry_from;
      const bool v_kept = k && *k != overflow_from;
      return (c_kept || c_dead_at(v_, i + 3)) && (v_kept || v_dead_at(v_, i + 3));
    };
    if (const auto* a0 = add_at(v_, i); a0 != nullptr && is_imm(a0->src, 0)) {
      if (clc_at(v_, i + 1)) {
        if (const auto* a = add_at(v_, i + 2); a != nullptr && folds(0xFF, 0x7F)) {
          apply({}, Rewrite{i, i + 3, {ir::Add{.src = a->src, .dst = kA}}});
          return true;
        }
      }
    }
    if (const auto* s0 = sub_at(v_, i); s0 != nullptr && is_imm(s0->src, 0)) {
      if (sec_at(v_, i + 1)) {
        if (const auto* s = sub_at(v_, i + 2); s != nullptr && folds(0x00, 0x80)) {
          apply({}, Rewrite{i, i + 3, {ir::Sub{.src = s->src, .dst = kA}}});
          return true;
        }
      }
    }
    return false;
  }

  // `ADC #k; CLC; ADC #n` => `ADC #k+n`, and the same for each mix of
  // `ADC` and `SBC`, where a mix takes n from k. `EOR #$FF; ADC #k; EOR
  // #$FF` subtracts k and the complement of the carry, as `SBC #k` does
  // (`feed`), and takes n the same way. The two give the same A, N, and
  // Z, so the carry and overflow must be dead after. reassoc_offset
  // turns `x - 9 - (y >= 10)` into `(x - (y >= 10)) - 9`, which puts the
  // `SBC #9` after the consumer of the compare's carry.
  bool fold_constants(std::size_t i) {
    const auto imm = [](const ir::Type_operand& op) -> std::optional<int> {
      if (const auto* n = as<ir::Imm>(op)) return static_cast<int>(n->value & 0xFF);
      return std::nullopt;
    };
    const auto is_eor_ff = [&](std::size_t at) {
      const auto* x = at < v_.size() ? as<ir::Xor>(v_[at]) : nullptr;
      return x != nullptr && x->dst == kA &&
             ((x->src1 == kA && is_imm(x->src2, 0xFF)) || (x->src2 == kA && is_imm(x->src1, 0xFF)));
    };
    std::optional<int> k;
    bool sbc = false;
    std::size_t len = 1;
    if (const auto* a = add_at(v_, i)) {
      k = imm(a->src);
    } else if (const auto* s = sub_at(v_, i)) {
      k = imm(s->src);
      sbc = true;
    } else if (is_eor_ff(i) && is_eor_ff(i + 2)) {
      if (const auto* a2 = add_at(v_, i + 1)) k = imm(a2->src);
      sbc = true;
      len = 3;
    }
    if (!k) return false;
    const std::size_t t = i + len;
    std::optional<int> n;
    bool then_sbc = false;
    if (clc_at(v_, t)) {
      if (const auto* a = add_at(v_, t + 1)) n = imm(a->src);
    } else if (sec_at(v_, t)) {
      if (const auto* s = sub_at(v_, t + 1)) n = imm(s->src);
      then_sbc = true;
    }
    if (!n || !c_dead_at(v_, t + 2) || !v_dead_at(v_, t + 2)) return false;
    const ir::Type_operand sum = ir::Imm{.value = (*k + (sbc == then_sbc ? *n : -*n)) & 0xFF};
    Rewrite r{.first = i, .last = t + 2, .with = {}};
    if (len == 3) {
      const ir::Type_operand ff = ir::Imm{.value = 0xFF};
      r.with = {ir::Xor{.src1 = kA, .src2 = ff, .dst = kA}, ir::Add{.src = sum, .dst = kA},
                ir::Xor{.src1 = kA, .src2 = ff, .dst = kA}};
    } else if (sbc) {
      r.with = {ir::Sub{.src = sum, .dst = kA}};
    } else {
      r.with = {ir::Add{.src = sum, .dst = kA}};
    }
    apply({}, r);
    return true;
  }

  // Returns whether `op` names a byte of the symbol `name`, or its
  // address.
  static bool names(const ir::Type_operand& op, const std::string& name) {
    if (const auto* d = as<ir::Data>(op)) return d->name == name;
    if (const auto* l = as<ir::ImmLabelLow>(op)) return l->name == name;
    if (const auto* h = as<ir::ImmLabelHigh>(op)) return h->name == name;
    if (const auto* x = as<ir::IndexedData>(op)) return x->name == name;
    return false;
  }

  static bool touches(const ir::Type_instruction& ins, const std::string& name) {
    bool found = false;
    for_each_operand<true>(ins, [&](const ir::Type_operand& op) { found |= names(op, name); });
    return found;
  }

  // Returns whether the slot `c` holds 0 or 1 wherever it's read. That's
  // so when every store into `c` stores 0, 1, the carry as a byte, or
  // its complement, apart from the store at `assumed`, which stores the
  // carry out of a sum of two bytes and `c` itself, and so stores 0 or 1
  // when `c` holds 0 or 1.
  bool zero_or_one(const ir::Type_operand& c, std::size_t assumed) const {
    const std::string& name = std::get<ir::Data>(c).name;
    for (std::size_t k = 0; k < v_.size(); ++k) {
      if (!touches(v_[k], name)) continue;
      // Every operand that names the symbol is the slot itself, so its
      // address is never taken and no other byte of it is named.
      bool only_c = true;
      for_each_operand<true>(v_[k], [&](const ir::Type_operand& op) {
        if (names(op, name)) only_c &= op == c;
      });
      if (!only_c) return false;
      const auto* m = as<ir::Mov>(v_[k]);
      if (m == nullptr) {
        // A read, or `LSR c`, which turns 0 or 1 into 0.
        if (isa<ir::Add, ir::Sub, ir::Compare, ir::And, ir::Or, ir::Xor, ir::BitTest, ir::Push,
                ir::LogicalShiftRight>(v_[k])) {
          continue;
        }
        return false;
      }
      if (m->dst != c) continue;
      if (k == assumed || is_imm(m->src, 0) || is_imm(m->src, 1)) continue;
      if (m->src != kA) return false;
      if (k >= 2 && carry_byte(v_, k - 2) == k) continue;
      if (k >= 3 && is_eor_1(v_[k - 1]) && carry_byte(v_, k - 3) == k - 1) continue;
      if (const auto* ld = k >= 1 ? mov_at(v_, k - 1) : nullptr;
          ld != nullptr && ld->dst == kA && (is_imm(ld->src, 0) || is_imm(ld->src, 1))) {
        continue;
      }
      return false;
    }
    return true;
  }

  // Folds the sum of two bytes and a slot `c` that holds 0 or 1, as two
  // 16-bit adds from the `CLC` at `i`, into one `ADC`.
  //
  //   CLC; ADC y; STA t1; LDA #0; ADC #0; STA t0; LDA t1; CLC; ADC c
  //   STA lo; LDA t0; ADC #0; STA hi
  //     =>  LSR c; ADC y; STA lo; LDA #0; ROL; STA hi
  //
  // The sum is at most 511, so its high byte is the carry out of one
  // `ADC` with `c` as the carry in. `LSR c` leaves A alone and makes `c`
  // 0, and nothing reads `c` after it.
  bool zero_one_add(std::size_t i) {
    if (!clc_at(v_, i)) return false;
    const auto* a1 = add_at(v_, i + 1);
    const auto* st1 = mov_at(v_, i + 2);
    if (a1 == nullptr || isa<ir::Reg>(a1->src) || st1 == nullptr || st1->src != kA ||
        !is_slot(st1->dst) || carry_byte(v_, i + 3) != i + 5) {
      return false;
    }
    const auto& t1 = st1->dst;
    const auto* st0 = mov_at(v_, i + 5);
    const auto* ld1 = mov_at(v_, i + 6);
    const auto* a2 = add_at(v_, i + 8);
    if (st0 == nullptr || st0->src != kA || !is_slot(st0->dst) || st0->dst == t1 ||
        ld1 == nullptr || ld1->src != t1 || ld1->dst != kA || !clc_at(v_, i + 7) || a2 == nullptr ||
        !is_slot(a2->src)) {
      return false;
    }
    const auto& t0 = st0->dst;
    const auto& c = a2->src;
    const auto* st_lo = mov_at(v_, i + 9);
    const auto* ld0 = mov_at(v_, i + 10);
    const auto* a3 = add_at(v_, i + 11);
    const auto* st_hi = mov_at(v_, i + 12);
    if (c == t0 || c == t1 || a1->src == c || st_lo == nullptr || st_lo->src != kA ||
        st_lo->dst == kA || st_lo->dst == t0 || st_lo->dst == c || ld0 == nullptr ||
        ld0->src != t0 || ld0->dst != kA || a3 == nullptr || !is_imm(a3->src, 0) ||
        st_hi == nullptr || st_hi->src != kA) {
      return false;
    }
    if (!dead_after(i + 6, t1) || !dead_after(i + 10, t0) || !dead_after(i + 8, c) ||
        !v_dead_at(v_, i + 13) || !zero_or_one(c, st_hi->dst == c ? i + 12 : v_.size())) {
      return false;
    }
    const ir::Type_operand c_op = c;
    const ir::Type_operand y = a1->src;
    const ir::Type_operand lo = st_lo->dst;
    const ir::Type_operand hi = st_hi->dst;
    apply({}, Rewrite{i,
                      i + 13,
                      {ir::LogicalShiftRight{.dst = c_op}, ir::Add{.src = y, .dst = kA},
                       ir::Mov{.src = kA, .dst = lo, .is_volatile = false},
                       ir::Mov{.src = kZero, .dst = kA, .is_volatile = false},
                       ir::RotateLeft{.dst = kA},
                       ir::Mov{.src = kA, .dst = hi, .is_volatile = false}}});
    return true;
  }

  // Returns whether `ins` neither reads nor writes the carry nor names
  // the symbol `name`, and isn't a label or a transfer of control.
  static bool keeps_carry(const ir::Type_instruction& ins, const std::string& name) {
    return isa<ir::Mov, ir::Inc, ir::Dec, ir::And, ir::Or, ir::Xor, ir::BitTest>(ins) &&
           !touches(ins, name);
  }

  // Keeps in the flag the slot `c` that a loop carries from one pass to
  // the next, with the `LSR c` at `q` at the loop's top.
  //
  //   LDA #0; STA c            CLC
  //   H: ... LSR c ...    =>   H: ... ...
  //   LDA #0; ROL; STA c       ...
  //   ... BNE H                ... BNE H
  //
  // when nothing between the first store and H, between H and the `LSR`,
  // or between the last store and the branch touches the carry or `c`,
  // and nothing else in the function names `c`. A first store of 1 becomes
  // `SEC`. When the first store is `STA c` after an `LDA` of 0 or 1, only
  // the `STA` is replaced, and the `LDA` stays.
  bool loop_carry(std::size_t q) {
    const auto* lsr = as<ir::LogicalShiftRight>(v_[q]);
    if (lsr == nullptr || !is_slot(lsr->dst)) return false;
    const ir::Type_operand c = lsr->dst;
    const std::string& name = std::get<ir::Data>(c).name;
    std::size_t h = q;
    while (h > 0 && keeps_carry(v_[h - 1], name)) --h;
    if (h == 0 || !isa<ir::Label>(v_[h - 1])) return false;
    const std::string head = std::get<ir::Label>(v_[h - 1]).name;
    --h;
    if (!flags_dead_at(v_, q + 1) || label_uses(head) != 1) return false;
    // The branch back, and the carry turned into `c` before it.
    std::size_t b = q + 1;
    for (; b < v_.size(); ++b) {
      const auto* br = as<ir::Branch>(v_[b]);
      if (br != nullptr && br->target == head) break;
    }
    if (b >= v_.size()) return false;
    const auto& cond = std::get<ir::Branch>(v_[b]).cond;
    if (!isa<ir::EQ, ir::NE, ir::MI, ir::PL>(cond) || !c_dead_at(v_, b + 1)) return false;
    std::size_t s = b;  // the store of the carry into c
    while (s > q + 1 && keeps_carry(v_[s - 1], name)) --s;
    --s;
    const auto* st = mov_at(v_, s);
    if (st == nullptr || st->src != kA || st->dst != c || s < 2 || carry_byte(v_, s - 2) != s ||
        !a_dead_at(v_, s + 1) || !flags_dead_at(v_, s + 1)) {
      return false;
    }
    // The store of 0 or 1 that starts the loop.
    std::size_t e = h;
    while (e > 0 && keeps_carry(v_[e - 1], name)) --e;
    if (e == 0) return false;
    --e;
    const auto* init = mov_at(v_, e);
    if (init == nullptr || init->dst != c) return false;
    std::optional<bool> one;
    std::vector<std::size_t> drops = {q, s - 2, s - 1, s};
    Rewrite r;
    if (is_imm(init->src, 0) || is_imm(init->src, 1)) {
      if (!a_dead_at(v_, e + 1) || !flags_dead_at(v_, e + 1)) return false;
      one = is_imm(init->src, 1);
    } else if (const auto* ld = e > 0 ? mov_at(v_, e - 1) : nullptr;
               init->src == kA && ld != nullptr && ld->dst == kA &&
               (is_imm(ld->src, 0) || is_imm(ld->src, 1))) {
      one = is_imm(ld->src, 1);
    } else {
      return false;
    }
    int uses = 0;
    for (const auto& ins : v_) uses += touches(ins, name) ? 1 : 0;
    if (uses != 3) return false;
    r.first = e;
    r.last = e + 1;
    if (*one) {
      r.with.push_back(ir::SetCarry{});
    } else {
      r.with.push_back(ir::ClearCarry{});
    }
    apply(drops, r);
    return true;
  }
};

// Returns whether the value that X, Y, or the byte `t` holds after
// `instrs[idx]` is read on no path forward. It returns false for A.
bool dead_at_or_after(const ir::Function& fn, std::size_t idx, const ir::Type_operand& t,
                      const AsmContext& ctx, const SymbolAddrs* slots) {
  if (const auto* r = as<ir::Reg>(t)) {
    if (isa<ir::X>(r->reg)) return x_dead_at(fn.instructions, idx + 1);
    if (isa<ir::Y>(r->reg)) return y_dead_at(fn.instructions, idx + 1);
    return false;
  }
  return asm_dead_store::mem_dead_after(fn.instructions, idx, t, ctx, fn.name, slots);
}

// The carry out of a byte add is the high byte of the 9-bit sum, so the
// sum is at least a byte d when the carry is set or the low byte is at
// least d.
//
//   CLC; ADC n; STA m        CLC; ADC n; STA m
//   LDA #0; ADC #0; STA t    STA e
//   LDA m; STA e       ->    BCS .ninebit@N
//   CMP d                    CMP d
//   LDA t; SBC #0            BCC L
//   BCC L                  .ninebit@N:
//
// m may be X or Y, and there may be any number of stores like `STA m`
// and `STA e`, which stay. The way past the branch and L see the carry
// as before, and A, t, N, Z, and V have to be dead at both. A `BCS L`
// becomes `BCS L; CMP d; BCS L`. `i` is the index of the `ADC n`.
bool nine_bit_compare(ir::Function& fn, std::size_t i, const AsmContext& ctx,
                      const SymbolAddrs* slots, asdl::Int& counter) {
  auto& v = fn.instructions;
  if (add_at(v, i) == nullptr) return false;
  std::size_t j = i + 1;
  std::vector<ir::Type_operand> stored;
  for (; const auto* st = mov_at(v, j); ++j) {
    if (st->src != kA || !isa<ir::Data, ir::ZP, ir::Reg>(st->dst) || st->dst == kA) break;
    stored.push_back(st->dst);
  }
  const std::optional<std::size_t> k = carry_byte(v, j);
  if (!k || *k + 1 >= v.size()) return false;
  const auto* hi = mov_at(v, *k);
  const auto* lo = mov_at(v, *k + 1);
  if (hi == nullptr || hi->src != kA || !isa<ir::Data, ir::ZP, ir::Reg>(hi->dst) ||
      hi->dst == kA || lo == nullptr || lo->dst != kA ||
      std::find(stored.begin(), stored.end(), lo->src) == stored.end() || lo->src == hi->dst) {
    return false;
  }
  std::vector<ir::Type_instruction> with;
  std::size_t p = *k + 2;
  for (; const auto* st = mov_at(v, p); ++p) {
    if (st->src != kA || !isa<ir::Data, ir::ZP>(st->dst) || st->dst == hi->dst) break;
    with.push_back(*st);
  }
  if (p + 3 >= v.size()) return false;
  const auto* cmp = as<ir::Compare>(v[p]);
  const auto* reload = mov_at(v, p + 1);
  const auto* sub = sub_at(v, p + 2);
  const auto* br = as<ir::Branch>(v[p + 3]);
  if (cmp == nullptr || cmp->left != kA || cmp->right == hi->dst || isa<ir::Reg>(cmp->right) ||
      reload == nullptr || reload->src != hi->dst || reload->dst != kA || sub == nullptr ||
      !is_imm(sub->src, 0) || br == nullptr || !isa<ir::CC, ir::CS>(br->cond)) {
    return false;
  }
  // A compare through a pointer may be a volatile read
  // (`volatile_void_read_cmp`), which the rewrite skips when the carry
  // is set.
  if (through_pointer(cmp->right)) return false;
  // The rewrite drops the load of t, so a compare indexed by the
  // register t names would read with the index it held before.
  if (const auto* x = as<ir::IndexedData>(cmp->right); x != nullptr) {
    if (const auto* t_reg = as<ir::Reg>(hi->dst); t_reg != nullptr && t_reg->reg == x->index) {
      return false;
    }
  }
  const std::size_t b = p + 3;
  const LabelMap labels(v);
  const long target = labels.find(br->target);
  if (target < 0) return false;
  for (const std::size_t at : {b + 1, static_cast<std::size_t>(target)}) {
    if (!a_dead_at(v, labels, at) || !flags_dead_at(v, labels, at) || !v_dead_at(v, labels, at)) {
      return false;
    }
  }
  if (!dead_at_or_after(fn, p + 2, hi->dst, ctx, slots)) return false;
  const ir::Type_operand right = cmp->right;
  const std::string target_name = br->target;
  if (isa<ir::CS>(br->cond)) {
    with.insert(with.end(), {ir::Branch{.cond = ir::CS{}, .target = target_name},
                             ir::Compare{.left = kA, .right = right},
                             ir::Branch{.cond = ir::CS{}, .target = target_name}});
  } else {
    const std::string ge = ".ninebit@" + asdl::int_to_string(counter);
    counter += 1;
    with.insert(with.end(), {ir::Branch{.cond = ir::CS{}, .target = ge},
                             ir::Compare{.left = kA, .right = right},
                             ir::Branch{.cond = ir::CC{}, .target = target_name},
                             ir::Label{.name = ge}});
  }
  v.erase(v.begin() + static_cast<long>(j), v.begin() + static_cast<long>(b) + 1);
  v.insert(v.begin() + static_cast<long>(j), with.begin(), with.end());
  return true;
}

}  // namespace

asm_ast::Program apply_carry_feed(asm_ast::Program prog, const AsmContext& ctx,
                                  const SymbolAddrs* zp_slot_symbols) {
  asdl::Int counter = next_label_number(prog, {".ninebit@"});
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      FunctionRewriter rewriter(*fn, ctx, zp_slot_symbols);
      while (rewriter.step()) {
      }
      for (std::size_t i = 0; i < fn->instructions.size(); ++i) {
        nine_bit_compare(*fn, i, ctx, zp_slot_symbols, counter);
      }
    }
  }
  return prog;
}

}  // namespace c6502::passes
