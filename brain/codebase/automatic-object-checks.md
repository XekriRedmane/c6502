# Where a rule for automatic objects has to be checked

- `TypeChecker::check_for_init` (cpp/src/passes/type_checker_decls.cpp) checks the declaration in a `for` and adds its symbol itself, without `check_block_var_body`, so a rule for every automatic object has to be in both. The alignment check of `alignas` was only in `check_block_var_body`, so `for (alignas(16) char i[3] = {0}; ...)` compiled and misaligned `i` (found on 24 Dec 2026).
- A struct temporary, such as the result of `c ? g : h`, has no declaration, so no check of declarations sees it, and `(c ? g : h).a` exposes its address through an array member. A test of such a rule needs a case for the `for` declaration and one for the temporary.

Related: [[codebase/type-checker-rechecks]]
