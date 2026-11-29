# tests/CLAUDE.md

[README.md](README.md) describes what is here, where the tests are,
and what each game's plays compare.

The repository has no Python, so a new test is a doctest case. A test of a
compile's text, its errors, or its command line goes in
cpp/tests/test_<topic>.cpp, and a test of a program's run goes in
cpp/tests/test_<topic>_sim.cpp, through `suite::build_sim`
(cpp/tests/sim_case.h).

## The game plays on Robert's machine

The reverse-engineering projects are cloned in F:/Projects, and
c6502_tests runs the plays with these set. The comparisons with dasm
run when `F:/dasm-2.20.14.1-win-x64` is on the PATH.

```sh
ZORK_DSK="F:/Projects/zorki-r15-reveng/Zork I r15 (4am crack).dsk"
LODE_RUNNER_DIR=F:/Projects/lode_runner_reveng
ALI_BABA_DIR=F:/Projects/ali_baba_reveng
```
