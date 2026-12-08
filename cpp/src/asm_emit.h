// Writes an asm2 program as dasm's 6502 assembly text.
#pragma once

#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "asm2_ast.h"
#include "passes/asm_context.h"

namespace c6502::asm_emit {

// Symbol names with their addresses, in the order they were added.
using OrderedAddrs = std::vector<std::pair<std::string, asdl::Int>>;

// The options of `emit_program`.
struct EmitOptions {
  // `zp_slot_symbols`: each symbol the output binds with an `EQU`, in
  // order, which decides the name `pick_symbol` gives a `(zp),Y`
  // pointer among several at one address. Empty means none.
  OrderedAddrs zp_slot_symbols;
  // `unlisted_zp_symbols`: the `extern` zero-page objects, each at its
  // provisional address, which name a `(zp),Y` base as the EQU symbols
  // do but get no `EQU` line, since the linker places them.
  OrderedAddrs unlisted_zp_symbols;
  // `link_metadata_lines`: the link metadata block
  // (`zp_link_metadata.format_metadata`), written after the EQU block.
  std::vector<std::string> link_metadata_lines;
  // `preferred_symbols`: for each function, the slot symbols of other
  // functions that hold its values (`slot_sharing.preferred_symbols`).
  std::map<std::string, passes::NameSet, std::less<>> preferred_symbols;
};

// Returns the text of `prog`: the EQU block, the link metadata block,
// and each function and static in order, one blank line apart, after
// `passes/y_peephole.h`'s rewrite of the `LDY` lines. `layout` is the
// runtime's zero-page layout of the compile. Throws a `CompileError`
// of type `ValueError` or `TypeError` for an instruction the 6502
// can't encode.
std::string emit_program(const asm2_ast::Program& prog, const passes::RuntimeLayout& layout,
                         const EmitOptions& options);

// Returns the line of one instruction as `_instr_line` writes it: the
// opcode in capitals at column 3 and the operand, when there is one, at
// column 9, or one space after an opcode that reaches it. The linker
// writes its own code (`__zp_init`, the startup code, and `__spill`)
// with it.
std::string instr_line(std::string_view opcode, std::string_view operand = {});

// Return the lines of one instruction, one function, and one static
// object outside `emit_program`, where no symbol names a `(zp),Y`
// pointer and the pointer is written as its address.
std::vector<std::string> emit_instruction(const asm2_ast::Type_instruction& instr);
std::vector<std::string> emit_function(const asm2_ast::Function& fn);
std::vector<std::string> emit_static_variable(const asm2_ast::StaticVariable& sv);

}  // namespace c6502::asm_emit
