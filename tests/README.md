# Tests

This directory holds the programs that c6502's tests compile, and no
test code. It has the chapter corpora, which `c6502cpp check-golden`
compiles and the doctest cases read, [STATUS.md](STATUS.md), and
`ir_dump/`, the four IRs of examples/paint_hud_strip_p1.c as the
Python compiler dumped them, which cpp/tests/test_ir_dump_files.cpp
reads and writes again.

The root README's "Running the tests" gives the commands. The tests
are doctest cases in cpp/tests, which only the whole C++ build makes
(cpp/README.md, "Building"). `C6502_CHECK_IR=1` makes `c6502cpp
compile` check the IR after every optimizer pass and at the asm stage
boundaries (cpp/src/passes/ir_check.h). The fuzzers (`c6502cpp fuzz`,
[fuzz/README.md](../fuzz/README.md)) always run with the checks on.

## Where the tests are

Step 9 of the port moved the Python suite to C++ (docs/cpp_port.md).
Its group G1 moved the tests that run no simulator, the TAC
interpreter's among them, to doctest cases in cpp/tests (cpp/README.md,
"The tests of whole compiles"), group G4 moved the tests that run the
simulator (cpp/README.md, "The simulator's harness"), and group R
removed the Python modules that were left. A test of a compile's text,
its errors, or its command line is in cpp/tests/test_<topic>.cpp, and
a test of a program's run is in cpp/tests/test_<topic>_sim.cpp, which
builds the program through `suite::build_sim` (cpp/tests/sim_case.h).

## Chapter corpora

`tests/chapter_<N>/` holds sample programs from
nlsandler/writing-a-c-compiler-tests, checked in verbatim or adapted
to c6502's widths. A program in `valid/` must compile, and one in an
`invalid_*` bucket must be rejected with a one-line error. The golden
files hold each program in each mode (golden/unopt.txt and O.txt the
exit status and message of `-S`, lex.txt, parse.txt, resolve.txt, and
tac.txt the text stages, and tacsim.txt what `main` returns in the TAC
interpreter), so `c6502cpp check-golden` reports any change. The
Python harnesses `test_chapter_<N>.py` and test_invalid_programs.py,
which checked the same and the class of each error, were dropped on 26
Nov 2026 (docs/cpp_port.md, "The tests golden/ covers"). The
`invalid_lex` and `invalid_parse` buckets' parses, with each error's
class, are doctest cases (cpp/tests/test_chapter_<N>_calls.cpp).
STATUS.md lists the programs c6502 doesn't handle as their bucket
says, with the reason for each.

`expected_returns()` in cpp/tests/sim_chapters.cpp gives what `main`
returns for 515 of the programs, traced by hand, which the simulator's
runs of the corpus check in both pipelines
(cpp/tests/test_sim_corpus.cpp). It was test_sim_chapters.py's
`EXPECTED_RETURNS` until step 9's G4. `opt_diverges()` in the same
file is the live list of optimizer bugs, and `sim_skips()` the
programs the simulator can't run (docs/sim_findings.md).

## The multi-unit examples

The three programs in examples/ that are linked from several units
with a linker script are covered by golden/O.txt, which holds each
unit's `-S -O` text, golden/links.txt, which holds each linked
program's digest, and the doctest cases of step 9's G5, which play the
games on the C++ machines (cpp/README.md, "The games' machines"). The
plays read files from the reverse-engineering projects, which aren't
in this repository, and are skipped without them. The root README's
"Running the tests" gives the variables that name the files,
`ZORK_DSK`, `LODE_RUNNER_DIR`, and `ALI_BABA_DIR`. The comparisons
of c6502's assembler with dasm run only where dasm is on the `PATH`.

- cpp/tests/test_zork_interpreter.cpp compares the linked program's
  `c6502cpp objdump -D` listing with its checked-in copy,
  examples/zork/interpreter.asm, and test_zork_interpreter_sim.cpp
  plays two sessions on the C interpreter and on Zork's own, read from
  the disk image, and compares every Monitor and RWTS call.
- cpp/tests/test_lode_runner_sim.cpp plays three scripts of keys on
  the C program and on the original. The scripts are the attract
  mode, a game that ends in the high-score table, and an edit, a save,
  a cleared level, and a game played from the editor. The two streams
  of soft-switch accesses and RWTS calls must be the same up to the
  event at which the original's run ends, and so must the disks at the
  end. On a difference, the failure message shows the events around
  the first one, each with the routine or function it came from.
- cpp/tests/test_ali_baba_sim.cpp plays six scripts on the original
  (the attract mode, a game, a save to a blank disk, a load, a visit to
  the forest's chests and shops, and a game in which a second character
  joins and Ali Baba retires) and checks what each reaches. Then it
  plays them on the linked C program too and checks that the events
  and disks are the same, and plays the game on the program linked by the README's
  command, with no `--defsym`. test_disk2.cpp round-trips disk images
  through the Disk II. `c6502cpp game-run ali_baba coverage` lists the
  original's routines no script reaches.

## Other grids

- cpp/tests/test_op_matrix_sim.cpp runs every assignment operator (`++`
  / `--` both ways, the compound assignments) over every integer type,
  seven storage classes (local, block `static`, global, zero-page
  global, `*p`, `a[i]`, struct member), and four uses of the result, in
  both pipelines. It covers a grid that the chapter corpus and the
  fuzzers sample sparsely, and running it found `return ++c;` on a static
  `unsigned char` losing A.
- cpp/tests/test_bitint_sim.cpp runs every operator, and the
  conversions to and from `long long`, `int`, `unsigned char`,
  `double`, and `float`, on every bit-precise type, `_BitInt(2)` to
  `_BitInt(64)` and `unsigned _BitInt(1)` to `unsigned _BitInt(64)`.
  Each result is compared byte for byte, padding included, against
  the Python model's bytes frozen in
  cpp/tests/frozen/sim/bitint_sim.txt. It also runs `++`, `--`, and
  compound assignments on bit-precise objects in the seven storage
  classes of the operator grid. Each program runs in both pipelines.

## Status

For what works, see docs/language.md and the root README's "Status"
section. What's missing is in the root README's "Currently
unsupported" section, and STATUS.md lists the chapter programs c6502 doesn't
handle as their bucket says.
