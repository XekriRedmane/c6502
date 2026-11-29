# docs/CLAUDE.md

[README.md](README.md) describes each document in this directory.

Adding an optimization pass takes a document in `optimizations/`, an entry
in both of `optimizations/README.md`'s indexes (alphabetical and
pipeline order), and its module in `kModules` in
cpp/tests/test_optimization_docs.cpp. The test fails until all three
are in place, and it fails too when a pass moves without the
pipeline-order list being updated.
