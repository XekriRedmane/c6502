# Flag liveness at the pseudo-instructions

- `one_flag_dead` in cpp/src/passes/asm_liveness.cpp counts `LoadAddress`, `AllocateStack`, and `FunctionPrologue` as reading every flag, since each expands to arithmetic whose flags it doesn't model. So `c_dead_at` and its siblings return false in front of any of them, whatever the code after them does with the flag.
- A check built on those functions therefore can't tell whether such an instruction clobbers a flag that's live into it. On 7 Dec 2026 an `InternalError` in prologue_synthesis meant to catch a `FunctionPrologue` placed before an `in_carry` read fired on 27 golden programs that had no `in_carry` parameter at all. The guarantee rests on the ABI instead: an `in_carry` function always gets zp_abi, and a zp_abi function under `-O` gets no `FunctionPrologue` (cpp/src/passes/CLAUDE.md).
- A pass that wants to put one of these instructions where a flag is live has to look for the flag's next reader by its own walk, or rely on a rule that keeps the two apart, as above.

Related: [[codebase/peephole-convergence]], [[codebase/reducing-ir-check-failures]]
