// The runtime helpers, the 6502 routines that compiled code calls to
// multiply, divide, shift by a variable count, convert to packed BCD,
// and call through a function pointer. helpers.cpp builds each one as
// an `asm_ast::Function`. The linker adds the ones a program calls
// (passes/runtime_library.h), the HARGS footprints are measured on them
// (passes::helper_footprints), and the simulator assembles all of them
// at $E000, reading them through `c6502cpp helper-dump`.
//
// Each helper reads its inputs at the low offsets of HARGS and writes
// its outputs at higher offsets, as `tac_to_asm` passes them, and the
// inputs survive the call, apart from `udivmod_by8`, which writes its
// quotient over its dividend. docs/architecture.md gives each layout. A
// helper may use more of HARGS as scratch, since HARGS is caller-saved.
//
// A shift by a count of the width or more gives 0 (`asl`, `lsr`) or the
// sign in every bit (`asr`). A division by zero gives the dividend as
// the remainder, a quotient of all ones from `udivmod`, and from
// `sdivmod` a quotient of -1 for a dividend of 0 or more and 1 for a
// negative one.
#pragma once

#include <string>
#include <vector>

#include "asm_ast.h"

namespace c6502::rtlib {

// Returns every helper that has 6502 code, in the order the simulator
// assembles them and the runtime library lays them out. The helpers
// are built on the first call, which checks them with `check_acyclic`.
const std::vector<asm_ast::Function>& all_helper_functions();

// Returns the dump of the program of every helper, in the dump format
// (src/asdl/runtime.h), which `c6502cpp helper-dump` writes.
std::string helper_dump();

// Returns the names of the helpers that set the decimal flag and must
// clear it before their `RTS`, in code-point order. `ir_check` checks
// them in place of the rule for compiled code, which allows `SED` only
// at the start of a packed BCD chain.
const std::vector<std::string>& decimal_mode_helpers();

// The trampoline of a call through a function pointer, `JMP (DPTR)`.
// Unlike the other helpers, it runs the program's own code, so a call
// of it is a call of an unknown function to every pass that tracks what
// a callee touches.
inline constexpr const char* kIcall = "icall";

// The helpers of the inline-string convention
// (docs/calling_conventions.md, "Strings after the JSR"). A function
// with an `[[c6502::inline_arg(text)]]` parameter that reads the string
// calls `inline_str_arg` as it starts, which returns the string's
// address, one more than the return address on the hardware stack, in
// A (low) and X (high) and leaves Y alone. Every such function calls
// `inline_str_ret` before each return that doesn't pass the string on,
// which finds the string's NUL and replaces the return address with the
// NUL's address, so that the function's `RTS` lands on the byte after
// the NUL. Both
// read the return address at $0103,X after a `TSX`, just above their
// own, so each has to be called with nothing else pushed since the
// function was entered. Neither touches HARGS.
inline constexpr const char* kInlineStrArg = "inline_str_arg";
inline constexpr const char* kInlineStrRet = "inline_str_ret";

// The helper that the entry `<f>@in` of a function with
// `[[c6502::inline_arg]]` value parameters calls, with a descriptor of
// the value bytes after its JSR, to copy the bytes after the JSR that
// called `<f>@in` into `<f>`'s slots (passes/inline_args.h). It reads
// both return addresses after a `TSX`, so the entry calls it first.
inline constexpr const char* kInlineArgs = "inline_args";

// Returns whether `name` is one of the three helpers above, which read
// the return address of the function that calls them, so that no pass
// moves a call of one into another function or turns it into a `JMP`.
bool reads_return_address(const std::string& name);

// The helper that divides an unsigned value of 2 to 4 bytes by a byte
// (helpers.cpp gives its layout).
inline constexpr const char* kUdivmodBy8 = "udivmod_by8";

// Throws `InternalError` when a helper reaches itself through the
// helpers of `fns` that it calls or jumps to. A footprint
// (passes::helper_footprints) counts the helpers a helper calls, which
// ends only without a cycle.
void check_acyclic(const std::vector<asm_ast::Function>& fns);

}  // namespace c6502::rtlib
