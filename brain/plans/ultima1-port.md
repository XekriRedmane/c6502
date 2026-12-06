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
