# cpp/src/binutils/CLAUDE.md

[README.md](README.md) describes the files, the object format, the
relocations, the addressing modes across units, and the disassembly.
This file holds what a change here has to keep or update.

- The usage and messages of `c6502cpp nm` and `c6502cpp objdump` name
  the programs `c6502-nm` and `c6502-objdump` on purpose. They are
  nm.py's and objdump.py's, and the frozen records compare them.
- A change to what the assembler, `elf::write`, the disassembler, nm,
  or objdump writes fails `c6502cpp check-frozen` on the binutils
  records in cpp/tests/frozen/binutils/. `check-frozen` has no
  `--update`, and the Python tools that recorded them are gone, so a
  change made on purpose needs the record's output written by hand or
  the record dropped (cpp/README.md, "The frozen captures").
- An executable has to hold the bytes dasm would assemble from the
  units' text with the program's addresses. `ld::relax` and
  `reassemble` together give that, and `relax` relies on deleting
  bytes only, so a branch it re-aims only gets shorter and never goes
  out of range. cpp/tests/test_binutils_source.cpp checks the bytes
  against dasm, but only where dasm is on the PATH, and it passes
  without checking anything elsewhere. Run it with dasm on the PATH
  after a change to the assembler, `relax`, `relocate`, or
  `reassemble`.
- A change to the disassembler, or to anything that moves or changes
  the linked Zork interpreter, changes examples/zork/interpreter.asm,
  which cpp/tests/test_zork_interpreter.cpp compares. The commands
  that write it again are in examples/zork/README.md.
