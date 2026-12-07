# Adding a TAC instruction

- A new kind in tac.asdl compiles everywhere, because most switches over `Kind_instruction` have a `default:`, so the compiler names none of the places that have to learn the kind. `PullReturnAddress` and `PushReturnAddress` (7 Dec 2026) needed var_visit.cpp's three walkers (`with_src_dst` covers a `src`/`dst` pair), SSA construction's own renaming switch in ssa_construction.cpp, `framework::dst_name`, `has_effect` in dead_loop_elimination.cpp, the TAC interpreter's `step`, and tac_to_asm's `translate_instruction`. A missing case in SSA construction leaves an operand unrenamed, and one in `has_effect` lets a loop holding the instruction be deleted. `recursion_saves::defs_in` and the IR check go through var_visit.
- Naming the operands `src` and `dst` lets the macros of var_visit.cpp and ssa_construction.cpp take the instruction as they take `Copy`.
- An instruction that must survive every pass, such as a read of a variable that C considers dead, is safest as an operand read (`uses_in`) of an instruction that no pass lists as pure. DSE, CSE, and the code-motion passes then leave it, and liveness keeps the variable's value to it.
- An in-place step emitted by tac_to_asm as `Binary(Add, x, 1, x)` can still land in two slots, because the asm optimizer's SSA splits the bytes. Emitting `Inc`, `Branch`, and `Label` directly kept the pulled return address in one slot.

Related: [[codebase/tac-interpreter]], [[codebase/golden-and-frozen-checks]], [[codebase/walking-pointer-loops]]
