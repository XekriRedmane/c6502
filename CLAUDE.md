# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when
working with code in this repository. It holds the rules for making
changes and the pitfalls that reading the source won't reveal. The
descriptions of the code are in the READMEs and docs/.

## Project overview

c6502 is a C23 compiler that targets the MOS 6502. The compiler is
written in C++, in cpp/, and its build makes one executable,
`c6502cpp`, which holds the compiler, the assembler, the linker, nm,
objdump, the TAC interpreter, a 6502 simulator, and the fuzzers.

## Where the descriptions are

- [docs/architecture.md](docs/architecture.md) summarizes what the
  code does, and it's the first thing to read for orientation.
- [cpp/src/README.md](cpp/src/README.md) describes the stages in
  cpp/src/ (the preprocessor, the lexer, the parser, `c99_to_tac`,
  `tac_to_asm`, and `asm_emit`), the runtime conventions, what
  `c6502cpp compile` does with its command line and each `-O` step,
  and the known gaps.
- [cpp/README.md](cpp/README.md) describes the C++ code as a whole,
  its build, the layout of its files, the IR classes, the dump format,
  the object-file tools, the simulator, and the golden files, frozen
  captures, and doctest cases.
- [docs/calling_conventions.md](docs/calling_conventions.md) traces
  a call through the soft stack and through zp_abi, and
  [docs/language.md](docs/language.md) lists the C that c6502 takes.
- What's missing is in the README, under "Currently unsupported", and `tests/STATUS.md` lists the chapter programs c6502 doesn't
  handle as their bucket says. `opt_diverges()` in
  cpp/tests/sim_chapters.cpp is the list of known optimizer bugs, and
  `sim_skips()` the programs the simulator can't run.

## Subdirectories

Each of these directories has a README.md that describes its files.
A directory with a CLAUDE.md of its own keeps the rules for working
there in it, so read that file before changing code in the directory.

- [cpp/src/passes/](cpp/src/passes/README.md) has the middle-end
  passes, the peephole fixed point, and the call-graph-disjoint zero-page
  allocation.
- [cpp/src/passes/optimization/](cpp/src/passes/optimization/README.md)
  has the TAC optimizer.
- [cpp/src/passes/optimization_asm/](cpp/src/passes/optimization_asm/README.md)
  has the asm optimizer, with its SSA round trip and byte-granular
  register allocation.
- [cpp/src/passes/optimization_ast/](cpp/src/passes/optimization_ast/README.md)
  has the unroller.
- [cpp/src/binutils/](cpp/src/binutils/README.md) has the object-file
  tools.
- [cpp/src/rtlib/](cpp/src/rtlib/README.md) has the runtime helpers.
- [cpp/src/sim/](cpp/src/sim/README.md) has the simulator.
- [docs/](docs/README.md) has the design notes, user guides, and
  reference grammars.
- [examples/](examples/README.md) has the real-world C sources, whose
  `-O` output is in golden/O/examples/.
- [include/](include/README.md) has c6502's headers.
- [fuzz/](fuzz/README.md) has YARPGen's build script and patch, and
  the fuzzers themselves are `c6502cpp fuzz` (cpp/src/fuzz/).
- [tests/](tests/README.md) has the chapter corpora.

## Common commands

```sh
# Build the compiler first (cpp/README.md, "Building"). On Linux, leave
# out -G, -A, and --config, and add -DCMAKE_BUILD_TYPE=Release to the
# first command.
cmake -S cpp -B cpp/build -G "Visual Studio 17 2022" -A x64
cmake --build cpp/build --config Release --parallel
ctest --test-dir cpp/build -C Release --output-on-failure   # the C++ tests, check-golden, check-frozen, check_asdl
cpp/build/bin/c6502_tests                        # the doctest cases
cpp/build/bin/c6502_tests -tc="parser:*"         # the doctest cases of one module
cpp/build/bin/c6502cpp check-golden -j 12      # the compiler against golden/
cpp/build/bin/c6502cpp check-golden -j 12 --update   # golden/ again, after a change made on purpose
cpp/build/bin/c6502cpp check-frozen            # the passes against cpp/tests/frozen
C6502_CHECK_IR=1 cpp/build/bin/c6502cpp compile <source.c> -S -O   # with IR checks after every pass
```

"The compile command" in [cpp/src/README.md](cpp/src/README.md) has
more command lines for `c6502cpp compile`, nm, and objdump.

`-o` with a `.s` or `.asm` file writes LF line endings, and `-o -`
writes CR LF on Windows, since stdout is in text mode there. A
comparison of output taken from stdout with a golden or `.s` file
has to allow for that.

## Rules for making changes

- `tools/run_exclusive.sh LABEL COMMAND...` runs a command while
  holding a machine-wide lock (`/c/w/heavy.lock`), so that agents
  working in parallel take turns at builds and test runs. Run builds
  and test runs through it. A build takes every core of Robert's
  machine, and eight at once stalled it.
- `.claude/hooks/no-comments-gate.sh` is a PreToolUse hook that
  refuses a commit on main whose staged diff touches code, and a merge
  into main that brings code, until a `/pstack:no-comments` review of
  that diff is recorded with `bash .claude/hooks/no-comments-gate.sh
  --record staged` (or `--record <ref>` for a merge). Stage in a
  command of its own before the commit, since the hook checks the
  staged diff before the command runs. When `/pstack:no-comments`
  isn't among the session's skills, a `pstack:comment-sicko` agent
  given `git diff --cached` and told to fix and re-stage does the
  review. Record only after its fixes are staged, since the record is
  keyed by the hash of the staged diff.
- The IR classes in cpp/generated/ are checked in, and asdlgen
  (cpp/tools/asdlgen.h) writes them from the four `.asdl` files at the
  root. The build runs it when an `.asdl` file or the tool changes, so
  a build after an edit writes them, and the changed files are
  committed with the edit. The ctest case `check_asdl` and a doctest
  case fail when the files differ from what asdlgen writes. It can be
  run by hand too, and `--check` compares the files with what it
  would write.

  ```sh
  cpp/build/bin/asdlgen cpp/generated c99.asdl tac.asdl asm.asdl asm2.asdl
  cpp/build/bin/asdlgen --check cpp/generated c99.asdl tac.asdl asm.asdl asm2.asdl
  ```

- The C grammar exists only as the LALR table in
  cpp/generated/c99_lalr.cpp. The repository holds no grammar file
  that a tool generates the table from, so a change to the grammar is
  made in the table by hand, and in the descent in
  cpp/src/parser_*.cpp, which follows the table's rule names. The `docs/*_grammar.txt` files are reference
  documentation that no tool reads.
- A pass that's added to `-O` or moved fails
  cpp/tests/test_optimization_docs.cpp until docs/optimizations/ and
  the test's `kModules` are updated, as
  [docs/CLAUDE.md](docs/CLAUDE.md) describes.
- A change to the compiler's output that's made on purpose is taken
  into golden/ with `check-golden --update`, and the changed golden
  files are committed with it.
- A change to a runtime helper takes changes to several other files
  with it, which [cpp/src/rtlib/CLAUDE.md](cpp/src/rtlib/CLAUDE.md)
  lists.

## Pitfalls and decisions that look wrong

- A caller relies on the flags a callee leaves in two cases only. One
  is C from a `return_bool_in_carry` function, whether annotated or
  chosen by `-O`, which the `save_c` flag on `Ret` / `Return` marks
  live at the return. The other, under `-O`, is N and Z from a zp_abi
  function that returns a one-byte integer in A, which
  `choose_nz_returns` in cpp/src/passes/nz_return.h selects. Each unit
  makes both choices for a function with external linkage from its
  declaration alone, so a unit that only calls the function agrees
  with the unit that defines it. A `static` function, which only its
  own unit calls, is also chosen by how its calls use the result.
  The passes on both sides of the N and Z promise run late in
  `optimized_region`, after every pass that reads flag liveness or
  puts code after a call, such as the `LDX` that `loop_counter_to_x`
  puts right after a call to restore its counter. `apply_nz_returns`
  adds a `TAX` before a callee's return that needs one,
  `apply_tests_after_nz_calls` then drops a caller's test of A after a
  call of such a callee, and `check_nz_returns` throws an
  `InternalError` when a later pass breaks a callee's promise. No
  check covers the caller's side. `asm_liveness` counts N and Z as
  dead after a call and at a return, so a pass that runs after
  `apply_tests_after_nz_calls` has to keep the flags a call leaves
  until the branch after it, and the flags a promised function sets
  until its return. In every other case a pass that tracks flags
  resets them at a call, and reading a callee's tail to learn what its
  flags hold at `RTS` is out of scope, since that state depends on the
  callee's last instruction.
- `HARGS` is caller-saved, so a value a helper returns in `HARGS` must
  be read right after the `JSR`.
- Compound assignment, `++`, and `--` are their own AST nodes
  (`CompoundAssignment`, `Prefix`, `Postfix`), so that `c99_to_tac`
  evaluates the lvalue's address once for an lvalue with side effects
  such as `arr[i++] += 1`. Rewriting them at parse time as an
  assignment of a binary expression would evaluate it twice.
- The grammar loosens the left side of an assignment from C99's
  `unary-expression` to `conditional_exp`, so `1+2=3+4` parses.
  Identifier resolution rejects the forms that aren't lvalues.
- The lexer treats a comment as a lex error, because the preprocessor
  has already removed them. Text given to the lexer directly has to be
  preprocessed first.
- `asr8` is mostly a placeholder, because `signed char >>` promotes
  to `int` before the shift and `asr16` does the work. It exists for
  completeness.
- An rvalue struct used as an lvalue (`f().m = …`, `(c?a:b).m = …`)
  is rejected on purpose. The sret slot has temporary lifetime, so
  assigning through it would write memory that's no longer the
  object's.
- `c99_to_tac` erases `short`, `unsigned short`, `bool`, and
  `nullptr_t`, so no pass after it sees them, and it replaces each
  bit-precise type with its storage type, which is a standard integer
  type for 1, 2, 4, and 8 bytes and a `BitInt` of whole bytes for 3,
  5, 6, and 7. A later pass tells that an object held
  a `bool` from `was_bool` on its `LocalAttr` / `StaticAttr`, and that
  a function returned `bool` from `FunAttr::returns_bool`.

## Brain

The `brain/` directory is an Obsidian vault, persistent memory across
sessions (from brainmaxxing, https://github.com/poteto/brainmaxxing).

- **Read first.** Read brain files relevant to your task before acting.
- **Write** after mistakes, corrections, or notable codebase learnings.
- **Structure:** One topic per file. Directories with `[[wikilink]]` indexes, no inlined content.
- **Maintain:** Delete outdated notes and stale artifacts.
