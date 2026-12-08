# Object sizes in the symbol table

- An array of unknown length, such as `extern uint8_t buf[];`, is an `Array` of size 0 in the symbol table (type_checker.cpp), so `sizeof_type` gives it 0. A pass that reasons from an object's size, such as "an index past the end is undefined, so it can't happen", checks every `Array` level for a size above 0 first. `fold_index_offset` in cpp/src/passes/optimization/index_offset.cpp took 0 for a real size on 7 Dec 2026 and folded `buf[(uint8_t)(n - 1)]` into `buf-1,X`, which reads `buf[-1]` where C reads `buf[255]` for `n = 0`. The golden corpus has no such access. A program compiled by hand showed it, and test_index_offset.cpp now covers it.
- A struct's layout isn't in the symbol table, so a size read from the symbol's type alone is right only for a scalar or an array of scalars.

Related: [[codebase/value-range-guards]], [[principles/prove-it-works]]
