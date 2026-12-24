# Where a rule for automatic objects has to be checked

- A declaration in a block and one in the first clause of a `for` each check their own syntax (`check_block_var_body` in cpp/src/passes/type_checker_init.cpp, `check_for_init` in type_checker_decls.cpp), and both add the object through `TypeChecker::declare_automatic`. A rule for every automatic object goes in `declare_automatic`. Before it existed, `check_for_init` added the symbol itself, so `for (alignas(16) char i[3] = {0}; ...)` compiled and misaligned `i` (found on 24 Dec 2026).
- A struct temporary, such as the result of `c ? g : h`, has no declaration, so no check of declarations sees it, and `(c ? g : h).a` exposes its address through an array member. c99_to_tac makes the temporaries, so its `check_seen_temporary` (cpp/src/c99_to_tac_lvalues.cpp) rejects the address of an aligned one when `address_seen` says the program sees it. A test of such a rule needs a case for the `for` declaration and one for the temporary.
- The operand of `sizeof` or `typeof` makes no object (C23 §6.5.4.4p2, §6.7.3.6p4), so a check of an automatic object or of a call skips it while `TypeChecker::unevaluated` is above 0.

Related: [[codebase/type-checker-rechecks]]
