#pragma once

#include <map>
#include <memory>
#include <set>
#include <string>
#include <string_view>

#include "asdl/runtime.h"

namespace c6502::asm_ast {
struct Program;
}

namespace c6502::passes {

using NameSet = std::set<std::string, std::less<>>;

using SymbolAddrs = std::map<std::string, asdl::Int, std::less<>>;

using RegisterPromises = std::map<std::string, NameSet, std::less<>>;

// The functions each function calls, directly or through others, by
// the spelling its slot symbols give it (`zpabi_slot_prefix` without
// `__zpabi_` and the closing `__`).
using Reaches = std::map<std::string, NameSet, std::less<>>;

class PointerProofs;

// Where the runtime's zero-page block goes. The defaults are the
// classic layout, SSP at $00, FP at $02, a 32-byte HARGS at $04, and
// DPTR at $24.
struct RuntimeLayout {
  asdl::Int ssp = 0x00;
  asdl::Int fp = 0x02;
  asdl::Int hargs = 0x04;
  asdl::Int hargs_size = 32;
  asdl::Int dptr = 0x24;

  // Returns the address of the runtime symbol `name` (SSP, FP, HARGS,
  // or DPTR), or null for any other name.
  const asdl::Int* addr(std::string_view name) const;

  // Returns every byte the block occupies: two each for SSP, FP, and
  // DPTR, and `hargs_size` for HARGS.
  std::set<asdl::Int> bytes() const;

  bool operator==(const RuntimeLayout&) const = default;
};

// The user globals that `[[c6502::zeropage]]` places in zero page for
// the compile, by name, and every byte they occupy.
struct UserZpGlobals {
  SymbolAddrs addrs;
  std::set<asdl::Int> bytes;
  // The objects declared with an address, which the linker keeps. The
  // linker places the others anew for the whole program, so `addrs`
  // gives their addresses only within the unit's own text.
  NameSet pinned;
  // The objects that `-O` moved into zero page, which the linker can put
  // back in the data segment.
  NameSet promoted;
  // The `extern` objects without an address, which another unit, or the
  // file that an assembler takes with the unit's `-S` text, places.
  NameSet external;
};

// The context of an asm pass. The tables it holds are shared and never
// changed, so a copy is cheap. `proofs` is the one exception, a cache
// whose answers depend only on the program it's asked about.
struct AsmContext {
  RuntimeLayout layout;
  // Never null. A default context has no user zero-page globals.
  std::shared_ptr<const UserZpGlobals> user_zp =
      std::make_shared<const UserZpGlobals>();
  // The names `may_alias` takes to be out of reach of a pointer, from
  // `unreachable_by_pointer`, or null outside a pass that installs
  // them.
  std::shared_ptr<const NameSet> pointer_proof;
  // The functions that return their byte in A with N and Z set from it
  // (passes/nz_return.h), or null when no function does.
  std::shared_ptr<const NameSet> nz_returns;
  // The functions and objects placed with `address(addr)` at $100 or
  // above, with their addresses, or null when there are none.
  std::shared_ptr<const SymbolAddrs> fixed;
  // The registers ("X", "Y") each function declared `preserves_x` or
  // `preserves_y` returns unchanged, by name, or null when there are
  // none (passes/register_promises.h).
  std::shared_ptr<const RegisterPromises> promises;
  // The unit's call graph, closed over paths, or null when the slot
  // addresses the unit gives are the ones the program runs with. The
  // linker places every slot anew from the whole program's call graph,
  // and puts the slots of two functions that never run at once in the
  // same bytes, wherever the unit's own plan put them.
  std::shared_ptr<const Reaches> reaches;
  // For each slot symbol of a share (slot_sharing.h), the functions of
  // the share by the same spelling, or null when there are none. The
  // linker keeps a share's bytes apart from every function that can run
  // while one of them does, as the unit's plan does.
  std::shared_ptr<const Reaches> share_users;
  // The cache of pointer proofs that `with_pointer_proof_of` reads, or
  // null, in which case each call computes the proof.
  std::shared_ptr<PointerProofs> proofs;

  bool is_user_zp_global(std::string_view name) const;
  // Returns the address of the user zero-page global `name` in the
  // unit, or null. A linked program has it at that address only when
  // `final_zp_address` gives one.
  const asdl::Int* user_zp_address(std::string_view name) const;
  // Returns the address of the user zero-page global `name` when its
  // declaration gives one, which is its address in every program, or
  // null.
  const asdl::Int* final_zp_address(std::string_view name) const;
  // Returns whether `name` is a user zero-page global that stays in zero
  // page wherever the unit or the linker places it. That is one that the
  // unit defines without an address, and that `-O` didn't promote.
  bool always_in_zero_page(std::string_view name) const;
  bool is_user_zp_byte(asdl::Int addr) const;
  bool in_pointer_proof(std::string_view name) const;
  // Returns whether `name` returns with N and Z set from its byte in A.
  bool returns_nz(std::string_view name) const;
  // Returns the address `address(addr)` gives `name` at $100 or above,
  // or null.
  const asdl::Int* fixed_address(std::string_view name) const;
  // Returns whether `name` is declared to return `reg` ("X" or "Y")
  // unchanged.
  bool keeps_register(std::string_view name, std::string_view reg) const;
  // Returns whether the linker may put the slot symbols `a` and `b` in
  // one byte, whatever bytes the unit gives them. That is when no
  // function that uses one of them, its slot's own or a function of its
  // share, is or calls or is called by a function that uses the other,
  // by `reaches`. A call from one to the other through another unit
  // only keeps the bytes apart, so the unit's graph is enough to say
  // they may meet.
  bool may_share_after_link(std::string_view a, std::string_view b) const;

  // Returns a copy of this context with `names` installed as the
  // pointer proof.
  AsmContext with_pointer_proof(NameSet names) const;

  // Returns a copy of this context with the pointer proof of `prog`
  // (`unreachable_by_pointer`) installed.
  AsmContext with_pointer_proof_of(const asm_ast::Program& prog) const;

  // Returns a copy of this context with `names` as the functions that
  // return with N and Z set from their byte.
  AsmContext with_nz_returns(NameSet names) const;
};

}  // namespace c6502::passes
