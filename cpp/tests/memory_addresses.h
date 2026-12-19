// The addresses of the bytes that asm operands name, as functions of
// the state of the symbolic 6502 (symbolic_6502.h), and the conventions
// of the alias query (asm_aliasing.h) that the proofs of
// test_memory_effects.cpp and test_known_state.cpp take, which the
// symbolic machine can't show.
#pragma once

#include <functional>
#include <optional>
#include <string>
#include <utility>

#include "asm_ast.h"
#include "emitted_forms.h"
#include "passes/asm_aliasing.h"
#include "passes/asm_effects.h"
#include "symbolic_6502.h"

namespace c6502::memory_addresses {

namespace ir = ::c6502::asm_ast;
namespace sym = ::c6502::symbolic;

// Reads the byte at an address, in some state of the machine.
using Reader = std::function<sym::Byte(const sym::Word&)>;

// The address of the byte `op` names, with the bytes of memory that
// `read` gives and the index registers `x` and `y`, or none for an
// operand that names no byte.
inline std::optional<sym::Word> address_of(const ir::Type_operand& op, const Reader& read,
                                           const sym::Byte& x, const sym::Byte& y) {
  using emitted_forms::kAddresses;
  const auto constant = [](asdl::Int v) { return sym::Word(static_cast<int>(v & 0xFFFF)); };
  // The two bytes at `z` and `z+1` in page 0, the way `(zp),Y` reads a
  // pointer.
  const auto pointer = [&](asdl::Int z) {
    const sym::Byte lo = read(sym::Word(static_cast<int>(z & 0xFF)));
    const sym::Byte hi = read(sym::Word(static_cast<int>((z + 1) & 0xFF)));
    return sym::Word(lo) | (sym::Word(hi) << 8);
  };
  const auto symbol = [](const std::string& name) { return kAddresses.at(name); };
  switch (ir::kind(op)) {
    case ir::Kind_operand::Data: {
      const auto& d = std::get<ir::Data>(op);
      return constant(symbol(d.name) + d.offset);
    }
    case ir::Kind_operand::ZP: {
      const auto& z = std::get<ir::ZP>(op);
      return constant(z.address + z.offset);
    }
    case ir::Kind_operand::Frame:
      return pointer(symbol("FP")) + constant(std::get<ir::Frame>(op).offset);
    case ir::Kind_operand::Stack:
      return pointer(symbol("SSP")) + constant(std::get<ir::Stack>(op).offset);
    case ir::Kind_operand::Indirect:
      return pointer(symbol("DPTR")) + constant(std::get<ir::Indirect>(op).offset);
    case ir::Kind_operand::IndirectY:
      return pointer(symbol("DPTR")) + sym::Word(y);
    case ir::Kind_operand::IndirectZp: {
      const auto& p = std::get<ir::IndirectZp>(op);
      return pointer(p.address) + constant(p.offset);
    }
    case ir::Kind_operand::IndirectZpY:
      return pointer(std::get<ir::IndirectZpY>(op).address) + sym::Word(y);
    case ir::Kind_operand::IndexedData: {
      const auto& x_op = std::get<ir::IndexedData>(op);
      const sym::Byte& index = asdl::isa<ir::X>(x_op.index) ? x : y;
      return constant(symbol(x_op.name) + x_op.offset) + sym::Word(index);
    }
    default:
      return std::nullopt;
  }
}

// Returns the states in which FP, SSP, DPTR, and the pointer at $80
// hold an address from $0100 to $FEFF, with the bytes `read` gives.
// A store through FP then never changes FP before the next store reads
// it.
inline sym::Node sane_pointers(const Reader& read) {
  sym::Bdd& d = sym::bdd();
  const auto sane = [&](asdl::Int z) {
    const sym::Byte hi = read(sym::Word(static_cast<int>((z + 1) & 0xFF)));
    return d.and_(d.not_((sym::Word(hi) == sym::Word(0)).n), d.not_((sym::Word(hi) == sym::Word(0xFF)).n));
  };
  sym::Node out = sym::kTrue;
  for (const char* name : {"SSP", "FP", "DPTR"}) {
    out = d.and_(out, sane(emitted_forms::kAddresses.at(name)));
  }
  return d.and_(out, sane(0x80));
}

inline constexpr const char* kSoftStackAboveZeroPage =
    "FP and SSP point into the soft stack, at $0800 or above";
inline constexpr const char* kFrameApartFromArgs =
    "a frame's bytes and the bytes passed on the soft stack are apart";
inline constexpr const char* kNoPointerIntoScratch =
    "no pointer points into the register allocator's pool or at the runtime's bytes";
inline constexpr const char* kNoPointerIntoPageOne = "no pointer points into page 1";
// The convention by which a volatile `Mov` keeps the facts about an
// operand that names a byte of a pseudo, the frame, the soft stack, or
// a zero-page slot, which a non-volatile access of its function names
// (known_state.h).
inline constexpr const char* kNamedPlainIsOrdinary =
    "a byte of the compiler's own that a non-volatile access of the function names belongs to no volatile object";

// Returns the convention that keeps two byte operands apart when their
// addresses can be equal, or null when none does.
inline const char* assumption(const ir::Type_operand& a, const ir::Type_operand& b) {
  for (const auto& [p, q] : {std::pair{&a, &b}, std::pair{&b, &a}}) {
    const auto* d = asdl::as<ir::Data>(*q);
    const bool zero_page = asdl::isa<ir::ZP>(*q) || (d != nullptr && passes::is_zp_symbol(d->name));
    if (asdl::isa<ir::Frame, ir::Stack>(*p) && zero_page) {
      return kSoftStackAboveZeroPage;
    }
    if (asdl::isa<ir::Frame>(*p) && asdl::isa<ir::Stack>(*q)) {
      return kFrameApartFromArgs;
    }
    if (asdl::isa<ir::Indirect, ir::IndirectY, ir::IndirectZp, ir::IndirectZpY>(*p) && zero_page) {
      return kNoPointerIntoScratch;
    }
  }
  return nullptr;
}

// Returns the convention that keeps the location `loc` apart from the
// byte `op` names, or null when none does.
inline const char* assumption(const passes::MemLoc& loc, const ir::Type_operand& op) {
  if (loc.kind == passes::MemLoc::Kind::kOperand) {
    return assumption(loc.op, op);
  }
  if (loc.kind == passes::MemLoc::Kind::kHardwareStack) {
    if (asdl::isa<ir::Frame, ir::Stack>(op)) {
      return kSoftStackAboveZeroPage;
    }
    if (asdl::isa<ir::Indirect, ir::IndirectY, ir::IndirectZp, ir::IndirectZpY>(op)) {
      return kNoPointerIntoPageOne;
    }
  }
  return nullptr;
}

}  // namespace c6502::memory_addresses
