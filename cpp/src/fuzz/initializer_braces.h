// Programs whose initializers leave out some of the braces around inner
// arrays, structs, and unions (C23 §6.7.11p21).
//
// Every path of a fuzzer run matches items to subobjects with the same
// code, so an item that goes to the wrong subobject gives the same wrong
// result on all of them. For that reason, the generator works out the
// value of each scalar as it writes the items, and a program compares
// every scalar of its objects with the value worked out for the scalar.
#pragma once

#include <string>

#include "asdl/runtime.h"

namespace c6502::fuzz::initializer_braces {

// Returns the program for `seed`. `main` returns 0, or the number of the
// first comparison that fails.
std::string program(asdl::Int seed);

}  // namespace c6502::fuzz::initializer_braces
