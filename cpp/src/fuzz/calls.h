// The fuzzer of call graphs, aimed at the calling conventions.
//
// Each program has three to six functions f0..fN arranged as a DAG (fi
// calls fj only for j > i), with extras chosen per seed:
//   * a recursive function `rec`, which can't get zp_abi and so stays on
//     the soft stack. In half the seeds that have it, it keeps locals
//     live across its recursive call marked
//     `[[c6502::save_hardware_stack]]`, which gives it a private pool and
//     saves them on the hardware stack;
//   * the last function called through a function pointer, which also
//     puts it, and every function making that indirect call, on the soft
//     stack;
//   * `register` parameters (A and X) and a `register unsigned char`
//     local (Y), on the functions that will get zp_abi;
//   * pointer parameters that receive the address of a caller's local,
//     some of them ahead of the other parameters;
//   * one-byte parameters left over after A and X, which -O passes in Y,
//     some of them an extra `unsigned char py`, and `static` functions,
//     which take such a parameter in Y only when that makes them and
//     their calls smaller;
//   * calls inside loops, and globals updated across calls;
//   * functions returning `bool`, half of them marked
//     `[[c6502::return_bool_in_carry]]`, called for their value or as an
//     `if` condition;
//   * functions returning a struct or union of 1 to 3 bytes, which comes
//     back in A, X, and Y, or a wider one, which comes back through a
//     hidden sret pointer, built member by member or as a compound
//     literal, and read whole into a local or one member at a time;
//   * `[[c6502::inline_arg(text)]]` parameters on the functions that will
//     get zp_abi, whose string literals follow each call's JSR, and the
//     functions `ssum` and `sfwd`, the second of which passes its
//     string on to the first. In some seeds one literal goes to most of
//     the calls, so that -O shares it among a function's calls through
//     a stub. Half the functions walk their string to its NUL in the
//     shape of the self-contained form (passes/inline_string_form.h),
//     and half of those require that form with `self_contained`;
//   * `[[c6502::preserves_x]]`, `preserves_y`, or both on functions
//     without an inline string, X only where the result has no byte in
//     X, so that callers keep values in the registers across the calls;
//   * `[[c6502::inline_arg]]` value parameters, one on some of the
//     functions that will get zp_abi and take neither a string nor a
//     carry, whose constant arguments follow the call's JSR and whose
//     other arguments go in the parameter's slot.
// The bodies compute random integer expressions over parameters, locals,
// and call results, and keep earlier locals live across the calls.
//
// The generator has no model of the result, so the TAC interpreter is
// the reference. Undefined behavior is avoided by construction: divisors
// are `(e | 1)` and shift counts `(e & 7)`. Signed overflow does occur,
// and every path wraps it the same way.
#pragma once

#include "asdl/runtime.h"
#include "fuzz/program.h"

namespace c6502::fuzz::calls {

// Returns the program for `seed`, with no expected return.
GeneratedProgram make_program(asdl::Int seed);

}  // namespace c6502::fuzz::calls
