// The two families of `loops` programs besides the loops over bytes of
// loops.cpp, which `loops::make_program` picks between by the seed.
#pragma once

#include <string>

#include "asdl/runtime.h"

namespace c6502::fuzz::loops {

// Returns the program of loops over words, signed bytes and words,
// pointers, struct members, and the global counters `gc` and `gw` for
// `seed`.
//
// Each program has a struct type `S`, byte, word, and signed globals
// (some in zero page), arrays of bytes, words, signed words, and `S`,
// and two helpers. `h0` reads `gc` and `gw` and writes `g1` and `w0`,
// and `h1` steps a byte loop of its own through `wa` and writes `g0`.
// Each helper may be marked `[[c6502::preserves_x]]` or `preserves_y`.
// One or two functions f0 and f1 have random statements around a loop,
// with up to three loops in a function, one after another or nested two
// deep. A loop's counter is one of these.
//   * a local byte, counting down to 0 or to 0xFF, or up to a constant;
//   * the global byte `gc`, which a helper reads;
//   * the global word `gw`, which a helper reads, and local words that
//     cross a page boundary or step by 2 or 0x80;
//   * local signed bytes and words that cross 0 or run near their
//     limits;
//   * pointers to bytes, words, and `S`, stepped up and down through
//     their arrays.
// A loop is a `for`, a `do`, or a `while`, with its step at the top or
// the bottom, and the body may leave it by `break`, `continue`,
// `return`, or a `goto` to the label just before the function's last
// `return`. The statements store through a pointer `bp` that a
// statement may point at a global, a struct member, an array element,
// a byte of a word, or a local whose address is taken, and they swap
// loop-carried bytes and words through temporaries.
//
// `main` calls the functions in turn, twice over, with constant
// arguments, folds each result and every global and array into a
// checksum, and returns it. The program is the one gen2.py, the
// generator that a review of the loop passes used, writes for the same
// seed.
//
// While a loop runs, only its own step writes its counter, which a
// helper may read. `gc` and `gw` aren't nested in a loop of their own
// kind, and the helpers don't write them. Every index is masked into its
// array, and a pointer that a loop leaves one past the end goes out of
// use with the loop.
std::string wide_program(asdl::Int seed);

// Returns the program of functions made of labels and `goto`s over bytes
// that hold constants for `seed`.
//
// Each of three functions has two to seven labels, and each label has
// up to three statements that store constants, copies, increments,
// calls of a helper, and stores to globals and an array, then up to two
// `if (...) goto` and maybe a `goto` or a `return`. The tests compare
// the bytes with constants and each other, so many of them have a value
// that the compiler can work out, and some functions loop forever with
// every test decided. A function draws its end from `goto l0;`,
// `return a;`, a `goto` to any label, and `for (;;) ;`.
//
// Each function is metered or not, by an even chance. A metered one
// counts each pass through a label down from a budget, and returns when
// the budget runs out. `main` calls each metered function twice, with a
// constant argument, and folds its results, the globals, and the array
// into a checksum. A function that isn't metered may never end, so `main`
// doesn't call it, and the fuzzer only compiles it.
std::string goto_program(asdl::Int seed);

}  // namespace c6502::fuzz::loops
