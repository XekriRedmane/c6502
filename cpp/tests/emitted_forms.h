// The asm instruction forms whose emitted code the proofs of
// asm_effects.h (test_asm_effects.cpp and test_memory_effects.cpp) and
// known_state.h (test_known_state.cpp) run, and the bytes the emitter
// writes for each.
#pragma once

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "asm_ast.h"
#include "passes/asm_effects.h"

namespace c6502::emitted_forms {

// The addresses the code gives its symbols. FP, SSP, DPTR, and the
// pointer at $80 point into $0500-$07FF in the states the tests make,
// so every access of the operands below stays under the code at $0800.
extern const std::map<std::string, std::int64_t> kAddresses;
inline constexpr std::uint16_t kCode = 0x0800;

// One operand of each form the IR has, apart from `Pseudo`, which
// `effects` takes as a `Data` byte and the emitter rejects.
std::vector<asm_ast::Type_operand> operands();

// Every instruction kind that runs straight through, with every operand
// form in each operand position.
std::vector<asm_ast::Type_instruction> instructions();

// The forms of `Ret` and `Return`, for each choice of the result's
// registers and carry. Each choice comes with no frame, with a frame of
// arguments alone, and with a frame of locals and callee-saved bytes
// whose teardown sets SSP more than 255 above FP. The code of each ends
// with its `RTS`.
std::vector<asm_ast::Type_instruction> returns();

// The forms before register allocation: each form of `instructions()`
// with a pseudo in one operand position or more, from `p` at offset 0,
// `p` at offset 1, and `q` at offset 0. A `LoadAddress` of `p` and the
// BCD chains on pseudos come too.
std::vector<asm_ast::Type_instruction> instructions_before_allocation();

// The `Phi`s before register allocation, each with a destination and
// the sources of its arguments from `operands()` and the pseudos.
std::vector<asm_ast::Type_instruction> phis();

// One coloring of the pseudos of a form: the colored form, and the
// home each pseudo has in it.
struct Colored {
  asm_ast::Type_instruction instr;
  std::map<std::string, passes::Homes> homes;
};

// Returns every coloring of the pseudos of `instr`, each pseudo as a
// `ZP` byte, a `Data` byte, a `Frame` slot, X, or Y, apart from X and Y
// for a pseudo that some operand names at an offset. A pseudo's bytes
// keep their offsets in memory, and no two pseudos share a byte.
std::vector<Colored> colorings(const asm_ast::Type_instruction& instr);

// Returns the bytes `asm_emit` writes for `instr`, to run at `kCode`,
// or none when the lowering, the emitter, or the assembler rejects it.
std::optional<std::string> code_of(const asm_ast::Type_instruction& instr);

// Returns the bytes of a function whose body is `instrs`, as `code_of`
// does for one instruction. A branch to a label in `instrs` assembles
// to its displacement. A reference to a symbol outside `kAddresses`
// fails the test when `strict` is true, and gives none otherwise.
std::optional<std::string> code_of(const std::vector<asm_ast::Type_instruction>& instrs,
                                   bool strict);

bool is_return(const asm_ast::Type_instruction& instr);

// Returns `code_of(instr)`, without the `RTS` that ends a return's
// code, since the symbolic machine throws `symbolic::Unsupported` at a
// jump to an address that differs between states.
std::optional<std::string> run_code(const asm_ast::Type_instruction& instr);

}  // namespace c6502::emitted_forms
