# Plan: cycles per unit for the Ultima I port

On 19 Dec 2026 Robert asked for the cycles each unit of
examples/ultima1 spends to be measured against the cycles the
original's code spends on the same game scripts, so that the README's
size table shows cycles next to bytes and the size loop
([[plans/ultima1-port]], `.claude/skills/port-size-loop/`) judges each
unit on both. He chose a harness that plays Ultima I on a stand-in
Apple II, for the original and for the port, as the Zork, Lode Runner,
and Ali Baba tests do ([[codebase/game-machines]]).

The port's twelve programs used to be twelve links, which laid out
zero page and the runtime's helpers differently, so one program's code
couldn't call another's. Robert chose one link of the whole game, with
the overlays as members of `OVERLAY`s (docs/linker_scripts.md,
"Overlays"), and examples/ultima1/ultima1.ld is that link.

## The finding that blocks the space script

The linker lets two members of one `OVERLAY` put their zero-page
globals on the same bytes. A global that `-O` promoted to zero page
and whose initial value isn't zero goes back in its unit's data, which
the member's file holds, so each load of the member gives it that
value again. A promoted global whose initial value is zero stays in
zero page, where nothing writes it when the member loads, so it holds
whatever the last member left in those bytes. SPA's `draw_flag` is at
$0C with OUT's `park_cnt`, and after OUT leaves 1 there, SPA's first
redraw skips the frame sync that the original's makes, because
`draw_flag` is 0 after its decrement where the original's DRAW_FLAG,
reloaded from SPA's file as 0, is $FF. The space script's events then
differ from the original's at event 1204.

Making every promoted member global with a definition go back in its
unit's data was tried on 19 Dec 2026. GEN's section then ran 102 bytes
past its region, and five objects that units reach as `(zp),Y`
pointers, which can't leave zero page, had no fix: `src` and
`strip_src` of MAKE.INDATA, `fv_buf` of GEN, and two return slots of
TM's `hgr1_row`. The choice among these is Robert's.

- Every promoted member global with a definition goes back in its
  unit's data, and a member's zero-page pointer with a definition is a
  link error. GEN has to lose 102 bytes, and the five pointers become
  locals or move out of the members.
- The linker writes a routine for each member that sets the member's
  zero-page globals to their initial values, and the program calls it
  where the member starts (in Ultima I, each overlay's entry). The
  globals keep sharing bytes.
- A promoted member global whose initial value is zero gets bytes no
  other object uses, which `__zp_init` clears once. It then keeps its
  value from one load of the member to the next, where the member's
  other globals are reloaded from its file, so `-O`'s choice of what
  to promote changes what the program does.

## Decisions

- ProDOS: the harness emulates the MLI at $BF00 and doesn't boot
  ProDOS. The port puts code in `over`, where ProDOS lives, so a
  booted ProDOS can't run it, and the machines have no ROM image for
  ProDOS's startup to call. Both programs make the same MLI calls, so
  ProDOS's time is the same in both, and it gets a row of its own. The
  volumes are files in memory: `/U1` read from the disk image's ProDOS
  directory, with the port's programs in place of the original's
  files, and `/U1.PLAYER` in drive 2, which saves write.
- The machine: a 64K Apple II+ (ROM id $EA at $FBB3, MACHID $60), so
  STUPH finds no mouse card, no RDVBL, and no IIgs, and FRAME_SYNC
  returns at once. The game then has no interrupts and no VBL waits,
  and its time is all code. FILE_LOAD shadows files on `/RAM` only on
  a 128K machine, so no `/RAM` exists. The Monitor routines the game
  calls (COUT, CROUT, HOME, TABV, PRBYTE, SETKBD, SETVID, SETTXT,
  INIT, MOVE, WAIT) are hooks that write text page 1 as the ROM does.
  WAIT takes the ROM's cycles, and every other hook takes an RTS's 6.
- Keys: each key of a script goes into KBD's latch a given number of
  KBD reads after the program took the previous one (read or wrote
  KBDSTRB with a key latched). The RNG advances with every cursor
  flash, one per KEY_GET, so the same reads give the same random
  numbers. A script ends a given number of KBD reads after its last
  key, and a cycle limit turns a run that never gets there into a
  failure.
- Events, as the other machines record them: each access to
  $C000-$C0FF, decoded before the instruction runs; each Monitor hook,
  with A for COUT and TABV; and each MLI call, with the call number,
  the pathname, the buffer, the requested count, the error, and the
  count moved. A WRITE's event carries a CRC of its bytes. Each event
  carries a CRC of hi-res pages 1 and 2, since the game draws on both.
- Departures: the allowed ones are those PORTING.md and each `.c`
  file's header list. One that changes events gets a filter, named
  after the header it comes from (`ultima1::Departures`, and
  `unheard_kbd_reads` for SFX_THUD's read of KBD). Any other
  difference is a bug in the port or the compiler, fixed with a test.
- Attribution: the machine adds each instruction's cycles to the owner
  of its address. A READ of a program file makes the file the owner
  of the bytes it reads, and a table of copies maps code that a
  program copies elsewhere, such as U1.SYSTEM's helpers at $0100 and
  library at $B700, back to the file. The port's runtime helpers are
  owned by "runtime", and the hooks by "ROM" and "MLI".
  `c6502cpp game-run ultima1 SCRIPT --profile FILE` writes the cycles
  of each address, and size_table.sh takes the original's and the
  port's profiles and the port's executable as optional arguments and
  maps the addresses to units through sizes.txt's ranges and the
  executable's symbols.
- The size loop counts a unit as over when its bytes or its cycles are
  more than 5% above the original's. A unit whose original takes under
  10,000 cycles in all the scripts isn't judged on cycles, because one
  call's difference in a loop's page crossing swamps it
  ([[codebase/game-machines]]).
- `ULTIMA1_DIR` names the reverse-engineering project, as the size
  loop's step 2 already does, and the tests skip without it.

## Scripts

Each script starts from the launcher and leaves the title with a key,
apart from `title`, which only waits at the title screen. The scripts
after `new` continue a save whose U1.VARS is the player block that
MI.U1 ships (the character Glinda, outdoors at (32,32)), with the edits
the script gives (`games::ultima1_player_disk`).

1. `new`: GEN's questionnaire and point-buy, the save to
   `/U1.PLAYER/U1.VARS`, GEN's menu again, "Continue previous game",
   a walk outdoors to Britain, and a few steps in the town.
2. `towns`: Britain's food shop and pub, Lord British's castle, the
   King's hits for pence, and an attack on a guard.
3. `dungeon`: the Mines of Mt. Drash, a walk on level 1, and a thief's
   attack.
4. `space`: a parked shuttle, liftoff, the sector scan, the front view
   with fire and a speed change, turns, and a refused hyperjump.
5. `tm`: a parked time machine and the four gems, the journey, and the
   fight with Mondain.

The formatter in GEN runs only when `/U1.PLAYER` is missing, and no
script covers it, since it drives the Disk II itself.

## Stages

1. Done: the machine and loading.
2. Done: `new` on the original.
3. Done: the port on `new`, with the events compared.
4. Done: attribution.
5. The other scripts. `towns`, `dungeon`, and `tm` agree with the
   original. `space` is blocked on the finding above.
6. Done: the README's table has the cycles of the four scripts that
   agree, and the size loop judges units on cycles too.
