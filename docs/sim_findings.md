# Chapter programs the simulator can't run

The 6502 simulator (cpp/src/sim/harness.h) compiles C through
`tac_to_asm` and an in-process assembler, and runs the program on a
6502 CPU until the boot stub's BRK. cpp/tests/sim_chapters.cpp runs it
across the chapter corpus. The programs it can't run are listed in
`sim_skips()` in that file, each with a category, and this file gives
the reason for each category.

## Externs that nothing defines (`extern_unresolved`)

These chapter files use a symbol from outside the translation unit.
`sizeof_not_evaluated.c` calls libc's `exit`, `arrow.c` calls
`calloc`, and the three `*_on_page_boundary.c` programs read
`on_page_boundary`, which the test suite defines in an assembly file
for each platform. c6502 has no libc, so these programs would fail to
link outside the simulator too. A small libc stub with `exit`,
`puts`, `putchar`, and `malloc` would let them run, along with other
chapter files that the suite leaves out for the same reason.

## Frame too large (`frame_too_large`)

The prologue and epilogue address the saved-FP slot with `LDY
#(M+2)` followed by `LDA (SSP),Y` or `STA (SSP),Y`, where M is the
function's local bytes. The `LDY` immediate is a single byte, so M can
be at most 253. `check_local_bytes` in cpp/src/passes/asm_to_asm2.cpp
rejects a larger frame with an error that suggests a `static` or a
global for a large array. Each of these chapter files has a function
whose locals need more than 253 bytes, such as the struct-heavy
`compound_assign_struct_members.c` and `nested_struct.c` of chapter
18.

There are two ways the limit could be lifted.

  (a) Address the saved-FP slot through a 16-bit pointer. The
      prologue and epilogue would stage `SSP+M+2` into a zero-page
      pointer pair and then use `LDA (PTR),Y` with Y = 0. That costs
      about 6 bytes in each of the prologue and the epilogue, and
      allows any frame size up to 64 KB.

  (b) Split a large frame. The first 253 bytes would be allocated
      through the existing FP machinery and the rest through a
      second frame pointer, or as a chunk addressed through DPTR.
      That's more work, but it stays within the existing addressing
      modes.
