# Pitfalls in doctest cases

- Parenthesize by C++ precedence. C++'s `&` binds looser than `==`. Doctest's `CHECK(a << k == b)` doesn't compile, since `<<` on the left operand binds to doctest's decomposer, so a shift or bitwise operand on the left of a comparison needs parentheses.
- A formatted message used as a value is a call of a variadic `cat`. `<<` chains work only inside `INFO` and the `_MESSAGE` macros.
- In a file inside `namespace c6502::suite`, overload resolution prefers the library's non-template function (`suite::codegen(const std::string&, bool = false)`) to a helper of the same name written as a template, such as `auto codegen(const auto& src)`. The call then compiles and silently drops `-O`. Name such helpers apart from the library's functions.
- A namespace named `sim` in a test file hides `c6502::sim`, and a function named `assert` collides with the macro.
- An expected value computed as `a * b` of two values up to 65535 overflows `int`, as it did in test_slot_coalescing. Use `std::int64_t` for the arithmetic of expected values.
- `both_paths` (cpp/tests/sim_case.cpp) runs each pipeline for at most `kDefaultMaxCycles` (10 million) and doesn't check `timed_out`, so a program whose unoptimized build runs longer returns whatever A and X hold, and the case fails or passes by chance. A copy over three pages with a checksum loop did that on 6 Dec 2026 (1796 against 8990). For a long program, run each pipeline with `build_sim(src, pipeline).run(limit)` and `REQUIRE(!result.timed_out)`, as `finished_paths` in test_page_loops_sim.cpp does.
- When the two pipelines disagree, compute the program's result with a short Python model before blaming either. On 6 Dec 2026 the model matched the optimized run once, because the unoptimized one had timed out, and matched neither the next time, because a scripted edit had left `sum += s1;` outside an unbraced `for`. That broken program then exposed a real optimizer bug, which `c6502cpp fuzz run` and `fuzz tac-passes` on a file of the program pinned to one pass.

Related: [[codebase/msbuild-stale-builds]], [[codebase/msvc-int128-alignment]], [[principles/make-checks-show-their-coverage]]
