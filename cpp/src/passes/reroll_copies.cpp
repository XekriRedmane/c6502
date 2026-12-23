// Turns a run of byte copies written out one by one into a loop.
//
// Pattern
//
// `win_save` in examples/ultima1/engine_popups.c copies the six Monitor
// bytes at $20-$25, which stuph.h declares as six objects, into a
// buffer, and the copies come out as six pairs of a load and a store.
//
//     LDA   MON_WNDLFT                LDX   #$05
//     STA   win_save_buf          .win_save@reroll@0:
//     LDA   MON_WNDWDTH       ->      LDA   MON_WNDLFT,X
//     STA   win_save_buf+1            STA   win_save_buf,X
//     ...                             DEX
//     LDA   MON_CV                    BPL   .win_save@reroll@0
//     STA   win_save_buf+5
//
// The copies read n consecutive bytes and write n consecutive bytes, so
// copy k is `dst[k] = src[k]`, and the loop does them all, from k = n-1
// down to 0. The 30 bytes become 10, and the 42 cycles become 85.
//
// Shapes
//
// A copy is a load into A, X, or Y and a store of that register, or a
// memory-to-memory `Mov`, neither volatile. Its source and its
// destination are each one of these.
//
//   * a `Data` byte, `name+off`, which the loop reads as `name+off,X` or
//     `name+off,Y`. The bytes of one run are those of one name, or are
//     runtime symbols and zero-page objects declared with an address,
//     whose addresses are final, so that six objects at consecutive
//     addresses count as one run. The linker can move apart two
//     zero-page objects without a declared address, so a run of those
//     stays within one name. A compiler slot (`__local_*`,
//     `__zpabi_*`) is left out, since the linker places each slot's
//     symbol on its own.
//   * a byte through a pointer, `(p),Y` with `LDY #off` (`IndirectZp`,
//     or `Indirect` through DPTR), which the loop reads as `(p),Y` with
//     Y counting. The offsets have to start at 0, where the count ends,
//     so when both sides go through pointers, their offsets are equal.
//
// The copies of a run are adjacent, and their sources are n
// consecutive bytes in any order that grows the range by one each time.
//
// Conditions
//
//   * No copy's source is another copy's destination, so the loop's
//     order gives the same bytes. Two `Data` names are different objects
//     (asm_aliasing.h), and a pointer may reach any byte other than a
//     name in the pointer proof (`unreachable_by_pointer`). A store
//     can't write a byte of the pointer the run reads through, nor of
//     the pointer it writes through, which a store can do when the
//     pointer's own bytes are where it may point. A user zero-page
//     pointer may point there, and so may a local in a compiler slot
//     whose address is taken.
//   * A, the counter, and the register that carried the bytes are dead
//     after the run, since the loop leaves the counter at $FF and A
//     with the byte at the lowest address, and so are N and Z, which
//     `DEX` sets. The loop leaves C and V alone, as the copies do. X
//     counts unless a side goes through a pointer, which needs Y, or X
//     is live after the run.
//   * The run has at most 128 copies, so that `BPL` ends the count, and
//     the loop is smaller than the copies.
//
// Sizes
//
// The loop is `LDX #n-1` (2), the load and the store, `DEX` (1), and
// `BPL` (2). An indexed byte in zero page takes 2 bytes with X and 3
// with Y, since the 6502 has no zero-page,Y form of `LDA` or `STA`. Any
// other indexed byte takes 3, and `(p),Y` takes 2. The size of the
// copies counts each pointer's `LDY #off` as `y_peephole` writes it, 2
// bytes for the first, 1 for an offset one away from the last, and none
// for the same offset. The pass weighs size alone, so a loop it makes
// is slower than the copies, as in `win_save`.
//
// The pass runs before `outline_runs`, which can't move a loop, since a
// loop holds a label. Copies that several places repeat can then cost
// more as loops than as one run that those places share. The pass
// can't run after `outline_runs`, since it reads liveness, which is
// wrong after `apply_jump_table_returns` (passes/CLAUDE.md).
#include "passes/reroll_copies.h"

#include <cstddef>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "passes/asm_aliasing.h"
#include "passes/asm_liveness.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::Int;
using ::c6502::asdl::isa;

using InstrVec = std::vector<ir::Type_instruction>;

constexpr std::size_t kMaxCopies = 128;

enum class Space { kNamed, kAbsolute, kPointer };

// One byte of a copy. `pos` is the offset from `name` for a named byte,
// the address for an absolute one, and the offset from the pointer for
// one through a pointer, whose zero-page address is `base` (-1 for
// DPTR). `unit_addr` is the byte's address in the unit's text, if it
// has one there. The linker can move a zero-page object without a
// declared address, but every use of its name in the unit moves with
// it, so `unit_addr` still tells whether the unit's text addresses the
// byte as zero page and whether the byte is in a pointer base.
struct Place {
  Space space;
  std::string name;
  Int offset = 0;
  Int pos = 0;
  Int base = 0;
  std::optional<Int> unit_addr;
};

std::optional<Place> place_of(const ir::Type_operand& op, const AsmContext& ctx) {
  if (const auto* d = as<ir::Data>(op)) {
    if (d->name.starts_with("__local_") || d->name.starts_with("__zpabi_")) {
      return std::nullopt;
    }
    const Int* addr = ctx.final_zp_address(d->name);
    if (addr == nullptr) {
      addr = ctx.layout.addr(d->name);
    }
    if (addr != nullptr) {
      return Place{.space = Space::kAbsolute, .name = d->name, .offset = d->offset,
                   .pos = *addr + d->offset, .unit_addr = *addr + d->offset};
    }
    std::optional<Int> unit_addr;
    if (const Int* zp = ctx.user_zp_address(d->name)) {
      unit_addr = *zp + d->offset;
    }
    return Place{.space = Space::kNamed, .name = d->name, .offset = d->offset,
                 .pos = d->offset, .unit_addr = unit_addr};
  }
  if (const auto* p = as<ir::IndirectZp>(op)) {
    return Place{.space = Space::kPointer, .pos = p->offset, .base = p->address};
  }
  if (const auto* p = as<ir::Indirect>(op)) {
    return Place{.space = Space::kPointer, .pos = p->offset, .base = -1};
  }
  return std::nullopt;
}

bool same_space(const Place& a, const Place& b) {
  if (a.space != b.space) {
    return false;
  }
  switch (a.space) {
    case Space::kNamed:
      return a.name == b.name;
    case Space::kPointer:
      return a.base == b.base;
    case Space::kAbsolute:
      return true;
  }
  return false;
}

struct Copy {
  Place src;
  Place dst;
  // The number of instructions the copy takes, one or two.
  std::size_t length;
  // A for a memory-to-memory `Mov`, which `asm_emit` writes through A.
  ir::Type_reg carrier;
};

std::optional<Copy> copy_at(const InstrVec& instrs, std::size_t i, const AsmContext& ctx) {
  const auto* first = as<ir::Mov>(instrs[i]);
  if (first == nullptr || first->is_volatile) {
    return std::nullopt;
  }
  const auto src = place_of(first->src, ctx);
  if (!src) {
    return std::nullopt;
  }
  if (const auto dst = place_of(first->dst, ctx)) {
    return Copy{.src = *src, .dst = *dst, .length = 1, .carrier = ir::A{}};
  }
  const auto* reg = as<ir::Reg>(first->dst);
  if (reg == nullptr || i + 1 >= instrs.size()) {
    return std::nullopt;
  }
  const auto* second = as<ir::Mov>(instrs[i + 1]);
  if (second == nullptr || second->is_volatile || second->src != first->dst) {
    return std::nullopt;
  }
  const auto dst = place_of(second->dst, ctx);
  // X and Y have no `(p),Y` load or store, so `asm_emit` carries such a
  // byte through A as well.
  if (!dst || (!isa<ir::A>(reg->reg) &&
               (src->space == Space::kPointer || dst->space == Space::kPointer))) {
    return std::nullopt;
  }
  return Copy{.src = *src, .dst = *dst, .length = 2, .carrier = reg->reg};
}

// Returns whether the bytes `a` and `b` may be the same.
bool may_overlap(const Place& a, const Place& b, const AsmContext& ctx) {
  if (a.space == Space::kPointer || b.space == Space::kPointer) {
    if (a.space == Space::kPointer && b.space == Space::kPointer) {
      return a.base != b.base || a.pos == b.pos;
    }
    const Place& other = a.space == Space::kPointer ? b : a;
    return other.space != Space::kNamed || !ctx.in_pointer_proof(other.name);
  }
  if (a.space != b.space || (a.space == Space::kNamed && a.name != b.name)) {
    return false;
  }
  return a.pos == b.pos;
}

// Returns whether a store to `dst` may write a byte of the pointer that
// `src` reads through.
bool writes_pointer(const Place& dst, const Place& src, const AsmContext& ctx) {
  if (src.space != Space::kPointer || !dst.unit_addr) {
    return false;
  }
  const Int base = src.base >= 0 ? src.base : ctx.layout.dptr;
  return *dst.unit_addr == base || *dst.unit_addr == base + 1;
}

// Returns whether a pointer may hold the address of the zero-page byte
// `addr`. The runtime's block has no address in the program, so no
// pointer reaches it. A byte of a user zero-page object may be reached,
// and so may a byte of a compiler slot unless the pointer proof names
// its object. That object is taken to be the slot at the highest address
// at or below `addr`, or each of the slots there when functions that
// never run at once share the byte. A longer slot of another function
// that starts below that one and also holds the byte isn't looked at.
// Without `slots`, every other byte may be reached.
bool pointer_may_reach(Int addr, const AsmContext& ctx, const SymbolAddrs* slots) {
  if (ctx.is_user_zp_byte(addr)) {
    return true;
  }
  if (ctx.layout.bytes().count(addr) != 0) {
    return false;
  }
  if (slots == nullptr) {
    return true;
  }
  std::optional<Int> start;
  for (const auto& [name, at] : *slots) {
    if (at <= addr && (!start || at > *start)) {
      start = at;
    }
  }
  if (!start) {
    return true;
  }
  for (const auto& [name, at] : *slots) {
    if (at == *start && !ctx.in_pointer_proof(name)) {
      return true;
    }
  }
  return false;
}

// Returns whether `dst` is written through a pointer that may point at
// its own bytes, as a user zero-page pointer or an address-taken local
// in a compiler slot may, so that a store through it moves the stores
// after it.
bool writes_own_pointer(const Place& dst, const AsmContext& ctx, const SymbolAddrs* slots) {
  return dst.space == Space::kPointer && dst.base >= 0 &&
         (pointer_may_reach(dst.base, ctx, slots) || pointer_may_reach(dst.base + 1, ctx, slots));
}

bool in_zero_page(const Place& p) { return p.unit_addr && *p.unit_addr <= 0xFF; }

// The size of an access to `p` written out, without a pointer's
// `LDY #off`.
int plain_size(const Place& p) {
  switch (p.space) {
    case Space::kNamed:
    case Space::kAbsolute:
      return in_zero_page(p) ? 2 : 3;
    case Space::kPointer:
      return 2;
  }
  return 3;
}

// The size of the loop's access to `p` indexed by X (`by_x`) or Y.
int indexed_size(const Place& p, bool by_x) {
  if (p.space == Space::kPointer) {
    return 2;
  }
  return by_x && in_zero_page(p) ? 2 : 3;
}

int straight_size(const std::vector<Copy>& run) {
  int size = 0;
  std::optional<Int> y;
  const auto access = [&](const Place& p) {
    size += plain_size(p);
    if (p.space != Space::kPointer) {
      return;
    }
    if (!y || (*y != p.pos && *y != p.pos + 1 && *y != p.pos - 1)) {
      size += 2;
    } else if (*y != p.pos) {
      size += 1;
    }
    y = p.pos;
  };
  for (const Copy& c : run) {
    access(c.src);
    access(c.dst);
  }
  return size;
}

// Returns the loop's operand for the bytes `places` of one side.
ir::Type_operand indexed(const std::vector<const Place*>& places, const ir::Type_reg& index) {
  const Place* low = places.front();
  for (const Place* p : places) {
    if (p->pos < low->pos) {
      low = p;
    }
  }
  if (low->space == Space::kPointer) {
    if (low->base < 0) {
      return ir::IndirectY{};
    }
    return ir::IndirectZpY{.address = low->base};
  }
  return ir::IndexedData{.name = low->name, .offset = low->offset, .index = index};
}

class Reroller {
 public:
  Reroller(const std::string& function, const InstrVec& instrs, const AsmContext& ctx,
           const SymbolAddrs* slots)
      : function_(function), instrs_(instrs), ctx_(ctx), slots_(slots), labels_(instrs) {}

  InstrVec run() {
    InstrVec out;
    out.reserve(instrs_.size());
    std::size_t i = 0;
    while (i < instrs_.size()) {
      const std::vector<Copy> group = run_at(i);
      std::size_t end = i;
      for (const Copy& c : group) {
        end += c.length;
      }
      if (group.size() >= 2) {
        if (auto loop = reroll(group, end)) {
          out.insert(out.end(), loop->begin(), loop->end());
          i = end;
          continue;
        }
      }
      out.push_back(instrs_[i]);
      i += 1;
    }
    return out;
  }

 private:
  // Returns the longest run of copies that starts at `i`.
  std::vector<Copy> run_at(std::size_t i) const {
    std::vector<Copy> group;
    Int low = 0;
    Int high = 0;
    for (std::size_t j = i; j < instrs_.size() && group.size() < kMaxCopies;) {
      const auto c = copy_at(instrs_, j, ctx_);
      if (!c) {
        break;
      }
      if (!group.empty()) {
        const Copy& first = group.front();
        if (!same_space(c->src, first.src) || !same_space(c->dst, first.dst) ||
            c->dst.pos - c->src.pos != first.dst.pos - first.src.pos ||
            (c->src.pos != low - 1 && c->src.pos != high + 1)) {
          break;
        }
      }
      low = group.empty() ? c->src.pos : std::min(low, c->src.pos);
      high = group.empty() ? c->src.pos : std::max(high, c->src.pos);
      group.push_back(*c);
      j += c->length;
    }
    return group;
  }

  // Returns the loop for the copies `group`, which end before
  // `instrs_[end]`, or none when a condition fails or the loop isn't
  // smaller.
  std::optional<InstrVec> reroll(const std::vector<Copy>& group, std::size_t end) {
    if (end >= instrs_.size()) {
      return std::nullopt;
    }
    for (std::size_t a = 0; a < group.size(); ++a) {
      if (writes_own_pointer(group[a].dst, ctx_, slots_)) {
        return std::nullopt;
      }
      for (std::size_t b = 0; b < group.size(); ++b) {
        if (writes_pointer(group[a].dst, group[b].src, ctx_) ||
            (a != b && may_overlap(group[a].src, group[b].dst, ctx_))) {
          return std::nullopt;
        }
      }
    }
    std::vector<const Place*> srcs;
    std::vector<const Place*> dsts;
    for (const Copy& c : group) {
      srcs.push_back(&c.src);
      dsts.push_back(&c.dst);
    }
    const auto low_pos = [](const std::vector<const Place*>& places) {
      Int low = places.front()->pos;
      for (const Place* p : places) {
        low = std::min(low, p->pos);
      }
      return low;
    };
    const Place& src = group.front().src;
    const Place& dst = group.front().dst;
    const bool src_ptr = src.space == Space::kPointer;
    const bool dst_ptr = dst.space == Space::kPointer;
    if ((src_ptr && low_pos(srcs) != 0) || (dst_ptr && low_pos(dsts) != 0)) {
      return std::nullopt;
    }
    if (!a_dead_at(instrs_, labels_, end) || !flags_dead_at(instrs_, labels_, end)) {
      return std::nullopt;
    }
    for (const Copy& c : group) {
      if ((isa<ir::X>(c.carrier) && !x_dead_at(instrs_, labels_, end)) ||
          (isa<ir::Y>(c.carrier) && !y_dead_at(instrs_, labels_, end))) {
        return std::nullopt;
      }
    }
    bool by_x = !src_ptr && !dst_ptr && x_dead_at(instrs_, labels_, end);
    if (!by_x && !y_dead_at(instrs_, labels_, end)) {
      return std::nullopt;
    }
    const int loop_size = 2 + indexed_size(src, by_x) + indexed_size(dst, by_x) + 1 + 2;
    if (loop_size >= straight_size(group)) {
      return std::nullopt;
    }
    const ir::Type_reg index = by_x ? ir::Type_reg{ir::X{}} : ir::Type_reg{ir::Y{}};
    const ir::Type_operand counter = ir::Reg{.reg = index};
    const ir::Type_operand a = ir::Reg{.reg = ir::A{}};
    const std::string label = fresh_label();
    return InstrVec{
        ir::Mov{.src = ir::Imm{.value = static_cast<Int>(group.size() - 1)}, .dst = counter},
        ir::Label{.name = label},
        ir::Mov{.src = indexed(srcs, index), .dst = a},
        ir::Mov{.src = a, .dst = indexed(dsts, index)},
        ir::Dec{.dst = counter},
        ir::Branch{.cond = ir::PL{}, .target = label},
    };
  }

  std::string fresh_label() {
    while (true) {
      // dasm scopes a `.` label to its SUBROUTINE, but the simulator's
      // assembler rejects the same label in two functions, so each
      // label carries its function's name.
      std::string name = "." + function_ + "@reroll@" + std::to_string(next_label_++);
      if (!labels_.contains(name)) {
        return name;
      }
    }
  }

  const std::string& function_;
  const InstrVec& instrs_;
  const AsmContext& ctx_;
  const SymbolAddrs* slots_;
  LabelMap labels_;
  int next_label_ = 0;
};

}  // namespace

asm_ast::Program apply_reroll_copies(asm_ast::Program prog, const AsmContext& ctx,
                                     const SymbolAddrs* slot_symbols) {
  const AsmContext proved = ctx.with_pointer_proof(unreachable_by_pointer(prog));
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      fn->instructions = Reroller(fn->name, fn->instructions, proved, slot_symbols).run();
    }
  }
  return prog;
}

}  // namespace c6502::passes
