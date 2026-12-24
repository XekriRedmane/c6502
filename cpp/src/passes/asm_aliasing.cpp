// Aliasing rules
//
// Two operands may alias unless they can be proved to name different
// bytes. The rules are conservative, and when in doubt the answer is
// true. These are the refinements over a model where anything indirect
// may alias anything.
//
//   * Frame / Stack and ZP never alias, nor Frame / Stack and a `Data`
//     byte of a zero-page symbol. FP and SSP point into the soft stack,
//     a region of main RAM well above zero page ($0800 and up by
//     c6502's convention), and offsets of 0 to 255 from them never reach
//     [0, 0xFF].
//   * The indirect forms and a ZP byte in the register allocator's pool
//     never alias. The pool ([Pool.start, 0xFF], $80 to $FF by default)
//     holds the compiler's scratch for locals whose address is never
//     taken. A local whose address is taken goes in the frame, so no
//     construct in the source can make a pointer into the pool. Literal
//     casts such as `*(uint8_t*)0x84` are out of scope.
//   * ZP and Data / IndexedData never alias. The asm IR keeps the two
//     apart: `Data(symbol, off)` names a byte through a symbol, which
//     the linker resolves, and `ZP(addr, off)` gives the address. Only
//     the register allocator makes ZP operands, for slots in the pool,
//     and the runtime's symbols are named as Data, never as ZP.
//   * Data and Data alias when they have the same name and offset. When
//     the options give `zp_slot_symbols`, two names of the runtime's
//     zero-page bytes or of the compiler's slots that the layout or
//     `zp_slot_symbols` give addresses alias when the addresses are
//     equal, since the zero-page plan gives the slots of two functions
//     that never run at once the same bytes. Otherwise two different
//     names with offsets 0 don't alias. With an offset on
//     either, two parameter slots of one function alias when their
//     addresses are equal or not known, since the bytes of a zp_abi
//     parameter each have a symbol of their own and an access through
//     the parameter's address offsets the first byte's symbol.
//   * Frame and Frame alias when their offsets are equal, since
//     different offsets from FP are different bytes of one frame, and
//     so do Stack and Stack.
//   * Frame and Stack don't alias. FP and SSP point to different frames
//     (SSP to the top of the arguments being passed, FP to the bottom of
//     the frame), and even where their ranges meet, the offsets used
//     from each are different bytes.
//   * An indirect form and a `Data` name of the installed pointer proof
//     don't alias. The proof is empty unless a pass installs one from
//     `unreachable_by_pointer`. Nor do an indirect form and a byte of the
//     function's own `__local_` slots whose address it doesn't take,
//     when the options name them, since no pointer to such a slot is
//     formed.
//   * A Frame or Stack byte, or an IndexedData on another name, and a
//     name of the pointer proof don't alias either. FP and SSP are
//     pointers into the soft stack, and an indexed access adds the index
//     to its own object's address, which C's indexing keeps inside that
//     object. Two parameter slots of one function are bytes of one
//     object, so an index on one may reach the other.
//   * An IndexedData or a Data byte on one user zero-page object and an
//     IndexedData on another don't alias, by the same reasoning, since
//     the compiler and the linker reject two such objects that overlap.
//   * Indirect and Indirect alias when their offsets are equal (both
//     through DPTR).
//   * IndirectZp and IndirectZp alias when they have the same base and
//     the same offset. Through different bases they may alias, since two
//     pointer variables can hold one address (`p = q`, or both set to
//     one buffer), and nothing here knows the pointers' values.
//   * Indirect and IndirectY alias, since both reach bytes through DPTR
//     and Y could equal `off`.
//   * Indirect / IndirectY and Frame / Stack alias, since the program
//     may pass `&local`, which points DPTR into the frame.
//   * Anything else may alias.
//
// The other kinds of location in asm_effects.h alias by these rules.
//
//   * Any byte may alias every operand.
//   * A call's bytes may alias every operand. A direct call's bytes,
//     which are those of a call that isn't through `icall`, don't
//     alias a `Data` byte of the caller's own `__local_` slots whose
//     address it doesn't take, when the options name them, and a
//     direct call's reads don't alias DPTR. The zero-page plan gives a
//     function no byte that a function it calls uses, and a function
//     called directly writes DPTR before it reads it. A call through
//     `icall` reads DPTR, which holds the address it jumps to, and it
//     isn't taken to leave the caller's slots alone. When the options
//     give the unit's call summaries (call_writes.h), the writes of a
//     direct call of a function that has one alias only what the
//     locations of its summary alias.
//   * The hardware stack, page 1, aliases an `IndexedData` operand and
//     a `Data` byte only when the object has a fixed address in page 1.
//     No object the compiler or the linker places is there, and no
//     pointer the program forms points there, so the indirect forms,
//     the frame, the soft stack, and zero page don't alias it.
//   * Any byte of an object aliases what an `IndexedData` operand on it
//     would alias.
#include "passes/asm_aliasing.h"

#include <algorithm>
#include <optional>
#include <string>
#include <tuple>

#include "passes/asm_operands.h"
#include "passes/slot_prefix.h"
#include "rtlib/helpers.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

// The names of the runtime's zero-page symbols, which match
// `sim.assembler.DEFAULT_ZP_SYMBOLS`.
bool is_runtime_zp_name(std::string_view name) {
  return name == "SSP" || name == "FP" || name == "HARGS" || name == "DPTR";
}

bool starts_with(std::string_view s, std::string_view prefix) {
  return s.substr(0, prefix.size()) == prefix;
}

bool is_imm(const ir::Type_operand& op) {
  return isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh>(op);
}

bool is_indirect(const ir::Type_operand& op) {
  return isa<ir::Indirect, ir::IndirectY, ir::IndirectZp, ir::IndirectZpY>(op);
}

bool zp_data_alias(const ir::ZP& zp, const ir::Data& data, const AsmContext& ctx,
                   const SymbolAddrs* zp_slot_symbols) {
  if (const asdl::Int* user = ctx.user_zp_address(data.name)) {
    return zp.address + zp.offset == *user + data.offset;
  }
  if (!is_zp_symbol(data.name)) {
    return false;
  }
  const asdl::Int* base = ctx.layout.addr(data.name);
  if (base == nullptr && zp_slot_symbols != nullptr) {
    const auto it = zp_slot_symbols->find(data.name);
    if (it != zp_slot_symbols->end()) {
      base = &it->second;
    }
  }
  if (base != nullptr) {
    return zp.address + zp.offset == *base + data.offset;
  }
  return true;
}

// Returns the zero-page address of the byte `data` names, when the
// runtime layout, the compile's user zero-page objects, or the slot
// addresses give its name one.
std::optional<asdl::Int> zp_address(const ir::Data& data, const AsmContext& ctx,
                                    const SymbolAddrs* zp_slot_symbols) {
  if (const asdl::Int* user = ctx.user_zp_address(data.name)) {
    return *user + data.offset;
  }
  if (const asdl::Int* base = ctx.layout.addr(data.name)) {
    return *base + data.offset;
  }
  if (zp_slot_symbols != nullptr) {
    if (const auto it = zp_slot_symbols->find(data.name); it != zp_slot_symbols->end()) {
      return it->second + data.offset;
    }
  }
  return std::nullopt;
}

// Returns a parameter slot's `zpabi_slot_prefix`, `__zpabi_f__` for
// `__zpabi_f__p_0`, which is the same for every parameter slot of the
// function, or "" for any other name.
std::string_view param_slot_owner(std::string_view name) {
  return name.starts_with("__zpabi_") ? slot_owner_prefix(name) : std::string_view{};
}

// Returns whether two `Data` operands with different names, at least
// one of them with an offset, may name the same byte. Each byte of a
// zp_abi parameter has a slot symbol of its own, and an access through
// the parameter's address names the first byte's symbol with an
// offset, so `__zpabi_f__p_0+2` is the byte `__zpabi_f__p_2`. Only the
// parameter slots of one function are taken to overlap that way. An
// address-taken local is one symbol with offsets, and the zero-page
// plan keeps a user zero-page object, a runtime symbol, and another
// function's slots that may be live at the same time off each other's
// bytes.
bool zp_bytes_alias(const ir::Data& a, const ir::Data& b, const AsmContext& ctx,
                    const SymbolAddrs* zp_slot_symbols) {
  const std::string_view owner = param_slot_owner(a.name);
  if (owner.empty() || owner != param_slot_owner(b.name)) {
    return false;
  }
  const std::optional<asdl::Int> addr_a = zp_address(a, ctx, zp_slot_symbols);
  const std::optional<asdl::Int> addr_b = zp_address(b, ctx, zp_slot_symbols);
  if (addr_a && addr_b) {
    return *addr_a == *addr_b;
  }
  return true;
}

// Returns whether `d` is a byte of the calling function's own
// `__local_` slots whose address it doesn't take, when the options name
// them.
bool own_private_slot(const ir::Data& d, const MayAliasOptions& options) {
  return !options.local_prefix.empty() && options.address_taken != nullptr &&
         d.name.starts_with(options.local_prefix) && !options.address_taken->contains(d.name);
}

}  // namespace

bool is_zp_symbol(std::string_view name) {
  return is_runtime_zp_name(name) || starts_with(name, "__zpabi_") ||
         starts_with(name, "__local_");
}

SymbolAddrs runtime_zp_addrs(const AsmContext& ctx) {
  return {{"SSP", ctx.layout.ssp},
          {"FP", ctx.layout.fp},
          {"HARGS", ctx.layout.hargs},
          {"DPTR", ctx.layout.dptr}};
}

bool may_alias(const ir::Type_operand& a, const ir::Type_operand& b,
               const AsmContext& ctx, const MayAliasOptions& options) {
  const auto* da = as<ir::Data>(a);
  const auto* db = as<ir::Data>(b);
  if (da != nullptr && db != nullptr) {
    if (da->name == db->name) {
      return da->offset == db->offset;
    }
    // The zero-page plan gives the slots of two functions that never run
    // at once the same bytes, and `slot_coalescing` gives a temporary a
    // byte of another slot, so two names may share a byte. The linker
    // makes a plan of its own, so the unit's addresses keep two such
    // functions' slots apart only in the unit's own text.
    if (ctx.may_share_after_link(da->name, db->name)) {
      return true;
    }
    if (options.zp_slot_symbols != nullptr && is_zp_symbol(da->name) && is_zp_symbol(db->name)) {
      const std::optional<asdl::Int> addr_a = zp_address(*da, ctx, options.zp_slot_symbols);
      const std::optional<asdl::Int> addr_b = addr_a ? zp_address(*db, ctx, options.zp_slot_symbols)
                                                     : std::nullopt;
      if (addr_a && addr_b) {
        return *addr_a == *addr_b;
      }
    }
    if (da->offset == 0 && db->offset == 0) {
      return false;
    }
    return zp_bytes_alias(*da, *db, ctx, options.zp_slot_symbols);
  }
  // Imm / ImmLabelLow / ImmLabelHigh are values, which never alias a
  // memory operand. `LDA #<label` loads the low byte of the label's
  // address and reads none of the memory the label names.
  if (is_imm(a) || is_imm(b)) {
    return false;
  }
  const auto* za = as<ir::ZP>(a);
  const auto* zb = as<ir::ZP>(b);
  const auto* xa = as<ir::IndexedData>(a);
  const auto* xb = as<ir::IndexedData>(b);
  if (za != nullptr && zb != nullptr) {
    return za->address + za->offset == zb->address + zb->offset;
  }
  if (za != nullptr && db != nullptr) {
    return zp_data_alias(*za, *db, ctx, options.zp_slot_symbols);
  }
  if (zb != nullptr && da != nullptr) {
    return zp_data_alias(*zb, *da, ctx, options.zp_slot_symbols);
  }
  // ZP vs IndexedData are distinct namespaces too. An IndexedData
  // names a static, in a namespace of its own, or a raw address of
  // $0100 or above. An indexed access to a user zero-page array does
  // reach zero page.
  if (za != nullptr && xb != nullptr) {
    return ctx.is_user_zp_global(xb->name) || is_zp_symbol(xb->name);
  }
  if (zb != nullptr && xa != nullptr) {
    return ctx.is_user_zp_global(xa->name) || is_zp_symbol(xa->name);
  }
  // An indexed access to a zero-page slot's object, a local array of a
  // function with a private pool, which `memory_value_propagation`
  // spells `name,Y` when a pointer holds its address, may reach any of
  // its bytes.
  if (da != nullptr && xb != nullptr && xb->name == da->name) {
    return true;
  }
  if (db != nullptr && xa != nullptr && xa->name == db->name) {
    return true;
  }
  // A slot symbol (`__local_*`, `__zpabi_*`) against an IndexedData
  // that names a static or a raw address of $0100 or above can't
  // alias, by the reasoning of the ZP rule above. The exception is two
  // parameter slots of one function, since each byte of a zp_abi
  // parameter has a slot symbol of its own and an indexed access names
  // the first byte's symbol, so `__zpabi_f__p_0,Y` with Y = 2 is the
  // byte `__zpabi_f__p_2`.
  for (const auto& [d, x] : {std::pair{da, xb}, std::pair{db, xa}}) {
    if (d != nullptr && x != nullptr && is_zp_symbol(d->name)) {
      const std::string_view owner = param_slot_owner(d->name);
      return !owner.empty() && owner == param_slot_owner(x->name);
    }
  }
  // A user zero-page object named by a `Data` operand, such as Lode
  // Runner's `GAME_COLNUM` at $85, against an indexed access to an
  // object outside zero page, follows the same reasoning as the
  // literal `ZP` operand above, since the name stands for its
  // zero-page address. Against an indexed access to another user
  // zero-page object, the index stays inside that object, and the
  // compiler and the linker reject two such objects that overlap.
  for (const auto& [d, x] : {std::pair{da, xb}, std::pair{db, xa}}) {
    if (d != nullptr && x != nullptr && ctx.is_user_zp_global(d->name) &&
        d->name != x->name && !is_zp_symbol(x->name)) {
      return false;
    }
  }
  if (xa != nullptr && xb != nullptr && xa->name != xb->name &&
      ctx.is_user_zp_global(xa->name) && ctx.is_user_zp_global(xb->name)) {
    return false;
  }
  if (isa<ir::Frame, ir::Stack>(a) && zb != nullptr) {
    return false;
  }
  if (isa<ir::Frame, ir::Stack>(b) && za != nullptr) {
    return false;
  }
  // A `Data` byte of a zero-page symbol, such as FP itself, is in zero
  // page too.
  for (const auto& [f, d] : {std::pair{&a, db}, std::pair{&b, da}}) {
    if (isa<ir::Frame, ir::Stack>(*f) && d != nullptr &&
        (is_zp_symbol(d->name) || ctx.is_user_zp_global(d->name))) {
      return false;
    }
  }
  if (is_indirect(a) && zb != nullptr &&
      !ctx.is_user_zp_byte(zb->address + zb->offset)) {
    const asdl::Int addr = zb->address + zb->offset;
    if (options.pool_lo <= addr && addr < options.pool_hi) {
      return false;
    }
  }
  if (is_indirect(b) && za != nullptr &&
      !ctx.is_user_zp_byte(za->address + za->offset)) {
    const asdl::Int addr = za->address + za->offset;
    if (options.pool_lo <= addr && addr < options.pool_hi) {
      return false;
    }
  }
  if (is_indirect(a) && db != nullptr &&
      (ctx.in_pointer_proof(db->name) || own_private_slot(*db, options))) {
    return false;
  }
  if (is_indirect(b) && da != nullptr && own_private_slot(*da, options)) {
    return false;
  }
  if (is_indirect(b) && da != nullptr && ctx.in_pointer_proof(da->name)) {
    return false;
  }
  // The same holds for an indexed access to such an object, a `static`
  // array whose address the unit never takes, such as a table of row
  // addresses: no pointer reaches any of its bytes.
  if (is_indirect(a) && xb != nullptr && ctx.in_pointer_proof(xb->name)) {
    return false;
  }
  if (is_indirect(b) && xa != nullptr && ctx.in_pointer_proof(xa->name)) {
    return false;
  }
  // A Frame or Stack byte, or an index on another object, against a name
  // of the pointer proof, by the rule at the top of this file.
  for (const auto& [p, d, x] : {std::tuple{&a, db, xb}, std::tuple{&b, da, xa}}) {
    const std::string* name = d != nullptr ? &d->name : x != nullptr ? &x->name : nullptr;
    if (name == nullptr || !ctx.in_pointer_proof(*name)) {
      continue;
    }
    if (isa<ir::Frame, ir::Stack>(*p)) {
      return false;
    }
    const auto* other = as<ir::IndexedData>(*p);
    if (other != nullptr && other->name != *name &&
        (param_slot_owner(*name).empty() ||
         param_slot_owner(*name) != param_slot_owner(other->name))) {
      return false;
    }
  }
  // IndirectZp / IndirectZpY vs Data(runtime symbol). These forms go
  // through an explicit zero-page base, never through DPTR, so they
  // alias neither DPTR (the pointer source of `Indirect`) nor any other
  // runtime symbol, since user pointers don't point into the runtime's
  // bytes by c6502's convention. `Indirect` / `IndirectY` do go through
  // DPTR and have to alias `Data("DPTR", _)`, or dead-store elimination
  // would drop a live `STA DPTR` that a later `LDA (DPTR),Y` reads, so
  // this rule is only for the two IndirectZp forms.
  if (isa<ir::IndirectZp, ir::IndirectZpY>(a) && db != nullptr &&
      is_runtime_zp_name(db->name)) {
    return false;
  }
  if (isa<ir::IndirectZp, ir::IndirectZpY>(b) && da != nullptr &&
      is_runtime_zp_name(da->name)) {
    return false;
  }
  if (const auto* fa = as<ir::Frame>(a)) {
    if (const auto* fb = as<ir::Frame>(b)) {
      return fa->offset == fb->offset;
    }
  }
  if (const auto* sa = as<ir::Stack>(a)) {
    if (const auto* sb = as<ir::Stack>(b)) {
      return sa->offset == sb->offset;
    }
  }
  if (const auto* ia = as<ir::Indirect>(a)) {
    if (const auto* ib = as<ir::Indirect>(b)) {
      return ia->offset == ib->offset;
    }
  }
  if (const auto* pa = as<ir::IndirectZp>(a)) {
    if (const auto* pb = as<ir::IndirectZp>(b)) {
      if (pa->address != pb->address) {
        return true;
      }
      return pa->offset == pb->offset;
    }
  }
  if ((isa<ir::Frame>(a) && isa<ir::Stack>(b)) ||
      (isa<ir::Stack>(a) && isa<ir::Frame>(b))) {
    return false;
  }
  return true;
}

namespace {

bool is_memory_operand(const ir::Type_operand& op) {
  return isa<ir::Stack, ir::Frame, ir::Data, ir::Indirect, ir::IndirectY, ir::IndirectZp,
             ir::IndirectZpY, ir::ZP, ir::Pseudo, ir::IndexedData>(op);
}

// Returns whether a fixed object's bytes from `name+offset` to `span`
// bytes past it may reach page 1.
bool fixed_in_page_one(const AsmContext& ctx, const std::string& name, asdl::Int offset,
                       asdl::Int span) {
  if (ctx.fixed == nullptr) {
    return false;
  }
  const auto it = ctx.fixed->find(name);
  if (it == ctx.fixed->end()) {
    return false;
  }
  const asdl::Int lo = it->second + offset;
  return lo <= 0x1FF && lo + span >= 0x100;
}

}  // namespace

bool may_alias(const MemLoc& loc, const ir::Type_operand& op, const AsmContext& ctx,
               const MayAliasOptions& options) {
  if (!is_memory_operand(op)) {
    return false;
  }
  using K = MemLoc::Kind;
  switch (loc.kind) {
    case K::kOperand:
      return may_alias(loc.op, op, ctx, options);
    case K::kObject: {
      const auto& d = std::get<ir::Data>(loc.op);
      return may_alias(ir::IndexedData{.name = d.name, .offset = 0, .index = ir::X{}}, op, ctx,
                       options);
    }
    case K::kHardwareStack:
      if (const auto* d = as<ir::Data>(op)) {
        return fixed_in_page_one(ctx, d->name, d->offset, 0);
      }
      if (const auto* x = as<ir::IndexedData>(op)) {
        return ctx.fixed == nullptr || !ctx.fixed->contains(x->name) ||
               fixed_in_page_one(ctx, x->name, x->offset, 0xFF);
      }
      return isa<ir::Pseudo>(op);
    case K::kCallRead:
    case K::kCallWrite: {
      const std::string& callee = std::get<ir::Data>(loc.op).name;
      const bool direct = callee != rtlib::kIcall;
      const auto* d = as<ir::Data>(op);
      if (d != nullptr && direct && own_private_slot(*d, options)) {
        return false;
      }
      if (loc.kind == K::kCallWrite && direct && options.call_writes != nullptr) {
        if (const auto it = options.call_writes->find(callee); it != options.call_writes->end()) {
          // A call may leave anything in DPTR, whatever its summary
          // holds (call_writes.h).
          const auto dptr = [&](asdl::Int k) {
            return may_alias(ir::Data{.name = "DPTR", .offset = k}, op, ctx, options);
          };
          return dptr(0) || dptr(1) ||
                 std::any_of(it->second.begin(), it->second.end(),
                             [&](const MemLoc& w) { return may_alias(w, op, ctx, options); });
        }
      }
      if (d == nullptr) {
        return true;
      }
      return !(loc.kind == K::kCallRead && is_call_scratch(*d) && direct);
    }
    case K::kAny:
      return true;
  }
  return true;
}

bool writes_memory(const ir::Type_instruction& instr, const ir::Type_operand& op,
                   const AsmContext& ctx, const MayAliasOptions& options) {
  if (!is_memory_operand(op)) {
    return false;
  }
  for (const MemLoc& w : memory_effects(instr).writes) {
    if (may_alias(w, op, ctx, options)) {
      return true;
    }
  }
  return false;
}

bool reads_memory(const ir::Type_instruction& instr, const ir::Type_operand& op,
                  const AsmContext& ctx, const MayAliasOptions& options) {
  if (!is_memory_operand(op)) {
    return false;
  }
  for (const MemLoc& r : memory_effects(instr).reads) {
    if (may_alias(r, op, ctx, options)) {
      return true;
    }
  }
  return false;
}

bool overwrites(const ir::Type_instruction& instr, const ir::Type_operand& op) {
  if (!isa<ir::ZP, ir::Data>(op)) {
    return false;
  }
  const std::vector<MemLoc> writes = memory_effects(instr).writes;
  return std::find(writes.begin(), writes.end(), operand_loc(op)) != writes.end();
}

bool moves_address(const ir::Type_instruction& instr, const ir::Type_operand& op,
                   const AsmContext& ctx, const MayAliasOptions& options) {
  Locs index = 0;
  if (const auto* x = as<ir::IndexedData>(op)) {
    index = loc_of(x->index);
  } else if (isa<ir::IndirectY, ir::IndirectZpY>(op)) {
    index = kLocY;
  }
  if ((effects(instr).writes & index) != 0) {
    return true;
  }
  const std::vector<MemLoc> bases = address_bytes(op);
  if (bases.empty()) {
    return false;
  }
  for (const MemLoc& w : memory_effects(instr).writes) {
    for (const MemLoc& b : bases) {
      if (may_alias(w, b.op, ctx, options)) {
        return true;
      }
    }
  }
  return false;
}

std::vector<ir::Type_operand> instruction_operands(const ir::Type_instruction& ins) {
  std::vector<ir::Type_operand> out;
  for_each_operand<true>(ins, [&](const ir::Type_operand& op) { out.push_back(op); });
  return out;
}

FunctionNames function_names(Instrs instrs) {
  FunctionNames out;
  for (const auto& ins : instrs) {
    if (const auto* call = as<ir::Call>(ins)) {
      out.called.insert(call->name);
    }
    if (const auto* la = as<ir::LoadAddress>(ins)) {
      std::visit(
          [&](const auto& src) {
            if constexpr (requires { src.name; }) {
              out.taken.insert(src.name);
            }
          },
          la->src);
    }
    for_each_operand<true>(ins, [&](const ir::Type_operand& op) {
      if (const auto* lo = as<ir::ImmLabelLow>(op)) {
        out.taken.insert(lo->name);
      } else if (const auto* hi = as<ir::ImmLabelHigh>(op)) {
        out.taken.insert(hi->name);
      } else if (const auto* d = as<ir::Data>(op)) {
        out.seen.insert(d->name);
      }
    });
    note_slots_reached_by_offset(ins, out.reached);
  }
  return out;
}

void note_slots_reached_by_offset(const ir::Type_instruction& ins, NameSet& objects) {
  for_each_operand<true>(ins, [&](const ir::Type_operand& op) {
    const std::string* name = nullptr;
    if (const auto* d = as<ir::Data>(op); d != nullptr && d->offset != 0) {
      name = &d->name;
    } else if (const auto* x = as<ir::IndexedData>(op)) {
      name = &x->name;
    }
    if (name != nullptr && !param_slot_owner(*name).empty()) {
      objects.insert(std::string(slot_object(*name)));
    }
  });
}

NameSet whole_objects(NameSet taken, const NameSet& objects, const NameSet& names) {
  NameSet all = objects;
  for (const auto& name : taken) {
    all.insert(std::string(slot_object(name)));
  }
  for (const auto& name : names) {
    if (all.contains(slot_object(name))) {
      taken.insert(name);
    }
  }
  return taken;
}

NameSet unreachable_by_pointer(const ir::Program& prog) {
  NameSet defined;
  for (const auto& tl : prog.top_level) {
    if (const auto* fn = as<ir::Function>(tl)) {
      defined.insert(fn->name);
    }
  }
  NameSet named = defined;
  NameSet statics;
  NameSet taken;
  NameSet seen;
  NameSet reached;
  for (const auto& tl : prog.top_level) {
    if (const auto* sv = as<ir::StaticVariable>(tl)) {
      if (!sv->is_global) {
        statics.insert(sv->name);
      }
      for (const auto& init : sv->init) {
        if (const auto* ai = as<ir::AddressInit>(init)) {
          taken.insert(ai->name);
        } else if (const auto* abi = as<ir::AddressByteInit>(init)) {
          taken.insert(abi->name);
        }
      }
    } else if (const auto* fn = as<ir::Function>(tl)) {
      FunctionNames names = function_names(fn->instructions);
      named.merge(names.called);
      taken.merge(names.taken);
      seen.merge(names.seen);
      reached.merge(names.reached);
    }
  }
  taken = whole_objects(std::move(taken), reached, seen);
  const auto own_slot = [&](const std::string& name) {
    const std::string_view owner = slot_owner_prefix(name);
    for (const auto& f : named) {
      if (owner == local_slot_prefix(f) || owner == zpabi_slot_prefix(f)) {
        return defined.count(f) != 0;
      }
    }
    return false;
  };
  NameSet out;
  for (const auto& name : statics) {
    if (taken.count(name) == 0) {
      out.insert(name);
    }
  }
  for (const auto& name : seen) {
    if (taken.count(name) == 0 && own_slot(name)) {
      out.insert(name);
    }
  }
  return out;
}

std::shared_ptr<const NameSet> PointerProofs::of(const ir::Program& prog) {
  if (!(program_ && *program_ == prog)) {
    proof_ = std::make_shared<const NameSet>(unreachable_by_pointer(prog));
    program_ = prog;
  }
  return proof_;
}

bool through_slot_pointer(const ir::Type_instruction& ins,
                          const std::set<asdl::Int>& slot_addrs) {
  bool found = false;
  for_each_operand<true>(ins, [&](const ir::Type_operand& op) {
    asdl::Int address = 0;
    if (const auto* p = as<ir::IndirectZp>(op)) {
      address = p->address;
    } else if (const auto* q = as<ir::IndirectZpY>(op)) {
      address = q->address;
    } else {
      return;
    }
    if (slot_addrs.count(address) != 0 || slot_addrs.count(address + 1) != 0) {
      found = true;
    }
  });
  return found;
}

std::set<asdl::Int> pointer_byte_addresses(Instrs instrs) {
  std::set<asdl::Int> out;
  for (const auto& ins : instrs) {
    for_each_operand<true>(ins, [&](const ir::Type_operand& op) {
      if (const auto* p = as<ir::IndirectZp>(op)) {
        out.insert(p->address);
        out.insert(p->address + 1);
      } else if (const auto* q = as<ir::IndirectZpY>(op)) {
        out.insert(q->address);
        out.insert(q->address + 1);
      }
    });
  }
  return out;
}

bool is_pointer_byte(const ir::Type_operand& op,
                     const std::set<asdl::Int>& pointer_addrs,
                     const SymbolAddrs* zp_symbol_addrs) {
  if (pointer_addrs.empty()) {
    return false;
  }
  if (const auto* zp = as<ir::ZP>(op)) {
    return pointer_addrs.count(zp->address + zp->offset) != 0;
  }
  if (const auto* d = as<ir::Data>(op)) {
    if (zp_symbol_addrs != nullptr) {
      const auto it = zp_symbol_addrs->find(d->name);
      if (it != zp_symbol_addrs->end()) {
        return pointer_addrs.count(it->second + d->offset) != 0;
      }
    }
    return is_zp_symbol(d->name);
  }
  return false;
}

}  // namespace c6502::passes
