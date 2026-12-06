# The golden files and the frozen captures

- `c6502cpp check-golden -j 12` takes about a minute with MSVC, and `c6502cpp check-frozen` about 28 s on Windows. A full `ctest` runs both, with check_asdl and c6502_tests, in about two minutes, and `ctest -R c6502_tests` runs only the doctest cases. cpp/README.md, "The checks", gives the formats.
- After `check-golden --update`, read each changed job in `git diff golden/` before committing. The linker's address-space check of 24 Nov 2026 turned up two corpus programs with more than 64K of `.bss` that way.
- The golden files name the repository's files relative to the root, and the check takes `<root>/` out of every message. A command's argument counts as such a path only when it starts with `examples/`, `tests/`, or `golden/`, so a new job that names another directory of the root needs that list (`kRootDirs` in cpp/src/golden.cpp) to grow.
- cpp/tests/frozen/binutils holds what nm and objdump printed, usage and messages included, so a change to what nm, objdump, or the assembler prints fails `check-frozen` even when the doctest cases and `check-golden` pass. Run all three after such a change.
- The frozen captures can't follow a change of a pass's input that a change to an earlier pass makes, since their inputs are frozen. A fix that changes a frozen call's result needs the record edited by hand, or the call dropped, with the reason in the commit.
- To edit a record, unpack the pass's archive with Python's `lzma` (the format is in cpp/src/frozen.h), run `c6502cpp check-captures --got <dir> <unpacked dir>` to get the new result, change the record's `output` lines, and repack in the original file order with `lzma.compress(..., check=lzma.CHECK_CRC32)`. The archives use CRC32, and Python's default is CRC64. Unpack the repacked archive and run `check-captures` on it before committing.

Related: [[codebase/compile-command]], [[codebase/tac-interpreter]], [[principles/make-checks-show-their-coverage]]
