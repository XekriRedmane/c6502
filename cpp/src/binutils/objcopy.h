// objcopy, which writes chosen output sections of a c6502 executable as
// a raw binary file, as GNU objcopy's `-O binary` does. A program whose
// parts are files it loads, such as the overlays of an `OVERLAY`
// (docs/linker_scripts.md), is linked once and each file written from
// its sections.
#pragma once

#include <string>
#include <vector>

#include "binutils/elf.h"
#include "binutils/nm.h"

namespace c6502::binutils::objcopy {

// The bytes of a raw binary file and the load address of its first
// byte.
struct Binary {
  std::int64_t address = 0;
  std::string bytes;
};

// Returns the bytes of the output sections `names` of executable `exe`,
// from the lowest load address among them to the end of the highest,
// with zero bytes in the gaps. Every section of `exe` that the file
// holds bytes for is taken when `names` is empty. Throws
// `CompileError("ObjcopyError", ...)` for a name that no output section
// has, a section with no bytes in the file (`NOLOAD`), and two sections
// whose bytes share an address.
Binary binary(const elf::ElfFile& exe, const std::vector<std::string>& names);

// Runs `c6502cpp objcopy -O binary [-j SECTION]... INPUT OUTPUT` on the
// command line `argv` (the program's name first), reading the input
// with `read_file`. Appends its messages to `err` and returns the exit
// status: 2 for a bad command line, 1 for a file that couldn't be read
// or written or a section `binary` refuses, and 0 otherwise.
int main(const std::vector<std::string>& argv, const nm::ReadFile& read_file, std::string& err);

}  // namespace c6502::binutils::objcopy
