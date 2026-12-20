# tests/CLAUDE.md

A new test is a doctest case. A test of a compile's text, its errors, or its command line goes in
cpp/tests/test_<topic>.cpp, and a test of a program's run goes in
cpp/tests/test_<topic>_sim.cpp, through `suite::build_sim`
(cpp/tests/sim_case.h).

Where a case's expected values come from the BCD arithmetic or the
bit-precise types, which the compiler folds constants with, the values
are frozen, as constants in the case or in cpp/tests/frozen/sim/, so
that a bug in the compiler's arithmetic can't also change the expected
value.

## The game plays on Robert's machine

The reverse-engineering projects are cloned in F:/Projects, and
c6502_tests runs the plays with these set. The comparisons with dasm
run when `F:/dasm-2.20.14.1-win-x64` is on the PATH.

```sh
ZORK_DSK="F:/Projects/zorki-r15-reveng/Zork I r15 (4am crack).dsk"
LODE_RUNNER_DIR=F:/Projects/lode_runner_reveng
ALI_BABA_DIR=F:/Projects/ali_baba_reveng
ULTIMA1_DIR=F:/Projects/ultima1_reveng
```
