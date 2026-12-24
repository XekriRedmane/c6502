# Plan: Ultima I in C, and the size loop

Robert asked on 5 Dec 2026 for Ultima I
(https://github.com/XekriRedmane/ultima1_reveng, at
`F:/Projects/ultima1_reveng`) to be translated into idiomatic C23 in
`examples/ultima1/`, measured unit by unit against the original, and
for the compiler to be improved until every unit is within 5% of the
original's code plus data. The loop is the `port-size-loop` skill.

## Scope

- Translated: `u1system` (with the file library it installs),
  `u1intro`, `makeindata`, `stuph`, `miu1`, and the seven overlays.
- Not translated: the ProDOS boot block, and the data files
  `mapchars`, `tcmaps`, and `nif`, which the C reads at their
  addresses.
- No harness that plays the game is part of this plan. The
  translations are checked by review and by linking each program.

The original's code is 39,146 bytes and its data 43,377 bytes over
the twelve programs (orig_sizes.awk on the dasm listings).

## Waves

1. Done: the skill, `apple2.h`, `prodos_mli.asm`, `PORTING.md`, and
   `sizes.txt`.
2. Wave 1, three agents in worktrees: stuph and miu1 (with `stuph.h`
   and `engine.h`), u1system, and u1intro with makeindata. Started 5
   Dec 2026 with delegate_task. Every translator reads
   C:/w/u1orig/BRIEF.md, and C:/w/u1orig/ holds the tangled assembly,
   listings, symbols, and binaries.
3. Wave 2, seven agents in worktrees, one per overlay, after wave 1's
   headers are on main.
4. The README with the first size table.
5. Rounds of the loop (skill steps 2 to 7), each recorded below.

## Compiler gaps found while translating

- `static_assert` unparsed, and `sizeof(struct s)` rejected as a
  constant at file scope: a compiler agent is fixing both.
- Calls through function pointers don't link ("private-pool model"),
  and an indirect call puts its function and callers on the soft stack.
  Translators use `switch` for now. A candidate for a later round.
- No `<string.h>`: memcpy and memset are written as loops (SPA). A
  candidate: c6502's include/ gains string.h with builtins or helpers.
- Fixed zero-page objects below $80 can fail the link with "no room
  below $80 for the runtime's HARGS block (32 bytes)" (SPA reserving
  $4E or $6E), so SPA keeps its zero-page state as ordinary variables.
- Wave 2 bugs sent to a fix agent: an enum constant with a fixed
  underlying type rejected as an array size, struct copies over 255
  bytes crash, `inline` unparsed.
- GEN: a 458-byte struct copy unrolls into 2,748 bytes (sent to the
  struct-copy fix); no way to receive a result in Y (a ProDOS driver's
  STATUS returns X and Y); fixed-address objects can't overlap, even
  across units, so DISK_IO at $C080 is a constant pointer, and stores
  through a constant pointer go through DPTR instead of absolute
  addressing (a candidate: fold a constant pointer's dereference to an
  absolute address).
- `ORA #$00` after a call whose result is tested; `__zp_init` written
  when nothing calls it (outside the unit sizes).
- The file library (system_mlib.c) is installed by u1system and called
  by stuph and gen. Each later link includes system_mlib.o as a stand-in
  for the installed copy, so its zero-page bytes are consistent within
  each link. The README says so.

## Rounds

### Pacing

The limit stopped every agent again at 6 Dec 2026, 02:00 or so, with
four agents and a few comment reviews running. Three agents at a time
leaves less work lost at a stop. After that stop: LICM, unused static
functions, and the round-2 narrowing were resumed; the three suspected
bugs (worktree t3/fix-zp-alias-and-fuzz-reduce) waits.

On 5 Dec 2026 about fifteen agents ran at once (seven overlay
translators, six compiler agents, comment reviews) and every one
stopped at the account's five-hour limit. Run at most four agents at a
time. After the stop: the seven overlays are committed on their
branches (t3/da589cb9 OUT, t3/7be90251 TWN, t3/9546eb34 CAS,
t3/cbbea959 DNG, t3/507e3784 SPA, t3/7e9b48d2 GEN, t3/08d28839 TM) and
need their comment reviews finished and merging. The compiler agents
left partial work in their worktrees: split-tables (1 commit + dirty),
cse-element-addresses (dirty), licm (dirty), hargs (dirty),
enum/struct-copy/inline and struct-return (nothing). Each is resumed
with t3_thread_send to its child thread, a few at a time.

### Round 9 analysis, the first with cycles (20 Dec 2026)

C:/w/u1loop/analysis9/round9.md, measured on main at f623c0f80, which
links the whole game with ultima1.ld and plays five scripts (new,
towns, dungeon, space, tm) on the original and the C. Bytes +0.1%,
the units' cycles +7.3%, and every run +16.6% with the runtime's
helpers (55.9M cycles). 26 units are over: 12 on bytes, 20 on cycles.
Three loops make up most of the cycles: `tm_render`'s `x / 7` and
`x % 7` through `udivmod16` (53.2M), `stuph_input` (+16.5M), and
`stuph_draw` (+10.6M). Ranked patterns: (1) a `uint16_t` divided by
a byte constant through `udivmod16`; (2) a small leaf called once per
pass of a loop (`hgr1_row`), 13 to 17M; (3) an index moved into Y
through the stack between two `(zp),Y` accesses, 15.9M; (4) a loop
counter's Z clobbered after its `DEC`, 6.6M and 57 bytes; (5) `LDY #k`
before each access through a pointer the loop steps, up to 10.6M;
(6) loop-invariant stores and loads, 2.0M; (7) a nibble of a
`uint32_t` through `lsr32`, 1.35M.

Robert's decisions of 20 Dec 2026: `tm_render` ports the original's
x/7 and x%7 tables, and the compiler also learns a faster division of
a `uint16_t` by a byte constant. A unit's cycles include the cycles
of the runtime helpers it calls. Feature 7 stays declined, and the
README records `stuph_input` and `stuph_draw` as over because the
original patches its own operands. Also to do: count MAKE.INDATA's
MI_PAYLOAD_IMAGE, a HEX block that runs, as code, and read `src[x]`
once in `stuph_draw`'s `text_scroll`.

Merged 21 Dec 2026: `udivmod_by8` for an unsigned word or long divided
by a constant byte (89f219380), then the helper cycles charged to
their callers, the `runs` lines of sizes.txt (111 bytes of
MI_PAYLOAD_IMAGE as code), TM's column tables, and text_scroll's
single read. Units +0.1% in bytes and +7.7% in cycles with the
helpers, which now take 2.7M. 29 units are over: 12 on bytes, 23 on
cycles (`engine_text`, `dng_monsters`, and `tm_cells` crossed the
line once helper cycles counted). `tm_render` stays +10.3%, 1.95M of
it two blit-loop branches that cross from page $9E to $9D since the
tables moved `anim_frame` (a layout matter, rank 15).

Then SWAP_STACK (rank 3), as the peephole pass `index_move_scratch`
(6f0ac3a3d): 15.9M cycles saved with no change in bytes. Units +0.1%
in bytes and +5.0% in cycles, `tm_render` +4.2%, `stuph_input` +38.6%.
28 units are over: 12 on bytes, 22 on cycles, 6 of them on both.

Then RELOAD_Z (rank 4), as `counter_step_sink`: 6.7M cycles and 65
bytes saved. Units +0.1% in bytes and +3.9% in cycles, and the same 28
units are over.

Robert decided on 21 Dec 2026 that `-O` may spend a few bytes (about 8
a site) to inline a very small function that's called inside a loop.
Elsewhere size still comes first. That is TINY_CALL (rank 2), in
inline_functions.cpp: 11.1M cycles saved for 27 bytes. Units +0.1% in
bytes and +2.0% in cycles, `tm_render` -6.0%, and the same 28 units
are over. Its limits were set to admit `hgr1_row`, so they rest on one
function.

Then PAGE_CROSS (rank 15, 6a1b0420d): the link metadata weighs the
branches in loops, and the linker reorders functions so that they stay
in a page. 2.1M cycles saved with no change in bytes. Units +0.1% in
bytes and +1.7% in cycles, and `intro_show` is no longer over in
cycles. 28 units are over: 12 on bytes, 21 on cycles, 5 of them on
both. Padding would save at most 13,600 cycles more, so it wasn't
added. The functions of a hand-written unit keep their places, since
one may run on into the next. Open: `fall_through` tries each pair
once, so a `JMP` to the next instruction can stay when functions of
two hand-written units chain with a compiled one (3 bytes, seen only
in made-up layouts).

Then LOOP_INV (rank 6), as a second run of licm after the loop rotation
and as `loop_constant_a` with a byte of memory: 1.86M cycles and 7
bytes saved. Units +0.1% in bytes and +1.4% in cycles, `stuph_draw`
+22.5%, and the same 28 units are over.

The reviews of LOOP_INV compiled random loop programs and found wrong
code that main already had, which the four fuzzers don't reach. The
programs are in C:/w/u1loop/loopfaults, loopfaults2, and loopfaults3.
The fixes and a `loops` generator for the fuzzer were merged on 22 Dec
2026 with no measurable cost, and a second set of fixes with a `mixed`
generator after it, for 1 byte. A third set, with an `aggregates`
generator, fixed what that review left open and three passes that an
audit found, and gave the byte back (23 Dec 2026). What its review
left open, the scope of declared names and the size of volatile
operands, was fixed the same day (7d2dc84fe), and then two faults of
PageLoops (311e4736c).

Then LSR32_NIBBLE (rank 7, 707104926): 1.54M cycles and 5 bytes saved.
Units +0.1% in bytes and +1.1% in cycles, `engine_text` +9.1%, and the
same 28 units are over. With `lsr32` out of the link, `umul8x8`
crosses the page at $DC00, which costs seven units up to 3,580 cycles
each. The linker reorders by the weights of loop branches in compiled
functions, and a helper has none. Forms left as a call because the read
is larger are a static's bit (8 bytes more, about 420 cycles a test
less, estimated) and a nibble of an array element or a member. Robert
hasn't decided whether loops may spend those bytes.

Then BITFIELD_ADDR (rank 8), as the pass `disjoint_add` with
`possible_bits` in value_range, and `fuse_byte_shifts`: 0.70M cycles and
16 bytes saved. Units +0.1% in bytes and +1.0% in cycles, `makeindata`
+9.6% in bytes and +9.4% in cycles, and the same 28 units are over.
What's left of `makeindata` is the loop's end (`DEC; LDA; CMP #$FF;
BNE`), `(line >> 6) * 0x28` from the bits in place, and ARG_PARK. Its
review found that slot_sharing misses an owner's own parameter when
another unit calls back, which 3196d2551 fixes with other faults of
shared parameter bytes and a `split` fuzzer of linked units, for 10
bytes and 266 cycles in `system_mlib`.

Then DEC_TOP (rank 12, 24 Dec 2026), for counters that go down through
0: 1,105 cycles and 10 bytes saved, where the ranking had 0.44M.
`text_scroll` needs MON_WNDWDTH at most 128, which nothing proves, and
`makeindata`'s `line` starts at 191, above what a sign test can take.
Units +0.0% in bytes and +1.0% in cycles, and the same 28 units are
over. Left open: one random function 154 bytes larger, whose test loses
a jump threading (C:/w/u1loop/downfaults/sz/u5058.c), and a `keep` loop
that a `goto` enters in the middle, which the two passes don't
recognize.
C:/w/u1loop/measure_cycles.sh OUTDIR prints the table.

Paused on 24 Dec 2026 at 3196d2551, on Robert's word, with no branch in
progress. Units +0.1% in bytes (48,627 of code and 37,455 of data) and
+1.0% in cycles (601,552,736). 28 units are over: 12 on bytes, 21 on
cycles, 5 of them on both. To resume, in this order:

1. Calls back from hand-written assembly into C, which the linker
   doesn't see, so that a value in shared bytes can be overwritten with
   no error. The work is on the local branch t3/hand-written-callbacks,
   and brain/codebase/hand-written-callbacks.md has the rule to try.
2. A new analysis of what makes the 28 units over, since round 9's
   table is from before all of these changes. The most cycles over are
   in `stuph_input` (10.7M) and `stuph_draw` (7.2M), which Robert
   accepted as over because the original patches its operands, then
   `makeindata_logo` (1.2M), `spa_draw` (0.7M), `makeindata` (0.6M), and
   `spa_flight` (0.4M). Of round 9's ranks, ARG_PARK (9), PHI_IN_Y (10),
   ZP_STATIC (11), SAVE_X (13), INDEX_FOLD (14), and PAGE_UNROLL (16)
   aren't built.
3. C that c6502 rejects, though it's valid: a declaration right after a
   `case` or a label, a label named like a typedef right after a `for`
   loop, `#line`, an unnamed parameter in a definition, a member of a
   `constexpr` struct in a constant expression, `alignof` and `alignas`,
   and a definition with a `volatile` parameter that another unit
   declares `const`. It accepts `int f(enum { A = 3 } x, int A);`, which
   is invalid. The programs are in C:/w/u1loop/loopfaults6b.
4. YARPGen seeds 200222, 200335, 87088, and 87108 take 300 to 400
   seconds to compile without `-O` (brain/codebase/compile-time.md).

Robert hasn't decided whether loops may spend about 8 bytes to test a
bit of a 32-bit static without the shift helper.

A comment edit broke size_table.sh, and the merge script had neither
ULTIMA1_DIR nor the fuzzers, so the merges f623c0f80 to 222d41475 went
in with those checks run only on their branches. merge_build_fuzz.sh
now has both and runs `bash -n` on every tracked script, and it passed
on 6f0ac3a3d, which holds all of those merges.

### All twelve programs merged (5 Dec 2026, evening)

The seven overlays merged after their comment reviews (main 9203f9df),
and the README with the first full table went in as 71b73963. Total:
original code 38,733 and data 47,297, C code 56,975 and data 46,303,
+20.0% (code +47.1%). Every program overflows into `over`. Running:
the enum/struct-copy/inline fixes, the HARGS fix, P1 split tables, and
the round-2 analysis of the overlays (C:/w/u1loop/analysis2/round2.md).
Waiting to resume: P2+P4 (worktree t3/cse-element-addresses-2d-indexing),
P3 (t3/licm-address-strength-reduction), struct returns (t3/8722e1a8),
and the BCD rewrite of engine_text.c.

### After round 1's merges (6 Dec 2026)

Merged: HARGS sizing (307c6578), split tables (8aabbf9c), CSE of
element addresses and 2-D byte-sum indexing (49a9ac25), enum sizes,
struct copies as loops, inline (47d4f1a5). C code 56,975 -> 53,136,
total +20.0% -> +15.6%. Programs: u1system +0.4, u1intro +31.9,
makeindata +2.3, stuph +12.1, miu1 +12.1, out +40.3, twn +11.7, cas
+75.3, dng +9.9, spa +13.5, gen +7.5, tm +7.5. Running: struct
returns, the YARPGen miscompiles (seeds 70038 and 5193), LICM, and
the C-side fixes (struct assignment for map copies, workaround
removal, BCD builtins in engine_text.c).

### Table at c238303c (6 Dec 2026)

After the value_range fix and loop values in X and Y: C code 52,842,
data 37,657, total +5.2%, 28 units over 5%. Largest: out_main 37.8,
makeindata.c 39.5, intro_show 34.1, stuph_input 31.7, out_world 31.5,
stuph_draw 26.7, stuph_machine 20.8, out_combat 19.2, twn_main 18.2.
Running: inline-string stub sharing, the Python-reference cleanup.
Next: a round-4 analysis of what's left.

### Table at 6e3c0501 (6 Dec 2026)

After inline strings, identity folds, page loops, and the jump layout:
C code 53,318 (strings after a JSR now count as code) and data 37,657
against the original's 38,733 and 47,297: +5.7% total, 29 units over
5%. Running: the loop-counter merge (X/Y for every loop value, about
193 more bytes), exprs seed 89077 in narrow_byte_range, and stub
sharing for repeated inline-string literals (Robert approved; within a
unit plus COMDAT-like merging at the link; a whole-program pre-pass is
his decision for later).

### Y parameter and N/Z merged (6 Dec 2026)

The merge failed one doctest whose check searched slot names (a byte
holding a Y parameter took a compound literal's name); the test now
checks the code (538ce42c). Table: C code 46,925, +8.4% (code +21.1%).
Running: loop counters to X/Y, page loops and nest merging, jump
layout and known-flag branches, the inline-argument convention.

### Round 6 analysis (7 Dec 2026)

C:/w/u1loop/analysis6/round6.md, on main at 9d942220: +1.8%, 16 units
over 5% (intro_show 30.2, out_main 26.5, out_world 24.7, makeindata
18.3, stuph_draw 17.9, stuph_machine 16.2, out_combat 14.7, engine_boot
14.2, tm_attack 13.3, twn_main 11.7, engine_text 8.5, gen_main 8.4,
engine_popups 7.8, stuph_input 7.6, out_places 7.3, intro_actors 6.2).
The ranked (a) items add up to about 335 bytes in those units and 540
in all. Only stuph_input and intro_actors reach 5% on (a) alone;
engine_boot also needs the open `(zp),Y` bases item; out_places needs
features 1 and 2; engine_text, tm_attack, and twn_main stay over even
with features; intro_show needs a new form for SCORE_TRACK's data;
out_world, out_main, out_combat, stuph_machine, stuph_draw, and
makeindata stay 25 to 140 bytes over with every item named; gen_main
and engine_popups need their routines read. Agents build PAGE0,
KNOWN_ZERO, SHIFT_OUT, INC16_TEST in one branch and RET_BR, BOOLMUL,
JMP_BACK, COMM_MEM, IDX_DEC in another. TAIL_ORDER, TAIL1, HOIST,
REMAT, SELCONST, IDXREG, BCD_SLOT, and the smaller items wait. The
(c) change sharing SCORE_TRACK's three duplicated tables saves about
48 (14 in intro_show, 34 in intro_actors).

### Round 3 analysis (6 Dec 2026)

C:/w/u1loop/analysis3/round3.md. At a4d2a3a0: +9.6% total, code
+23.8%, 36 units over 5%. Ranked compiler patterns (~1,900 bytes): (1)
loop counters in zero-page slots, ~334, loop_counter_to_x or regalloc
[agent started]; (2) byte loops over a 16-bit index with 16-bit
counters, ~283, a page-loop pass after strength reduction; (3) a
one-byte parameter in Y, 214 [agent started]; (4) ORA #$00 after a
call, 148 [same agent]; (5) JMP to code placed right after it, ~117,
shared_tails and layout; (6) nested loops over a whole 2-D array not
merged, ~116, same pass as (2); (7) a[y][x] op= v index recomputed,
~104, cse and recognize_indexed_store; (8) JMP where a branch on a
known flag would do, ~85, short_jumps. Smaller: struct-copy loop
index in a slot 80, split-edge blocks at the function's end 68, loop
entered by JMP to its known test 68, stores at the end of ?: arms not
sunk 64, *p++ through a static pointer copies it 64.

The finding that matters most: arguments after the JSR (MSG_PRINT,
MSG_AT, STR_NTH_CAP take their text after the call; the C passes a
pointer) cost 1,630 bytes over 365 calls, a sixth of the code gap.
Only a convention where the compiler emits a string argument after the
JSR and the callee reads it from the return address closes it. That's
Robert's decision (an attribute, or inference); asked on 6 Dec 2026.
He chose the attribute for functions other units call, plus inference
for static functions, and asked that the attribute and its limitations
and requirements be documented very thoroughly (docs/attributes.md,
calling_conventions.md, an optimization document for the inference).
Implemented as `[[c6502::inline_string]]` on t3/inline-string-arg-convention
(runtime helpers inline_str_arg 16 bytes and inline_str_ret 39 bytes,
which scans to the NUL at the return; +93 cycles per call plus 12 per
byte). Ultima I: code+data 93,252 -> 91,544 (-1,708); the strings now
count as code in the C columns. Open: prove the body's own walk ends
past the NUL to drop the second scan (cycles); STR_NTH_CAP's inline
table address and the file library's inline paths aren't covered.
Without it, only cas_main, spa_combat, and engine_modes reach 5% by
compiler work; with it, cas_king, twn_drop, and tm_spells too. out_main
(~+35%), intro_show (~+33%), out_world (~+34%), makeindata.c (~+27%),
and the stuph units (~+23-25%) stay far over: the original's patched
JSR dispatch, TXS resets, fall-through routines with several entries,
register passing, shared SIGN_ABS, and MI_DECOMP's bit shuffle.

C side (round 3): engine_popups.c ready_cmd's header says it switches
on an index into READY_KEYS, but the C tests 'S', 'W', 'A' in an if
chain (fix the code to the table, ~60 bytes, or the header);
out_world.c mon_act writes sign and absolute value per axis where the
original calls SIGN_ABS (~30 bytes); spa_main.c clears its grid by row
and column with no reason in the header.

### Table at 7812d44c (6 Dec 2026)

After struct returns, dead static functions, LICM and induction, and
TWN's struct returns: C code 48,331 (original 38,733), total +10.0%
(code +24.8%). Programs: u1system +0.4, u1intro +28.3, makeindata
+2.2, stuph +11.2, miu1 +8.7, out +34.9, twn +12.1, cas +14.1, dng
+7.6, spa +8.4, gen +7.5, tm +6.7. 37 units are still over 5%; the
largest are makeindata.c +50.7, out_main +71.2, intro_show +40.3,
out_world +39.4, out_combat +36.9, stuph_input +35.9, twn_main +33.1.
Running: round-2 narrowing, the three suspected bugs, struct-return
copy elision and long return tails. Next: a round-3 analysis on the
current code once those land.

### Struct returns merged (6 Dec 2026)

zp_abi struct and union returns merged (−4,471 bytes of Ultima I code
against the pre-round-1 main; no unit uses the soft stack). Open
follow-ups: TWN's npc_at, cell_probe, and rand_adj go back to
returning structs (a scratch copy came out 56 bytes larger in
twn_main.c, cause unknown, a loop item); two code questions from the
review to check with tests: asm_aliasing.cpp's param_slot_owner takes
the text up to the last `__`, wrong for a parameter whose name holds
`__`; zp_slot_allocation keeps make_layout's addrs for a function
missing from the topological order, swapping an sret pointer's and the
parameters' addresses.

From TWN's struct returns (C:/w/u1loop/twn_struct_gap.md): (a) a
returned struct is copied through a temporary; pass the address of a
local whose address isn't taken as the hidden sret pointer, and keep a
local that's returned unchanged in the function's own return slot
(forward the incoming hidden pointer); (b) identical return tails
longer than four instructions aren't shared (tail_merge's kMaxTail is
4, and cross_jump ignores tails ending in RTS). From the dead-functions
work: the inliner's cost estimate counts widenings that compile to
nothing; a per-instruction
byte estimate would inline TM's hgr1_row without inlining Zork's
get_dictionary_addr.

From the round-2 narrowing work: (c) a byte compare of a constant
stored in a local array leaves `LDA #$FC; CMP #$FC; BNE` that no asm
pass folds (return_char.s, partial_initialization.s grew by it); (d) a
test the optimizer settles late can leave a short-circuit's jumps with
nothing between them; (e) a shorter unit moves every unit linked after
it, and Lode Runner's play_note tone loop now straddles $7DFF/$7E00,
so two branches pay a page-crossing cycle each pass (+0.3% to +0.6%
cycles in its scripts), which the linker's reordering now addresses.

From call-only jump-table cases: a non-call case ending in `JMP end`
could end in RTS instead of starting with PLA PLA (~70 bytes over OUT
and TWN's ~18 cases; needs an IR form later passes read as a jump to
end). The asm_remat widening made Zork's do_var load in the other
order (+1 byte, +0.1% instructions) and lost an outline_runs share in
chapter 18's dot.c (+37 bytes); both open.

The linker scripts' comments cite byte counts of each unit in `over`
and how far each region falls short, and every compiler change makes
them stale (out.ld's out_world.o 2,063 is now 1,959). Either drop the
counts from the comments (sizes.txt and the README carry sizes) or
refresh them all once the loop ends; units that now fit should move
back out of `over`.

From page loops: out_main.c's out_entry copies OBJ_HP from
map[3328 + i] without a page loop, and its pointer's high byte is
recomputed every pass (LICM doesn't hoist it after the first page loop
shares map's pointer). Cause found: the TAC optimizer has no x + 0
identity, so `map` stays `Add 0, GetAddress(MAP_BASE)` and
static_indexed_access can't use MAP_BASE+3328,X; and
recognize_indirect_indexed (after LICM) puts `p + k` for k > 255 right
before the access. Fix: a constant-fold rule turning x+0, 0+x, x-0 into
a Copy where widths match (golden review needed); fallback, put p + k
in the preheader when p is loop-invariant.

From loop counters: teach apply_jump_tables to take a chain of CPX
compares.

From inline_string's last review (no wrong code; estimate imprecision):
uses_helpers ignores constant if conditions (`if (1) { rom(s); return; }`)
and a switch without default whose cases cover every value, so the
inference can link the 55 helper bytes for a 14-byte gain; a label
nested in a skipped block makes it miss a helper call (loses savings
only). tac_to_asm_calls.cpp's "A call with no destination is a call of
a void callee" is wrong for a struct returned through the hidden
pointer (the code is right).

Measurement caveat (from the jump-layout work): the size table sums
each unit's object, before the link, so it counts a tail `JMP g` that
link_layout::fall_through removes when it places the function right
before g. Round 3's rank 5 (~117 bytes) is this overcount, not code in
the linked programs. The README should say so beside the table.

Cleanups: 25 test files' headers cite `tests/*.py` files that no
longer exist (the repository's Python was deleted), and others, such as
test_known_compare_thread.cpp, call their cases recordings of the
Python pass and cite tools/capture_passes.py, which is gone too; narrow_widened_arith.cpp's
`rewrite()` names a Binary's index `trunc_idx`.

Refactor to do: the rule "an ordering is unsigned when either operand
is unsigned" is copied three times (cmp_zero_jump_fold.cpp's
is_unsigned_operand, tac_to_asm.cpp's Translator::is_unsigned_val,
c99_to_tac.cpp's is_unsigned_integer); it should be one shared
function. The copies already differ: is_unsigned_integer counts Bool as
unsigned and the other two don't (harmless if bool is erased before
the TAC passes, which CLAUDE.md says it is).

### Round 4 analysis (6 Dec 2026)

C:/w/u1loop/analysis4/round4.md, measured at a5b7ec49 (+5.2%, 28 units
over 5%, all of them over in code). Compiler fixes alone bring only
stuph_input, cas_combat, cas_items, twn_pub, dng_monsters, and
gen_format to 5%; dng_gen and intro_actors come within 12 bytes. The
other 20 need a language feature, an idiomatic change to the C, or
can't get there: intro_show's 256-byte SCORE_TRACK exists because the
original reads its own page $09 as the rhythm track. out_world (140),
out_main, out_combat, stuph_draw, and others keep 20 to 140 bytes no
cause was found for, likely values in slots that the original keeps in
registers or in shared zero-page bytes.

Ranks 1 to 3 merged on 6 Dec 2026: reach_layout (−173), carry_compare
and carry_feed (−136), jump-table cases keeping the pushed address,
even-keyed tables, and far branches sharing a JMP (−247 on top of
reach_layout). With the C-side changes the table went to +4.5% at
a270599f, 25 units over 5%. Ranks 4, 5, and 7 (loop counters in slots,
walking pointers, phi stores) went to agents next. Still open: the
read-modify-write index (72), `*p++` through a static (64), inlining
with constant arguments (60), rerolled copies (57), and ranks 12 to 18.
The jump-table agent left five cases in out_main, twn_main, and
dng_main that branch conditionally to the join, spa_flight's case 21
returning from inside the case, and one case in stuph_input.c that
still pops for an unknown reason. The carry agent left
`ga - (gb < 10)` and TAC's separate `zext(a)+zext(b)` and `a+b` adds,
and found that dropping dead compares makes a 14-link `LDA; BNE` chain
exceed the peephole fixed point's 16-sweep cap.

Stub sharing merged at c647b558: 14 stubs, −27 bytes of Ultima I code
(the scan's ~69 counted copies shared_tails already shared), nothing
from the link-time merge since the identical stubs are in overlays
never linked together. Open: inline_string_choice.cpp still prices a
static function's inline strings as a copy of the literal at every
call, so it can pass over a function that stubs would make worthwhile.

Rest of round 4, merged 7 Dec 2026, all compiler work (table +3.6% at
c856f57d, 24 units over 5%): byte induction beside the counter (−19),
join_sink (−165), walking_y and test_before_step (−18), constant
arguments in the inline cost (−57), the shared read-modify-write index,
`*p++` through a static, and CSE across stores (−254), y_peephole across
labels and reroll_copies (−75), round 4's small items (−118), and
copied_y_index with the narrower offset reassociation (−30). Round 4's
compiler list is used up; what's left needs the language features
below or a new analysis.

Open from these: the loop counters left by cause (inner loops using X
and Y, 20; two `(zp),Y` bases a constant apart, 15; X refused behind a
Y-pinned index setup, 10); four of rank 13's byte differences, which
need a range no jump gives (brain/codebase/value-range-guards.md);
reversing count-up clearing loops (5 sites); the rerolled pointer form
never fires because a static isn't proven out of a pointer's reach
(brain/codebase/pointer-loads.md); kDerefWeight is 8 with no
derivation (the copy it saves is 10 bytes); the regalloc rule that
keeps loop values out of Y in functions with address-taken locals
(stmts seed 94138) may be removable now that pools grow for those
locals; induction's add_term can step from an SSA copy `t = g` onto
the global `g` (no miscompile found); a pool that still doesn't fit
after kPoolRetries throws an InternalError (never hit). RP, returning
a pointer in zero page from an extern function, needs an opt-in
attribute.

Open from the round 5 merges (7 Dec 2026): build_interference
(interference.cpp) takes any `Call` to clobber the caller-saved zero
page, though a runtime helper touches only HARGS and the registers, so
a value live across `JSR umul8x8` moves to callee-saved bytes
(golden/O/fuzz/calls22.s, +30). The `CLC`s of a Horner multiply (two
per ×11 index) stay until a known upper bound of the shifted byte
reaches carry_known. walking_y
could keep `INY` in a self-contained loop by adding Y to the pointer
before the exit pushes. print_inline keeps `c` in a slot across the
`ROM_MACHID` compare (8 bytes), and launch_intro sits in
`.text.page1.over` because page one is 13 bytes short; u1system.ld's
`.over` also still catches `__zp_init`, which now fits in the file.
ROTATE's first form (replacing the entry `JMP` with `BEQ exit`) needs
a "flags reflect A" check across the `STA n` (~3 per loop). SUBCMP
leaves `hit`'s difference in two slots because the low byte is stored
after the high. pick_key's return range would narrow two of rank 13's
four leftover byte differences. Lode Runner's `sound_delay1` inner
loop crossed the $7D00 page (+19M cycles in `demo`), and the linker
now pads to keep every `[[c6502::keep]]` loop in one page (b77aea67).
Under -O, `(NOREORDER)` keeps the compiler's order of a file's
functions (docs/linker_scripts.md).

Open from the round 6 merges (7 Dec 2026), none in TODO.md: a
promising function saves X or Y around the whole body, where the
original `NEWLINE` saves them only around the call that writes them;
inside a promising function the index register that isn't promised
could take the work; `obj_cell()` returns a pointer, so it can't
promise X. The status builtins don't keep A across themselves, and
`lives_across_call` treats a status call conservatively. A ckd of an
indexed operand such as `move_cnt[i]` goes through a temporary.
`rng_step_pix`'s tail takes `ASL; LDA #0; ROL; EOR #1; CMP #1` to put
the inverted sign bit in C. Error messages name parameters by their
resolved names, such as `@0.a`. JMP_BACK saves cycles but no bytes,
since every site's loop exits elsewhere than after the `JMP`.

Open from the later round 6 merges (8 Dec 2026, through c4da55cd),
none in TODO.md: REORDER (2 bytes each in `mon_melee` and `cmd_cast`)
changes the order of c99_to_tac's temporaries and so most of golden/.
REMAT and SELCONST lose a few bytes to the pass that holds a slot in
Y and to `shared_tails` (incr_and_decr_through_pointer +4,
compound_assign_through_pointer +2, convert_by_assignment +6), and
late rewrites in general can make two copies that `shared_tails` or
`outline_runs` would share differ (calls71, exprs0). No pass folds
`LDA #k; BEQ L` with A dead at L, or the `EOR #$FF` of a known A that
REVSUB can leave. HOIST can't move loads that set the Z a `BEQ` after
`TXA` reads (`step`). BCD_SLOT folds one-byte chains only, and not a
store past a store to a `Data` global. AND_MASK, COPY_RELOAD, and
INL_ADDR were left (2, 4, and 8 bytes). intro_show's `anim` could live
in `INTRO_TABLES`. Under -O the linker refuses a unit with an
indirect call, since its private pools can't tell which functions a
pointer call reaches; that also keeps `JMP (ptr)` off RAM pointers.
A function with parameters gets a frame when it calls through a
pointer, so that call can't be a tail call. `asm_dead_store` keeps
the stores before `JSR icall` that nothing reads.

Open from the round 7 merges (8 Dec 2026, through 2fd37be3), none in
TODO.md: known_store returns an `optional<optional>` that would read
better as a named result, and `dead_at_or_after` would be clearer as
`dead_after`. EXIT_SPILL (3 bytes), the cost of inlining `cell_rand`,
and `sky_wipe`'s `k` counter (about 11 bytes) were left. SEL_BR
doesn't reach a switch arm that sets two variables. STORE_KNOWN and
SEL_BR grew some golden files while shrinking Ultima I. In
page_loops.cpp, `fusable_accesses` reads the loop's forms from the
current loop that `enter_counted` or `start_loop` set, which is why
`fuse_next` has to enter the second loop before the first. Passing
the forms in would remove that ordering. The `keep` program in
test_page_loops_sim.cpp doesn't reach the check on the `defined` set,
because its value leaves through a non-counter Phi that already
stops the fusion.

Open from the round 8 merges (8 Dec 2026, through 794322be), none in
TODO.md. Ultima I's code is 48,870 bytes, +0.3% with data, and 11
units are still over 5% (out_main 21.6%, intro_show 20.7%, out_world
19.9%, stuph_machine 12.3%, stuph_draw 11.5%, makeindata 11.4%,
out_combat 11.2%, tm_attack 8.4%, engine_popups 7.2%, out_places
6.7%, twn_main 6.5%). The `ckd_add` port of `mon_spawn` (ad213a98)
costs 4 bytes, because `9 + (px >= 10)` is computed apart from the
add, the sum reaches `right` through X, and the two `EOR #1`s of
`!ckd_sub` stay with a move through X between them. The `a - k - !c`
fold into one `SBC` wasn't built. The jump table writes its own
`CMP`/`BCS` range check and doesn't read the TAC ranges, so
`unreachable()` after `get_command()` can't remove it. An extern
function's pointer returned in zero page cost 419 golden bytes when
each unit chose it from the declaration alone (side branch
`t3/extern-zero-page-returns-experiment`, 38538727). The design that
could cost nothing marks the callee's stores to the slot removable
and has the linker delete them where no unit reads the slot
(brain/codebase/zero-page-returns.md), and it waits on Robert. The
simulator refuses a program whose bytes cover $7FFF, but a program
that ends just below it can still be overwritten by deep frames.
Hand-written `.asm` and unoptimized `-S` text carry no link metadata,
so the mixed -O link check can't see them.

On 9 Dec 2026 Robert asked for four optimizations of `mon_spawn`'s
`ckd_` chain, made one at a time: the fold of `x + (k + cmp)` into
one ADC's carry-in (4b4270a5), the store of a `ckd_` result straight
into its destination (bc631b0b), `eor_cancel` for two `EOR #imm`s with
nothing between them that touches A (24a37b9a), and the fold of `a -
(k + !c)` into one `SBC` with the carry walk passing a forward branch
(dfc71b89). `mon_spawn` went from 249 to 212 bytes and out_world.c
from 1,581 to 1,544, and its box now matches the original's code.
`x - (k + (y >= n))` became one `SBC #k` with the compare turned
around (60ceafae), which changed no Ultima I object. Two cases of it
are still long: in `x - 9 - (y >= 10)` with y in X, the `SBC #9` stays
before the compare (11 bytes where 8 would do), and `y < n` with a
constant n is lowered as `LDA #n; CLC; SBC y` where `LDA #n-1; CMP y`
is a byte shorter. `ckd_` operands now have ranges through negation
and wrapped casts (3895576d), and a static function that returns 2 or
3 bytes in registers takes the register order that makes its unit
smallest, found by compiling the unit once per order tried
(da6deca3). Those trials tripled out_world.c's compile time, from
0.54 s to 1.78 s, and check-golden's comparison step went from 61 s to
94 s. Ultima I's code is 48,820 bytes after them (43864d62).

Robert's decisions of 7 Dec 2026: build the self-contained inline_string
callee (PLA/PLA at entry, PHA/PHA/RTS at exit, when the compiler proves
the parameter sits on its NUL at every return), chosen by -O where it
proves it and required, with a compile error where it can't, by an
argument on the attribute; system_launcher's page-one print_inline is
the first user. Also build fall-through layout (round 4 feature 1),
preserves_x/preserves_y on C functions (feature 3), and the restart
builtin (feature 4). Features 2, 5, 6, 7 and round 5's tail call
through a function pointer are not decided. Built and merged:
self-contained inline_string (`inline_string(self_contained)`), the
fall-through layout, and the restart as `__c6502_reset_stack()` at the
target's entry. Robert also decided that every byte product calls
umul8x8. Later on 7 Dec 2026, preserves_x/preserves_y (54ef102b),
feature 5 (`in_carry` and the checked BCD builtins), and feature 6
(the SEI/CLI/PHP/PLP builtins) were built and merged (163e8ce7); feature 2 is wanted as a generalization of
inline_string (value and text forms of one parameter attribute), with
inline_string removed after its users move; feature 7 is declined; the
tail call through a function pointer is an ordinary optimization, and
the linker must keep every `JMP (addr)` operand off $xxFF.

Robert's decisions of 8 Dec 2026 on round 7's (b) features. RP is
declined as an attribute that names a zero-page pair. The compiler
may instead choose on its own to return a value in zero page, where it
proves the bytes overlap no other use. A 3-byte struct is returned in
A, X, and Y, which extends the rule for A and X. C23's `unreachable()`
is supported as a source of value ranges, because it is standard C.
`<stdckdint.h>`'s `ckd_add` and `ckd_sub` are wanted. GET_COMMAND's
carry is ported with the existing convention, a struct of the command
and a `bool` under `return_bool_in_carry`, and its doubled index is
left out. Calls through function pointers under -O stay unlinkable,
and the linker's error names them in words and is shown in the README.

C side (round 4): out_combat's aim struct at file scope (~20),
coin_digit's text as inline_string (~5), mi_decode taking the line and
column (~15), plot_row declared at $26 (~10).

Candidate features for Robert to decide on, from round4.md's last
section: fall-through layout of a tail-called function (~144, no
language change), `[[c6502::inline_args]]` (~100), `preserves_x` /
`preserves_y` (~150), a restart builtin (~60), carry in and out of
the BCD builtins (~30), SEI/CLI/PHP/PLP intrinsics (~25), opt-in
self-modifying operands (~150).

### Round 2 analysis (5 Dec 2026, night)

C:/w/u1loop/analysis2/round2.md. Struct returns cost ~4,200 bytes in
the overlays (soft-stack frames up the call graph; 14 functions in
CAS), the GEN struct copy 2,733, P2-P4 ~800. New patterns, ranked:
(1) a signed byte tested ==0 or against a negative constant widened to
16 bits, ~235, cmp_zero_jump_fold should follow SignExtend; (2) the
first leftover one-byte parameter in Y, ~200, default_param_registers;
(3) ORA #$00 after a call, ~190; (4) jump-table cases that only call a
function, 6-byte JSR/JMP stubs, 162, jump_table; (5) a 16-bit static's
high byte through X into a temporary, ~115, asm_remat; (6) a local
maybe read uninitialized forces a soft-stack frame, 62 (tm idle_poll);
(7) a wide shift masked to a byte calls lsr32, ~60,
narrow_widened_arith; (8) a 16-bit switch with byte cases tests the
high byte per case, ~60; (9) ranges from dominating branches unused,
~60, value_range; (10) a value tested by a branch recomputed, ~30;
(11) shared tails and long branches, 30-130.

Runtime risk: no Ultima I program sets SSP at its entry, so any
soft-stack function writes to an unknown address. The struct-return
agent lists the soft-stack functions left after its change.
C side: once register struct returns land, twn's npc_at, cell_probe,
and rand_adj go back to returning structs; once struct copies are
loops, cas_main and twn_main go back to struct assignment.

### Round 1 (5 Dec 2026)

Wave 1 merged (946a6d88, 2e25c2d8, 62f24758), with static_assert and
struct sizeof in constant expressions (7c8542a0). Table before any
optimization, five programs: original code 7,614 and data 22,468, C
code 10,780 and data 22,475, +10.5% overall (code +41.6%). Over 5%:
intro_show +57.3%, makeindata.c +57.2%, intro_actors +46.7%,
engine_text +45.5%, stuph_input +41.9%, stuph_draw +39.8%,
engine_popups +28.8%, stuph_machine +28.2%, engine_boot +19.8%,
system_launcher +9.9%, engine_modes +5.7%.

The file-library interface (mlib.h) and the link layout (overflow in
`over` at $D000, overlay_template.ld) merged as 5f27471a. Wave 2
started: seven overlay agents (out, twn, cas, dng, spa, gen, tm). Also
running: the HARGS fix for fixed zero-page objects.

The round-1 analysis (C:/w/u1loop/analysis/round1.md) ranks: P1 split
tables missed for extern tables and reads in loops (~336 bytes), P3
loop-invariant address arithmetic and strength reduction (150-250,
big cycle win), P2 CSE of GetAddress (~80), P4 small 2-D arrays read
with an 8-bit offset (~45), P7 runs of byte copies (~46), P5 loop
test rotation limit (~45, mostly follows from the others), P6 ORA #$00
after calls (28), P8 a loop's carry kept in a byte (~25). C side:
engine_text.c's BCD should use __c6502_bcd_add/sub and
__c6502_bin_to_bcd (~240 bytes), and SCORE_TRACK's 256 bytes are kept
on purpose. Compiler agents started for P1, P3, and P2+P4, with the
shared brief C:/w/u1loop/COMPILER_BRIEF.md. Still to start: P6, P7,
P8, and the BCD rewrite. C:/w/u1loop/measure.sh compiles
every unit and prints the table.
