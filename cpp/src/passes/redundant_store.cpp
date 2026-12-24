// The pass follows, within a basic block, for each byte `D` at a stable
// address, the byte `S` whose value was last stored into `D`. A pair
// `Mov(S, A); Mov(A, D)` is dropped when `D` is known to hold a copy of
// `S` and nothing since has changed either one. When A is read after the
// pair, only the store goes and the load stays.
//
// Aliasing
//
// The bytes followed are those at a stable address, which depends on no
// register or pointer.
//
//   * `ZP(addr, off)`, the zero-page byte at `addr + off`.
//   * `Data(name, off)` with `name` one of SSP, FP, HARGS, and DPTR, the
//     runtime's symbols, which resolve to known zero-page bytes
//     (`runtime_zp_addrs`).
//   * `Data(name, off)` with `name` a slot that `zp_slot_symbols` places,
//     followed as the byte of that slot (`slot_byte`) at the unit's
//     address for it. The plan gives the slots of functions that never
//     run at once the same bytes, so one function can name a byte by two
//     slots, such as the parameters it passes to two callees, and a
//     store to either may write both. The linker places the slots again
//     for the whole program, so two slots at one address in the unit
//     may be two bytes in the program, and two slots at different
//     addresses in the unit may be one byte
//     (`AsmContext::may_share_after_link`). A store through one slot
//     therefore drops the entries of the other and records no copy into
//     the other.
//   * `Data(name, off)` with `name` a user static, whose link-time
//     address isn't known here. It is followed by `(name, off)` and
//     taken to overlap no other static and no zero-page byte.
//
// These aren't followed.
//
//   * `Frame(off)`, `Stack(off)`, `Indirect(off)`, and `IndirectY()`,
//     which go through a zero-page pointer (FP, SSP, or DPTR). The byte
//     they reach depends on the pointer's value at run time, which the
//     pass doesn't model.
//   * `IndexedData(name, off, X|Y)`, which writes the byte at
//     `name + off + index_reg`, anywhere in a range of 256 bytes.
//
// Invalidation
//
// For each instruction, the pass finds the bytes it may write and drops
// every entry whose key or value may alias one of them. A write it
// can't classify, such as `STA (DPTR),Y`, clears the whole map.
//
// A write through `IndexedData` with a known base writes the range from
// the base to the base plus 255, and a followed byte with a known
// address is in it when `base <= addr <= base + 255`. A user static
// `(name, off)`, whose address isn't known, may be in any such range,
// and so may a slot that the linker may share with a byte of the range.
// A `ZP` byte is followed by the unit's address alone, so it may be the
// byte of any slot that the unit places at that address.
//
// The flags
//
// Dropping the pair drops the `LDA`'s setting of N and Z, so a later
// branch would read what the previous flag-setter left. The pass keeps
// the pair when a branch reads N/Z before another instruction sets
// them.
#include "passes/redundant_store.h"

#include <compare>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

#include "passes/asm_aliasing.h"
#include "passes/asm_liveness.h"
#include "passes/slot_prefix.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

// A byte the pass follows. A `kByte` of a slot keeps the slot's byte in
// `name` and `offset` (`slot_byte`) as well as the unit's address, so
// two slots at one address in the unit are two bytes. Any other `kByte`
// has an empty `name`.
struct AddrId {
  enum Kind { kByte, kStatic };
  Kind kind = kByte;
  long long addr = 0;
  std::string name;
  long long offset = 0;

  auto operator<=>(const AddrId&) const = default;
};

struct WriteId {
  bool unknown = false;
  bool is_range = false;
  std::optional<long long> base;
  AddrId id;
};

bool is_reg_a(const ir::Type_operand& op) {
  const auto* r = as<ir::Reg>(op);
  return r != nullptr && isa<ir::A>(r->reg);
}

bool is_stable_mem(const ir::Type_operand& op) { return isa<ir::ZP, ir::Data>(op); }

using Known = std::map<AddrId, AddrId>;

class Pass {
 public:
  Pass(const AsmContext& ctx, const SymbolAddrs* zp_slot_symbols)
      : ctx_(ctx), zp_bytes_(runtime_zp_addrs(ctx)) {
    if (zp_slot_symbols != nullptr) {
      for (const auto& [name, addr] : *zp_slot_symbols) {
        zp_bytes_.emplace(name, addr);
        slots_at_[static_cast<long long>(addr)].push_back(name);
      }
    }
  }

  void rewrite_function(ir::Function& fn) const;

 private:
  std::optional<AddrId> addr_id(const ir::Type_operand& op) const {
    if (const auto* z = as<ir::ZP>(op)) {
      return AddrId{.kind = AddrId::kByte,
                    .addr = static_cast<long long>(z->address + z->offset)};
    }
    if (const auto* d = as<ir::Data>(op)) {
      const auto it = zp_bytes_.find(d->name);
      if (it != zp_bytes_.end()) {
        AddrId id{.kind = AddrId::kByte,
                  .addr = static_cast<long long>(it->second + d->offset)};
        if (is_slot(d->name)) {
          std::tie(id.name, id.offset) = slot_byte(d->name, static_cast<long long>(d->offset));
        }
        return id;
      }
      return AddrId{.kind = AddrId::kStatic,
                    .name = d->name,
                    .offset = static_cast<long long>(d->offset)};
    }
    return std::nullopt;
  }

  // Returns the first address that `op` may write, or null when that
  // isn't known. A slot's place in the program is the linker's, so a
  // range from a slot isn't known.
  std::optional<long long> indexed_base(const ir::IndexedData& op) const {
    if (op.name.empty()) {
      return static_cast<long long>(op.offset);
    }
    if (ctx_.reaches != nullptr && is_slot(op.name)) {
      return std::nullopt;
    }
    const auto it = zp_bytes_.find(op.name);
    if (it != zp_bytes_.end()) {
      return static_cast<long long>(it->second + op.offset);
    }
    return std::nullopt;
  }

  WriteId write_of(const ir::Type_operand& dst) const {
    if (is_stable_mem(dst)) {
      return WriteId{.id = *addr_id(dst)};
    }
    if (const auto* idx = as<ir::IndexedData>(dst)) {
      return WriteId{.is_range = true, .base = indexed_base(*idx)};
    }
    return WriteId{.unknown = true};
  }

  std::vector<WriteId> memory_writes(const ir::Type_instruction& instr) const {
    if (const auto* mov = as<ir::Mov>(instr)) {
      if (isa<ir::Reg>(mov->dst)) {
        return {};
      }
      return {write_of(mov->dst)};
    }
    if (isa<ir::Add, ir::Sub, ir::And, ir::Or, ir::Xor, ir::ClearCarry,
            ir::SetCarry, ir::Compare>(instr)) {
      return {};
    }
    const ir::Type_operand* dst = nullptr;
    if (const auto* inc = as<ir::Inc>(instr)) {
      dst = &inc->dst;
    } else if (const auto* dec = as<ir::Dec>(instr)) {
      dst = &dec->dst;
    } else if (const auto* asl = as<ir::ArithmeticShiftLeft>(instr)) {
      dst = &asl->dst;
    } else if (const auto* lsr = as<ir::LogicalShiftRight>(instr)) {
      dst = &lsr->dst;
    } else if (const auto* rol = as<ir::RotateLeft>(instr)) {
      dst = &rol->dst;
    } else if (const auto* ror = as<ir::RotateRight>(instr)) {
      dst = &ror->dst;
    }
    if (dst != nullptr) {
      if (isa<ir::Reg>(*dst)) {
        return {};
      }
      if (is_stable_mem(*dst)) {
        return {WriteId{.id = *addr_id(*dst)}};
      }
      return {WriteId{.unknown = true}};
    }
    if (isa<ir::Push, ir::Pop>(instr)) {
      return {};
    }
    return {WriteId{.unknown = true}};
  }

  bool aliases(const AddrId& id, const WriteId& w) const;
  void forget(Known& known, const WriteId& w) const;

 private:
  static bool is_slot(std::string_view name) { return !slot_owner_prefix(name).empty(); }

  // Returns the slot bytes that `id` may be in the program: its own slot,
  // or for a `ZP` byte each slot the unit places at its address.
  std::vector<std::string_view> slots_of(const AddrId& id) const {
    if (!id.name.empty()) {
      return {id.name};
    }
    std::vector<std::string_view> out;
    if (const auto it = slots_at_.find(id.addr); it != slots_at_.end()) {
      out.assign(it->second.begin(), it->second.end());
    }
    return out;
  }

  // Returns whether the linker may put `a` and `b` in one byte, where
  // the unit puts them at different addresses.
  bool may_share(const AddrId& a, const AddrId& b) const {
    if (ctx_.reaches == nullptr) {
      return false;
    }
    for (const std::string_view x : slots_of(a)) {
      for (const std::string_view y : slots_of(b)) {
        if (ctx_.may_share_after_link(x, y)) {
          return true;
        }
      }
    }
    return false;
  }

  const AsmContext& ctx_;
  SymbolAddrs zp_bytes_;
  // The slots that the unit places at each address.
  std::map<long long, std::vector<std::string>> slots_at_;
};

bool Pass::aliases(const AddrId& id, const WriteId& w) const {
  if (w.is_range) {
    if (!w.base) {
      return true;
    }
    if (id.kind == AddrId::kByte) {
      // A range that reaches zero page may write any slot, wherever the
      // linker puts it.
      return (*w.base <= id.addr && id.addr < *w.base + 256) ||
             (ctx_.reaches != nullptr && *w.base < 0x100 && !slots_of(id).empty());
    }
    return true;
  }
  if (w.id.kind == AddrId::kByte && id.kind == AddrId::kByte) {
    return w.id.addr == id.addr || may_share(id, w.id);
  }
  if (w.id.kind == AddrId::kStatic && id.kind == AddrId::kStatic) {
    return w.id.name == id.name && w.id.offset == id.offset;
  }
  return false;
}

std::optional<std::pair<const ir::Type_operand*, const ir::Type_operand*>>
match_lda_sta(const ir::Type_instruction& a, const ir::Type_instruction* b) {
  if (b == nullptr) {
    return std::nullopt;
  }
  const auto* load = as<ir::Mov>(a);
  const auto* store = as<ir::Mov>(*b);
  if (load == nullptr || store == nullptr) {
    return std::nullopt;
  }
  if (load->is_volatile || store->is_volatile) {
    return std::nullopt;
  }
  if (!(is_reg_a(load->dst) && is_reg_a(store->src))) {
    return std::nullopt;
  }
  if (!(is_stable_mem(load->src) && is_stable_mem(store->dst))) {
    return std::nullopt;
  }
  return std::make_pair(&load->src, &store->dst);
}

// Drops every entry whose key or value `w` may write.
void Pass::forget(Known& known, const WriteId& w) const {
  for (auto it = known.begin(); it != known.end();) {
    if (aliases(it->first, w) || aliases(it->second, w)) {
      it = known.erase(it);
    } else {
      ++it;
    }
  }
}

void Pass::rewrite_function(ir::Function& fn) const {
  const std::vector<ir::Type_instruction>& instrs = fn.instructions;
  const LabelMap labels(instrs);
  Known known;
  std::vector<ir::Type_instruction> out;
  out.reserve(instrs.size());
  bool changed = false;
  std::size_t i = 0;
  while (i < instrs.size()) {
    const ir::Type_instruction& instr = instrs[i];
    const ir::Type_instruction* next = i + 1 < instrs.size() ? &instrs[i + 1] : nullptr;
    const auto pair = match_lda_sta(instr, next);
    if (pair && flags_dead_at(instrs, labels, i + 2)) {
      const auto src_id = addr_id(*pair->first);
      const auto dst_id = addr_id(*pair->second);
      if (src_id && dst_id) {
        const auto it = known.find(*dst_id);
        if (it != known.end() && it->second == *src_id) {
          if (!a_dead_at(instrs, labels, i + 2)) {
            out.push_back(instr);
          }
          changed = true;
          i += 2;
          continue;
        }
      }
      if (dst_id) {
        forget(known, WriteId{.id = *dst_id});
        if (src_id) {
          known[*dst_id] = *src_id;
        }
      }
      out.push_back(instr);
      out.push_back(*next);
      i += 2;
      continue;
    }
    if (isa<ir::Label, ir::Jump, ir::Branch, ir::Ret, ir::Return, ir::Call,
            ir::FunctionPrologue, ir::AllocateStack, ir::LoadAddress, ir::Phi>(
            instr)) {
      known.clear();
    } else {
      for (const WriteId& w : memory_writes(instr)) {
        if (w.unknown) {
          known.clear();
          break;
        }
        forget(known, w);
      }
    }
    out.push_back(instr);
    ++i;
  }
  if (changed) {
    fn.instructions = std::move(out);
  }
}

}  // namespace

asm_ast::Program apply_redundant_store_elimination(asm_ast::Program prog,
                                                   const AsmContext& ctx,
                                                   const SymbolAddrs* zp_slot_symbols) {
  const Pass pass(ctx, zp_slot_symbols);
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      pass.rewrite_function(*fn);
    }
  }
  return prog;
}

}  // namespace c6502::passes
