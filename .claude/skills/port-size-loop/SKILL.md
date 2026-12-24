---
name: port-size-loop
description: >-
  Runs the size loop for a game port in examples/: translates hand-written
  6502 assembly into idiomatic C23, compiles it with -O, writes the
  port's size table against the original, picks the units more than 5%
  larger or slower than the original, works out which compiler
  improvements close the gap, implements them, and repeats until every
  unit is within 5%.
  Triggers: "size loop", "port loop", /port-size-loop.
---

# The size loop for a game port

A game port in `examples/<game>/` exists to find what the compiler
should do better. The loop below measures each C unit against the
original assembly it translates, and turns the largest differences into
compiler improvements, until no unit is more than 5% larger than the
original's code and data, or more than 5% slower than the original's
code on the port's game scripts, where the port has them.

The argument names the port's directory, such as `ultima1`. The port's
own `PORTING.md` holds the rules its translators follow, its
`sizes.txt` maps each C unit to the original's labels, and its README
holds the size table. The progress of the loop is kept in the port's
plan in `brain/plans/`, which says which step comes next.

## Step 1. Translate

Skip this step for the units that already exist. Each unit is written
as idiomatic C23 by an agent that reads the port's `PORTING.md`, the
headers, and the original's code for its routines. The rules that
matter most, which every brief repeats:

- A routine reads as the C a C programmer would write. It says what
  the routine computes in C's own terms, with no transliteration of
  the instructions, and no C written to steer the code generator.
  Where idiomatic C compiles larger, the compiler is what changes.
- Named constants are `constexpr` objects or enums, never `#define`.
- The original's behavior is kept, bugs included, with a comment at
  each bug.
- Tables are copied from the original's binary by a script, never typed
  by hand.
- Each unit adds its lines to `sizes.txt`, and every label of the
  original is in some unit's range, or in a `-` range with the reason
  in a comment.
- The agent commits in its worktree and reports the hash, and the
  units compile with `-c -O` before the agent reports.

## Step 2. Measure

Build the original's listings, compile each unit, and print the table.
The port's README gives its build commands. For Ultima I, with
`ULTIMA1_DIR` naming the reverse-engineering project:

```sh
L=fuzz_out/ultima1/orig; O=fuzz_out/ultima1/obj; mkdir -p $L $O
(cd $ULTIMA1_DIR && python weave.py) && cp $ULTIMA1_DIR/output/*.asm $L/
for t in u1system u1intro miu1 out twn cas dng spa gen tm makeindata stuph; do
    (cd $L && dasm $t.asm -f3 -o$t.bin -l$t.lst -s$t.sym)
done
for f in examples/ultima1/*.c; do
    cpp/build/bin/c6502cpp compile $f -c -O -o $O/$(basename ${f%.c}).o
done
cpp/build/bin/c6502cpp compile -T examples/ultima1/ultima1.ld $O/*.o -o $O/ultima1.elf
P=fuzz_out/ultima1/prof; mkdir -p $P
for s in new towns dungeon space tm; do
    cpp/build/bin/c6502cpp game-run ultima1 $s --profile $P/orig.$s -o /dev/null
    cpp/build/bin/c6502cpp game-run ultima1 $s --exe $O/ultima1.elf --profile $P/c.$s -o /dev/null
done
cat $P/orig.* > $P/orig.prof; cat $P/c.* > $P/c.prof
bash .claude/skills/port-size-loop/size_table.sh examples/ultima1/sizes.txt $L $O \
    $P/orig.prof $P/c.prof $O/ultima1.elf
```

The `game-run` commands play each game script of
`cpp/src/sim/games.cpp` on the original and on the link, and write the
cycles spent at each address. With the profiles and the link,
`size_table.sh` adds each unit's cycles in the original and in the C,
and their difference. A cycle goes to the unit whose label or
function holds the instruction's address. The original has no runtime
helpers, so a cycle spent in a helper goes to the unit of the
instruction that called the outermost helper, and the unit's row
counts the helpers it calls, directly or through another helper. The
Monitor and MLI hooks get a row of their own after the total, and the
last rows break down the helpers' cycles, which the units' rows
already count, by helper. The port's README names the scripts that
the table covers.

`orig_sizes.awk` splits a dasm listing into code and data by label.
HEX, DC, DS, BYTE, WORD, and ALIGN lines are data, and every other line
that emits bytes is code. Some programs hold code in data lines, such
as a routine kept as a HEX block that the program copies elsewhere and
runs there. Each such label goes on a line `runs PROGRAM LABEL[:N]` of
the size map, and the first N bytes of its data lines count as code,
or all of them when N is left out, so that a packed stream after the
code stays data. `size_table.sh` adds up the labels of each
unit's ranges and compares them with the unit's object, whose code is
its `T` and `t` symbols and whose data is its `D`, `R`, and `B`
symbols, as `c6502cpp nm -S` gives them. `__zp_init` is left out,
since the linker writes it for the whole program, and so are the
statics that `-O` moves into zero page, which have no size in the
object, just as the original's zero-page variables have none in its
listing. The script exits with status 1 and names the label when a
label is in no range, so a unit that loses a routine shows up.

Link the game too, as the port's README does. For Ultima I that's one
link of every object with `examples/ultima1/ultima1.ld`, which fails
when a file's region overflows. When a unit has shrunk enough for its
file's region to hold what the script puts in `over`, move it back and
update the script's comment, which gives each region's shortfall.

## Step 3. Write the table into the README

The port's README has a "Size" section with the table that
`size_table.sh` prints, per unit, with a subtotal for each original
program and the total. The paragraph under the table names the largest
differences and what causes each, in the terms of the C and of the
compiler's output, and says nothing about the compiler changes that
the loop made (`examples/CLAUDE.md`).

## Step 4. Pick the units over 5%

The units whose difference in bytes or in cycles is more than +5.0%
are the work of this round. A unit whose original takes fewer than
10,000 cycles over all the scripts isn't judged on cycles, because one
branch taken differently or one page crossed in a loop is a large
share of so few. Write them, with their percentages, into the plan, and stop the
loop when there are none.

## Step 5. Find what the compiler should learn

For each unit picked, compare it routine by routine:

```sh
cpp/build/bin/c6502cpp nm -S -n $O/<unit>.o      # each function's size
awk -v end=0xFFFF -f .claude/skills/port-size-loop/orig_sizes.awk $L/<program>.lst
cpp/build/bin/c6502cpp compile examples/<game>/<unit>.c -S -O -o fuzz_out/<unit>.s
```

Read the largest functions' `-S` text beside the original's
instructions and name each pattern that costs bytes, such as a value
stored to zero page and loaded back, a 16-bit operation on a value
that fits in a byte, a call's arguments stored into the callee's
parameters where the original passes them in registers, or a loop
counter kept in memory. Count the bytes each pattern costs across all
the units, not just this one, and order them by that count.

Before blaming the compiler, check the C. A unit that does more than
the original, or that holds a table the original doesn't, is fixed in
the C. A unit that is idiomatic and faithful stays as it is, even when
writing it differently would shrink it.

Prefer improvements that apply to C in general over ones that match
one game's idiom. Each improvement is checked against the other ports
(Zork, Lode Runner, Ali Baba) and the golden corpus, where a rule that
helps one program and hurts another shows up.

## Step 6. Implement

One improvement per commit, each with a test (a doctest case or a
golden program that shows the new output), and for each:

- Build and test under the machine-wide lock, with Visual Studio's
  cmake on the PATH (brain/codebase/git-bash-on-windows.md):
  `tools/run_exclusive.sh build cmake --build cpp/build --config Release --parallel`
  and `tools/run_exclusive.sh ctest ctest -j 14 --test-dir cpp/build -C Release --output-on-failure`.
- Take the intended changes to golden/ with `check-golden --update`
  and read the diff of golden/ as the review of the change.
- Run the fuzzers for a pass that changed (`c6502cpp fuzz exprs`,
  `calls`, `stmts`, `yarpgen`) and compile the ports with
  `C6502_CHECK_IR=1`.
- Play the other games where their files are present:
  `ZORK_DSK="F:/Projects/zorki-r15-reveng/Zork I r15 (4am crack).dsk"`,
  `LODE_RUNNER_DIR=F:/Projects/lode_runner_reveng`,
  `ALI_BABA_DIR=F:/Projects/ali_baba_reveng`, and
  `ULTIMA1_DIR=F:/Projects/ultima1_reveng`, set for the ctest run.
- Report the size change with its cycle cost, measured on a game
  session.
- Fix any compiler bug found along the way, with its own test and
  commit.
- Before the commit, stage the change, run the `/pstack:no-comments`
  review (or a `pstack:comment-sicko` agent on `git diff --cached`),
  and record it with `bash .claude/hooks/no-comments-gate.sh --record
  staged`, as the root CLAUDE.md describes.
- Compare `git diff --numstat` with `git diff --numstat
  --ignore-cr-at-eol` before staging, and restore any file whose line
  endings changed.

Push main once the checks pass.

## Step 7. Repeat

Go back to step 2. Each round updates the README's table and the plan,
so that a later session picks up where this one stopped. The loop ends
when step 4 finds no unit over +5.0%, and the README's table then
shows every unit within 5%.
