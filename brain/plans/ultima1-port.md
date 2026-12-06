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
   and `engine.h`), u1system, and u1intro with makeindata.
3. Wave 2, seven agents in worktrees, one per overlay, after wave 1's
   headers are on main.
4. The README with the first size table.
5. Rounds of the loop (skill steps 2 to 7), each recorded below.

## Rounds

(none yet)
