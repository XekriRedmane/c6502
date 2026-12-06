# Shorter jumps

`apply_short_jumps` in
[cpp/src/passes/short_jumps.h](../../cpp/src/passes/short_jumps.h)
shortens jumps once the branches have their final reach. It runs once,
right after long-branch expansion, at the end of the `-O` asm
pipeline, and makes three changes, each of which only removes bytes, so
no branch falls out of reach.

- A `JMP .L`, or a [jump table](jump_table.md)'s entry for `.L`, where
  the first instruction at `.L` is a `JMP` to another function, goes
  to that function itself. A switch case that only calls a function
  and breaks is such a stub, since [tail call](tail_call.md) makes it
  `JMP f`, and so is a default that calls a function that doesn't
  return.
- A label that nothing names any more, after an instruction that
  doesn't fall through, goes, and so does the code after it up to the
  next label. That's each stub the first change leaves behind.
- A `JMP .L` to a label in the function becomes a branch that is
  always taken, when one of the flags N, Z, C, or V has a known value
  on every path to the `JMP` and `.L` is within a branch's reach with a
  byte to spare each way. The branch is `BEQ` or `BNE` for a known Z,
  `BMI` or `BPL` for N, `BCS` or `BCC` for C, and `BVS` or `BVC` for
  V. A load of a constant sets N and Z, a store of a constant is
  `LDA #k; STA m` and sets them too, `CLC` and `SEC` set C, and a
  conditional branch gives its flag one value on the path it takes
  and the other on the path that falls through. Stores, `INC` and
  `DEC`, and the logical operations keep the flags they don't set, and
  a call, an addition, or any instruction whose effect isn't certain
  forgets them. A label's flags are those that agree on every path
  into it, its fall-through and each branch and jump to it, and
  nothing is known at a label that a jump table or an operand names.
  `tac_to_asm` lowers a comparison kept as a value as `Bcc t; LDA #0;
  JMP end; t: LDA #1; end:`, whose `JMP` is one of these, and so is
  the `JMP` that ends an arm of an `if` or `?:` that stores a constant.
  An `LDY #k` sets the flags only where the emitter is known to write
  it, because the emitter drops an `LDY #k` when Y holds `k` already
  (cpp/src/passes/y_peephole.h), and the branch would then read the
  flags of the instruction before it. The pass follows Y as the
  emitter does, from the last label, `JSR`, or `TAY`.

A jump table's entry is the address the dispatch's `RTS` goes to
minus one, so an entry may name any function. The function returns
to the switch's caller, as it would from the stub's `JMP`. A table
with a `return_to` ([jump tables](jump_table.md)) has no such entries,
since each of its label targets starts with the pops of the pushed
address. When the code at its `return_to` is a jump to another
function, the first change makes the dispatch push that function's
address instead, so the case's function returns into it.

## Example

From `do_1op` in `examples/zork/decode.c`, a switch of 15
cases, 7 of which only call a function.

### Before

```
   CMP   #$10
   BCC   .lb_skip@0
   JMP   .default@33
.lb_skip@0:
   ASL
   ...
.jtab@1:
   DC.W  .case@18-1
   DC.W  .case@19-1
   ...
.case@18:
   LDA   OPERANDS+1
   ORA   OPERANDS
   BEQ   .cmp_true@2
   LDA   #$00
   JMP   .cmp_end@1
.cmp_true@2:
   LDA   #$01
.cmp_end@1:
   JMP   branch
.case@19:
   JMP   instr_get_sibling
   ...
.default@33:
   JMP   internal_error
```

### After

```
   CMP   #$10
   BCC   .lb_skip@0
   JMP   internal_error
.lb_skip@0:
   ASL
   ...
.jtab@1:
   DC.W  .case@18-1
   DC.W  instr_get_sibling-1
   ...
.case@18:
   LDA   OPERANDS+1
   ORA   OPERANDS
   BEQ   .cmp_true@2
   LDA   #$00
   BEQ   .cmp_end@1
.cmp_true@2:
   LDA   #$01
.cmp_end@1:
   JMP   branch
```

Each stub that goes saves 3 bytes, and each `JMP` that becomes a
branch saves 1. Together with the jump table's handling of a case for
0 after an `ORA #$00`, which gives this listing its first line, the
pass takes 112 bytes off `decode.c`'s four dispatch switches and 9
off the rest of Zork's interpreter.

## When it applies

- A jump or table entry goes to the function a stub jumps to when
  neither the `JMP` to the stub nor the stub's `JMP` passes arguments
  in registers (`reg_args`).
- A stub goes only when no branch, jump, jump table, or operand names
  its label, and the instruction before the label is a `JMP`, `RTS`,
  or jump table.
- A flag has a known value on every path to a `JMP` that becomes a
  branch, and the `JMP`'s target is a label in the function. The
  displacement is measured on the code as it stands, less a byte,
  since the `JMP` itself loses one.

## What it leaves alone

- A branch to a stub, since a branch can't leave its function. The
  stub stays for it.
- A `JMP` where no flag has the same known value on every path to it.
- The unoptimized pipeline.

## Related

[Jump tables](jump_table.md) make the tables whose entries this
redirects, and [long-branch
expansion](../../cpp/src/passes/long_branches.h) fixes the branches'
reach that this relies on.
