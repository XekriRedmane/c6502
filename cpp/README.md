# The C++ compiler

This directory holds c6502's compiler, written in C++. One executable,
`c6502cpp`, holds the preprocessor, the parser, the front end's
passes, `c99_to_tac`, the TAC optimizer, code generation, the asm
optimizer and every asm pass, emission, the assembler, the linker, nm,
objdump, the TAC interpreter, the IR checks, a 6502 simulator, and the
fuzzers. `c6502cpp compile`, `c6502cpp nm`, and `c6502cpp objdump` are
the command lines of the compiler and its tools ("The compile command
line" and "The object-file tools"), and their usage and messages name
the programs `c6502`, `c6502-nm`, and `c6502-objdump`.

[src/README.md](src/README.md) describes the stages and what each
option of `c6502cpp compile` does. This file describes the build, the
layout of the files, the IR classes and their dump format, the
conventions the code follows, the object-file tools, the TAC
interpreter, the simulator, the fuzzers, and the checks, which are the
golden files, the frozen captures, and the doctest cases ("The
checks").

## Building

Building requires CMake 3.20 or newer and a C++20 compiler. On Windows
it uses the MSVC 2022 Build Tools through CMake's Visual Studio
generator, which finds the Build Tools without `vcvars64.bat`. On this
machine CMake 4.3.1 came with STM32CubeCLT and is on the PATH, and the
Build Tools also install a CMake under
`Common7\IDE\CommonExtensions\Microsoft\CMake`. `winget install
Kitware.CMake` installs one elsewhere.

```sh
# Windows (Git Bash or cmd), from the repository's root
cmake -S cpp -B cpp/build -G "Visual Studio 17 2022" -A x64
cmake --build cpp/build --config Release --parallel
ctest --test-dir cpp/build -C Release --output-on-failure

# Linux, with GCC or Clang
cmake -S cpp -B cpp/build -DCMAKE_BUILD_TYPE=Release
cmake --build cpp/build --parallel
ctest --test-dir cpp/build --output-on-failure
```

The executables go in `cpp/build/bin` with either generator, and a
Debug build of the Visual Studio generator puts them in
`cpp/build/bin/debug`. `cpp/build/` is ignored by git.

The build has been tested with MSVC 19.36 (Build Tools 14.36), and
with GCC 12.2 and Clang 14.0.6 on Debian 12 in WSL.

The build makes these targets.

- `asdlgen`, the generator of the IR classes in `generated/`
  (`tools/asdlgen_main.cpp`, with the parser and the generator in
  `tools/asdlgen.*` as the library `asdlgen_lib`). It uses none of the
  generated code, and the target `asdl_generated` runs it before
  `c6502` is built ("The IR classes").
- `c6502`, a static library with all of the compiler's code (`src/`
  and `generated/`). A `.cpp` file added under `src/`, `src/asdl/`,
  `src/passes/`, `src/passes/optimization/`,
  `src/passes/optimization_asm/`, `src/rtlib/`, or `src/sim/` is
  picked up the next time CMake runs.
- `c6502_tests`, the unit tests in `tests/`, on doctest.
- `c6502cpp`, the CLI (`src/main.cpp`), with the commands `compile`,
  `nm`, and `objdump`, the checks ("The checks"), `fuzz`, `game-run`,
  `helper-dump`, and `pass-order`. `c6502cpp` with no command prints
  the usage of each.

Warnings are on (`/W4`, `-Wall -Wextra`) and aren't errors yet.

## Layout

```
cpp/
  CMakeLists.txt
  tools/asdlgen.*     the generator of the IR classes
  generated/          checked in
    asm_ast.h/.cpp    one header and one source per .asdl module, which
                      asdlgen writes, never edited
    c99_lalr.cpp      the LALR tables of the C grammar (lark_table.h),
                      edited by hand
  src/
    asdl/runtime.*    Int, Box, isa/as, the dump format's Reader/Writer,
                      py_repr
    errors.h          CompileError, InternalError
    json.*            a JSON reader, and a writer in the text the
                      records hold (Python's `json.dumps`)
    argparse.*        the reader of the command lines of compile, nm,
                      and objdump, after Python 3.11's argparse
    compile_command.*   `c6502cpp compile`
    pass_order.*      `c6502cpp pass-order`
    binutils/elf.*    the ELF reader and writer
    binutils/opcodes.*   the 6502 opcode table
    binutils/nm.*     `c6502cpp nm`
    binutils/objdump.*, disasm.*   `c6502cpp objdump` and its listing
    binutils/assembler.*   the assembler
    binutils/ld.*     the generic half of linking
    binutils/checks.*    `c6502cpp check-binutils`, the checks of the
                      binutils records
    golden.*          `c6502cpp check-golden`, the check of the golden
                      files ("The golden files")
    frozen.*, unxz.*  the frozen captures' archives, and their .xz
                      decompression with XZ Embedded
    sha256.*          SHA-256, for the golden files' digests
    sha512.*          SHA-512, for the string seeds of py_random
    py_random.*       CPython's random.Random, for the tests and the
                      fuzzers ("The tests of whole compiles")
    rtlib/helpers.*   the runtime helpers' asm functions ("The runtime
                      library")
    fuzz/             the fuzzers and `c6502cpp fuzz` ("The fuzzers")
    processes.*       child processes, for check-golden's workers and
                      the fuzzers
    py_int.*          Python's `int()` of a string and its integer
                      operators, in 128 bits with an error past them
    capture.*         the reader of capture files and their contexts
    helper_checks.*   `c6502cpp check-helpers`, the checks of records
                      of the helpers' values ("The frozen captures")
    stage_helper_checks.cpp, tac_helper_checks.cpp,
      front_helper_checks.cpp   check-helpers' records of code
                      generation, the TAC optimizer, and the front end
    asm_emit.*        the asm2 program as dasm's text
    pyrepr.*          Python's repr and formatting, for messages and text
    ordered_map.h     OrderedMap, a map in the order of insertion
    py_int_set.h      PyIntSet, a set of ints that iterates as CPython's
                      does
    tagged_json.*     the codecs of the compile's tables
    stage_checks.*    check-captures' checks of the stage calls
    tac_sim.*         the TAC interpreter ("The TAC interpreter")
    tac_sim_modes.*   the interpreter's runs of a source
    passes/           the passes, one .cpp/.h per pass or module
      peephole_fixedpoint.*   the peephole fixed point
      optimized_asm.* the back end's region from apply_licm through
                      apply_outline_runs, and the unoptimized pipeline's
                      fixed point and long branches
      codegen.*       the region through emission
      optimized_front.*   the -O stage from select_abi through
                      synthesize_prologue
      codegen_stage.* the stage from the c99 program to the text, which
                      `c6502cpp compile`, the simulator, and the tests run
      front_end.*     the front end, from the source text through the
                      type checker
      translate_for_codegen.*   `translate_for_codegen` and
                      `optimized_tac`
      text_stages.*   `--parse`, `--resolve`, and `--tac`, which print
                      the tree with `asdl::py_pretty`
      return_in_zero_page.*   the `F@ret` objects of `static` pointer
                      results
      asm_to_asm2.*   the lowering to the asm2 IR
      ir_check.*      the checks of the IR between passes
      linker.*        `link_objects` and `link_files`, on
                      linker_metadata.* and linker_objects.*
      link_script.*, link_layout.*   linker scripts and the layout
      runtime_library.*   the helpers a link takes and the text of
                      runtime.o
      emission_args.* the decoders of the arguments of the work after the
                      region, for the registry
      asm_context.*   AsmContext, the compile's state the asm passes read
      asm_operands.h  for_each_operand, a walk over an instruction's operands
      optimization_asm/cfg.*   the asm CFG and its dominators
      optimization_asm/owned_cfg.*   the asm CFG with blocks that own
                      their instructions
      optimization_asm/ssa_*, parallel_copies.*, copy_propagation.*, ...
                      the asm SSA round trip
      optimization_asm/liveness.*, interference.*, coalescing.*,
                      hwreg_eligibility.*, regalloc.*, all_operands.*,
                      regalloc_stage.*   the register allocation, and
                      its codecs and runners
      optimization_asm/optimizer.*, apply_coloring.*, const_static_fold.*,
                      dead_static.*, optimizer_stage.*   the asm
                      optimizer's driver and its runners
      function_local_sizing.*   the sizes of the pools the driver fills
      local_slot_names.*  the names of a pool's bytes, which
                      apply_coloring and compute_local_slot_names share
      registry.*      the passes by name, for check-captures
      stage_registry.*  the stage calls' signatures and runners
      stage_registry_abi.*, stage_registry_sharing.*,
        stage_registry_frames.*   the runners of the stage calls of the
                      ABI, the sharing and zero-page allocators, and
                      the end of the stage
      address_taken_zp.*, lower_data_load_address.*,
                      replace_pseudoregisters.*, zp_slot_naming.*   the
                      end of the stage
      slot_prefix.h   the start of each function's slot symbols
      optimization/   the TAC optimizer, with pool, register_allocation,
                      the interference graph, and var_visit
      optimization/framework.*, value_range.*, tac_stage.*   the TAC
                      optimizer's run loops and helpers, and the
                      signatures of its calls
      optimization/driver.*, optimizer.*, ssa_construction.*,
                      ssa_destruction.*   the TAC optimizer's driver,
                      its table of passes, and SSA
      front_stage.*   the signatures and runners of the front end's calls
      type_checking_types.*   the type queries that the front end's
                      passes share
      type_checker.h  the TypeChecker class and the free functions the
                      four parts share
      type_checker.cpp, type_checker_init.cpp, type_checker_decls.cpp,
                      type_checker_exp.cpp   the type checker's parts
      constant_expression.*, designators.*, stdbit_functions.*   the
                      modules the type checker reads
      identifier_resolution.*, label_resolution.*, loop_labeling.*,
                      string_lifting.*   the name passes and string
                      lifting
      optimization_ast/unroll.*   the unroller of `[[c6502::unroll]]`
      preprocess_stage.*  the runner of the stage call `preprocess`
      significant_bytes.*, in_place_member_update.*, pointer_restage.*,
                      shift_cost.*   the modules tac_to_asm reads
      capture_args.*  the decoders of a captured call's keyword arguments
    tac_to_asm.*      `tac_to_asm::translate_program`, its driver, and
                      the queries the parts share
    tac_to_asm_translator.h, tac_to_asm_calls.cpp, tac_to_asm_arith.cpp,
      tac_to_asm_compare.cpp   the Translator and the parts of the
                      lowering, which are calls, the ABI, and memory,
                      then arithmetic, then casts, unary operators,
                      jumps, and comparisons
    tac_to_asm_stage.*  the runner of the stage call `tac_to_asm`
    c99_to_tac.*      `c99_to_tac::translate_program`, its driver, the
                      builtins, and the declarations
    c99_to_tac_translator.h, c99_to_tac_exp.cpp, c99_to_tac_lvalues.cpp,
      c99_to_tac_conversions.cpp   the Translator and the parts of the
                      lowering, which are statements, calls, and
                      expressions, then initializers and lvalues, then
                      increments, compound assignments, casts, and the
                      short-circuit operators
    c99_to_tac_stage.*  the runner of the stage call `c99_to_tac`
    fp_arith.*        the IEEE 754 patterns and their arithmetic
    builtin_functions.*   the builtins' names, the packed BCD arithmetic,
                      and the <stdbit.h> operations
    bit_precise.*     the bit-precise types, for code generation,
                      c99_to_tac, and pp_numbers
    pp_numbers.*      the spelling of numbers
    lark_table.h      the parser's tables, which cpp/generated/c99_lalr.cpp
                      holds
    py_regex.*        Python 3.11's `re`, its parser, compiler, and matcher,
                      for the grammar's terminals and `--passthru-includes`
    py_regex_cases.*  `c6502cpp check-regex`, the check of records of
                      matches
    lark_lexer.*      Lark's basic lexer and its UnexpectedCharacters
    lark_parser.*     Lark's LALR ParserState as a recognizer, and its
                      UnexpectedToken
    lexer.*           `check_number` and `tokenize`
    parser_context.*  the scopes, the typedef-aware TokenStream, and the
                      rewording of syntax errors
    parser_token_checks.*   the checks of recorded token streams
    parser.h          `parse`, the parser's entry point
    parser_descent.*  the recursive descent's class, its start rule, its
                      tokens, and the guard of its actions
    parser_folds.cpp, parser_walk.h   the parser's folds through the type
                      checker, and its walks over the AST
    parser_declarations.*, parser_declarators.cpp, parser_specifiers.cpp
                      the declarations, declarators, specifiers, and
                      attributes
    parser_statements.cpp, parser_expressions.cpp   the statements,
                      expressions, constants, and initializers
    diagnostics.*     the warnings
    fnmatch.*         Python 3.11's `fnmatch`, for the linker scripts'
                      patterns
    preprocessor.*    c6502's configuration of pcpp and its C23 hooks
    pcpp_preprocessor.*   pcpp 1.30's Preprocessor: lines, macros,
                      directives, includes, and `write`
    pcpp_lexer.*      pcpp's PLY lexer, its rules tested in PLY's order
    pcpp_evaluator.*, pcpp_evaluator_tables.h   pcpp's `#if` evaluator
                      and PLY's LALR loop, with its tables, edited by
                      hand
    pcpp_token.h      pcpp's token, with Python's reference semantics
    pcpp_text.*, pcpp_unicode.h   Python's `str`, `os.path`, and text
                      files as pcpp uses them, with the Unicode classes of
                      `\w`, `\d`, and the spaces and line breaks, and
                      `re`'s simple case mappings, edited by hand
    preprocessor_cases.*  `c6502cpp check-preprocess`, the check of
                      records of calls of `preprocess`
    sim/assembler.*   the simulator's assembler: `assemble`, which lays
                      an asm program down in a 64K image in two passes,
                      and `instruction_size`, the sizes its first pass
                      lays the labels out by, which the passes that
                      measure branches read
    sim/cpu.*         the simulator's 6502, which executes as py65 1.2.0
                      does, with its trap table and callbacks
    sim/cpu_run.*     zlib's CRC-32 and the digest of the CPU's state,
                      for `game-run` and the tests
    sim/runtime.*     the simulator's runtime: the boot stub, the
                      helpers at $E000, `icall`, and the hooks of the
                      helpers with no 6502 code, which compute with
                      fp_arith
    sim/harness.*     the simulator's harness: `build_sim` of an asm
                      program, `build_linked_sim` of an executable,
                      `Simulation`, and `SimResult`
    sim/source_sim.*  the build of a C source in the simulator, for the
                      fuzzers and the tests
    sim/apple2.*      Zork's Apple II
    sim/lode_runner.* Lode Runner's machine
    sim/disk2.*       the Disk II, a nibble at a time
    sim/ali_baba.*    Ali Baba's machine
    sim/game_machine.*  what Lode Runner's and Ali Baba's machines share:
                      the decoding of a soft-switch access, the CRC of a
                      hi-res page, and the names of routines
    sim/games.*       the games' scripts and the setups the tests play
                      them in
    sim/game_run.*    `c6502cpp game-run`, which plays a script and
                      writes its events
    main.cpp          the c6502cpp CLI
  tests/              doctest unit tests, test_<module>.cpp
    compile_case.*    the library of the tests of whole compiles
    sim_case.*        the library's runs of a source in the simulator
    game_case.*       the build of a multi-unit example for the games'
                      cases
    sim_chapters.*    the tables of the simulator's runs of the corpus:
                      each chapter program's traced return, the skips,
                      and the known optimizer divergences
    frozen/           the frozen captures, an .xz archive per function
                      ("The frozen captures")
    frozen/rtlib_helpers.txt   the dump of the runtime helpers, which
                      test_rtlib_helpers.cpp compares with
                      `helper_dump()`
    frozen/sim/       the expected values of the simulator's tests of
                      bit-precise arithmetic (bitint_sim.txt)
    frozen/py_random.txt   CPython 3.11's results of random.Random,
                      which test_py_random.cpp checks py_random against
    frozen/cpu/       py65's single steps and decimal-mode results, for
                      test_cpu.cpp ("The simulator's CPU")
    asm_text.h        a test's program and expected instructions as dump text
    call_case.h       a recorded call of a function of emission
    tac_to_asm_case.h a recorded call of tac_to_asm
    record_case.h     a recorded call in the capture format
    lexer_case.h, constant_expression_case.h   recorded calls of
                      `tokenize` and of the constant-expression evaluator
  third_party/doctest doctest.h 2.4.12 and its MIT license
  third_party/xz-embedded   XZ Embedded's decoder (release 2024-12-30),
                      the eight files its README lists for embedding,
                      and its 0BSD license
```

Neither cpp/generated/c99_lalr.cpp nor src/pcpp_evaluator_tables.h
nor src/pcpp_unicode.h has a generator in the repository, so a change
to any of them is made by hand.

doctest is the test framework because it is one header of about 320 KB
with no dependencies, which compiles quickly and gave no warnings at
`/W4` or `-Wall -Wextra` with any of the three compilers. Catch2
version 3's amalgamated distribution is a header and a source file
several times that size (a figure from memory, not measured here), and
compile time matters for a suite that covers every pass.

## The IR classes

asdlgen (`tools/asdlgen.h`) writes `<name>_ast.h` and `<name>_ast.cpp`
from `<name>.asdl`, in namespace `c6502::<name>_ast`. The build runs
it on the four `.asdl` files at the root (`add_custom_command` in
CMakeLists.txt) whenever one of them or the tool is newer than the
last run's stamp, and it rewrites only the files whose bytes differ.
The files stay checked in, so a change to an `.asdl` file is committed
with the generated diff that its build wrote. The ctest case
`check_asdl` runs `asdlgen --check`, which compares the files with what
it would write without writing them, and the doctest case
"regenerating the IR classes gives the checked-in files" does the
same, so a hand edit of a generated file fails both.

Each constructor is a struct with the constructor's name and its
fields as members, in the `.asdl`'s order (`asm_ast::Mov{src, dst,
is_volatile}`). A sum type is `Type_<name>`, a `std::variant` of its
constructors' structs (`asm_ast::Type_operand`), and a product type is
a struct `Type_<name>` (`c99_ast::Type_var_decl`). A field whose name
is a C++ keyword gets a trailing underscore
(`c99_ast::Constant::const_`). An optional field is a `std::optional`
and a sequence a `std::vector`. Every struct is an aggregate, so a
value is built with designated initializers, and a field left out
takes its default.

```cpp
asm_ast::Mov{.src = asm_ast::Data{.name = "x"}, .dst = asm_ast::Reg{.reg = asm_ast::A{}}}
```

A sum type is a variant for the speed of dispatch and comparison. The
value is held inline, so a `std::vector<Type_instruction>` is one block
of memory with no pointer to follow per instruction, and finding the
constructor reads the variant's index. `kind(v)` returns that index as
the enum `Kind_<type>`, whose enumerators are the constructors' names,
for a `switch`. A base class with a kind field and a pointer per node
would cost an allocation per instruction and a pointer chase per test.
`==` on a variant compares the alternative and then the value, and
every struct's `operator==` compares all of its fields.

A field whose type is in a cycle with its struct's type (an `exp` in
`c99_ast::Binary`, the `ret` of `tac_ast::FunType`) is an
`asdl::Box<T>`, a pointer with value semantics. Copying a box copies
the value and `==` compares values. A box takes a `T` or any
constructor of `T`, so `ptr.referenced_type = c99_ast::Char{}` works.
asdlgen finds the cycles from the strongly connected components of
the fields' types, so the asm IR, which has none, has no boxes.

An ASDL `int` is `asdl::Int`, a signed 128-bit integer (`__int128` on
GCC and Clang, `std::_Signed128` on MSVC), because the IR holds both
values of 64 unsigned bits (a `double`'s bit pattern in `DoubleInit`,
`ConstULongLong`) and negative ones. MSVC's type converts to the
built-in integers only explicitly, so code writes
`static_cast<int>(op.offset)`.

A string (`identifier` or `string`) is a `std::string` in UTF-8. A
string that holds bytes, such as `StringInit.str`, holds them as the
code points 0 to 255, which take two bytes each in UTF-8 from 0x80 up,
so code that reads the bytes decodes the string first
(`pyrepr::code_points`).

asdlgen also writes a `repr` for each struct and sum type,
`ClassName(field=value, ...)` with the fields in the `.asdl`'s order,
which `asdl::py_repr(v)` returns and the messages quote. Strings go
through `pyrepr::string`, which writes U+0080 to U+00A0 and U+00AD as
`\x80` and so on. And it writes a `pretty` for each, the text that
`--parse`, `--resolve`, and `--tac` print ("The back end through
c6502cpp").

## The dump format

The dump format is a canonical text form of any value of the four IRs,
which the frozen captures, the doctest cases, and tests/ir_dump/ hold.
It is the generated `read` and `write` functions with `asdl::Reader`
and `asdl::Writer` (src/asdl/runtime.h), through `asdl::dump(v)` and
`asdl::load<T>(text)`, and a value read back is equal (`==`) to the one
dumped. This is its grammar, with `|` for alternatives.

```
value   = ctor | ctor "(" fields ")"       a sum type's value
        | name "(" fields ")"              a product type's value
        | int | bool | string | "None" | seq
fields  = value (" " value)*               in the .asdl's field order
seq     = "[" "]" | "[" value (" " value)* "]"
int     = -?[0-9]+
bool    = "true" | "false"
string  = '"' ... '"'
```

A constructor with no fields is its bare name (`IndirectY`), and one
with fields always has parentheses. A product type's value starts with
the type's name (`var_decl(...)`), so every value names its type. A sum
type's attributes, which no module uses, follow the constructor's own
fields. An optional field holds `None` or its value. A string's
characters are written as themselves when they are printable ASCII,
other than `"` and `\`, which are written `\"` and `\\`. Every other
character is `\xHH` when its code is below 0x100 and `\u{H...}` above,
in lowercase hex.

Every element of a sequence of top-level items, instructions,
declarations, or block items goes on a line of its own, indented by two
spaces for each such sequence it is in, and the closing `]` goes on a
line of its own (`dump_line_type` in tools/asdlgen.cpp). Every other
value is on one line, so a function's instructions are one per line. A
dump ends with a newline, and the reader skips any whitespace between
tokens.

```
Program([
  Function("f" true [] [
    Mov(Imm(1) Reg(A) false)
    Return(true false false)
  ])
])
```

tests/test_ir_dump_files.cpp reads the dumps of tests/ir_dump/, the
four IRs of examples/paint_hud_strip_p1.c, and checks that writing
them again gives the same bytes.

## The compile's context

The asm passes read three pieces of state that belong to the compile:
the runtime's zero-page layout, the user globals that
`[[c6502::zeropage]]` puts in zero page, and the names `may_alias`
takes to be out of reach of a pointer while a pass runs. They are one
value, `passes::AsmContext` (`src/passes/asm_context.h`), which every
asm pass takes as `const AsmContext& ctx` after the program and passes
on to each helper that reads it.

- `ctx.layout` is a `RuntimeLayout`, whose defaults are the classic
  layout, and `ctx.layout.addr("DPTR")` gives a runtime symbol's
  address.
- `ctx.user_zp` holds the zero-page globals by name and the bytes they
  occupy, which `ctx.is_user_zp_global(name)`,
  `ctx.user_zp_address(name)`, and `ctx.is_user_zp_byte(addr)` look
  up.
- `ctx.pointer_proof` is null outside a pass that installs one. Such a
  pass makes `const AsmContext inner = ctx.with_pointer_proof(names);`
  and gives `inner` to the helpers it calls while the proof applies.

The tables are held through `shared_ptr<const ...>`, so a copy of a
context costs two reference counts and the tables are never changed
after they are built. A frozen capture records the context of each
call on its `context` line, and `capture::context(call)` returns it,
which `check-captures` passes to the registered pass.

## The compile's tables

The stages before `apply_licm` read values that aren't IR: the symbol
table with each symbol's attributes, the type table of struct and
union layouts, the calling conventions (`abi`), the shares and
bindings of slot sharing, the pools, the colorings of the register
allocation, the frames `replace_pseudoregisters` computes, and the
zero-page plan. Each is a C++ type written by hand.

| Type | Header |
|---|---|
| `SymbolTable`, `Symbol`, `IdAttr`, ..., `ValueTree` (the initial values) | `src/passes/type_checking.h` |
| `TypeTable`, `StructLayout`, `MemberInfo` | `src/passes/type_checking.h` |
| `ZpLayout`, `SoftStackLayout`, `ParamLayout`, `Abi` | `src/passes/abi_selection.h` |
| `SlotShare`, `Bindings` | `src/passes/slot_sharing.h` |
| `Pool`, `Range` | `src/passes/optimization/pool.h` |
| `Coloring` | `src/passes/optimization/register_allocation.h` |
| `FrameDims` | `src/passes/replace_pseudoregisters.h` |
| `ZpGlobals`, `ZpObjectMeta` | `src/passes/zp_globals.h`, `zp_link_metadata.h` |

Emission reads the same types. `place_zp_globals` and `link_records`
take the `ZpGlobals`, `link_records` returns `ZpObjectMeta`s, and the
link metadata's shares are `SlotShare`s.

A map that a pass walks is an `OrderedMap` (`src/ordered_map.h`), which
iterates in the order of insertion. The symbol table, the type table,
the ABI, the colorings' `assignments`, and every map from functions to
their values are `OrderedMap`s, since their order reaches the output.
A set is a `std::set`, since no pass's output may depend on the order
of a set. A c99 type is the generated `c99_ast::Type_data_type`, an
initial value's float is the bits of the double, and a tuple is a
`std::vector`.

The frozen records hold these values as tagged JSON.
`src/tagged_json.h` has a codec for each form, a struct with a `type`,
a `decode` from a `json::Value` that throws `DecodeError` for a class
or a field the C++ type doesn't hold, and an `encode` that writes the
record's text byte for byte. The codecs of containers take their
elements' codecs, so a map from strings to lists of ints is
`DictOf<Str, ListOf<IntC>>`, and `SetOf` writes its elements sorted by
their JSON text (`10` before `9`).

## Writing a pass

These are the conventions of the passes.

- **Files and names.** A pass is `src/passes/<name>.h` and `.cpp`, or
  `src/passes/<dir>/<name>.*` (add the directory to
  `CMakeLists.txt`'s glob). Code is in namespace `c6502::passes`, and
  functions are in snake_case (`apply_<name>`, `rewrite_function`),
  with private helpers in an anonymous namespace. Types are CamelCase,
  constants `kName`. An IR module is aliased as `namespace ir =
  ::c6502::asm_ast;`. A helper that other modules call, but that
  isn't part of its module's interface, goes in a namespace named for
  its module (`passes::decimal_arith::reads`,
  `passes::asm_dead_store::mem_dead_after`).
- **Signatures.** A pass takes the program by value and returns it,
  `asm_ast::Program apply_x(asm_ast::Program prog, const AsmContext&
  ctx, ...)`, and rewrites a function in place only when it changes
  something, so a caller that moves the program in copies nothing. A
  pass that reads none of the context, such as `split_mem_to_mem`,
  leaves the parameter out.
- **Comments.** The `.cpp` opens with a block comment that describes
  the pass, with every reason and every example of a bug the pass once
  had. The header gets a short comment on the entry point. Each
  function has a comment above it that opens with a third-person verb.
- **Tests of a constructor.** `asdl::as<ir::C>(x)` returns a pointer or
  null, and `asdl::isa<ir::C>(x)` returns whether `x` is a `C`, and
  `asdl::isa<ir::C, ir::D>(x)` whether it is either. A chain of tests
  on one value with more than three branches is a `switch
  (ir::kind(x))`.
- **Dispatch on several constructors with a switch over `kind`.** The
  Release build of MSVC 19.36 miscompiled a helper of `asm_remat`
  written as `std::visit` with a generic lambda, which set a captured
  `bool` from the `dst` of the constructors an `if constexpr` chain
  named. It ran as if the lambda returned false for a `Sub` into A.
  GCC 12.2 ran the same source correctly, and so did MSVC once the
  helper was a `switch (ir::kind(instr))` with a `std::get` in each
  case. The `std::visit` version also ran correctly in MSVC's Debug
  build and in a Clang build with `-fsanitize=address,undefined`,
  which reported nothing, so the fault lies in MSVC's optimizer.
  Building it with a second copy of the helper beside it, to compare
  the two, made the difference disappear.
- **Arithmetic.** C++'s `/` and `%` round toward zero, so a floor
  division or remainder of values that can be negative is
  `asdl::floor_div` or `asdl::floor_mod`. A map that a pass iterates
  is a vector of pairs or an `OrderedMap`, never `std::unordered_map`.
- **Identity.** The C++ IR has value semantics, so a pass that has
  to tell two equal nodes apart keys them by the instruction's index.
  A pass that keys a table by a value (common-subexpression
  elimination, `tail_merge`, `shared_tails`, `outline_runs`) keys it by
  the value's dump, which is equal for two values exactly when the
  values are.
- **Errors.** A problem with the program is thrown as
  `c6502::CompileError("<type>", "<message>")`, whose type is the name
  of the error's class (`python_type()`, such as `TypeCheckError` or
  `ZpSlotAllocationError`), and a bug of the compiler as
  `c6502::InternalError` (`src/errors.h`). The golden files and the
  tests hold the messages word for word.
- **Registration and checks.** Each pass has an entry in
  `src/passes/registry.cpp` under its name, with a function that takes
  the call's context, decodes its tagged-JSON arguments, and returns
  the result's dump, so that `check-captures` runs its frozen records.
  A keyword argument such as `zp_slot_symbols` is decoded with
  `src/passes/capture_args.h`. The tests of a pass are
  `tests/test_<name>.cpp`, where `tests/asm_text.h` builds a test's
  program from the dump format and compares the instructions as dump
  text, so a failure shows both listings. `check-golden` shows what a
  change to a pass does to the whole corpus, and `check-frozen` what it
  does to the pass's frozen calls.
- **The stage calls.** A call of code generation that takes the
  compile's tables is registered by giving its entry in
  `src/passes/stage_registry.cpp` a `run`, which decodes the arguments
  with the codecs of `src/tagged_json.h` and returns the result's dump
  or tagged JSON and, for a call that changes an argument in place,
  the `mutated` line of its record. `synthesize_prologue` is the
  model.
- **Order of evaluation.** C++ leaves the order of a call's arguments
  open, so a lowering that makes two labels or temporaries makes each
  in a statement of its own. The counters behind them run over the
  whole program, so their order is part of the output.

## The shared helpers

The asm passes walk the instructions as `passes::Instrs`, a
`std::span<const asm_ast::Type_instruction>`, so a pass can pass a
function's vector or a part of one. A `Cfg`
(`src/passes/optimization_asm/cfg.h`) keeps index ranges into the
function's instructions, so the function has to outlive the CFG and
stay unchanged while it is used, and so does a `Liveness` built on
one. `cfg.instructions(id)` gives a block's span. The synthetic
`Label; Return` blocks that `build_cfg_tolerant` adds for targets
outside the function live in `cfg.extra`. SSA construction and
destruction, which rewrite blocks in place, use `OwnedCfg`, whose
blocks own their instructions ("The asm SSA round trip").

Every walk of `asm_liveness` and `asm_dead_store` finds jump targets
through a map of label indices. Each walk has an overload that takes a
`LabelMap`, and one that builds it. A pass that queries one list many
times builds `LabelMap labels(instrs)` once, and builds it again after
it changes the list. `unreachable_by_pointer` computes the names each
function's instructions call, take the address of, and read each time
(`function_names`). A pass that calls it often on mostly unchanged
programs could keep a cache keyed by the function's index and a
generation count.

The TAC CFG is in namespace `passes::tac_cfg`, since the asm CFG has
the same names. Its blocks own copies of their instructions, so a pass
can edit them in place and flatten the graph with `cfg_to_function`.
SSA construction and the loop passes walk dominance frontiers and loop
bodies, which are sets of block ids, so the order of those sets
reaches the output. They are `PyIntSet`s (`src/py_int_set.h`), which
keep the table of CPython 3.11's `setobject.c`, with its probing and
resizing, and iterate in the order of its slots, which is the order
the golden files record. `recursion_saves::defs_in` differs from
var_visit's `defs_in` only for an `IndirectIndexedLoad`, whose
destination it counts.

`rewrite_uses_in` (`src/passes/optimization/var_visit.h`) takes a
mapper that returns none to leave an operand, and returns none when
nothing changed. `uses_in` and `defs_in` return the names as
`std::string_view`s into the instruction, since a `tac_ast::Var` is
only its name, and `share_conflicts` returns the indices of the
shares.

`constant_folding::fold` returns a `FoldResult`, whose outcome is
`kUnchanged`, `kDropped` (a jump never taken), or `kReplaced` with the
folded instruction. `fp_arith` takes and returns the bit patterns as
`asdl::Int`s. It converts an integer or a decimal string to a `float`
through a `double`, so the result is rounded twice, and
`single_bits_to_int` and `double_bits_to_int` return the integer part
as a `TruncatedInt`, since a double's can take 1,024 bits. A caller
reduces it modulo 2^N with `wrapped`, or takes it whole with `exact`
when it fits in an `asdl::Int`, as c99_to_tac does for a conversion
to `bool`.

src/sim/assembler.h's `assemble` is what the simulator assembles with.
`instruction_size` is the compiler's too, since six passes size code
with it. It throws `InternalError` (`AssemblerError: ...`) for an
instruction the assembler can't encode.

## Orders that reach the output

Several passes number what they make, or take things in an order that
shows in their result, so a change to one of these orders changes the
output that the golden files record.

- The labels and the cycle-break temporaries of `tac_to_asm` are
  numbered by two counters over the whole program, so the order of the
  lowering is part of its output.
- The first name from the source at an address names its slot, so the
  order of `Coloring.assignments` is read. The asm optimizer's driver
  adds the coalesced names to it in the order of the coalescing's
  `representative`.
- SSA construction of the asm IR places a `Phi` for each pair of a
  name and a byte in the order of the pair's first definition, which
  is the order of the `Phi`s in a block and of the moves `from_ssa`
  writes.
- The inliner takes its next `@N` and `%N` from the largest in the
  whole symbol table, and it numbers its copies' labels `.ik_` in the
  order it copies them, so the order in which it takes the functions
  (leaves first, by name within a round) is part of its output. Its
  estimate of cost runs `optimize_function` on a copy of the callee
  with a copy of the symbol table.
- `@scfold@N` starts at 0 in each call of `fold_short_circuit_jump` and
  skips the labels the function has, and `@cthread@N` starts one past
  the largest one in the function. `next_label_number`
  (`src/passes/label_numbers.*`) gives the number after the largest of
  a family such as `.thread@N`, which `branch_thread`,
  `branch_value_thread`, `cross_jump`, and `jump_table` start their
  counters from.
- Identifier resolution names its `@N.` objects from one counter in
  the order of its walk. A compound literal is named before its type's
  tags are resolved, a declaration before its type and its
  initializer, and a call's arguments are resolved before its name, so
  an undeclared name among the arguments is the one reported.
- String lifting numbers the `str@N` statics in the order of its walk,
  which visits a do-while's body before its condition.
- A temporary is added to the symbol table, an `OrderedMap` whose
  entries move when it grows, so `c99_to_tac` never holds a reference
  to a symbol across the creation of a temporary.

## The TAC optimizer's driver

`passes::framework::PhaseDriver` (`src/passes/optimization/driver.h`)
runs the TAC optimizer on a function. Its six lists hold `NamedPass`
entries, each a pass's `name`, a pointer to the pass, and the name of
its class, and it runs them with `to_ssa` and `from_ssa` between them
and the two fixed points swept until a sweep leaves the function equal
to what it started with, or 256 times. `ctx.ssa_dsts` stays set after
SSA destruction, so the passes after it get the SSA names. With the IR
checks on, the driver checks the TAC as it comes in and after every
pass and both SSA conversions ("The IR checks"), and the message names
the pass by its class, so both rule sets are `RuleSet`. After each
check the driver calls the observer that `framework::set_observer`
gives, which only `tac_sim_modes::first_changing_pass` sets ("The TAC
interpreter").

`passes::tac_driver()` (`src/passes/optimization/optimizer.cpp`) is the
table of every pass in its order. `tests/test_tac_driver.cpp` checks
the table's names against the signatures of tac_stage.cpp, and runs a
driver of several passes on three functions.

A pass takes the function and a `passes::framework::PassContext`, the
symbol table and the SSA names, either of which may be null.
`src/passes/optimization/framework.h` has the run loops (`run_window`,
`run_rules`, `run_def_use`, `run_sink`, `run_operand_rewrite`), each of
which takes the pass's matching and rewrite as one function that
returns none where the pattern doesn't match or the rewrite declines.
`fold_truncate_extend` and `fold_extend_extend`
(`src/passes/optimization/truncate_extend_fold.*`) are the model of a
pass on `run_def_use`. A pass on `run_def_use` that reads use counts
computes `count_uses` before the walk and reads it with `use_count`
(`extend_add_chain.h`).

## The front end

`passes::type_checking::check_program` (`src/passes/type_checker.h`)
stamps the c99 program it is given in place and returns the symbol
table and the type table. The `TypeChecker` class is declared once in
type_checker.h, and its methods are defined in four files:
`type_checker.cpp` (the free functions that every part reads, with
`sizeof_type`, `check_well_formed_type`, the null pointer constants,
`convert_to`, and `decay_if_array`), `type_checker_init.cpp` (static
initializers and `constexpr`), `type_checker_decls.cpp`
(`check_program`, declarations, layouts, functions, calls, and
statements), and `type_checker_exp.cpp` (`check_exp`). A method that
changes an expression takes a reference to the expression's slot, and
a function that returns a new expression wrapping its argument, such
as `convert_to`, takes the expression by value, so a caller writes `e
= convert_to(std::move(e), t)`.

`constant_expression.h` has the evaluator and the validator, and
`NamedConstants`, an RAII guard that installs a resolver of named
constants on a stack kept per thread. `designators.h` has
`normalize_initializer`, which string lifting calls, and
`stdbit_functions.h` has `add_definitions`. The parser's folds
(`parser_folds.cpp`) make a checker of their own for each array size,
enumeration value, `_BitInt` width, designator index, `constexpr`
initializer, and operand of `typeof` and `auto`, fill its public
`symbols`, `types` (through `check_struct_decl`), and
`constexpr_values` with what the parser has read so far, install its
`named_constant` with `NamedConstants`, and call `check_exp` or
`check_block_var`.

Loop labeling puts the same case value in both a `SwitchStmt`'s
`cases` and the body's `CaseStmt`, and the IR holds two copies, so
`check_switch` copies each stamped value into the body's `CaseStmt`
with the same label. The checker computes the type `char[N+1]` of a
`String` where it uses it, since the IR gives a `String` no
`data_type`, and so does the evaluator for `sizeof "abc"`.

A declaration may leave a parameter unnamed, and the c99 program holds
the empty string for it in `function_decl.params`, which no C
identifier spells. `select_abi` and `fixed_address_layouts` spell that
parameter's slot by its position.

`diagnostics::Collecting` (`src/diagnostics.h`) is an RAII block that
collects the warnings `diagnostics::warn` issues, and its innermost
block is kept per thread.

## The back end through c6502cpp

`passes::peephole_fixedpoint` (`src/passes/peephole_fixedpoint.*`)
holds the peephole fixed point. `peephole_sweep` lists the passes of
the sweep in its order, each with its keyword arguments bound, and
`run_to_fixed_point` repeats the sweep until a sweep leaves the program
equal to what it started with, giving up with an error after 16
sweeps.

`c6502cpp pass-order` (src/pass_order.*) lists the passes of each of
the optimizer's drivers in the order a compile runs them, one `<driver>
<pass>` line each, and tests/test_optimization_docs.cpp checks the
pipeline order of docs/optimizations/README.md against `listing()`.
Each run of a driver opens a `pass_order::Run` and reports each pass
with `pass_order::ran`. The peephole fixed point (`peephole`) and the
TAC optimizer's driver (`tac`) report their tables before each run of
them, and the straight-line drivers (`asm_optimizer` and, once for
each function, `asm_optimizer.function`, then `optimized_tac`,
`optimized_front`, and `optimized_asm`) report each pass beside its
call, so a pass that a driver calls twice is listed twice. The command
compiles a small built-in program with `-O` inside a
`pass_order::Recording`, which keeps the first run of each driver, and
outside one a report costs a test of a thread-local pointer.

`passes::optimized_region` (`src/passes/optimized_asm.*`) runs the
passes of the back end's region from `apply_licm` through
`apply_outline_runs` on the program after `synthesize_prologue`. Its
`RegionArgs` are the values those passes read: `all_slot_symbols`,
`zp.addrs`, `noreturn`, what `apply_slot_coalescing` reads of `abi`
and `shares`, the functions eligible for the coalescing of `F@ret`,
and the zero-page names and slot addresses of the last two passes. It
returns the program, the slots `apply_slot_coalescing` made each
function write, and the functions `apply_shared_tails` and
`apply_outline_runs` made, each a `NewFunction` with the function
whose symbol it copies, and the caller enters those in the symbol
table. `passes::unoptimized_region` is the unoptimized pipeline's
fixed point and long branches.

`passes::front_end` (`src/passes/front_end.*`) is the front end, from
the source text through the type checker, as one function:
`preprocessor::preprocess` with the arguments, the file name, and the
directory of c6502's headers, `parser::parse`, under `-O`
`unroll_program`, `resolve_identifiers`, `lift_strings`,
`resolve_labels`, `label_program`, and `check_program`, which returns
the program and its two tables. The preprocessor's warnings go to the
caller's `diagnostics::Collecting` block, and what it writes to stderr
is kept when a later pass throws.

`passes::codegen` (`src/passes/codegen_stage.*`) runs the whole of
code generation from the type-checked c99 program:
`translate_for_codegen`, the names of static storage at that point,
and under `-O` a copy of the TAC for `plan_zero_page`,
`optimized_tac`, and `optimized_stage`, and without it
`unoptimized_stage`. It keeps the TAC it lowered for the IR checks.

`passes::optimized_stage` and `unoptimized_stage` run the stage from
the TAC. Each starts with `plan_zero_page`, whose HARGS measurement
lowers the unoptimized TAC with `tac_to_asm` in a default
`AsmContext`, since the measurement comes before the plan exists. The
plan's layout and objects then make the `AsmContext` of the rest of
the compile. Under `-O` the stage runs `optimized_front` on the
optimized TAC, builds the link metadata's records of the TAC and the
tables, and runs `optimized_text` (or `optimized_program` for the
simulator's harness). Without it the stage runs
`fixed_address_layouts`, `tac_to_asm` with that ABI,
`replace_program`, and `unoptimized_text` (or the unoptimized region
and `place_zp_globals`). Each returns its changes to the symbol table,
which are the `<param>.reg` locals `tac_to_asm` added, the functions
the carry-return choices gave the carry-flag return, and the functions
the region made.

`plan_zero_page` reads the TAC from before the TAC optimizer, with the
symbol table the optimizer left. The optimizer adds locals, the halves
of the tables of row addresses, and temporaries, and gives a split
table a type of bytes. `allocate_zp_globals` places none of those and
promotes none (it promotes scalars by their weight in the unoptimized
TAC), and the names it had keep their order, so the plan is the one
the unoptimized TAC gives. The names of static storage that
`replace_pseudoregisters` and the asm optimizer take as
`extra_statics` are those from before the optimizer added the tables.

`passes::optimized_front` (`src/passes/optimized_front.*`) runs the
`-O` stage after the TAC optimizer: `select_abi`, the two
carry-return choices, `recursive_pool_functions` and `pool_eligible`,
`find_shares`, `allocate_zp_slots`, `pinned_param_copies`,
`slot_aliases`, `tac_to_asm`, the asm optimizer's preliminary run, the
sizing of the pools, the final run with the pools grown up to three
times (`kPoolRetries`), the address-taken slots,
`replace_pseudoregisters_bare_exit`, the names and `EQU` table of the
pools' bytes, `lower_data_load_address`, and `synthesize_prologue`.
Several of them change the symbol table that later ones read, so the
order is fixed.

`--lex` runs the preprocessor and `lexer::format_tokens`. `--parse`,
`--resolve`, and `--tac` run `passes::run_text_stage`
(src/passes/text_stages.h), which runs the parser, `passes::resolved`
(the name passes, with the unroller under `-O`), or those, the type
checker, and `c99_to_tac` followed under `-O` by the inliner and the
TAC optimizer only, and prints `asdl::py_pretty` of the tree. The
pretty text is the class name, then a `name=value,` line for each
field with two spaces of indentation per level, in the `.asdl`'s order
(a sum type's attributes first, though no module has any), with lists
one item to a line and each leaf as its `repr`. A string goes through
`pcpp::py_repr`, which escapes every code point that Python's
`str.isprintable()` rejects. The IRs hold no floats, since a floating
constant is its bit pattern in an `int`. Under `C6502_CHECK_IR=1` the
TAC optimizer's driver checks the TAC of `--tac -O` after each pass.

`-c` and a link take every input of the command line in one process.
The command compiles each C input with the metadata block and
assembles its text, assembles each `.asm` input, and reads each
object, in the command line's order, stopping at the first error, and
for `-c` writes each object. It writes what each C input's
preprocessor wrote and its warnings, reports its error, and writes its
object in that order. A link gives the assembled objects to
`passes::linker::link_objects` as they are, reads the script after
the inputs, and writes the executable. `elf::write`
(src/binutils/elf.h) throws an `ElfError` for an addend, an address,
or a size outside its field, which the command reports as an error of
the input for `-c` and as a link error for a link, before it opens
the output file. An executable that can't be opened or written gives
the errno and the C library's message.

## The compile command line

`c6502cpp compile` (src/compile_command.h) takes the command line
after the program's name, in one process. It reads the command line
with the parser built on src/argparse.h, with `parse_known_args`,
whose leftovers go to the preprocessor. Then it makes its own checks
of the stage and the inputs, compiles each C input of `--lex`,
`--parse`, `--resolve`, `--tac`, and `-S`, and compiles, assembles,
and links the inputs of `-c` or a link ("The back end through
c6502cpp", above). Its usage line and messages name the program by
`argv[0]`, which `c6502cpp compile` sets to `c6502` (`usage: c6502
...`, `c6502: link error: ...`). A problem with the program
(`CompileError`) is reported after the warnings and stderr of the
rejected program, and a bug the passes report (`InternalError`) as
`internal error: <message>` with exit status 3, as c6502cpp's other
commands report one. Under `C6502_CHECK_IR=1` the command turns the IR
checks on ("The IR checks").

`compile_command::run` returns an `Outcome`, which holds each write to
stdout and stderr in its order, and either the exit status or the
exception that ends the command, with an OSError's strerror. The help
and a usage error end the command with argparse's exit status.
check-golden runs its command lines through `run` ("The golden
files").

`c6502cpp compile` writes to its own stdout and stderr in text mode,
which on Windows ends each line with CR LF, reads stdin as UTF-8 with
universal newlines, and finds c6502's include/ above the executable or
else in the source tree it was built from (`C6502_SOURCE_ROOT`, set in
CMakeLists.txt for compile_command.cpp alone). A `-o` file with `.s` or
`.asm` gets LF bytes, while `-o -` to stdout gets CR LF on Windows. An
exception that escapes the command ends it with the line `<type>:
<message>` and status 1. The help wraps to the width that
`argparse::terminal_columns` reads, from `COLUMNS` or else from the
terminal.

src/argparse.h is the part of Python 3.11's argparse that the three
command lines use, so their usage, help, and errors read as argparse
writes them. compile's parser takes options that store a value (`-o`,
`-T`), `store_const` options in a mutually exclusive group (the six
stage flags, whose conflict is `argument -S: not allowed with argument
--lex`), a number type on `--origin` (`invalid _number value: 'x'`),
`append` with a `metavar` (`--defsym NAME=VALUE`), and
`parse_known_args`. nm and objdump use options that store true or
append, one positional of one or more values, and the help action.
All three take abbreviations and combined short flags. The usage
brackets the group with `|` between its options and the separators'
spaces taken out. `wrap_text` is `textwrap.wrap` with textwrap's
`wordsep_re`, which ends a word after a hyphen that has two letters (or
a letter, a hyphen, and a letter) before it and a letter after it, or
before an em-dash, and with `_handle_long_word`, which breaks a word
too long for a line after its last hyphen that fits. The widths count
bytes, which is the count of characters for the tools' ASCII help.
`path_str` gives a path as the messages show it.

`compile_command::number` reads `--origin` and the `--defsym` values
with Python's `int` rules for a sign, a prefix, underscores, leading
zeros, and the whitespace around it, in 128 bits. A wider number
throws `argparse::ArgumentTypeError`, which argparse reports as
`argument --origin: the number '...' is too wide`, and the digits and
spaces of scripts other than ASCII are no number here.

golden/cli.txt has a job for each terminal width of 1, 20, 41, 80,
132, and 200 columns, which cover each way the usage and help wrap,
and each job runs the same command lines: the help, each pair of stage
flags apart and run together, a bad `--origin` in each way it can be
rejected, each option without its value, an explicit argument a flag
ignores, the command's own checks, options abbreviated and run
together, arguments that go to the preprocessor, and links with each
spelling of `-Ttext` and `--origin`.

## The IR checks

`passes::ir_check` (src/passes/ir_check.h) holds the checks of the IR
between passes: `check_tac`, `check_asm`, and `check_asm2`, and the
lists of problems behind them, `tac_problems`, `asm_problems`, and
`decimal_region_problems`. It reads the helpers the passes share,
which are `uses_in` (src/passes/optimization/var_visit.h),
`recursion_saves::defs_in`, the TAC CFG's `build_cfg` and
`immediate_dominators`, `optimizer::all_operands_in`,
`decimal_arith::form_problems`, and `rtlib::decimal_mode_helpers`. A
message names an instruction or an operand by its constructor
(`asdl::constructor_name`, the start of its `py_repr`) and an
`IndexedData` by its whole `py_repr`. The SSA test keeps the blocks and
dominators of each control skeleton, at most 512 of them.

The checks are off unless `ir_check::enable()` or an `ir_check::Enabled`
turns them on for the process. `c6502cpp compile` turns them on under
`C6502_CHECK_IR=1`, the tests' compiles and their runs in the
simulator (tests/compile_case.h and tests/sim_case.h) unless a case
turns them off, and the fuzzers' runner (src/fuzz/runner.h) for every
path. A failed check throws `InternalError`, which `c6502cpp compile`
reports as an internal error.

| After | Where |
|---|---|
| `c99_to_tac` (at the driver's start), each TAC pass by its class name, `to_ssa`, and `from_ssa` | `framework::PhaseDriver::apply` (src/passes/optimization/driver.cpp), which the inliner's estimate of each callee runs too |
| `tac_to_asm`, with `Pseudo`s, under `-O` | `optimized_front` (src/passes/optimized_front.cpp) |
| the asm optimizer, with `Pseudo`s | `optimized_front` |
| each sweep of the peephole fixed point | `run_to_fixed_point` (src/passes/peephole_fixedpoint.cpp) |
| the `-O` pipeline, after `place_zp_globals` | `optimized_program` (src/passes/codegen.cpp) |
| `tac_to_asm`, with `Pseudo`s, without `-O` | `unoptimized_stage` (src/passes/codegen_stage.cpp), for the text alone, since the simulator harness's own path doesn't check there |
| the pipeline without `-O`, after `place_zp_globals` | `unoptimized_text` (src/passes/codegen.cpp) |
| `asm_to_asm2`, the decimal flag | `lower_to_asm2` (src/passes/asm_to_asm2.cpp), which lowers the runtime library's helpers at a link too |

tests/test_ir_check.cpp runs the cases of tests/ir_check_cases.h, each
the dump of an input and the message the checks give for it, with the
checks of the decimal regions among them.

## Emission

`passes::lower_to_asm2` (`src/passes/asm_to_asm2.*`) lowers the asm
program to the asm2 IR, and `asm_emit::emit_program` (`src/asm_emit.*`)
writes it as text, running `passes::apply_y_peephole` on its lines. The
work between the region and emission is in a file for each part.
`place_zp_globals` and `link_records` are in `src/passes/zp_globals.*`,
with `hargs_need` and `check_hargs`. `check_shares` is in
`src/passes/slot_sharing.*`, `prune_unused_locals` in
`src/passes/prune_unused_slots.*`, `section_items` in
`src/passes/sections.*`, and the records of the link metadata with
`format_metadata` in `src/passes/zp_link_metadata.*`.
`passes::optimized_text` and `unoptimized_text` (`src/passes/codegen.*`)
run the region and all of these and return the text, and
`optimized_program` runs the region and the steps after it
(`link_records`, `place_zp_globals`, and `check_shares`) for the
simulator's harness.

The HARGS footprints of the runtime helpers are measured on the helpers
built into the program ("The runtime library" below). The link
metadata's records that read the TAC, the ABI, and the symbol table
(`build_metadata`, `changed_param_slots`, the carry functions,
`preferred_symbols`, and the `ext` records of the unoptimized
pipeline) are computed in the driver after the stage, and so is what
`section_items` reads of each top-level name's symbol (`section_info`
in `src/passes/codegen_stage.cpp`). A function that `shared_tails` or
`outline_runs` makes takes its owner's section, since its symbol is a
copy of the owner's.

The messages quote IR values and strings in the form of Python's
`repr` (`src/pyrepr.*`), and the hexadecimal and signed forms of the
text follow Python's format specifications.

## The asm SSA round trip

The passes of the asm optimizer around the register allocation are
each in a file under `src/passes/optimization_asm/`: `to_ssa`
(`ssa_construction.*`), `copy_propagate`, `backward_copy_propagate`,
`byte_dce`, `absorb_zero_load` (`or_zero_absorb.*`), and `from_ssa`
(`ssa_destruction.*`). Each takes one asm function and the static
names (`StaticNames`). These pieces are shared.

- `order_parallel_copies` (`parallel_copies.h`) orders the moves of a
  parallel copy, which `from_ssa` and `tac_to_asm` call, the second for
  the arguments of a call that go in the callee's slots. It counts the
  temporaries it takes in an `int&`.
- `OwnedCfg` (`owned_cfg.h`) is the asm CFG with a vector of
  instructions per block, which SSA construction and destruction edit
  in place. Its `graph` is a `Cfg` whose instruction ranges are unused,
  so the dominator functions of `cfg.h` take it unchanged.
- `excluded_pseudo_names` (`ssa_construction.h`) gives the names every
  pass of the round trip leaves unversioned.
- `decimal_arith.h` has `pseudo_reads`, `pseudo_writes`, `map_reads`,
  `map_writes`, `later_sources`, and `early_write_pairs`.
- `ssa_operands.h` has the two walks over an instruction's operands
  that the passes share, all of them and those read.

The passes keep pairs of a name and a byte in ordered sets, since
their order changes no result. `from_ssa` renames the predecessor
labels of its input's `Phi`s in place.
`tests/test_asm_ssa_round_trip.cpp` holds recorded calls of the round
trip, among them calls on a function with a `DecimalArith`.

## The preprocessor's code

`preprocessor::preprocess(source, argv, filename, host, include_dir)`
(src/preprocessor.h) runs pcpp 1.30, written in C++ in src/pcpp_*,
with c6502's hooks and its flags, and strips the pragmas after it. It
returns the text and what it writes to stderr (pcpp's `<file>:<line>
error:` lines, `#error` and `#warning`, the NOTEs about unknown flags,
and the `--time` report), issues the `_Bool` warnings through
`diagnostics::warn`, and throws a `CompileError` for a
`PreprocessorError` or any other error that escapes pcpp, such as the
IndexError of `#define` alone. A `pcpp::Host` gives it what it reads
from the machine: the rules of paths (Windows or POSIX) and the
current directory, the encoding a header is read in, and the files.
`pcpp::native_host()` is this machine's, and the tests' host holds
only the files a case lists.

- **The lexer** (`pcpp_lexer.*`) tests pcpp's rules in the order of
  PLY's master regular expression, which sets the rule that makes
  the token where several rules match. So `^=` is two tokens, a lone
  `=` at the start of an input is a CPP_XOREQUAL, an unclosed quote or
  comment is punctuation, and a character no rule takes is a `Char`
  token whose type is the character.
- **The tokens** (`pcpp_token.h`) are shared pointers, since pcpp
  copies a token in a way that shares its `expanded_from` list, and
  changes tokens in place where several lists hold them.
- **The text** (`pcpp_text.*`) has `str.splitlines`, `rstrip`,
  `strip`, `split`, and `repr` with Python's Unicode classes, the
  functions of ntpath and posixpath, and the decoding of a header with
  cp1252, UTF-8, Latin-1, or ASCII and universal newlines.
- **pcpp** (`pcpp_preprocessor.*`) has `group_lines`, the macros, the
  `#if` evaluation, `parsegen` with every directive and the
  include-guard heuristic, `include` with its search and pcpp's
  rewriting of paths, and `write`. `parsegen` hands each token to
  `write`'s consumer as it makes it, so a `_Bool` written out before
  an error is warned about.
- **The evaluator** (`pcpp_evaluator.*`) runs PLY's parse loop on the
  tables of `pcpp_evaluator_tables.h`.

A macro that expands inside its own argument is stopped at 300 nested
expansions (`kMaxExpansionDepth`) with a RecursionError.

With `--debug`, the preprocessor writes `pcpp_debug.log` in the current
directory, with a line for each directive, each definition (with the
macro's repr), the end of each conditional, each decision about an
include guard, and each include it skips as already included
(`Preprocessor::debug_print`). The text is encoded in the locale's
encoding (cp1252 on Windows and UTF-8 on Linux), with "\n" written as
"\r\n" on Windows, and a character the encoding lacks raises
UnicodeEncodeError. Each token of a macro's value is written as
`LexToken(type,'value',lineno,lexpos)`, with `lexpos` in code points.
The file is written through `Host::write_debug_log` when the run ends,
whether or not it throws, so a compile of several C files leaves the
last one's log.

pcpp compiles the pattern of `--passthru-includes` and matches it
against the text of an `#include` line's tokens with py_regex
(src/py_regex.h), which has Python 3.11's syntax and semantics. An
invalid pattern gets `re.error` with Python's message, such as
"missing ), unterminated subpattern at position 0", "nothing to
repeat", or "bad escape \q". `c6502cpp compile` doesn't catch it, so
the command ends with the error's class and message. py_regex throws
`Unsupported` for what it doesn't take, which the preprocessor turns
into a NotImplementedError that names the construct. Those are
backreferences, conditionals, `\N{name}`, group names with non-ASCII
characters, a class for which Python warns of a future change (`[[`,
or `--`, `&&`, `~~`, or `||` inside a class), and a possessive repeat
of anything but one character or class. A possessive repeat doesn't
restore its position after an iteration past the minimum fails, as in
Python 3.11.3, so `(x|(?<=a))++` matches the empty string at the start
of "x". `tests/test_py_regex_records.cpp` holds recorded matches and
calls of `preprocess` with `--passthru-includes`.

C has no `\N{name}` escape (C23 §6.4.4.4), and c6502's lexer rejects
such a character constant outside an `#if` as it rejects `'\q'`. So
`call_evaluator` rewrites each character constant before pcpp's
evaluator reads it (`pcpp::expand_escapes_without_names`). The
rewritten constant holds the expansion of the other escapes with each
backslash doubled, so pcpp reads `\N` as two characters and reports
the TypeError of `ord()` for the constant, as it does for `'\q'`. The
evaluator's own `\N{name}` branch, which no compile reaches, throws
`InternalError`.

## The object-file tools

The tools that read and write objects and executables are in
src/binutils/ and src/passes/, with src/argparse.* for the command
lines.

- `binutils::elf` (`elf.h`) holds the `ElfFile`, its sections,
  symbols, relocations, and segments, and `read` and `write`, which
  throw `CompileError("ElfError", ...)` for a damaged file at the
  point of the read. The linker renames and redefines a symbol in
  place so that every relocation of it follows, so the sections and
  symbols are `shared_ptr`s, a symbol names its section by pointer (or
  `shndx` for an undefined or absolute one), and a relocation names
  its symbol by pointer. `read` rejects an object with a relocation
  past the end of its section's bytes.
- `binutils::opcodes` (`opcodes.h`) is the table of the 151 documented
  opcodes, with `decode`, `opcode`, `size`, and `zp_form`.
- `binutils::nm` (`nm.h`) is `c6502cpp nm`, which reads its command
  line as UTF-8 on Windows from the wide command line, and writes the
  listing and the help as bytes with LF, and stderr with LF. Its usage
  and messages name the program `c6502-nm`.
- `binutils::disasm` (`disasm.h`) is the listing in dasm's syntax that
  `objdump -d` and `-D` print. The labels, mapping symbols,
  relocations, and an executable's symbols are `std::map`s by address,
  and the lists in them keep the symbol table's order for the stable
  sorts. `format_hex` writes a negative value as `-` and the digits
  inside the width (a branch to before an object's section is
  `$-07E`), and `ljust` pads by code points. A `SEG`'s name replaces
  each code point outside `[A-Za-z0-9_]` with one `_`.
- `binutils::objdump` (`objdump.h`) is `c6502cpp objdump`, on the same
  argparse, `read_path`, and output conventions as nm. The section
  contents are lowercase hex in groups of four bytes, and the
  alignment is `2**(align.bit_length() - 1)`. A command line that
  selects no output returns 2 with a message of its own. Its usage and
  messages name the program `c6502-objdump`.
- `passes::parse_metadata` (src/passes/zp_link_metadata.h) reads an
  object's `.c6502.link` text, which the assembler and the linker run
  it on. It splits lines as `str.splitlines` does and records at
  Unicode's spaces, reads each number with `py_int::parse`, which is
  Python's `int(text, base)` with its digits of any script, its
  underscores, its `0x` prefix, its messages, and its limit of 4,300
  decimal digits, and throws a ValueError, or the KeyError of a field
  read without a default, for a malformed block.
  tests/test_link_metadata.cpp has a case for each of its ValueError
  messages.
- `binutils::assembler` (`assembler.h`) is the assembler. It holds each
  line as a `std::u32string`, so that positions and lengths count code
  points, uppercases a mnemonic with `pcpp::upper` (`str.upper`, with
  the full mappings of `kToUpperFull`, which make "ß" "SS"), and
  matches its tokens, `EQU`s, labels, and operands by hand. It
  computes with `py_int`'s checked operators, in the 128 bits of
  `asdl::Int`, with floor division and an arithmetic `>>`. A value
  wider than that throws an OverflowError that names the limit, and an
  expression nested past 400 calls a RecursionError (`kMaxDepth`). The
  values c6502 writes take at most 32 bits. tests/test_assembler.cpp
  has a case for each AssemblerError message that a text can reach.
  `c6502cpp compile -c` assembles each unit's text in the process that
  compiles it ("The back end through c6502cpp").

`json::dump` (src/json.h) writes a `json::Value` in the text of
Python's `json.dumps`, with `json::quote` for its strings, which
`registry::json_quote` calls.

`c6502cpp check-binutils <capture dir>...` (src/binutils/checks.h)
checks binutils records, and `check-frozen` runs it on the frozen ones
("The frozen captures"). Every record's JSON makes the trip to C++ and
back, every object and executable a record holds is read and written
again byte for byte, every `elf_read` record's file is read with the
recorded rewrite or error, every `disassemble` record's file is
disassembled with the recorded options and compared line for line,
every `nm` and `objdump` record is run, comparing stdout, stderr, and
the exit status, and every record of a function of the assembler or
the linker is run and compared with its result or error.

### The runtime library

src/rtlib/helpers.cpp builds each helper's `asm_ast` function, with
the builders that several share (`negate_n_inplace`, `copy_n_via_a`,
`shift_wide`, `sdivmod_wide`) and a comment on each that gives its
`HARGS` layout and its algorithm. `rtlib::all_helper_functions` builds
them on the first call, and `rtlib::helper_dump` gives their program in
the dump format, which `c6502cpp helper-dump` writes, so that
cpp/tests/frozen/rtlib_helpers.txt can be written again after a change
made on purpose to a helper. test_rtlib_helpers.cpp compares the file
with `helper_dump()` and checks the helpers' footprints. The call
edges between the helpers are found in the functions' `Call` and
`Jump` instructions, and `rtlib::check_acyclic`, which
`all_helper_functions` runs, throws for helpers that call each other
in a cycle, since a footprint counts the helpers a helper calls.

`passes::helper_footprints` (src/passes/zp_globals.h, beside
`hargs_need`) measures each helper's footprint on the functions.

`passes::needed`, `closure`, `helper_names`, and `library_text`
(src/passes/runtime_library.h) pick the helpers a link takes and write
their text. `library_text` lowers the helpers with `lower_to_asm2` and
writes them with `asm_emit` after the metadata block of
`format_metadata`, and the linker assembles it with the assembler as
`runtime.o`.

### The linker

`passes::link_script` (src/passes/link_script.*) reads a linker script
(`parse_script` and `read_script`), and `passes::link_layout`
(src/passes/link_layout.*) lays the sections out (`lay_out`,
`default_script`, `fall_through`, `tail_jump`, and `startup_lines`). The
layout returns the `Placed` and `OutputSection` of binutils/ld.h. It
builds a `Unit` for each object, with `tail_jump` filling `tails`,
gives `lay_out` a `Lookup` over the names it placed, the absolute
symbols, and the `--defsym`s, and keys the placed sections by
`Placed::section`'s pointer. A `ScriptError` and a `LayoutError` are
`CompileError`s of those types, and `read_script` throws `LinkError`s
itself.

- The script's lexer runs on py_regex, so `\s` and `\d` are Unicode's,
  and a number may be written in another script's digits, which are
  read by their decimal values (`digit_value`). Positions and the 20
  characters `can't read` shows count code points.
- `read_script` reads the file in the locale's encoding
  (`locale_encoding`): "utf-8" under `PYTHONUTF8=1`, the ANSI code page
  on Windows (cp1252 here), and on Linux the locale's codeset, or UTF-8
  for the C and POSIX locales. It decodes with
  `pcpp::decode_text_file`, with universal newlines. The bytes C3 A9
  are one character on Linux and two on Windows, which the tests show
  in a message's repr.
- The script's numbers and the evaluator's values are held in 128
  bits, and a value of more than 125 bits throws `InternalError`, so no
  sum of two values overflows. The layout's addresses and symbols are
  64-bit, and one past that throws `InternalError` too. `$-080` is the
  form of -0x80 (`pyrepr::hex`).
- The file and section patterns match with `fnmatch::fnmatchcase`
  (src/fnmatch.*), whose `translate` gives a regular expression that
  py_regex matches, on the input's name after its last `/` or `\`.
  `section_symbol` makes one `_` of each code point.
- `can't use ...` prints the expression's repr.

tests/test_link_script.cpp and tests/test_link_layout.cpp have a case
for each error of the two modules, with `fnmatchcase` and `translate`
on each of their special characters.

`passes::linker` (src/passes/linker_metadata.*) holds the functions of
the linker that work on the link metadata: `merge`, `carry_conflict`,
`arrivals`, `validate_eligibility`, `synthesize`, `rename_locals`,
`rename_meta`, `merge_zp_objects`, `place_zp_objects`, `choose_layout`,
`runtime_bytes`, `link_shares`, `bind_extern_params`,
`drop_unused_locals`, `init_lines`, `data_lines`, and `regs`.
`merge_shares` and `check_linked_shares` are in
src/passes/slot_sharing.*. The comment at the top of
linker_metadata.cpp gives the order in which `link_objects` calls them.
They reuse the `LinkMetadata` records of src/passes/zp_link_metadata.h,
`ZpLayout` and `SoftStackLayout` of the ABI, `hw_stack_cycles`,
`cycles`, and `call_graph` of src/passes/recursion_saves.h,
`choose_layout` and `RuntimeLayout` for the runtime's block,
`asm_emit::instr_line` for the linker's own lines, and the allocators
(`allocate_zp_slots`, `allocate_function_locals`,
`build_local_slot_symbols`), which run on `synthesize`'s program.

- `rename_locals` takes the objects by reference and renames their
  symbols in place, so that every relocation, which names its symbol by
  pointer, follows the rename. `drop_unused_locals` and
  `bind_extern_params` change their merged metadata and their names in
  place too.
- `merge` returns copies of the units' records. After the merge,
  `link_objects` changes only the merged records (`drop_unused_locals`)
  and reads nothing of the units' `def` records but their `pinned`
  addresses.
- The names `merge` and `merge_shares` sort compare as `std::string`
  does, which for UTF-8 is code-point order, so `B` comes before `a`
  and `é` after `z`. Every map the linker walks is an `OrderedMap` in
  insertion order. A message with a sorted list prints it as a repr
  (`['B', "it's", 'é']`), and the message for calls of externs no unit
  defines has U+2192 (`main → ['puts']`).
- `place_zp_objects` sorts the promoted objects by the double
  `-weight / size` and then by name. The division of two doubles is
  exact only while both are, so a weight or size of 2**53 or more
  throws `InternalError`, and a size of 0 throws ZeroDivisionError.
- `merge_shares` takes the union of the shares with a slot in common.
- `validate_eligibility` rejects a cycle of calls across units, so the
  allocators' cycle error never comes from a link.

tests/test_linker_metadata.cpp has a case for each error of these
functions. It also runs the allocators on `synthesize`'s program of a
function with 4,097 parameter bytes and one with 4,097 local bytes,
with the options `link_objects` gives them under a script, and gets
the `ZpSlotAllocationError` and `ZpLocalAllocationError`.

`binutils::ld` (src/binutils/ld.*) holds `global_definitions`, the
`Resolver`, `relax`, `relocate`, and `executable`, beside the `Placed`
and `OutputSection` of the layout. `passes::linker`
(src/passes/linker_objects.*) holds the functions of the linker that
work on the objects: `runtime_library` (which assembles
`library_text` as `runtime.o`), `object_items`, `item_symbol`,
`without_init`, `unit`, `apply_renames`, `pointer_names`, `reassemble`,
`output_symbols`, `merge_identical`, and `contents`.

- The objects of a link are `ld::Objects`, a vector of names and
  `ElfFile`s. The linker renames and redefines symbols in place, and
  `merge_identical` turns a later copy's symbol into an undefined
  reference to the kept one, so every relocation that names the symbol
  follows it. The placed sections are keyed by the address of their
  `Section` (`PlacedBySection`).
- `output_symbols` returns `OutputSymbol`s, which hold the index of
  the output section, and `executable` gives each symbol that output
  section's ELF section. It sorts each table of the linker's names by
  value with `std::stable_sort`, and names each file by
  `argparse::path_name`, the last part of its path on the platform (a
  drive and `\` count on Windows only).
- `relocate` computes S + A in the 128 bits of `asdl::Int`, and prints
  a value in hex with its sign, so an address of -1 is `$-1`. A
  one-byte write outside the bytes throws `InternalError`.
- The hint for an undefined name, which names `--defsym`, is given
  for the 101 names of runtime helpers that `helper_names` lists.
- `contents` sorts the relocations by offset, type, target, and
  addend.
- `reassemble` rethrows the assembler's `AssemblerError` as a
  `LinkError` and passes every other error through unchanged.

tests/test_ld.cpp and tests/test_linker_objects.cpp have a case for
each error of ld.h and of these functions, and cases of `relax`,
`output_symbols`, `merge_identical`, and `contents` on small objects.

`passes::linker::link_objects` (src/passes/linker.*) is the link, and
`link_files` reads the objects and the script from their paths and
writes the executable. The link runs the functions above in a fixed
order, so it has no logic of its own beyond the order, the tables it
builds between the calls, and the errors of its five raise sites. It
takes the objects as `ElfFile`s with their names, which the caller
reads from their bytes.

- Every table of names the link builds between the calls (the runtime's
  names, the placed slots, the zero-page objects, the spilled slots,
  and the lookups of the layout and the `Resolver`) is an `OrderedMap`,
  and a key assigned again keeps its place. A spilled slot is taken out
  of the placed names and put back at the end with its address in
  `__spill`.
- `merged.zp_objects` lists the objects in the order of a stable sort
  by address. MSVC's `std::stable_sort` can't take an element with a
  128-bit member, so it sorts the positions.
- The functions of the metadata side take addresses as `asdl::Int` and
  binutils/ld.h as 64-bit values. Every address the link computes fits
  in 64 bits, and one that doesn't throws `InternalError`.
- A metadata block that `parse_metadata` rejects with a ValueError is a
  `LinkError` that names the object, and any other error of it passes
  through. So does an `AssemblerError` of the linker's own code and a
  `LayoutError` of the layout.
- `link_files` gives the strerror of a file it can't read
  (`missing.o: No such file or directory`), which it takes from
  `nm::read_path`'s message. When the executable can't be written, it
  throws `InternalError` with a message that says so.

`c6502cpp compile` links in the process that compiles a link's C
inputs. A `--defsym` value past 64 bits is a usage error, which the
command reports before it reads the inputs. `link_objects` takes the
origin as an `asdl::Int`, so an origin past 64 bits gets the link
error of any origin outside $0000-$FFFF. tests/test_linker.cpp has a
case for each error of `link_objects` and `link_files`.

The link of Ali Baba, from the objects' bytes to the executable's,
takes about 75 ms (best of five), of which about 22 go to
`allocate_function_locals`, most of them to the call-graph closures it
builds on sets of names before it places a pool, 16 to parsing the
objects' metadata and listing their items, 10 to `allocate_zp_slots`, 6
to `merge`, 5 to `link_shares`, and 2.5 to `elf::read` and
`elf::write`. Zork's takes about 26 ms and Lode Runner's about 34.

## The TAC interpreter

`tac_sim::Simulator` (`src/tac_sim.*`) runs a TAC program with its
symbol table and type table, on the unoptimized TAC, the optimized
TAC, and the SSA form between the optimizer's passes. A scalar lives
in its frame as an unsigned 64-bit integer of its type's width, and
the arithmetic gives the result of unbounded integers where the
result could differ. A shift by 64 places or more gives 0 (or the
sign, for a signed `>>`), and the signed division and remainder work
on the magnitudes in 128 bits, so `INT64_MIN / -1` wraps. Memory is a
vector of bytes for the addresses below 16 MiB and a map for any
other, both reading 0 where nothing was written. The frames are a list
the interpreter keeps, so a call of the program is no call of C++, and
a recursion of up to `kMaxCallDepth` (100,000) frames runs.

An error comes back as a `SimError` with a class and a message,
`TacSimError` for the interpreter's own and one of `KeyError` (a name
missing from the symbol table, or a label missing from the function),
`ValueError` and `OverflowError` (a floating NaN or infinity converted
to an integer), `AttributeError`, and `UnicodeEncodeError` for the
others a program can reach. tests/test_tac_sim.cpp has a case for each
of the interpreter's errors that hand-built TAC can reach.
tests/test_tac_sim_optimized.cpp runs the interpreter on the TAC
optimizer's output and on a function in SSA form. Each of six programs
gives the instruction it is named for after `optimize_program` and the
result it gave before the optimizer, and a loop's SSA form from
`to_ssa` has a Phi and gives the result of the TAC before it.
tests/test_tac_sim_optimized_source.cpp checks that
`first_changing_pass` names no step for three programs that the TAC
optimizer compiles correctly.

`tac_sim_modes::translate` (`src/tac_sim_modes.h`) runs the front end
and `c99_to_tac` on a source, and `run_plain_and_optimized`,
`first_changing_pass`, and `falls_off_end` run the interpreter on the
result, for the fuzzers (src/fuzz/), the `tacsim` jobs of
`check-golden`, and the tests. `run_plain_and_optimized` gives `main`'s
result on the TAC, and on request on the TAC after `optimize_program`
too. In `first_changing_pass`, the TAC optimizer's driver calls an
observer after every pass and after SSA construction and destruction
(`framework::set_observer`), which runs `main` on the program with the
function at that step and names the first step after which the result
changes, by the class of its pass (`NamedPass::class_name`). With the
IR checks on, the driver also checks the TAC after each pass, as the
fuzzers' runner does. `falls_off_end` appends a call of
`__reduce_fell_off` to each function that returns a value, other than
`main`, after the parser and before identifier resolution, and reports
whether the run reached one.

## The checks

The golden files hold what each command of the corpus gives, and the
frozen captures hold a few recorded calls of each function with their
results, which the C++ checkers run. ctest runs both, as the entries
`check_golden` and `check_frozen` beside `c6502_tests` and `check_asdl`
("The IR classes"), and a run of the C++ tests alone is `ctest -R
c6502_tests`.

### The golden files

The golden files hold the output of each program of the corpus (the
examples, the games' units, the chapters' programs, and seeds 0 to 99
of the `stmts`, `calls`, and `exprs` fuzzers) in each of the modes
`O`, `unopt`, `cO`, `c`, `lex`, `parse`, `resolve`, `resolveO`, `tac`,
`tacO`, and `tacsim`, of the `links` jobs, which compile and link the
three games and link the damaged files and the bad command lines, and
of the `cli` jobs, which run the compiler's help, usage errors, and
spellings of `-Ttext` at six terminal widths. A job's `columns` step
sets the width for the commands after it, which is 80 before one. They
are under `golden/`, which is checked in raw. Each mode has a
manifest, `golden/<mode>.txt`, with a block for each job that lists
its steps, each command line with its exit status, its stdout, its
stderr, and the exception it raised, and the SHA-256 of each file the
job left. The `-S` texts of `O` and `unopt` are files of their own,
`golden/O/examples/sfx_tone.s` for `examples/sfx_tone.c`, so that a
change to one program's text shows in a diff as a diff of that text.
The other modes' texts are kept as their hashes. The fuzz programs'
sources are in `golden/fuzz/`, and the commands compile them from
there. `golden/blobs/` holds the files over 120 bytes that a job
writes before a command. src/golden.h gives the format.

The mode `tacsim` holds the TAC interpreter's results on the corpus.
For each program, `check-golden` runs `main` on the TAC, on the TAC
after the TAC optimizer, and under `fuzz tac-passes`'s observer, with
`tac_sim_modes::run_plain_and_optimized` and `first_changing_pass`.

A command names each file of the repository by its path relative to the
root, as in `examples/zork/main.c`, and the checker runs it with
`<root>/` in front and takes `<root>/` out of what it writes. The
messages then name the files the way the command line does, and the
files are the same on every machine.

```sh
cpp/build/bin/c6502cpp check-golden -j 12
cpp/build/bin/c6502cpp check-golden --manifest O --label examples/sfx_tone.c
cpp/build/bin/c6502cpp check-golden -j 12 --update
```

`c6502cpp check-golden` (src/golden.h) reads the manifests and splits
the jobs among `-j` worker processes, which are c6502cpp started again
with `--worker`, since a job changes the current directory. Each worker
takes every job's steps in an empty directory. It runs each command
line through `compile_command::run`, the code of `c6502cpp compile`,
in the same process. It writes the manifest's lines for what the job
gave and compares them with the manifest's own, and each `-S` text
with its file, and prints a `DIFFER` line for each job that differs,
with the command and the first line that differs. A run takes about 60
seconds with 12 processes in the MSVC build, and about 40 in GCC's
build in WSL.

A change made on purpose that changes an output shows as `DIFFER` lines.
To accept it, run `check-golden --update`, which writes the manifests
and the `-S` texts again from what the compiler gives and removes the
texts that no job names any longer, and review the change with `git
diff golden/` before committing it. A change to a job's commands, or a
new job, is an edit of the manifest by hand, after which `--update`
fills in what the commands give. A new mode requires a step of its own
in src/golden.cpp's `run_job` too, as `tacsim` has.

### The frozen captures

The frozen captures are a few recorded calls of each function that the
C++ checkers check, with each call's arguments, its input program, and
its output. For each function they hold the 50 smallest calls that
changed the result, and of the calls that raised, the smallest for
each form of the error's message, which is its class and its text with
the numbers and the quoted names and lists taken out. A function with
fewer than 50 calls that change the result has its smallest other
calls added, so that every function is checked on something. The
records of one function are in one archive,
`cpp/tests/frozen/<kind>/<function>.xz`, an xz stream with a CRC32
check of the record files with their paths and lengths, and of the
blobs that a binutils record names. No binutils record names an object
by a Windows path, since Linux reads such a path as one file name.
src/frozen.h gives the format.

They hold 10,043 calls of 194 functions (the asm passes and the work
after them through emission, the stage calls of code generation and
of the TAC optimizer, the TAC optimizer's passes, and the front end's
calls) and 2,113 binutils records of 47 kinds with the 1,046 objects
and executables they name, 108 MB raw and 3.2 MB with xz. The largest
are the calls that carry whole symbol tables, such as
`inline_functions` (14.5 MB raw) and `tac_fold_static_const_reads`
(12.8 MB).

```sh
cpp/build/bin/c6502cpp check-frozen
```

`c6502cpp check-frozen` decompresses each archive with XZ Embedded
(cpp/third_party/xz-embedded, src/unxz.h), unpacks the records into a
temporary capture directory of each kind (src/frozen.h), and runs
`check-captures` on the passes' records and `check-binutils` on the
binutils records ("The object-file tools"), so each mismatch and each
count names its function. It takes about 28 seconds in the MSVC build
and 4 in the GCC build. A change made on purpose that changes a
function's result on a frozen call is taken in by writing the record's
output by hand or by dropping the call. The inputs are frozen, so a
change to an earlier pass that would change a later pass's input goes
unseen by the later pass's records, and the golden files are the check
of that.

`c6502cpp check-captures <path>...` reads the records under each path.
It checks that each record's dumps read and write back as the same
bytes, and for each pass in `src/passes/registry.cpp` it runs the pass
on the recorded input and compares the dump of the result with the
recorded output. For a stage call, `src/passes/stage_registry.cpp`
gives the call a signature, the codec of each positional and keyword
argument and of the result, and a runner. `check-captures` reads every
value into its C++ type and writes it back, requires the text of the
record (the input's dump, the `args` line, the `mutated` line, and the
result), runs the call, and compares its result and the arguments it
changed with the record. It reports `<name>: N calls, N round-trip`,
and `M match, 0 differ` after it. `--got <dir>` writes the output of
each pass or stage call that differs from its record to a file named
for the record, for comparing the two or for writing the record again.

- A record of a pass of the TAC optimizer, `tac_<name>`, holds the
  function, the symbols the call read before it wrote them, in the
  table's order, and the SSA names. Its `mutated` line holds the
  symbols read or added after the call, and the SSA names, when either
  changed, and `run_tac_pass` in tac_stage.cpp writes the same line.
- A record whose input is a function (`Function(`) is read as a
  top-level item, and one whose first argument isn't an IR value holds
  its tagged JSON under `input-json`. A registry entry for a function
  whose input isn't an asm program sets `run_text` and the module of
  its dumps (`input_module`, `output_module`).
- A call that raised has an `output-error` section, `{"type": ...,
  "message": ...}`, which `capture::Call` reads as `output_is_error`,
  and `check-captures` writes the same JSON for the error the C++ code
  throws (`stage_checks::error_text`). An `InternalError` is written as
  an `AssertionError`. A call that issued warnings has a `warnings`
  line, the JSON list of `[where, message]` pairs, which a runner
  returns in `StageOutput::warnings`.
- `c99_to_tac` and the type checker change the c99 program they are
  given in place, and their `mutated` line holds the program after the
  call under `input`.

`c6502cpp check-binutils` checks the binutils records ("The
object-file tools"). The repository keeps records of these two kinds
only in the frozen captures. `c6502cpp check-helpers`,
`check-preprocess`, and `check-regex` check records of the helpers'
values, of calls of `preprocess`, and of py_regex's matches, in the
formats of src/helper_checks.h, src/preprocessor_cases.h, and
src/py_regex_cases.h. The repository keeps no records of those three
kinds outside the doctest cases.

## The recorded cases

Many doctest cases hold a recorded call of a function with its result,
the arguments it changed, or the error it raised, and check that the
C++ function gives the same. A case compares the whole result, so a
change made on purpose to a function's output means writing the case's
expected result again. A test of a new function is written by hand.

- `check_record` (`tests/record_case.h`) runs a call in the capture
  format, as `check-captures` does. The case files are
  `test_<module>_calls.cpp`, or `test_<module>_recorded.cpp` beside a
  `_calls.cpp` written by hand.
- `check_translator` (`tests/translator_case.h`) runs one method of a
  `tac_to_asm` `Translator` made with no tables and the default
  options, on the dumps of the arguments, and compares the dump of the
  result, one dump per instruction. `check_translator_session` replays
  several calls on one `Translator` made with a symbol table.
- `check_c99_session` (`tests/c99_session_case.h`) replays the calls of
  a `c99_to_tac` `Translator` on one C++ `Translator` made with the
  recorded symbol table, so that the temporaries and labels are
  numbered on from one call to the next, and checks the symbol table
  after the last.
- `check_rules_case` (`tests/tac_rules_case.h`) runs a `RuleSet` of
  jump-fold rules that the driver doesn't run.
- `check_tokens` (`tests/lexer_case.h`) compares the lines `--lex`
  prints for a source, or its error, with `format_tokens`.
- `check_constant_expression` (`tests/constant_expression_case.h`)
  checks the evaluator's or the validator's value on an expression.
- `check_preprocess_case` (`tests/preprocessor_case.h`) runs
  `preprocess` on a host that holds only the files the case lists, with
  the bytes of `pcpp_debug.log` under `--debug`.
- `tests/stage_case.h`, `tests/call_case.h`, `tests/tac_to_asm_case.h`,
  `tests/sharing_case.h`, and `tests/pass_case.h` run recorded stage
  calls, calls of emission, calls of tac_to_asm, the sharing calls, and
  calls of the asm passes.

`apply_row_address_tables` takes an optional `fixed_saving`, the bytes
each lookup saves in place of the estimate, and its stage call the
keyword `saving`, so that a case can make every table pay. The stage
calls `optimize_tac` and `dispatch_const_pointer_arrays` run without a
symbol table when the record has none.

A digit after an octal escape in a case's literal starts a new literal,
since MSVC warns of it (C4125). test_unit_helpers.cpp calls seven
helpers that the passes keep in an unnamed namespace and that their
headers declare for it: `match_transfer_chain` and
`rewrite_redundant_transfers` (passes/optimization_asm/apply_coloring.h),
`same_index_apart` (passes/redundant_load.h), `split_entry_stubs`
(passes/prologue_synthesis.h), `instr_writes_hwregs`
(passes/optimization_asm/regalloc.h), and `unop_atoms` and
`shift_loop` (tac_to_asm_translator.h).
test_if_character_constants_rewriting.cpp calls
`preprocessor::without_named_escapes`, which preprocessor.h declares
for it. test_bin_to_bcd_front_end.cpp runs `passes::front_end` without
the preprocessor, on sources that declare the `<stdint.h>` types they
use with the header's typedefs.

## The tests of whole compiles

The tests that compile a program and check its text, its error, or its
command line, and those that run `main` in the TAC interpreter, are
doctest cases written by hand. The cases of a topic are in
`tests/test_<topic>.cpp`, or `tests/test_<topic>_source.cpp` beside
another file of that name, and each case's name starts with
`<topic>:`, so that `c6502_tests -tc="<topic>:*"` runs one topic's.

They share the library in tests/compile_case.h, which runs the
compiler in process.

- `compile` runs a source to one of the stages (`--lex`, `--parse`,
  `--resolve`, `--tac`, `-S`), with `-O`, inlining, link metadata, the
  preprocessor's arguments, and a file name, through the functions
  `c6502cpp compile` calls (`passes::front_end`, `passes::codegen`,
  `passes::run_text_stage`), and returns the text, what the
  preprocessor wrote to stderr, the warnings, and the error's class and
  message. The IR checks are on unless a case turns them off.
  `run_source`, `codegen`, and `compile_error` throw when the result
  differs from the case's expected result.
- `is_a` gives the hierarchy of the errors' classes by name, so that an
  error of a subclass of the expected class passes a case's check.
- `tac_program` returns the TAC that `--tac` prints, and `tac_main` /
  `run_program` what `main` returns in the TAC interpreter, through
  `tac_sim_modes::translate`.
- `compile_main`, `nm_main`, and `objdump_main` run the three command
  lines in process with a given stdin, and `TempDir` and `ChangeDir`
  give them a directory.
- `compile_object`, `link` (with the `--defsym` pairs of the
  simulator's helpers, `sim::defsym_args`), `linked_text`, `listing`,
  and `symbols` compile, link, and read objects and executables.
  `linked_text` reads the executable with `c6502cpp objdump -D
  --no-show-raw-insn --no-addresses` and `--link-metadata`.
- `function_body` returns one function's lines of the `-S` text.
- tests/sim_case.h's `build_sim` compiles a source and loads it in the
  simulator ("The simulator's harness"), and `run_c_program` and
  `build_linked_sim` are the harness's.

The cases that run the simulator are in `tests/test_<topic>_sim.cpp`,
or in `tests/test_<topic>.cpp` for a topic whose name ends in `_sim`.
A slow test is split into shards, one case per shard, named `shard:
<name>`. CMakeLists.txt reads those names from the test files when
CMake runs and gives each shard a ctest entry of its own, and the
`c6502_tests` entry runs every other case, so `ctest -j` spreads the
slow runs over the cores. CMake has to run again after a shard is
added. Where a case's expected values come from the BCD arithmetic or
the bit-precise types, which the compiler folds constants with, the
values are frozen, as constants in the case or in tests/frozen/sim/,
so that a bug in the compiler's arithmetic can't also change the
expected value. Where a case generates its programs, it writes them
with py_random on fixed seeds and checks a CRC-32 of the sources.

The tests find the checkout through `C6502_SOURCE_ROOT`, which
CMakeLists.txt defines. src/py_random.h is CPython 3.11's
`random.Random`, and tests/test_py_random.cpp checks it against
CPython's results, which tests/frozen/py_random.txt holds. Nothing in
the repository writes that file.

## The simulator's CPU

src/sim/cpu.h is the 6502 that the simulator runs on. It executes each
instruction as py65 1.2.0's `MPU` does, py65's departures from the
NMOS 6502 included, because the simulator's expected values and cycle
counts were all taken on py65. A step reads and writes memory in
py65's order, so `set_io`'s callbacks on an address range are called
for a read-modify-write's read before its write. `run` checks the
cycles, an instruction count, the trap table, and BRK before each
instruction, and then calls `before_instruction`, which the game
machines' decoding of each instruction's soft-switch access can use.

cpp/tests/frozen/cpu/vectors.txt holds 2,971 single steps of py65 from
random states, with the cases of each addressing mode forced (a page
crossed and not, an index that wraps in page 0, a pointer at $FF,
branches taken across a page, the stack pointer at each end, and the
instruction at the end of memory). Each gives the bytes read before
written, every read address in order, the state and cycles after, and
every write. decimal.txt holds a CRC-32 of the A and P that ADC and
SBC give in decimal mode for each operand, per accumulator and carry.
test_cpu.cpp runs the CPU on all of them. Nothing in the repository
writes the two files, and they are the reference for py65's behavior.
`cpu_run::digest` (src/sim/cpu_run.h) is a digest of the CPU's state,
which `game-run` writes for each event.

## The simulator's harness

src/sim/harness.h and src/sim/runtime.h are the simulator that the
tests run programs on.

- `build_sim` assembles a finished asm program at $0800 with
  src/sim/assembler.h's `assemble`, which lays every function and
  static down in source order, with the runtime for the layout that
  the program's SSP, FP, HARGS, and DPTR give. `build_linked_sim`
  loads an executable at its segments' load addresses instead, and
  checks that the helpers it gives absolute addresses are at the
  runtime's.
- The runtime is the boot stub at $0600 (`LDA #$FF; STA SSP; LDA #$7F;
  STA SSP+1; [JSR __zp_init;] JSR main; BRK`), the helpers with 6502
  code assembled at $E000 from src/rtlib/helpers.h, `icall` (`JMP
  (DPTR)`) after them, and a trap address for each helper with no 6502
  code, 16 bytes apart from the next multiple of 16. The addresses are
  the same for every layout, and `defsym_args` gives them as `--defsym`
  arguments.
- `Simulation::run` runs the CPU from the boot stub until the byte at
  PC is $00 or the cycles reach the limit (10,000,000 by default). A
  run that reaches the limit throws `CycleLimitError`, because the
  registers then hold whatever the program's loop left in them, unless
  the caller passes `AtLimit::kReturn`, as the fuzzers' runner and the
  tests of a program that waits forever do. A trap runs its hook on
  memory and returns as RTS does, in no cycles. `SimResult` holds the
  registers, the cycles, memory, and `timed_out`, and its accessors read a return of one or two bytes
  from A and X and one of four or eight bytes from the program's HARGS.
- The hooks (the 64-bit helpers, the conversions, `fadd` to `ddiv`,
  and the orderings) compute with src/fp_arith.h, as the TAC
  interpreter and constant folding do. A division by zero of a 64-bit
  helper fails with a `RuntimeError`, and a conversion of a NaN or an
  infinity to an integer with the TAC interpreter's `ValueError` or
  `OverflowError`, each as a `HookError` that carries the class's name.

## The games' machines

src/sim/apple2.h, lode_runner.h, ali_baba.h, and disk2.h are the
stand-in Apple IIs that Zork's interpreter, Lode Runner, and Ali Baba
run on. Each runs its own loop over `Cpu::step` and decodes each
instruction's soft-switch access before it runs
(`game::soft_switch_access`). The CPU's read and write callbacks would
also be called for accesses such as `JMP ($C0xx)`, which the decoding
leaves out. src/sim/games.h holds the scripts the games are played
with and the setups the tests play them in.
cpp/tests/test_zork_interpreter_sim.cpp, test_lode_runner_sim.cpp, and
test_ali_baba_sim.cpp play them, and they run only where ZORK_DSK,
LODE_RUNNER_DIR, and ALI_BABA_DIR name the games' files (doctest
reports them as skipped otherwise). test_disk2.cpp runs everywhere.

`c6502cpp game-run GAME SCRIPT` plays one script on the original, or
with `--exe` on a linked C program, and writes each event with its PC,
its cycle count, and a CRC-32 of the CPU's registers and cycles, then
the machine's state at the end (src/sim/game_run.h). With
`--steps-after <event> --steps <n>` it also writes a line for each of
the n instructions after an event. `c6502cpp game-run ali_baba
coverage` lists the original's routines that the scripts reach.

## The fuzzers

src/fuzz/ holds the fuzzers, and `c6502cpp fuzz` runs them
(src/fuzz/command.h, and fuzz/README.md for how to use them).

- exprs.h, calls.h, and stmts.h are the generators, and
  bit_precise_types.h the rules of the bit-precise types that exprs
  and stmts model. They draw from src/py_random.h, so a seed gives the
  same program on every machine, and compute with `asdl::Int`. A
  product of two 64-bit values is taken modulo 2^128 (`wrapping_mul`),
  which keeps its low 64 bits, the bits an unsigned result keeps. A
  signed one fits in 128 bits. stmts's interpreter throws
  `UndefinedBehavior`, `PastStepLimit`, `Returned`, `Broke`, and
  `Continued`, and counts the arms that `type_of` evaluates for their
  type among its steps. cpp/tests/test_fuzz_generators.cpp checks the
  generators against the programs of golden/fuzz/.
- runner.h runs a program on the three paths in process: the TAC
  interpreter through tac_sim_modes.h, and the simulator through
  src/sim/source_sim.h, which the test library's `build_sim` calls too.
  An error result names a `CompileError` by its type, an
  `InternalError` as `InternalError`, an assembler error as
  `AssemblerError`, a hook's by its class, and the CPU's error, such as
  its word read at $FFFF, as `CpuError`.
- reduce.h is the reducer, with its regex written as a matcher of its
  own, since each repeat in it is followed by a character the repeat
  can't take. yarpgen.h runs YARPGen through src/processes.h and
  merges its three files.
- command.h is the command line. `-j` starts a process per seed
  (`fuzz worker`), each of which writes a record of its seed to a file
  that the parent reads in seed order, since the switch of the IR
  checks, the TAC optimizer's observer, and the caches in ir_check.cpp
  and fnmatch.cpp are globals.

cpp/tests/test_fuzz.cpp holds the tests of the runner, the reducer,
and the other tools of the fuzzers.
