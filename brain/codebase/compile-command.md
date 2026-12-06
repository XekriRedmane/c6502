# c6502cpp compile

- golden/cli.txt holds no `raised` line, so check-golden passes whatever class or message the command gives an uncaught error, and nothing there tests a value past 64 bits. Test a change to either with a doctest in cpp/tests/test_compile_command.cpp.
- `c6502cpp nm` and `c6502cpp objdump` write their help and their listings as bytes, so on Windows the help ends its lines with LF, where the compile command's stdout ends them with CR LF.
- `c6502cpp compile -o` takes only `.asm` or `.s` for `-S`, and with stderr redirected its error was silent. Read stderr when a step produces no file.

- `compile --tac -O` prints the TAC after the TAC optimizer, but without `apply_split_tables`, the last call in `optimized_tac` (cpp/src/passes/translate_for_codegen.cpp): on 5 Dec 2026 its output held SSA block labels and the unsplit `Load`s, and two compilers that differed only in that pass printed the same TAC for examples/ali_baba/ai.c. Read the split in the `-S` output, or call the pass on hand-written TAC in a doctest.

Related: [[codebase/golden-and-frozen-checks]], [[codebase/git-bash-on-windows]]
