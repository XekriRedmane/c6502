# Plan: cycles per unit for the Ultima I port

On 19 Dec 2026 Robert asked for the cycles each unit of
examples/ultima1 spends to be measured against the cycles the
original's code spends on the same game scripts, so that the README's
size table shows cycles next to bytes and the size loop
([[plans/ultima1-port]], `.claude/skills/port-size-loop/`) judges each
unit on both. He chose a harness that plays Ultima I on a stand-in
Apple II, for the original and for the port, as the Zork, Lode Runner,
and Ali Baba tests do ([[codebase/game-machines]]).

## The finding that blocks the port's half

The twelve programs of the port can't run together as they're linked.
Each linker script links its own copy of STUPH, the engine, and the
file library, and the linker lays out zero page and the runtime
helpers for each link separately. In the links made on 19 Dec 2026
from a83b5d57, 172 of the 587 symbols that resident.ld's link and
out.ld's link share have different addresses. They include the
engine's state that `-O` keeps in zero page (`cursor_frame` is $11 in
one and $13 in the other, `vbl_tick` $10 and $12), every parameter
and local byte of STUPH's functions, and STUPH's keyboard routines in
`over` (`key_get` is $D1A3 in one and $D05C in the other). The copy of
the file library at $B700 differs between any two of the twelve links
in 19 to 57 bytes. MI.U1 and STUPH come from resident.ld's link, so
OUT's code would call `key_get` at an address where resident.ld put
something else, and pass arguments in bytes STUPH doesn't read.

A harness that loads each program's whole link and moves the state
across at each load was considered and rejected. During a load,
functions of the old link are on the stack (GAME_LOAD calls FILE_LOAD,
which calls the file library), and their locals are in the old link's
zero-page bytes when the new link's code takes over. MAKE.INDATA, run
by U1.INTRO, returns into U1.INTRO after its own link's locals have
written over U1.INTRO's.

Two changes to the linker would make the port one program, and the
choice is Robert's.

- One link of the whole game, in which the seven overlays are output
  sections that share the run address $8956, and U1.INTRO and
  MAKE.INDATA share STUPH's addresses. The linker lays out zero page
  for every function once, rejects a call from one section of a shared
  address into another, and writes each section as a file of its own.
  This is the recommended change, because zero page and the helpers
  then have one layout, as in the original.
- Each overlay linked against the executable of resident.ld, reading
  its symbols and keeping its own zero-page bytes off every byte the
  resident link uses. U1.INTRO and U1.SYSTEM's copies of the file
  library need the same treatment.

Either way the port also needs RAM at $D000-$FFEF until the size loop
empties `over`, which the emulated MLI below allows and real ProDOS
doesn't.

## Decisions

- ProDOS: the harness emulates the MLI at $BF00 and doesn't boot
  ProDOS. The port puts code in `over`, where ProDOS lives, so a
  booted ProDOS can't run it, and the machines have no ROM image for
  ProDOS's startup to call. Both programs make the same MLI calls, so
  ProDOS's time is the same in both, and it gets a row that counts
  calls. The volumes are files in memory: `/U1` read from the disk
  image's ProDOS directory, with the port's programs in place of the
  original's files, and `/U1.PLAYER` in drive 2, which saves write.
- The machine: a 64K Apple II+ (ROM id $EA at $FBB3, MACHID $60), so
  STUPH finds no mouse card, no RDVBL, and no IIgs, and FRAME_SYNC
  returns at once. The game then has no interrupts and no VBL waits,
  and its time is all code. FILE_LOAD shadows files on `/RAM` only on
  a 128K machine, so no `/RAM` exists. The Monitor routines the game
  calls (COUT, CROUT, HOME, TABV, PRBYTE, SETKBD, SETVID, SETTXT,
  INIT, MOVE, WAIT) are hooks that write text page 1 as the ROM does.
  WAIT takes the ROM's cycles, and every other hook takes an RTS's 6.
- The port's programs: the size loop compiles the units, and the
  harness links them as the README's build does, from an object
  directory given on the command line. Until the linker change, the
  test links them and checks only that they link.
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
  MOVE's addresses aren't compared, because the port's U1.SYSTEM
  copies its helpers from where its link put them.
- Departures: the allowed ones are those PORTING.md and each `.c`
  file's header list. One that changes events gets a filter in the
  machine, named with the header it comes from. Any other difference
  is a bug in the port or the compiler, fixed with a test.
- Attribution: each cycle goes to the unit whose code holds the PC.
  For the original, the labels of each program's dasm `.sym`, in the
  `.lst` order, map to units through sizes.txt's ranges, as
  size_table.sh reads them. The program at an address is the file the
  MLI last read there, and U1.SYSTEM's helpers and library are fixed
  at $0100 and $B700. For the port, each function of a link belongs to
  the object that defines it (`nm` of each object, with the linker's
  `.N` suffixes and `@tail`/`@run` names mapped back), the runtime's
  helpers and `__zp_init` get a "runtime" row, and the hooks a "ROM"
  row. A PC that maps to nothing ends the run with an error.
- Results: `c6502cpp game-run ultima1` plays a script and prints its
  events, and a `cycles` form plays every script on both programs and
  writes a file of cycles per unit. size_table.sh takes that file as
  an optional fourth argument and adds the cycle columns, and the
  README's table is regenerated with it. The size loop counts a unit
  as over when its bytes or its cycles are more than 5% above the
  original's. A unit whose original takes under 10,000 cycles in all
  the scripts isn't judged on cycles, because one call's difference
  in a loop's page crossing swamps it ([[codebase/game-machines]]).
- `ULTIMA1_DIR` names the reverse-engineering project, as the size
  loop's step 2 already does, and the tests skip without it.

## Scripts

Each script starts from the launcher and leaves the title with a key,
apart from `title`, which only waits at the title screen and serves
as the machine's first check.

1. `new`: GEN's questionnaire and point-buy, the save to
   `/U1.PLAYER/U1.VARS`, GEN's menu again, "Continue previous game",
   a walk outdoors to Britain, and a few steps in the town, which
   loads TWN, TCMAPS, and MAPCHARS. The original runs it in 55.3
   million cycles.
2. `towns`: from `new`'s player disk, a town and a castle, with a
   purchase, an attack, and the King.
3. `dungeon`: a dungeon's levels, a fight, and the climb out.
4. `space`: a shuttle bought in a town, take-off, flight, a fight,
   and docking.
5. `tm`: the time machine, which needs a player disk edited to the
   endgame (the four gems and the quest flags), made by the test
   from `new`'s with the bytes the player block's section gives.

The formatter in GEN runs only when `/U1.PLAYER` is missing, and no
script covers it, since it drives the Disk II itself.

## Stages

1. Done: the machine and loading, with doctest cases of the volume
   reader and the MLI calls.
2. Done: `new` on the original.
3. The port on `new`, with the events compared. Blocked on the linker
   change above.
4. Attribution.
5. The other scripts.
6. The table, size_table.sh's columns, and the skill's update.
