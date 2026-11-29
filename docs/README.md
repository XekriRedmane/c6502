# Documentation

This directory holds the design notes, user guides, walkthroughs, and
reference material for c6502. They are written for people reading
about the compiler, and no tool parses them. The root README's
"Documentation" section lists the user guides for someone who wants to
write C for c6502.

## Long-form docs

- `architecture.md` describes how the compiler is put together, for
  people working on it. It has the pipeline as a Mermaid diagram with
  a table of stages and modules, the four IRs and the asm operands,
  the names each stage makes up, the lowerings to recognize in the
  output, the zero-page map, return values, each runtime helper's
  `HARGS` layout, the output format, and the link steps as a diagram.
  The root README links it from "Working on the compiler", and the
  root CLAUDE.md as the summary of what the code does.
- `language.md` is the user guide to the C that c6502 compiles. It
  covers C99 and each C23 feature c6502 takes (attributes, `bool` and
  `nullptr`, the empty and designated initializers, binary constants
  and digit separators, `_BitInt`, `<stdbit.h>`, the BCD builtins,
  `constexpr`, storage classes on compound literals, `typeof`, `auto`,
  and enumerations with a fixed type), with what c6502 does where C
  leaves the choice to the implementation. The root README links it,
  and lists what's missing under "Currently unsupported".
- `attributes.md` is the user guide to c6502's C23 attributes
  (`[[c6502::zp_abi]]`, `return_bool_in_carry`, `zeropage`, `address`,
  `section`, ...). It says where they go and which standard
  attributes c6502 accepts, and describes the statement attributes,
  which are `unroll` and `keep` before a `for`, and
  `save_hardware_stack`, with the cautions about the hardware stack's
  depth that come with it. These replaced the `#pragma c6502`
  directives. It also covers declaring and calling ROM routines, with
  Apple II Monitor examples, the errors the compiler reports, and
  current limits.
- `builtins.md` is the user guide to the builtins. For
  `__c6502_bcd_add` and `__c6502_bcd_sub` it explains what packed BCD
  is, the operand and result types, wrap-around and borrow, what
  digits above 9 produce (py65's model of the NMOS 6502), constant
  folding, the code they compile to, the guarantee that the decimal
  flag is set only across the chain, and the caution about interrupt
  handlers on an NMOS 6502, with a score as the example, the errors,
  and the limits. For `__c6502_bin_to_bcd` it gives its types, the
  runtime helper `bin16_to_bcd` (the doubling algorithm, its `HARGS`
  layout, bytes, and cycles), constant folding, printing a number as
  the example, and the errors.
- `stdbit.md` is the user guide to `<stdbit.h>`. It covers the forms
  of one type and the type-generic forms, the types they take and
  return, each function's result with the values for 0 and all ones,
  constant folding, the loops they compile to with a listing and a
  table of sizes, the functions a program reaches by address (defined
  in each unit, with internal linkage), the header's other names, the
  errors, and the limits.
- `linker_scripts.md` is the user guide to linking with `c6502cpp
  compile -T`. It covers sections (the defaults and
  `[[c6502::section("name")]]`), the GNU ld script subset, the runtime
  library and where its helpers go, the section symbols, the startup
  copy and clear, and how the linker computes the layout and writes
  the executable.
- `calling_conventions.md` is the user guide to c6502's two calling
  conventions. For the soft stack it covers SSP and FP, and traces a
  call through the caller's argument push, the prologue, the frame
  layout, and the epilogue. For zp_abi it covers the per-function
  zero-page parameter and local bytes, why call-graph siblings may
  share them, `register` parameters, which functions qualify, mixing
  the two conventions, and linking. It also covers return values,
  costs, and limits.
- `cpp_port.md` is the history of the port of the compiler to C++,
  decided on 19 Nov 2026. It records the decisions (stage by stage
  with the frozen Python compiler as the byte-identical reference, the
  scope, which since 21 Nov 2026 takes in the simulator, the tests,
  and the fuzzers, the hand-written parser, and the build), how each
  stage is checked, the order of the stages, the surveys and groups of
  steps 4 to 7, and their status.
- `optimizations/` has one document per optimization, each with what
  it does, a before-and-after example captured from a compile, when it
  applies, and what it leaves alone. `optimizations/README.md` opens
  with how `-O` is organized (SSA at two levels, diagrams of the
  stages and the two asm optimizer runs, one value followed from a C
  variable to a zero-page byte, and how the fixed points repeat), then
  indexes the documents alphabetically and in pipeline order.
  cpp/tests/test_optimization_docs.cpp fails when that order no longer
  matches the order `c6502cpp pass-order` gives for the optimizer's
  drivers, or when a document is missing from the index.
- `leaf_zp_abi.md` is the design for `[[c6502::zp_abi]]` and the
  call-graph-disjoint zero-page allocator, which gives a leaf function
  a bare-RTS prologue and epilogue when its argument bytes fit in a
  private zero-page slice.
- `sim_findings.md` lists the bugs and gaps found by running the 6502
  simulator across the chapter corpus, most of them fixed since. The
  ones still open are the categories of `sim_skips()` in
  cpp/tests/sim_chapters.cpp.

## Reference grammars

`docs/*_grammar.txt` are reference documentation for the spec
grammars that the C parser implements. The parser's LALR tables are
in cpp/generated/c99_lalr.cpp, which is now the grammar's source, and
its descent is in cpp/src/parser*.cpp. No tool parses the grammar
files. They exist so the parser's choices (operator precedence,
dangling-else resolution, cast-vs-paren disambiguation) can be
checked against the spec without leaving the repository.

- `chars_grammar.txt` is C99 §6.4.4.4, the character-constant
  grammar.
- `floats_grammar.txt` is C99 §6.4.4.2, the floating-constant
  grammar, with C23's digit separators.
- `ints_grammar.txt` is C99 §6.4.4.1, the integer-constant grammar,
  with C23's binary constants, digit separators, and `wb` suffix.
- `strings_grammar.txt` is C99 §6.4.5, the string-literal grammar.

## Drafts

`drafts/` holds in-progress blog-post material, session logs, and
design proposals that haven't been built. `drafts/log/` has
per-session retrospectives and lessons learned, and `drafts/r6502/`
has article-style writeups for an outside audience.
`drafts/dual_index_promotion.md` proposes keeping two indices in X
and Y at once.
