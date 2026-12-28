// Programs that use the members of anonymous structs and unions (C23
// §6.7.3.2), next to a twin of each type.
//
// Every path of a fuzzer run parses and checks a program with the same
// code, so a member taken for another one gives the same wrong result on
// all of them. For that reason, each type has a twin with the same
// members, except that the twin's inner structs and unions have names. A
// program does the same things to an object of each of the two types,
// with `x.a` for one and `x.u1.u2.a` for the other, and compares the two
// objects.
#pragma once

#include <string>

#include "asdl/runtime.h"

namespace c6502::fuzz::anonymous_members {

// Returns the program for `seed`. `main` returns 0, or the number of the
// first comparison that finds a difference between the twins.
std::string program(asdl::Int seed);

}  // namespace c6502::fuzz::anonymous_members
