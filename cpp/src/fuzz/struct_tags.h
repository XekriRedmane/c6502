// Programs whose functions define the same few struct tags again and
// again, in declarations and in type names, in nested scopes of every
// kind (C23 §6.2.1, §6.8.1p3).
//
// The generator keeps a model of the scopes and of each type's size. The
// parser and the type checker each work out which type a tag means, so a
// function checks the model's sizes against both. A wrong size in a
// `static_assert`, which the parser folds, is an error, and so is one in
// a `case` label, which the type checker folds and which then has the
// same value as another label.
//
// A frame of the unoptimized build holds 253 bytes, and each sum takes
// some of them for its temporaries, so a function has only a few
// statements, and a program has more functions to make up for it.
#pragma once

#include <string>

#include "asdl/runtime.h"

namespace c6502::fuzz::struct_tags {

// Where a program defines structs besides declarations and type names.
// Each value adds to the one before it.
enum class Places {
  kNoMore,
  // In the type of another struct's member.
  kMembers,
  // In a parameter's own type and in the first clause of a `for`. A
  // program with this value also repeats some definitions in the scope
  // that already holds them (C23 §6.7.3.4p1).
  kAllForms,
};

// Returns the program for `seed`. `main` folds each function's result
// into a checksum, which it returns.
std::string program(asdl::Int seed, Places places);

}  // namespace c6502::fuzz::struct_tags
