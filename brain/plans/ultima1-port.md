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
- `ORA #$00` after a call whose result is tested; `__zp_init` written
  when nothing calls it (outside the unit sizes).
- The file library (system_mlib.c) is installed by u1system and called
  by stuph and gen. Each later link includes system_mlib.o as a stand-in
  for the installed copy, so its zero-page bytes are consistent within
  each link. The README says so.

## Rounds

(none yet)
