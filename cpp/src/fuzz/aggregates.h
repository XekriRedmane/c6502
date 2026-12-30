// The fuzzer of pointers and aggregates, aimed at the passes that follow
// memory through pointers, indexes, and fields.
//
// Every program from a seed below `kAutoAlignSeeds` declares the same
// types and globals. They are `struct S`, which holds a byte, a word, a
// byte array, a nested `struct N`, a `union U`, and a pointer to another
// `struct S`; the smaller `struct T`, `struct M`, and `struct N`; `union
// U` of a long, words, bytes, a signed word, and a float; and `union D`
// of a double, longs, and bytes. The globals include an array of four
// `struct S` linked in a ring, an array of pointers to them, byte arrays
// of text, volatile bytes, a volatile word and long, and a pointer in
// zero page.
// Eleven of the other globals, arrays and a pointer among them, are each
// in zero page with a chance of one in four.
//
// A program has one to four functions, and in three seeds of ten also
// two functions of one signature before them, which the others call
// directly and through a table of pointers. A function takes bytes,
// words, longs, signed values, pointers to structs, bytes, and words,
// unions, and structs by value, and returns any of those or a pointer to
// a byte, `bool`, or nothing. The statements are assignments and
// compound assignments to fields reached through `.`, `->`, `(*p)->`,
// and an index, loops over an array of structs by pointer, loops over
// strings and bytes by pointer, writes through a pointer to a pointer,
// a walk of the array of pointers to structs, compound assignments
// through a volatile pointer, calls, new locals of every type, copies
// of whole structs and unions, a choice of pointer by `?:`, rows of a
// two-dimensional array reached by a pointer to the row, `switch`es with
// fall-through, and early returns. A function may be recursive on its
// first parameter, may point a byte pointer at the bytes of a parameter
// and leave it in the zero-page pointer until its return, and may be
// `[[c6502::preserves_x]]`, `preserves_y`, or both. `main` calls each
// function in two places, which half the seeds put in a loop of three
// rounds, and folds each result, the globals, and the bytes of a float
// into a checksum with `mix()`. It leaves out `gd` and `ps`. The folds
// of the globals are in four small functions, since in one they take
// more than the 253 bytes a frame of the unoptimized build can address,
// and about half of the programs then compile without -O too.
//
// The generator draws from Python's `random.Random(seed)` stream
// (py_random.h). It has no model of the result, so the TAC interpreter
// is the reference. Each program ends and has no undefined behavior by
// construction. A loop's counter is written only by its step, a loop in
// a loop makes no calls, a recursive function's depth is its first
// argument masked to 3, an index is masked to its array, a divisor is
// odd, and no float is read from a union's bytes, which could hold a
// NaN or -0.
#pragma once

#include "asdl/runtime.h"
#include "fuzz/program.h"

namespace c6502::fuzz::aggregates {

// The first seed whose programs also declare `struct A`, with members
// under `alignas`, and aligned globals of it, of bytes, and of a word,
// which a function writes through a pointer and copies, and which the
// checksum folds in with the low bits of their addresses and every byte
// of one that nothing writes, padding included. The alignments and the
// values come from a stream of their own. `c6502cpp fuzz aggregates
// --start 1000000000` reaches them.
constexpr asdl::Int kAlignSeeds = 1'000'000'000;

// The first seed whose programs have the functions of
// fuzz/aligned_automatic.h, whose locals, parameters, results, compound
// literals, and temporaries have alignments above 1. They have none of
// the functions described above, since most programs that hold those
// have a frame larger than the 253 bytes the unoptimized build can
// address. `c6502cpp fuzz aggregates --start 2000000000` reaches them.
constexpr asdl::Int kAutoAlignSeeds = 2'000'000'000;

// The first seed whose programs are those of struct_tags.h. They hold
// none of the functions and objects described above, so that they stay
// small enough to compile without -O. `c6502cpp fuzz aggregates --start
// 3000000000` reaches them.
constexpr asdl::Int kTagSeeds = 3'000'000'000;

// The first seed whose programs also define struct tags in the types of
// other structs' members. `c6502cpp fuzz aggregates --start 4000000000`
// reaches them.
constexpr asdl::Int kNestedTagSeeds = 4'000'000'000;

// The first seed whose programs are those of anonymous_members.h, whose
// `main` returns 0. `c6502cpp fuzz aggregates --start 5000000000` reaches
// them.
constexpr asdl::Int kAnonymousSeeds = 5'000'000'000;

// The first seed whose programs are those of initializer_braces.h, whose
// `main` returns 0. `c6502cpp fuzz aggregates --start 6000000000` reaches
// them.
constexpr asdl::Int kBraceSeeds = 6'000'000'000;

// The first seed whose programs are those of struct_tags.h again, with
// struct tags also defined in the types of parameters and in the first
// clause of a `for`, and some structs defined more than once in one
// scope. `c6502cpp fuzz aggregates --start 7000000000` reaches them.
constexpr asdl::Int kEveryTagSeeds = 7'000'000'000;

// The first seed whose programs are those of compatible_structs.h, whose
// `main` returns 0. `c6502cpp fuzz aggregates --start 8000000000` reaches
// them.
constexpr asdl::Int kCompatibleSeeds = 8'000'000'000;

// The first seed whose programs are those of initializer_braces.h again,
// with items that initialize part of what a string or an expression of
// struct or union type initialized before them. `c6502cpp fuzz aggregates
// --start 9000000000` reaches them.
constexpr asdl::Int kUpdateSeeds = 9'000'000'000;

// Returns the program for `seed`. A program has an expected return only
// when its seed is at least `kAnonymousSeeds` and less than
// `kEveryTagSeeds`, or at least `kCompatibleSeeds`.
GeneratedProgram make_program(asdl::Int seed);

}  // namespace c6502::fuzz::aggregates
