// The fuzzer of small loops, aimed at the passes that keep a loop's
// values in registers and the copies on the edges between its blocks.
//
// A seed's program is of one of three families, drawn from a random
// stream of the seed's own. A quarter of the seeds write loops over
// words, signed values, pointers, struct members, and global counters,
// and 15 percent write functions of labels and `goto`s
// (loops_families.h describes both). The rest write the loops over
// bytes described here.
//
// Each program of loops over bytes has two fixed helpers and one to
// three functions f0..fN, each of whose bodies is random statements
// around a loop, with up to three loops in a function, one after
// another or nested two deep:
//   * `do`, `while`, and `for` loops over a one-byte counter, counting up
//     to a constant or down to 0 from a constant or from another byte's
//     low bits plus 1, and a `for (;;)` that tests its counter for 0 or 1
//     at the top and steps it down at the bottom;
//   * exits from a loop by `return` of a value or of a call (a tail
//     call), by `break`, by `continue`, and by `goto` to a label just
//     before the function's last `return`;
//   * loops entered in the middle, by a `goto` from before the loop to a
//     label in the loop's body;
//   * `switch` with fall-through in a loop's body;
//   * stores in one arm of an `if` to globals, zero-page globals, a
//     global array through indexes that may reach any of its first 32
//     bytes, a pointer into the array, and a pointer to an address-taken
//     local or a global, and two-byte globals;
//   * a counter written right after its loop, and loop-carried bytes
//     swapped through another byte;
//   * functions marked `[[c6502::preserves_x]]`, `preserves_y`, or both,
//     and `static` ones.
// In half the seeds the array is at a fixed address, a function steps a
// second pointer through the array's pages, and stores through it and
// through a pointer one page bit away. `g0` and `m0` are each in zero
// page in half the seeds.
//
// `main` calls the functions in turn, twice over, with constant
// arguments, and folds each result and every global into a checksum with
// `mix()`. It calls a function that returns a value a second time as the
// condition of an `if`. Then it folds bytes of the array and returns the
// checksum.
//
// The generator has no model of the result, so the TAC interpreter is
// the reference. Each program ends and has no undefined behavior by
// construction. While a loop runs, only its own step writes its
// counter, and every counter starts at a value from which the step
// reaches the test's limit. A `continue` is drawn only where it reaches
// the step. Every index is a loop's counter, which is at most 9, or is
// masked, so that it stays in its array. Arithmetic on bytes is
// converted back to a byte, every shift count is masked to 0 to 7, and
// a function calls only the functions defined before it.
#pragma once

#include "asdl/runtime.h"
#include "fuzz/program.h"

namespace c6502::fuzz::loops {

// The first seed whose programs of loops over bytes may count down
// through 0, with `while (i--)`, `for (i = n - 1; i != 0xFF; i--)`,
// `for (i = n; i-- > 0;)`, `do ... while (i-- != 0)`, and, over an
// `int8_t`, `do ... while (--i >= 0)` and `for (i = n - 1; i >= 0;
// i--)`. A function's outermost such loop may start from any byte.
// `c6502cpp fuzz loops --start 1000000000` reaches them.
constexpr asdl::Int kCountdownSeeds = 1'000'000'000;

// Returns the program for `seed`, with no expected return.
GeneratedProgram make_program(asdl::Int seed);

}  // namespace c6502::fuzz::loops
