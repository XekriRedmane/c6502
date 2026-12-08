# Who places a static object

- c6502's linker refuses every unit whose functions call through a pointer (`validate_eligibility` in cpp/src/passes/linker_metadata.cpp). A C program with a function pointer is therefore built from its `-S` text with dasm, or run in the simulator by `sim::assemble`, and the `-S` text has no `ORG`, so the assembler that takes it places every static in RAM.
- A rewrite that is correct only at some addresses can rely on the address only when the unit itself places the object. Those are zero-page globals (`AsmContext::user_zp_address`) and `[[c6502::address]]` objects (`fixed_address`). `apply_indirect_jumps` (passes/indirect_jump.h) first jumped through any static pointer, with the simulator's assembler and the linker padding the static off $xxFF. On 8 Dec 2026 it was narrowed to those two kinds, because nothing on the dasm path keeps `JMP (ptr)` off $xxFF, where the NMOS 6502 reads the target's high byte from the start of the page.
- The late passes `shared_tails` and `outline_runs` cut a run of instructions wherever two functions share it. A rewrite that needs a whole window, such as the copy of a pointer into DPTR before `JMP icall`, runs before them, or the shared tail leaves part of the window behind a label.

Related: [[codebase/size-table-and-link]], [[codebase/fuzzers]]
