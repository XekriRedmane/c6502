# Checking a change to the fuzzers' reducer

- A reducer is compared by breaking a pass in the working tree only (making the TAC constant fold of a subtraction add 1 worked), finding seeds the break makes fail, and reducing each with both reducers on that build. Revert with `git checkout <file>` and rebuild before committing anything.

Related: [[codebase/tac-interpreter]], [[principles/prove-it-works]]
