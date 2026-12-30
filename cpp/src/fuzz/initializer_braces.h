// Programs whose initializers leave out some of the braces around inner
// arrays, structs, and unions (C23 §6.7.11p21).
//
// Every path of a fuzzer run matches items to subobjects with the same
// code, so an item that goes to the wrong subobject gives the same wrong
// result on all of them. For that reason, the generator works out the
// value of each scalar as it writes the items, and a program compares
// every scalar of its objects with the value worked out for the scalar.
// The exception is a union that an expression initializes and a later item
// gives another member. The scalars of the new member that no item
// initializes hold bytes of the expression's value, which the generator
// doesn't work out, so the program doesn't compare them.
#pragma once

#include <string>

#include "asdl/runtime.h"

namespace c6502::fuzz::initializer_braces {

// What the items of a list can override.
enum class Overrides {
  // An item can override a scalar, or all or part of a braced list.
  kBraced,
  // An item can also override all or part of what a string or an
  // expression of struct or union type initializes.
  kAny,
};

// Returns the program for `seed`. `main` returns 0, or the number of the
// first comparison that fails.
std::string program(asdl::Int seed, Overrides overrides);

}  // namespace c6502::fuzz::initializer_braces
