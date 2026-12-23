// The fuzzer of programs split over separately compiled units, aimed at
// what a unit decides from its own call graph while a call leaves it.
//
// A seed's program has two or three units and four to seven functions
// f0..fN, each in a unit drawn at random, and `main` in the first. A
// function calls only the functions before it, so the program has no
// recursion, which the linker rejects, but a call can go from one unit
// to another and back again, as when f5 in the first unit calls f3 in
// the second, which calls f1 in the first. A function that only its own
// unit calls may be `static`. The parameters are bytes, words, and longs,
// signed and unsigned, and pointers to a global array. A function often
// passes its own parameter on to a callee in the same position, which
// makes the callee's bytes the parameter's home (passes/slot_sharing.h),
// and reads its parameters and locals again after its calls. A parameter
// the definition never assigns may be `const` in the definition or in
// another unit's declaration, which lets that unit keep a value in the
// callee's bytes across the call. A function may take one byte in A or
// X, and may promise X or Y. The first unit defines the globals, among
// them a zero-page byte and a volatile byte, and the other units declare
// them `extern`.
//
// The units are joined into one source, each after a `// c6502-unit`
// line (`runner.h`). The whole text is one valid program too, which the
// TAC interpreter runs as the reference, while the asm paths compile
// each unit with `-c` and link them. The arithmetic is unsigned or
// converted from unsigned, a divisor is odd, and a shift count is below
// the width, so the program has no undefined behavior.
#pragma once

#include "asdl/runtime.h"
#include "fuzz/program.h"

namespace c6502::fuzz::split {

// Returns the program for `seed`, with no expected return.
GeneratedProgram make_program(asdl::Int seed);

}  // namespace c6502::fuzz::split
