// The functions that the programs of `aggregates` have from
// `aggregates::kAutoAlignSeeds` on, whose automatic objects have
// alignments above 1.
//
// Each function has a few locals: byte arrays, words, and structs under
// `alignas` or of a type with an aligned member, some volatile, next to
// locals with no alignment, and pointers to compound literals and to the
// temporaries that hold the results of `?:` and of calls. It writes them
// by name and through pointers, copies the structs, passes and returns
// them by value, and calls the functions before it and itself. Then it
// folds the bytes of each local into the checksum with the low bits of
// its address, which are 0 on an aligned object.
#pragma once

#include <string>

#include "asdl/runtime.h"

namespace c6502::fuzz::aggregates {

struct AlignedAutomatic {
  // The struct type, its globals, and the functions. They use `mix`.
  std::string functions;
  // The statements of `main` that call them.
  std::string calls;
  // Whether the program has nothing else. The functions are then short
  // enough that the unoptimized frames of most, which hold at most 253
  // bytes, have room for their locals and temporaries. The functions
  // that `aggregates` writes mostly take more.
  bool alone = false;
};

// Returns the functions for `seed`, from a random stream of their own.
AlignedAutomatic aligned_automatic(asdl::Int seed);

}  // namespace c6502::fuzz::aggregates
