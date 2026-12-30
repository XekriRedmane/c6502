// Programs that define the same struct or union in many scopes and use
// one of the resulting types where another is required. C23 makes those
// types compatible (§6.2.7p1).
//
// The generator writes each function twice. The first copy often defines
// `struct s0 {...}` again where it names the type, in parameters, blocks,
// compound literals, and `extern` declarations. The second copy, its
// twin, uses `struct w0`, which is defined once, at file scope. The two
// copies do the same operations on objects of their own, and the program
// compares the bytes of those objects after it has called both. Equal
// objects have equal bytes, because the types have no padding and the
// pointers in them stay null.
#pragma once

#include <string>

#include "asdl/runtime.h"

namespace c6502::fuzz::compatible_structs {

// Returns the program for `seed`. `main` returns 0, or the number of the
// first comparison that fails.
std::string program(asdl::Int seed);

}  // namespace c6502::fuzz::compatible_structs
