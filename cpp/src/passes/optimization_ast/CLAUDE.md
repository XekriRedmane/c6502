# cpp/src/passes/optimization_ast/CLAUDE.md

[README.md](README.md) describes the AST-level unroller.

`unroll_program` has to stay before identifier resolution. Each
unrolled body then gets its own renamed identifiers, and the symbol
table is built after the copies exist. Moving it later would mean
renaming each copy's locals and adding their symbols by hand.
