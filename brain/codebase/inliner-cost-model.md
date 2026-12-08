# The inliner's cost model

- `pays` in cpp/src/passes/optimization/inline_functions.cpp compares `kBytesPerCost` (3) times the cost that the copies add with a budget of each site's call bytes. `inline_cost` counts a call inside the callee as 3 units, so 9 bytes, where the `JSR` and its arguments take about 5. On 8 Dec 2026 Ultima I's `cell_rand(&at)` was costed at 33 against a budget of 23, and inlining both of its calls by hand saved 8 bytes. Counting a call as one unit plus its argument bytes inlined it, but made Ultima I 57 bytes larger in all (gen_rwts.c alone grew 37), so the weight stayed. Measure a change to the weights on the whole of Ultima I before keeping it.
- A call's copy is costed with its known arguments set at the entry. A constant is copied into the parameter, and an object's address, such as `&at` for a local, is a `GetAddress` of a stand-in static of the object's type. Two calls with the same arguments share one costing.
- To see why a function stays a call, print the candidate test's result and `pays`'s numbers (body, copies, added, budget) from a scratch build. A function that never reaches `pays` was refused by `candidate`, by `site_ok`, or by `same_section`.

Related: [[codebase/size-table-and-link]], [[codebase/splitting-golden-between-commits]]
