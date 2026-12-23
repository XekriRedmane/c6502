// The fuzzer of values of every width, aimed at the passes that follow
// bytes through memory and the conventions of calls.
//
// A seed's program is of one of two families, drawn from Python's
// `random.Random(seed)` stream (py_random.h). A seed that leaves 4 when
// divided by 5 writes call chains, and every other seed writes the
// programs of mixed values.
//
// A program of mixed values has one to three functions. In a quarter of
// the seeds it also has four functions of one signature, which `main`
// calls directly and the others call directly and through a table of
// pointers to them. Their values are bytes, words, 32- and 64-bit
// integers, unsigned `_BitInt(12)`, `(24)`, and `(40)`, signed bytes,
// words, and longs, and structs of one to five members passed and
// returned by value. The statements are assignments, compound
// assignments, increments, swaps through a temporary, calls, `if`s,
// dense `switch`es with fall-through and returns, and `for`, `do`, and
// `while` loops whose counter is a byte, a word, a long, a signed value,
// a `_BitInt`, or a 64-bit value. A function may be recursive on its
// first parameter, may take a parameter's or a local's address into a
// pointer `q` that reads and writes it in pieces, may have a volatile
// local, may leave a loop by `goto`, and may be
// `[[c6502::preserves_x]]`, `preserves_y`, or both. In the seeds from
// `kFieldSeeds` on, a right shift may also have a few bits of a wider
// value XORed into it, taken at a shift by a variable multiple of 1, 2,
// 4, or 8 under a mask or a byte truncate, with draws from a stream of
// their own, so that every lower seed writes the program it wrote
// before the shape was added. In the seeds from `kPackSeeds` on, a
// shift may also have XORed into it a sum or OR of bit fields of a
// byte, which are masked, shifted, multiplied, or a byte shifted one
// way and then the other, or a byte read from a table at a fixed
// address at such a sum, from a stream of their own too. Each global that
// isn't an array is in zero page with a chance of one in three, and a
// volatile global is added in half of the seeds. `main` calls each
// function twice and folds each result and every global into a checksum
// with `mix()`.
//
// A program of call chains has three to seven functions of one to six
// byte, word, long, and signed byte parameters, which assign to their
// parameters and locals, use them as loop counters, call the functions
// before them with values made from their own, and may return the
// result of one in a tail call. Two in five of those that return a
// byte, a bool, or nothing promise X or Y.
//
// The generator has no model of the result, so the TAC interpreter is
// the reference. Each program ends and has no undefined behavior by
// construction. A loop's counter is written only by its step, starts at
// a value from which the step reaches the test, and isn't reachable
// through a pointer. A recursive function's depth is its first
// argument, which is below 5, and a function calls only the functions
// before it. Arithmetic on bytes is converted back to its type, a shift
// count is below the width, a divisor is odd, an index is masked to its
// array, and a signed value is made by converting an unsigned one.
#pragma once

#include "asdl/runtime.h"
#include "fuzz/program.h"

namespace c6502::fuzz::mixed {

// The first seed whose programs of mixed values may read a few bits of
// a wider value at a variable shift. `c6502cpp fuzz mixed --start
// 1000000000` reaches them.
constexpr asdl::Int kFieldSeeds = 1'000'000'000;

// The first seed whose programs of mixed values may sum bit fields of a
// byte. `c6502cpp fuzz mixed --start 2000000000` reaches them.
constexpr asdl::Int kPackSeeds = 2'000'000'000;

// Returns the program for `seed`, with no expected return.
GeneratedProgram make_program(asdl::Int seed);

}  // namespace c6502::fuzz::mixed
