# cpp/src/rtlib

This directory holds c6502's runtime library, the 6502 helpers that
compiled code calls for operations it doesn't do inline, such as
`udivmod16` for a 16-bit division by a variable, or a multiply of two
16-bit values. Every linked program takes them from here, and the
simulator runs the same code.

`helpers.h` / `helpers.cpp` build the helpers as `asm_ast::Function`s,
with functions that share builders such as `negate_n_inplace` and
`copy_n_via_a` (`all_helper_functions`, in the library's order). Each
helper reads its operands at the low offsets of `HARGS` and leaves its
results at higher offsets, as `tac_to_asm` passes them. The comment on
each builder gives its layout and its algorithm, and
[docs/architecture.md](../../../docs/architecture.md), "The helpers'
exchange block", gives every helper's layout in one table.
[cpp/README.md](../../README.md), "The runtime library", describes the
builders, `helper_dump`, and `check_acyclic`.

The linker emits the helpers a program calls with `asm_emit`,
assembles them into an object named `runtime.o`, and links that in
(cpp/src/passes/runtime_library.h), so a program links with no
`--defsym`. [docs/linker_scripts.md](../../../docs/linker_scripts.md)
says where a linker script puts them. `passes::helper_footprints`
(cpp/src/passes/zp_globals.h) measures each one's `HARGS` footprint
on them, counting the helpers it calls, and `check_acyclic`, which
`all_helper_functions` runs, refuses helpers that call each other in a
cycle, where that count wouldn't end.

`bin16_to_bcd`, the helper behind `__c6502_bin_to_bcd`, converts a
16-bit value to five packed BCD digits by doubling in decimal mode.
It's the one helper that sets the decimal flag (`SED` and `CLD`, the
asm atoms `SetDecimal` and `ClearDecimal`, which only helpers write),
so it's named in `decimal_mode_helpers`, and the IR checks
(cpp/src/passes/ir_check.h) check that it clears the flag before its
`RTS` in place of the rule for compiled code.
[docs/builtins.md](../../../docs/builtins.md) gives its algorithm,
bytes, and cycles.

`inline_str_arg` and `inline_str_ret` serve a function with an
`[[c6502::inline_string]]` parameter, whose string follows the caller's
`JSR` ([docs/calling_conventions.md](../../../docs/calling_conventions.md),
"Strings after the JSR"). When the function reads the string, it
calls `inline_str_arg` as it starts, which returns the string's
address, one more than the function's return address, in A and X. The
function calls `inline_str_ret` before each return, which replaces
the function's return address with the address of the string's NUL.
Both helpers reach that return address with `TSX` and `$0103,X`, just
above their own, and the IR checks reject `StackPointerToX`, the asm
instruction for `TSX`, in compiled code. They touch no `HARGS` byte, and
`inline_str_ret` uses `DPTR` to scan the string.
`reads_return_address` names them, so that `tail_call` and
`outline_runs` never move a call of one into another function or turn
it into a `JMP`.

cpp/tests/frozen/rtlib_helpers.txt is a dump of the helpers, and
cpp/tests/test_rtlib_helpers.cpp checks that the builders give it and
that each helper's footprint is the number the test lists for it.

The simulator's runtime (cpp/src/sim/runtime.h) assembles every helper
at `$E000` with `sim::assemble`, lays `icall` (`JMP (DPTR)`) after
them, and runs a helper with no 6502 code (the 64-bit and
floating-point ones) as a hook at a trap address after that. The two
inline-string helpers go after the last trap, so that the other
helpers, `icall`, and the hooks keep the addresses that recorded links
were made with.
cpp/tests/test_runtime_helpers_sim.cpp tests the helpers through the
harness, cpp/tests/test_runtime_library_sim.cpp through linked C, and
cpp/tests/test_bin_to_bcd_sim.cpp runs `bin16_to_bcd` on the
simulator's CPU for all 65536 inputs, with its cycles.
