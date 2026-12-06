# Jump tables

`apply_jump_tables` in
[cpp/src/passes/jump_table.h](../../cpp/src/passes/jump_table.h) turns
a chain of compares of A with constants, each followed by a branch to
its case, into a dispatch through a table of the cases' addresses. It
runs once, at the end of the `-O` asm pipeline, after every pass that
follows control flow, so none of those passes has to know the table.

A `switch` on a byte becomes a chain of `CMP #k; BEQ case`, 4 bytes a
case, and 7 when the case is too far for a branch and the `BEQ` grows
into `BNE; JMP`. The table takes 2 bytes a case, from the smallest
value to the largest, and 15 for the bounds check and the dispatch:

```
   CMP   #max+1
   BCS   default
   ASL
   TAY
   LDA   table+1,Y
   PHA
   LDA   table,Y
   PHA
   RTS
table:
   DC.W  case0-1
   DC.W  case1-1
   ...
```

`RTS` pulls the address the two `PHA`s pushed and adds one, so each
entry is its case's address minus one. A value that no case names
gets an entry for the default. Every case takes the same 32 cycles or
so to reach, where the chain took 5 for each compare before the
right one. Zork's own interpreter dispatches its instructions through
four tables the same way.

## Example

From `do_2op` in `examples/zork/decode.c`, a switch of 24
cases on the opcode's low five bits.

### Before

```
   LDA   __local_do_2op__equal
   CMP   #$01
   BNE   .lb_skip@28
   JMP   .case@35
.lb_skip@28:
   CMP   #$02
   BNE   .lb_skip@27
   JMP   .case@36
   ...
.lb_skip@5:
   JMP   .default@59
```

### After

```
   LDA   __local_do_2op__equal
   CMP   #$19
   BCC   .lb_skip@2
   JMP   .default@59
.lb_skip@2:
   ASL
   TAY
   LDA   .jtab@2+1,Y
   PHA
   LDA   .jtab@2,Y
   PHA
   RTS
.jtab@2:
   DC.W  .default@59-1
   DC.W  .case@35-1
   DC.W  .case@36-1
   ...
```

`do_2op` is 103 bytes shorter, and the four dispatch switches of
`decode.c` together 151.

## When it applies

- At least four compares of A with constants from 0 to 127, one
  after another, each followed by a `BEQ` to its case, with no label
  in the chain and no constant twice. The case for 0 may be a `BEQ`
  right after the load of A, or after an `ORA #$00` that tests a
  register parameter already in A, with no compare. That `ORA` goes,
  since the bounds check's `CMP` sets the flags again.
- After the chain, a `JMP` to the default, or code that is the
  default, which gets a label (`.jtdef@N`).
- At every case and at the default, A, N, Z, and C are dead, since
  the dispatch leaves them as the table's load set them, and so is Y,
  the index, or else X, which takes its place.
- The table is shorter than the chain, counting each compare and
  branch as 2 bytes, as they are when the branch reaches its case, or
  the stubs that [cases that only call a function](#cases-that-only-call-a-function)
  remove make up the difference.
  When the smallest constant is 2 or less, the table starts at 0,
  which costs at most two entries and saves the `CMP; BCC` of a lower
  bound.

The pass labels each table `.jtab@N`, numbered across the program.
The dispatch and the table are one `JumpTable` instruction in the asm
IRs, which `asm_emit` and the simulator's assembler write out.

## Cases that only call a function

A command loop's switch often has many cases of the form `case k:
f(); break;`, each of which becomes a 6-byte stub, `JSR f; JMP end`,
that the table names. When those stubs outweigh what the change below
costs, the pass points each such entry at `f` itself and makes the
dispatch push `end - 1` first (the table's `return_to`), so that `f`'s
`RTS` goes to `end`.

```
   CMP   #max+1
   BCS   default
   ASL
   TAY
   LDA   #>(end-1)
   PHA
   LDA   #<(end-1)
   PHA
   LDA   table+1,Y
   PHA
   LDA   table,Y
   PHA
   RTS
table:
   DC.W  f0-1
   DC.W  f1-1
   ...
```

`f` starts with the same X, Y, memory, and hardware stack depth that
the stub's `JSR` gave it, and returns to the same place in the same
state, so the flags and registers it leaves don't matter. A is dead at
every case, so its different value there doesn't matter either. A
case keeps its stub when its callee takes a parameter in X or Y
(`reg_args` on the `Call`), or when its `JMP` passes one to another
function (`JSR f; JMP g`). The register walks of asm_liveness see a
register read at a `JSR` in the function, but not one read by a
function the table names, so a pass after this one, such as `apply_copy_through_index`,
would take the register for dead at the dispatch and could overwrite
the argument. A case that is `JSR f` followed by the label of `end`,
such as a default that falls into the code after the switch, counts as
a 3-byte stub.

Every other case pops the pushed address first, since it doesn't
return through it. When only the table enters the case (no other code
names its label, and the code before it doesn't fall into it), the pass
puts `PLA; PLA` at its start, which costs 2 bytes. Otherwise it puts a
stub of `PLA; PLA; JMP case`, labelled `.jtpop@N`, after the dispatch
and points the entry there, which costs 5. A default that does more
than call a function gets such a stub for the values that no case
names, since the bounds check also branches to it. A case that only
jumps to a function, which is how [tail call](tail_call.md) leaves
`case k: return f();`, costs 3 bytes more, since
[shorter jumps](short_jumps.md) would otherwise name the function in
the table and drop the case. The push costs 6 bytes, and the pass
makes the change only when the stubs it removes save more than the
push and the pops cost. When the stubs jump to different places, the
pass pushes the place that saves the most.

A call-only case reached through the table takes 1 cycle more than
through its stub (the push's 10 cycles in place of the `JSR` and `JMP`,
9), and any other case 18 more, or 21 through a `.jtpop@N` stub.

`cas_entry` in `examples/ultima1/cas_main.c` dispatches the castle's
commands through a table of 26 entries, for 18 cases, 13 of which only
call a handler. Its default calls `query_mark` and falls into the code
after the switch, so the 8 values with no case point at `query_mark`
too, and only the other five cases pop the address. The code of
`cas_main.c` is 65 bytes shorter than with the stubs.

## What it leaves alone

- A case that reads A, which still holds the value in the chain.
- A chain whose compares aren't all of A with constants, such as the
  2-byte compares of a switch on an `int` with a case above 255 or
  below 0. When a switch on an `int`, a `long`, a `long long`, or
  their unsigned types has two cases or more, every case is from 0 to
  255, and the control is read from an object or returned by a call,
  `c99_to_tac` makes a control outside 0 to 255 jump to the default,
  or past the switch when there is none, and compares the control's
  low byte with the cases (`byte_switch_type` in
  cpp/src/c99_to_tac_exp.cpp). That chain compares A with constants,
  so it becomes a table when it meets the conditions above.
- The unoptimized pipeline.

## Related

[Shorter jumps](short_jumps.md) points each entry for a case that
only jumps to another function at that function, and drops the case.
It also replaces a `return_to` whose code is only a jump to another
function with that function.

[Tail call](tail_call.md) makes each case that ends in a call and a
`break` a `JMP` to the function it calls.
