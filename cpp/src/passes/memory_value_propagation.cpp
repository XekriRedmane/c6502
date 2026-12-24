// Memory-value propagation.
//
// The pass takes what each byte of memory holds before each instruction
// from `KnownStateAnalysis` (known_state.h), and rewrites an operand
// whose byte another operand gives as well, where that operand costs no
// more or lets a store go.
//
//   - An access through DPTR (`Indirect(off)` / `IndirectY`) becomes
//     `IndirectZp(N, off)` / `IndirectZpY(N)` where DPTR's two bytes
//     hold the values of the zero-page bytes at N and N+1.
//   - An access through a pointer whose two bytes hold `#<name` and
//     `#>name` goes to the label: `(N),Y` becomes `name,Y`, and the
//     constant-Y `IndirectZp(N, k)` becomes `Data(name, k)`. Such a
//     label is a local array of a function with a private pool, which
//     has a fixed address, as Zork's `print_number` keeps its digits in
//     (examples/zork/numbers.c). The pointer's stores then go when
//     nothing else reads them.
//   - An access through a zero-page pointer whose two bytes hold the
//     values of a user's zero-page pointer goes through that pointer.
//   - A read of a zero-page byte that holds an immediate or a half of a
//     label's address reads the immediate.
//   - In a `Mov`, a read of a zero-page byte that holds the value of an
//     element of a user's zero-page array reads the element.
//   - A read of one of the function's `__local_*` slots that holds the
//     value of a byte of a user's zero-page object or of HARGS, of a
//     byte of a static outside zero page, or, in a `Mov`, of an
//     `abs,X` / `abs,Y` element, reads that byte instead.
//
// Reads of a slot that copies another byte
//
// The last kind of rewrite pays only when the store into the slot goes
// with it, so a read of a slot takes its source only when every read
// that the slot's stores reach takes a source or a constant in its place
// (`allowed_slot_reads`). A load of an absolute `Data` byte or an
// `abs,X` / `abs,Y` element takes 3 bytes, where a load of the
// zero-page slot takes 2, and one cycle more, so at most two such reads
// of one store's value may take the longer form (`kMaxDearerReads`). A
// first walk of the rewriter only records the candidates.
//
// Each rewrite reads the same byte or the same value as the operand it
// replaces, and its code writes no register or flag that the old code
// leaves different. A constant-offset pointer access that becomes an
// absolute one drops its `LDY #off`, which leaves Y as it was, and the
// analysis takes Y to be unknown after the old access. So every fact the
// analysis gives for the input is true of the output, and the rewrites
// of one round are independent of each other.
//
// Where it runs
//
// After `replace_program_bare_exit`, so the operands are concrete, and
// inside the peephole fixed point. It overlaps with `apply_remat`'s and
// `mem_const_prop`'s rewrites of `Imm`, `Data`, and `ImmLabel` sources.
#include "passes/memory_value_propagation.h"

#include <algorithm>
#include <cstddef>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "passes/asm_aliasing.h"
#include "passes/asm_dead_store.h"
#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"
#include "passes/asm_operands.h"
#include "passes/known_state.h"
#include "passes/slot_prefix.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;
using K = ir::Kind_instruction;

constexpr int kMaxDearerReads = 2;

bool is_slot_name(std::string_view name) {
  return name.starts_with("__local_") || name.starts_with("__zpabi_");
}

bool is_local_slot_data(const ir::Type_operand& op) {
  const auto* d = as<ir::Data>(op);
  return d != nullptr && d->name.starts_with("__local_");
}

// Returns the zero-page address of the byte `op` names, when `op` is a
// `ZP` byte or a `Data` byte whose symbol `zp_addrs` places in zero
// page.
std::optional<long long> zp_addr(const ir::Type_operand& op, const SymbolAddrs& zp_addrs) {
  if (const auto* z = as<ir::ZP>(op)) {
    return static_cast<long long>(z->address + z->offset);
  }
  if (const auto* d = as<ir::Data>(op)) {
    const auto it = zp_addrs.find(d->name);
    if (it == zp_addrs.end() || it->second + d->offset > 0xFF) {
      return std::nullopt;
    }
    return static_cast<long long>(it->second + d->offset);
  }
  return std::nullopt;
}

// A read of the slot byte at zero-page address `second` by the
// instruction at index `first`.
using ReadKey = std::pair<std::size_t, long long>;

struct Ctx {
  const AsmContext& actx;
  const SymbolAddrs& zp_addrs;
  const KnownStateAnalysis& known;
  bool probing = false;
  // The candidate reads of slots, the slot at each candidate's address,
  // the candidates that take a longer form, and the candidates that
  // `allowed_slot_reads` lets take their source.
  std::set<ReadKey> probe;
  std::map<long long, ir::Type_operand> slots;
  std::set<ReadKey> dearer;
  std::set<ReadKey> allowed;
  std::size_t index = 0;
  // The prefixes of the function's own slots, the unit's addresses of
  // every slot, the addresses that two slots share, and those that two
  // of the function's own slots share (`names_base`).
  std::string own_zpabi;
  std::string own_local;
  std::set<long long> slot_addrs;
  std::set<long long> shared_slot;
  std::set<long long> shared_own;
  // The zero-page address of each of `known`'s locations, indexed by
  // `LocId`, with -1 for one outside zero page and -2 for one not yet
  // looked up.
  mutable std::vector<int> loc_zp;
};

// Returns the zero-page address of the byte that location `id` names.
std::optional<long long> loc_zp_addr(LocId id, const Ctx& ctx) {
  if (id >= ctx.loc_zp.size()) {
    ctx.loc_zp.resize(id + 1, -2);
  }
  if (ctx.loc_zp[id] == -2) {
    const auto addr = zp_addr(ctx.known.names().loc(id).op, ctx.zp_addrs);
    ctx.loc_zp[id] = addr ? static_cast<int>(*addr) : -1;
  }
  if (ctx.loc_zp[id] < 0) {
    return std::nullopt;
  }
  return ctx.loc_zp[id];
}

// What is known of one byte before an instruction: the value it holds,
// and the operands of the other bytes that hold the same value.
struct ByteView {
  std::optional<ir::Type_operand> value;
  std::vector<ir::Type_operand> same;
};

// Returns what is known of the byte `op` names in `s`. A zero-page byte
// may have facts under several operands, a `ZP` one and a symbol's,
// which name it alike.
ByteView view(const ir::Type_operand& op, const KnownState& s, const Ctx& ctx) {
  ByteView out;
  if (!s.reached || s.mem.empty()) {
    return out;
  }
  const auto take = [&](const ir::Type_operand& named) {
    if (!out.value) {
      out.value = ctx.known.mem_value(s, named);
    }
    for (ir::Type_operand& other : ctx.known.same_bytes(s, named)) {
      if (std::find(out.same.begin(), out.same.end(), other) == out.same.end()) {
        out.same.push_back(std::move(other));
      }
    }
  };
  if (const auto addr = zp_addr(op, ctx.zp_addrs)) {
    for (const MemFact& f : s.mem) {
      if (loc_zp_addr(f.loc, ctx) == addr) {
        take(ctx.known.names().loc(f.loc).op);
      }
    }
  } else if (fact_loc(op)) {
    take(op);
  }
  return out;
}

// Returns whether `op` is a byte of a user's zero-page object, which
// the linker doesn't move.
bool user_zp_byte(const ir::Type_operand& op, const Ctx& ctx) {
  const auto* d = as<ir::Data>(op);
  return d != nullptr && !is_zp_symbol(d->name) && zp_addr(op, ctx.zp_addrs).has_value();
}

bool hargs_byte(const ir::Type_operand& op) {
  const auto* d = as<ir::Data>(op);
  return d != nullptr && d->name == "HARGS";
}

bool in_zero_page(const std::string& name, asdl::Int offset, const Ctx& ctx) {
  if (const auto it = ctx.zp_addrs.find(name); it != ctx.zp_addrs.end()) {
    return it->second + offset <= 0xFF;
  }
  return ctx.actx.is_user_zp_global(name);
}

// Returns whether the `(zp),Y` base at address `addr`, whose byte `op`
// names, is written by `op`'s symbol in the emitted code. The operand
// keeps only the unit's address, and `Emitter::pick_symbol` names it by
// one of the function's own slots first, and then by a slot that the
// function names. Several functions' slots can share an address in the
// unit, and the linker may place them apart, so a callee's parameter
// slot that still holds a copied pointer after the call may be written
// by the name of another callee's slot at the same address, which
// holds something else. So the base is one of the function's own
// slots, which no other of them shares, or another function's slot
// that no slot shares, or a byte that no slot symbol names, such as a
// caller-saved byte at a fixed address, which keeps its address.
bool names_base(const ir::Type_operand& op, long long addr, const Ctx& ctx) {
  const auto* d = as<ir::Data>(op);
  if (d == nullptr || !is_slot_name(d->name)) {
    return true;
  }
  if (d->name.starts_with(ctx.own_zpabi) || d->name.starts_with(ctx.own_local)) {
    return !ctx.shared_own.contains(addr);
  }
  return !ctx.shared_slot.contains(addr);
}

// Returns the address N of a zero-page pair whose two bytes hold what
// the pair at `base` holds, other than `base` itself. With `fixed`, both
// of N's bytes are `user_zp_byte`s, and N is below `base` when `base`
// is a user's byte too, so that two user pointers holding one value
// don't rewrite into each other in every sweep of the fixed point.
// Without it, both bytes are `names_base`.
std::optional<long long> copied_pair(long long base, const KnownState& s, const Ctx& ctx, bool fixed) {
  const ByteView lo = view(ir::ZP{.address = base, .offset = 0}, s, ctx);
  if (lo.same.empty()) {
    return std::nullopt;
  }
  const ByteView hi = view(ir::ZP{.address = base + 1, .offset = 0}, s, ctx);
  const bool user_base = ctx.actx.is_user_zp_byte(base);
  for (const ir::Type_operand& l : lo.same) {
    const auto la = zp_addr(l, ctx.zp_addrs);
    if (!la || *la == base || (fixed && (!user_zp_byte(l, ctx) || (user_base && *la > base))) ||
        (!fixed && !names_base(l, *la, ctx))) {
      continue;
    }
    for (const ir::Type_operand& h : hi.same) {
      if (zp_addr(h, ctx.zp_addrs) == *la + 1 &&
          (fixed ? user_zp_byte(h, ctx) : names_base(h, *la + 1, ctx))) {
        return *la;
      }
    }
  }
  return std::nullopt;
}

std::optional<ir::Type_operand> op_for_dptr(const ir::Type_operand& op, long long base) {
  if (const auto* ind = as<ir::Indirect>(op)) {
    return ir::IndirectZp{.address = base, .offset = ind->offset};
  }
  if (isa<ir::IndirectY>(op)) {
    return ir::IndirectZpY{.address = base};
  }
  return std::nullopt;
}

std::optional<ir::Type_operand> label_pointer_operand(const ir::Type_operand& op, const KnownState& s,
                                                      const Ctx& ctx) {
  long long base = 0;
  bool y_form = false;
  asdl::Int k = 0;
  if (const auto* ind = as<ir::Indirect>(op)) {
    base = static_cast<long long>(ctx.actx.layout.dptr);
    k = ind->offset;
  } else if (isa<ir::IndirectY>(op)) {
    base = static_cast<long long>(ctx.actx.layout.dptr);
    y_form = true;
  } else if (const auto* zp = as<ir::IndirectZp>(op)) {
    base = static_cast<long long>(zp->address);
    k = zp->offset;
  } else if (const auto* zpy = as<ir::IndirectZpY>(op)) {
    base = static_cast<long long>(zpy->address);
    y_form = true;
  } else {
    return std::nullopt;
  }
  const ByteView lo = view(ir::ZP{.address = base, .offset = 0}, s, ctx);
  const auto* l = lo.value ? as<ir::ImmLabelLow>(*lo.value) : nullptr;
  if (l == nullptr) {
    return std::nullopt;
  }
  const ByteView hi = view(ir::ZP{.address = base + 1, .offset = 0}, s, ctx);
  const auto* h = hi.value ? as<ir::ImmLabelHigh>(*hi.value) : nullptr;
  if (h == nullptr || h->name != l->name || h->offset != l->offset) {
    return std::nullopt;
  }
  // An offset from 0x8000 up is most often a negative one taken modulo
  // 2^16, such as `BUF - 0xB0` folded to `BUF+65360`. In an absolute
  // operand it gives the linker an address past 0xFFFF, which it refuses.
  if (l->offset >= 0x8000) {
    return std::nullopt;
  }
  if (y_form) {
    return ir::IndexedData{.name = l->name, .offset = l->offset, .index = ir::Y{}};
  }
  return slot_byte_data(l->name, l->offset + k);
}

std::optional<ir::Type_operand> copied_pointer_operand(const ir::Type_operand& op, const KnownState& s,
                                                       const Ctx& ctx) {
  if (const auto* zp = as<ir::IndirectZp>(op)) {
    if (const auto n = copied_pair(static_cast<long long>(zp->address), s, ctx, true)) {
      return ir::IndirectZp{.address = *n, .offset = zp->offset};
    }
  } else if (const auto* zpy = as<ir::IndirectZpY>(op)) {
    if (const auto n = copied_pair(static_cast<long long>(zpy->address), s, ctx, true)) {
      return ir::IndirectZpY{.address = *n};
    }
  }
  return std::nullopt;
}

// Returns `source` for the read of slot `op` when the read may take it.
// In the first walk, records the read as a candidate and returns none.
std::optional<ir::Type_operand> slot_read(const ir::Type_operand& op, ir::Type_operand source, bool dearer,
                                          Ctx& ctx) {
  const ReadKey key{ctx.index, *zp_addr(op, ctx.zp_addrs)};
  if (ctx.probing) {
    ctx.probe.insert(key);
    ctx.slots.emplace(key.second, op);
    if (dearer) {
      ctx.dearer.insert(key);
    }
    return std::nullopt;
  }
  if (!ctx.allowed.contains(key)) {
    return std::nullopt;
  }
  return source;
}

// In the first walk, records a read of slot `op` that the output won't
// have, which keeps no store into the slot.
void gone(const ir::Type_operand& op, Ctx& ctx) {
  if (ctx.probing && is_local_slot_data(op)) {
    if (const auto addr = zp_addr(op, ctx.zp_addrs)) {
      ctx.probe.insert(ReadKey{ctx.index, *addr});
    }
  }
}

// Returns what a read of `op` in the state `s` may read in its place.
// `indexed` allows an `abs,X` / `abs,Y` element. Only a read of zero
// page is rewritten, and `mem_const_prop` replaces the reads of other
// bytes that hold an immediate.
std::optional<ir::Type_operand> rewrite_src(const ir::Type_operand& op, const KnownState& s, Ctx& ctx,
                                            bool indexed) {
  if (!zp_addr(op, ctx.zp_addrs)) {
    return std::nullopt;
  }
  const ByteView v = view(op, s, ctx);
  if (v.value) {
    gone(op, ctx);
    return v.value;
  }
  // An element of a zero-page array costs what the zero-page byte does,
  // so any zero-page byte that copies one reads the element. The read
  // of an element is never rewritten back.
  if (indexed) {
    for (const ir::Type_operand& m : v.same) {
      if (const auto* x = as<ir::IndexedData>(m);
          x != nullptr && !is_slot_name(x->name) && in_zero_page(x->name, x->offset, ctx)) {
        return m;
      }
    }
  }
  if (!is_local_slot_data(op)) {
    return std::nullopt;
  }
  for (const ir::Type_operand& m : v.same) {
    if (user_zp_byte(m, ctx)) {
      return slot_read(op, m, false, ctx);
    }
  }
  for (const ir::Type_operand& m : v.same) {
    if (hargs_byte(m)) {
      return slot_read(op, m, false, ctx);
    }
  }
  for (const ir::Type_operand& m : v.same) {
    const auto* d = as<ir::Data>(m);
    if (d != nullptr && !is_slot_name(d->name) && !zp_addr(m, ctx.zp_addrs)) {
      return slot_read(op, m, !in_zero_page(d->name, d->offset, ctx), ctx);
    }
  }
  if (!indexed) {
    return std::nullopt;
  }
  for (const ir::Type_operand& m : v.same) {
    if (const auto* x = as<ir::IndexedData>(m); x != nullptr && !is_slot_name(x->name)) {
      return slot_read(op, m, true, ctx);
    }
  }
  return std::nullopt;
}

template <class Fn>
bool rewrite_reads(ir::Type_instruction& instr, Fn&& fn, bool push) {
  switch (ir::kind(instr)) {
    case K::Add: {
      auto& i = std::get<ir::Add>(instr);
      if (auto n = fn(i.src)) {
        i.src = std::move(*n);
        return true;
      }
      return false;
    }
    case K::Sub: {
      auto& i = std::get<ir::Sub>(instr);
      if (auto n = fn(i.src)) {
        i.src = std::move(*n);
        return true;
      }
      return false;
    }
    case K::And: {
      auto& i = std::get<ir::And>(instr);
      if (auto n = fn(i.src)) {
        i.src = std::move(*n);
        return true;
      }
      return false;
    }
    case K::Or: {
      auto& i = std::get<ir::Or>(instr);
      if (auto n = fn(i.src)) {
        i.src = std::move(*n);
        return true;
      }
      return false;
    }
    case K::Xor: {
      auto& i = std::get<ir::Xor>(instr);
      auto n1 = fn(i.src1);
      auto n2 = fn(i.src2);
      if (n1) {
        i.src1 = std::move(*n1);
      }
      if (n2) {
        i.src2 = std::move(*n2);
      }
      return n1 || n2;
    }
    case K::Compare: {
      auto& i = std::get<ir::Compare>(instr);
      if (auto n = fn(i.right)) {
        i.right = std::move(*n);
        return true;
      }
      return false;
    }
    case K::Push: {
      if (!push) {
        return false;
      }
      auto& i = std::get<ir::Push>(instr);
      if (auto n = fn(i.src)) {
        i.src = std::move(*n);
        return true;
      }
      return false;
    }
    default:
      return false;
  }
}

// Rewrites the pointer operands of `instr` with `fn`. A `Mov` into Y
// keeps its source and a `Mov` from X or Y keeps its destination, since
// the 6502 has no `LDY abs,Y` and no `STX` / `STY` with an index of Y,
// and a `Mov` keeps both when both would become `IndexedData`.
template <class Fn>
void rewrite_operands(ir::Type_instruction& instr, Fn&& fn) {
  if (auto* mov = as<ir::Mov>(instr)) {
    std::optional<ir::Type_operand> new_src;
    std::optional<ir::Type_operand> new_dst;
    const auto* dst_reg = as<ir::Reg>(mov->dst);
    const auto* src_reg = as<ir::Reg>(mov->src);
    if (!(dst_reg != nullptr && isa<ir::Y>(dst_reg->reg))) {
      new_src = fn(mov->src);
    }
    if (!(src_reg != nullptr && isa<ir::X, ir::Y>(src_reg->reg))) {
      new_dst = fn(mov->dst);
    }
    const ir::Type_operand& src = new_src ? *new_src : mov->src;
    const ir::Type_operand& dst = new_dst ? *new_dst : mov->dst;
    if (isa<ir::IndexedData>(src) && isa<ir::IndexedData>(dst)) {
      return;
    }
    if (new_src) {
      mov->src = std::move(*new_src);
    }
    if (new_dst) {
      mov->dst = std::move(*new_dst);
    }
    return;
  }
  rewrite_reads(instr, fn, false);
}

void rewrite_instr(ir::Type_instruction& instr, const KnownState& s, Ctx& ctx) {
  if (!s.reached) {
    return;
  }
  // The search for a copy of DPTR runs at the first access through it,
  // since most instructions make none.
  std::optional<std::optional<long long>> dptr_copy;
  const auto through_dptr = [&](const ir::Type_operand& op) -> std::optional<ir::Type_operand> {
    if (!isa<ir::Indirect>(op) && !isa<ir::IndirectY>(op)) {
      return std::nullopt;
    }
    if (!dptr_copy) {
      dptr_copy = copied_pair(static_cast<long long>(ctx.actx.layout.dptr), s, ctx, false);
    }
    return *dptr_copy ? op_for_dptr(op, **dptr_copy) : std::nullopt;
  };
  if (auto* mov = as<ir::Mov>(instr)) {
    if (auto src = through_dptr(mov->src)) {
      mov->src = std::move(*src);
    }
    if (auto dst = through_dptr(mov->dst)) {
      mov->dst = std::move(*dst);
    }
  } else {
    rewrite_reads(instr, through_dptr, false);
  }
  rewrite_operands(instr, [&](const ir::Type_operand& op) { return label_pointer_operand(op, s, ctx); });
  rewrite_operands(instr, [&](const ir::Type_operand& op) { return copied_pointer_operand(op, s, ctx); });
  if (auto* mov = as<ir::Mov>(instr)) {
    // A volatile read has to happen, and a move of a byte to itself has
    // no code.
    if (mov->is_volatile || mov->src == mov->dst) {
      return;
    }
    const auto* r = as<ir::Reg>(mov->dst);
    auto src = rewrite_src(mov->src, s, ctx, true);
    if (!src) {
      return;
    }
    // The 6502 has no `LDX abs,X` or `LDY abs,Y`.
    if (const auto* x = as<ir::IndexedData>(*src)) {
      if (r != nullptr && r->reg.index() == x->index.index()) {
        return;
      }
    }
    mov->src = std::move(*src);
    return;
  }
  rewrite_reads(instr, [&](const ir::Type_operand& op) { return rewrite_src(op, s, ctx, false); }, true);
}

class Webs {
 public:
  std::size_t find(std::size_t x) {
    parent_.try_emplace(x, x);
    std::size_t root = x;
    while (parent_.at(root) != root) {
      root = parent_.at(root);
    }
    while (x != root) {
      std::size_t& p = parent_.at(x);
      x = p;
      p = root;
    }
    return root;
  }
  void join(std::size_t a, std::size_t root) { parent_[find(a)] = root; }

 private:
  std::map<std::size_t, std::size_t> parent_;
};

// Returns the candidate reads that may take their source, which are
// those whose web reaches only candidate reads, at most
// `kMaxDearerReads` of them dearer. The stores of a slot that reach one
// read are in one web, so two reads that share a store are in one web.
// The reads and writes of each instruction come from its memory
// effects.
std::set<ReadKey> allowed_slot_reads(Instrs instrs, const Ctx& ctx, const MayAliasOptions& alias) {
  std::set<ReadKey> out;
  const LabelMap labels(instrs);
  const std::size_t n = instrs.size();
  for (const auto& [addr, slot] : ctx.slots) {
    std::vector<bool> reads(n);
    std::vector<bool> writes(n);
    std::vector<bool> kills(n);
    for (std::size_t i = 0; i < n; ++i) {
      const MemEffects& me = ctx.known.memory_of(i);
      reads[i] = std::any_of(me.reads.begin(), me.reads.end(),
                             [&](const MemLoc& r) { return may_alias(r, slot, ctx.actx, alias); });
      writes[i] = std::any_of(me.writes.begin(), me.writes.end(),
                              [&](const MemLoc& w) { return may_alias(w, slot, ctx.actx, alias); });
      kills[i] = std::find(me.writes.begin(), me.writes.end(), operand_loc(slot)) != me.writes.end();
    }
    // The stores that may reach each instruction.
    std::vector<std::optional<std::set<std::size_t>>> in(n);
    std::vector<std::size_t> work;
    if (n != 0) {
      in[0].emplace();
      work.push_back(0);
    }
    while (!work.empty()) {
      const std::size_t i = work.back();
      work.pop_back();
      std::set<std::size_t> after;
      if (!kills[i]) {
        after = *in[i];
      }
      if (writes[i]) {
        after.insert(i);
      }
      for (const std::size_t next : asm_dead_store::successors(instrs, i, labels)) {
        auto& into = in[next];
        const bool first = !into;
        if (first) {
          into.emplace();
        }
        const std::size_t before = into->size();
        into->insert(after.begin(), after.end());
        if (first || into->size() != before) {
          work.push_back(next);
        }
      }
    }
    Webs webs;
    std::vector<std::pair<ReadKey, std::size_t>> read_webs;
    for (std::size_t i = 0; i < n; ++i) {
      // A read that the analysis doesn't reach never runs, and the
      // passes that decide the branch before it drop it.
      if (!reads[i] || !in[i] || in[i]->empty() || !ctx.known.before(i).reached) {
        continue;
      }
      const std::size_t first = *in[i]->begin();
      const std::size_t root = webs.find(first);
      for (const std::size_t d : *in[i]) {
        webs.join(d, root);
      }
      read_webs.emplace_back(ReadKey{i, addr}, first);
    }
    std::set<std::size_t> bad;
    std::map<std::size_t, int> dearer;
    for (const auto& [key, web] : read_webs) {
      if (!ctx.probe.contains(key)) {
        bad.insert(webs.find(web));
      }
      if (ctx.dearer.contains(key)) {
        ++dearer[webs.find(web)];
      }
    }
    for (const auto& [root, count] : dearer) {
      if (count > kMaxDearerReads) {
        bad.insert(root);
      }
    }
    for (const auto& [key, web] : read_webs) {
      if (ctx.probe.contains(key) && !bad.contains(webs.find(web))) {
        out.insert(key);
      }
    }
  }
  return out;
}

// What one round of rewrites did to a function.
enum class Round { kNone, kSameWrites, kOtherWrites };

// Rewrites `fn` with the facts of one analysis. Returns whether it
// changed `fn`, and whether a rewritten instruction writes other
// registers, flags, or memory than before.
Round rewrite_once(ir::Function& fn, const AsmContext& actx, const SymbolAddrs& zp_addrs,
                   const CallWrites& summaries) {
  const NameSet taken = asm_dead_store::collect_address_taken_names(fn.instructions);
  const std::string prefix = local_slot_prefix(fn.name);
  const MayAliasOptions alias{.zp_slot_symbols = &zp_addrs,
                              .local_prefix = prefix,
                              .address_taken = &taken,
                              .call_writes = &summaries};
  std::vector<ir::Type_instruction> out;
  {
    const KnownStateAnalysis known(fn.instructions, KnownStateOptions{.ctx = &actx, .alias = alias});
    Ctx ctx{.actx = actx,
            .zp_addrs = zp_addrs,
            .known = known,
            .own_zpabi = zpabi_slot_prefix(fn.name),
            .own_local = prefix};
    std::set<long long> own_addrs;
    for (const auto& [name, slot_addr] : zp_addrs) {
      const auto addr = static_cast<long long>(slot_addr);
      if (!is_slot_name(name)) {
        continue;
      }
      if (!ctx.slot_addrs.insert(addr).second) {
        ctx.shared_slot.insert(addr);
      }
      if ((name.starts_with(ctx.own_zpabi) || name.starts_with(ctx.own_local)) &&
          !own_addrs.insert(addr).second) {
        ctx.shared_own.insert(addr);
      }
    }
    const auto walk = [&] {
      out = fn.instructions;
      for (std::size_t i = 0; i < out.size(); ++i) {
        ctx.index = i;
        rewrite_instr(out[i], known.before(i), ctx);
      }
    };
    ctx.probing = true;
    walk();
    if (!ctx.probe.empty()) {
      ctx.allowed = allowed_slot_reads(fn.instructions, ctx, alias);
      if (!ctx.allowed.empty()) {
        ctx.probing = false;
        walk();
      }
    }
  }
  Round round = Round::kNone;
  for (std::size_t i = 0; i < out.size() && round != Round::kOtherWrites; ++i) {
    if (out[i] == fn.instructions[i]) {
      continue;
    }
    round = effects(out[i]).writes != effects(fn.instructions[i]).writes ||
                    memory_effects(out[i]).writes != memory_effects(fn.instructions[i]).writes
                ? Round::kOtherWrites
                : Round::kSameWrites;
  }
  if (round != Round::kNone) {
    fn.instructions = std::move(out);
  }
  return round;
}

// Rewrites `fn` until a round leaves what each instruction writes as it
// was, and returns whether `fn` changed. A rewrite that changes what an
// instruction writes can keep a fact alive past it, as a store through
// DPTR that comes to name the label DPTR points to no longer forgets
// DPTR's value, and the fact then allows the next rewrite. The rewrites
// therefore repeat after such a round, up to a limit past which the
// peephole fixed point reports a pass that never settles. A rewrite
// that keeps the writes reads the same value as before, and on golden/
// a round after such rewrites alone rewrote nothing.
bool rewrite_function(ir::Function& fn, const AsmContext& actx, const SymbolAddrs& zp_addrs,
                      const CallWrites& summaries) {
  constexpr int kMaxRounds = 256;
  bool changed = false;
  for (int k = 0; k < kMaxRounds; ++k) {
    const Round round = rewrite_once(fn, actx, zp_addrs, summaries);
    changed = changed || round != Round::kNone;
    if (round != Round::kOtherWrites) {
      break;
    }
  }
  return changed;
}

}  // namespace

asm_ast::Program apply_memory_value_propagation(asm_ast::Program prog, const AsmContext& ctx,
                                                const SymbolAddrs* zp_symbol_addrs,
                                                const NameSet& noreturn, SummaryMemo* memo) {
  if (memo != nullptr && memo->unchanged.unchanged(prog)) {
    return prog;
  }
  SymbolAddrs addrs = runtime_zp_addrs(ctx);
  if (zp_symbol_addrs != nullptr) {
    for (const auto& [name, addr] : *zp_symbol_addrs) {
      addrs[name] = addr;
    }
  }
  const CallWrites summaries = memo != nullptr ? call_writes(prog, noreturn, *memo) : call_writes(prog, noreturn);
  return rewrite_functions(std::move(prog), ctx, memo != nullptr ? &memo->unchanged : nullptr,
                           [&](ir::Function& fn, const AsmContext& inner) {
                             return rewrite_function(fn, inner, addrs, summaries);
                           });
}

}  // namespace c6502::passes
