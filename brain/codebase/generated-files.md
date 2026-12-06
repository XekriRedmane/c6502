# Generated files and their checks

- Check a change to asdlgen before any full build, since the build overwrites the checked-in cpp/generated/ with whatever the tool writes. Build the tool alone with `cmake --build cpp/build --config Release --target asdlgen`, which takes seconds, and run `cpp/build/bin/asdlgen.exe --check cpp/generated c99.asdl tac.asdl asm.asdl asm2.asdl`.
- `c6502cpp helper-dump > cpp/tests/frozen/rtlib_helpers.txt` writes LF, since `write_stdout` sets binary mode, so redirecting it is safe where redirecting other output isn't ([[codebase/git-bash-on-windows]]).

Related: [[codebase/golden-and-frozen-checks]], [[codebase/msbuild-stale-builds]], [[codebase/grammar-changes]]
