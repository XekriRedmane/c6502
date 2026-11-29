# Pitfalls in doctest cases

- Parenthesize by C++ precedence. C++'s `&` binds looser than `==`. Doctest's `CHECK(a << k == b)` doesn't compile, since `<<` on the left operand binds to doctest's decomposer, so a shift or bitwise operand on the left of a comparison needs parentheses.
- A formatted message used as a value is a call of a variadic `cat`. `<<` chains work only inside `INFO` and the `_MESSAGE` macros.
- In a file inside `namespace c6502::suite`, overload resolution prefers the library's non-template function (`suite::codegen(const std::string&, bool = false)`) to a helper of the same name written as a template, such as `auto codegen(const auto& src)`. The call then compiles and silently drops `-O`. Name such helpers apart from the library's functions.
- A namespace named `sim` in a test file hides `c6502::sim`, and a function named `assert` collides with the macro.
- An expected value computed as `a * b` of two values up to 65535 overflows `int`, as it did in test_slot_coalescing. Use `std::int64_t` for the arithmetic of expected values.

Related: [[codebase/msbuild-stale-builds]], [[codebase/msvc-int128-alignment]], [[principles/make-checks-show-their-coverage]]
