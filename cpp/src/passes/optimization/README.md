# The TAC optimizer

This directory holds the TAC-level optimizer, which runs under `-O`
after `c99_to_tac` and before `tac_to_asm`. It rewrites whole values,
such as an `int` or a pointer, while arithmetic and control flow are
still easy to recognize, and it hands `tac_to_asm` non-SSA TAC. The
asm-level SSA round trip that runs after `tac_to_asm` is described in
[../optimization_asm/README.md](../optimization_asm/README.md), and
the AST-level unroller that runs before identifier resolution in
[../optimization_ast/README.md](../optimization_ast/README.md).

[docs/optimizations/README.md](../../../../docs/optimizations/README.md)
describes how `-O` is organized, with diagrams, and lists every
optimization in pipeline order, the peepholes included. Each
optimization pass in this directory has a document there, which gives its rationale, an
example captured from a compile, the conditions under which it
applies, and what it leaves alone. A pass's document is named after
its header, so `cse.h` is described in
[docs/optimizations/cse.md](../../../../docs/optimizations/cse.md).
This file describes what each file holds and how the passes are put
together.

## The driver's names

The driver's table (`make_driver` in optimizer.cpp, which `tac_driver`
returns) gives each pass a name, the function that runs it, and a
class name (`class_name`, which the IR check's messages give), such
as `ConstantFold`. The roster below gives the function and that class
name. The phases it names (PreSsaPass, PreFixedpointPass,
FixedpointPass, PostFixedpointPass, PostDestructionPass,
PostDestructionFixedpointPass) are the driver's lists (`pre_ssa`,
`pre_fixedpoint`, `fixedpoint`, `post_fixedpoint`, `post_destruction`,
`post_destruction_fixedpoint`). The bases it names (WindowPass,
DefUsePass, SinkPass, OperandRewritePass, RuleSet) are the loops of
framework.h that a pass runs on (`run_window`, `run_def_use`,
`run_sink`, `run_operand_rewrite`, `run_rules`), and a "raw" pass
walks the function itself. The frozen captures record a pass's name
as `tac_<name>`.

## Module roster

### Infrastructure

- `framework.h` — the context every pass takes (`PassContext`) and the
  loops most passes are built on: the window scan of `WindowPass` and
  `RuleSet` (`run_window`, `run_rules`), the SSA def-use walk of
  `DefUsePass` (`run_def_use`), the move of `SinkPass` (`run_sink`),
  and the operand walk of `OperandRewritePass` (`run_operand_rewrite`).
  A loop takes the matching and the rewrite as one function, which
  tests the instruction's kind and fields directly, and a `RuleSet`'s
  rules become one function that tries them in order. It also has
  `single_use` and `observable_names`, the names that can be read
  without a Var use in the function (the statics it names and the
  names a `GetAddress` takes the address of).
- `driver.h` — `PhaseDriver`, which runs a function through its six
  lists of passes, with SSA construction and destruction between them
  and two fixed points. Each fixed point stops after a sweep that
  changes nothing, or after `fixedpoint_cap` (256) sweeps.
- `optimizer.h` — `optimize_function` / `optimize_program`.
  `tac_driver` returns the `PhaseDriver` that `make_driver` builds with
  the passes, and `optimize_function` calls its `apply` per function.
- `tac_stage.h` — `signatures`, the stage calls of the TAC optimizer
  (one per pass, `tac_<name>`, plus `tac_to_ssa` and `tac_from_ssa`)
  and of the program-level TAC passes, which `c6502cpp check-frozen`
  replays against the captures in cpp/tests/frozen.
- `cfg.h` — control-flow graph helpers (basic-block construction,
  dominator tree, natural-loops detection).
- `interference.h` — the interference graph type (`InterferenceNode`,
  `InterferenceGraph`), which the asm optimizer's `build_interference`
  fills. No TAC pass builds one.
- `pool.h` — `Range`, the addresses the zero-page allocators draw from
  (their `window` and `fallback`), and `Pool`, the bytes from `start`
  to $FF split into a caller-saved half and a callee-saved half
  (`caller_saved`, `callee_saved`).
- `register_allocation.h` — `Coloring`, the result of the asm-level
  register allocation, and `blocked_bytes` / `find_fit`, which the asm
  regalloc and the asm optimizer's driver use to find free bytes.
  `address_taken_zp.h`, `local_slot_names.h`, and the stage codecs
  (`tagged_json.h`) read a `Coloring` too.
- `ssa_construction.h` — `to_ssa`. SSA construction (Cytron 1991).
  A Phi argument from a path on which no definition reaches is a 0 of
  the variable's type, since the local's value there is indeterminate.
- `ssa_destruction.h` — `from_ssa`. Parallel-copy ordering by
  topological sort fixes the "lost copy" problem, and a cycle is broken
  with a fresh `.<funcname>@cycle_tmp@N`.
- `var_visit.h` — utility for visiting and rewriting TAC operands. It's
  the one home of `uses_in` / `defs_in` (the Var read and write
  operands of an instruction) and `count_uses(instrs)` (a count of each
  USE-position Var name, built on `uses_in`). Passes that need
  use-counts or def/use enumeration call these.
- `value_range.h` — `max_value(val, def_of, symbols, ssa_dsts)`:
  the largest value an operand can hold when it can't be negative,
  from its type (an unsigned type's largest value) and, for an SSA
  name, from its definition (an extend, a copy, `&`, `|`, `^`, `+`,
  `*`, `<<` that doesn't wrap, `>>`, `/`, `%`, a `Phi`), walking back
  at most 12 definitions. `narrow_byte_range` and strength reduction
  use it.
- `extend_add_chain.h` — the recognizer core that the three
  addressing-mode recognizers share. `recognize_extend_add_chain(addr_var,
  env, ctx)` walks back `%addr → Binary(Add, base, %ext) → %ext :=
  ZeroExtend(idx)`, applying the gates all three share (symbols
  present, `%addr` and `%ext` SSA-renamed, `%addr` single-use, a 1-byte
  `idx`). A SignExtend index doesn't fold, since X and Y are unsigned
  and `p[-1]` would address `p + 255`. The walk looks through a few
  `Copy`s to the extend (an `int` to `unsigned` cast is a Copy that
  copy propagation keeps). A multi-use `%ext`, as CSE leaves when
  subscripts share an index, still folds, and the chain's
  `drop_defs()` leaves its def for the other uses. It also has
  `is_1_byte_var`, `is_1_byte_val`, and `all_dsts`. Each recognizer
  post-checks `base`'s kind (a Constant for absolute,X, a pointer Var
  for (zp),Y) and emits its node.

### Before SSA construction

- `loop_rotate.h` — `rotate_signed_countdown_loops`
  (`RotateSignedCountdownLoops`, PreSsaPass, one-shot). It turns the
  `for (i = N; i >= 0; i--)` shape `c99_to_tac` writes, with its test
  at the top, into a test at the bottom, which saves one unconditional
  jump per iteration. It runs before SSA because the rewrite is
  structural. There are no Phis yet, so only the def/use chain of the
  loop's one counter has to be fixed up, and `to_ssa` builds the Phis
  afterward. The constant init must be written after the last label
  before the loop, so it reaches the loop on every path, and the
  counter's address must never be taken. The test may only compute `%`
  temporaries (`computes_temporary`), since the rotated loop skips the
  first test, and `i-- >= 0` or `(n++, i) >= 0` would lose a write.
- `noreturn_call.h` — `noreturn_calls` (`NoreturnCalls`, PreSsaPass).
  After a `FunctionCall` to a function with `FunAttr.noreturn` (from
  `[[noreturn]]` on any declaration), a `Ret(val=None)` replaces the
  instructions up to the next label, so values read after the `if`
  around the call needn't survive it. The `Ret` has no value in any
  function, so `JSR f; RTS` becomes `JMP f`. The call graph reads
  `FunctionCall.noreturn`, which `c99_to_tac` sets from the same
  attribute, and leaves out such a call when it has no arguments
  (`../call_edges.h`). Every pass that rebuilds a `FunctionCall`
  copies the flag, as it does `hw_stack_save`.

### Right after SSA construction

- `static_const_fold.h` — `fold_static_const_reads`
  (`FoldStaticConstReads`, PreFixedpointPass wrapping an internal
  `OperandRewritePass`). One-shot, after SSA construction. It replaces
  every read of a `static const` scalar with its value.

### The fixed point

These run in this order in each sweep of the fixed point.

- `constant_folding.h` — `constant_fold` (`ConstantFold`, WindowPass).
  It folds a Unary, Binary, comparison, cast, conditional jump with a
  constant condition (including a `JumpIfCmp` of two constants), and a
  Phi whose arguments agree, wrapping at the operand's declared width.
  The const-array-subscript fold (`fold_indexed_load`) is part of this
  pass, and so is the read of a table that `apply_split_tables` laid
  out by planes (`fold_plane_load`). A packed BCD `Binary(BcdAdd |
  BcdSubtract)` of two constants folds at its dst's width with
  `builtin_functions.bcd_add` / `bcd_sub` (`fold_bcd`). Every other
  pass treats those two ops as an opaque pure binary operation.
  A Binary of an integer or pointer variable and the constant that
  leaves it unchanged (`x + 0`, `x * 1`, `x & ~0`, and the rest), whose
  dst has the variable's width, becomes a Copy of the variable
  (`fold_identity`).
- `distribute_constant.h` — `DistributeConstant` (raw
  FixedpointPass, right after `ConstantFold`). `(x ± c) * k`, with
  the sum single-use and `x` an SSA `ZeroExtend` of a byte, becomes
  `x * k ± c * k` (a negative product subtracted, so its top byte is
  `SBC #0`, which `carry_inc` makes `BCS; DEC`). The product of one
  significant byte shifts in A or is an 8-by-8 loop. `&p->options[n -
  1]` with 9-byte options is `n * 9 - 9`.
- `phi_constant_fold.h` — `FoldIntoConstantPhi` (raw
  FixedpointPass, after `DistributeConstant`). A `Phi` of integer
  constants whose SSA dst has one reader, a `Unary`, a `Binary` with
  a constant other operand, or a `Truncate` that `constant_folding.fold`
  folds for every argument, takes the reader's operation in its
  arguments. The Phi defines the reader's dst (an SSA name) and the
  reader goes, or the Phi defines a new temporary that the reader
  becomes a copy of. An extend isn't taken, since a byte Phi of 0 and 1
  is what `rotate_in` looks for. `B = (flag ? 3 : 2) + 1` loads 4 or 3.
- `strength_reduction.h` — `reduce_strength` (one `RuleSet` of three
  rules, for `Multiply`, `Divide`, and `Modulo`, which match disjoint
  operators, so the pass tries the one that matches).
  `Multiply(x, 2^k)` → `LeftShift`, unsigned `Divide(x, 2^k)` →
  `RightShift`, unsigned `Modulo(x, 2^k)` → `BitwiseAnd`.
  `Multiply(x, 2^a ± 2^b)` → two `LeftShift`s and an `Add` /
  `Subtract` through fresh temps `<dst>.sr0` / `<dst>.sr1`
  (registered in the symbol table and `ctx.ssa_dsts`), made only
  when `inline_shift_ok` (`../shift_cost.h`) gives every shift as
  inline at the dst's width, so `mul*` is never traded for an `asl*`
  call. A byte `Multiply` by a constant of three signed powers of two
  (69 = 64 + 4 + 1) becomes three shifts and two adds
  (`three_term_byte_multiply`). A signed Divide or Modulo is skipped,
  since C99's truncation differs from an arithmetic shift, unless
  `value_range.max_value` shows the dividend can't be negative, which
  makes `(space + 1) / 2` on a byte a shift. Each rule's rewrite is
  computational (log2 or mask construction).
- **Jump-fold family** (`cmp_zero_jump_fold.h`, `and_zero_jump_fold.h`,
  `lnot_jump_fold.h`, `nonnegative_compare.h`) — rules of one `RuleSet`
  (`JumpFoldRule` in `fold_producer_jumps.h`: `kCmpZero`,
  `kNarrowValueCompare`, `kNarrowJumpCompare`, `kAndZero`, `kLnot`,
  `kLnotOfZeroOrOne`, and `kNonnegativeCompare`, in that order) that
  share the window of a producer and the jump after it and the
  `single_use` gate (framework.h). Each module has a function per
  rule, `<rule>_at`, which tries the rule at one position.
  `run_jump_fold_rules` runs any of the rules as one sweep, and
  `fold_producer_jumps` runs all seven as a single merged `RuleSet` in
  the fixed point. The AND rule also takes a wide operand whose mask
  falls in one byte `k` (`x & 0x8000`), testing byte `k` through new
  `>> 8k` and `Truncate` temporaries (`try_wide_byte`).
  - `fold_cmp_zero_jump_at` (`kCmpZero`) fuses `Binary(cmp, ...);
    JumpIf*` into direct conditional jumps. `== 0` / `!= 0` traces
    through ZeroExtend and SignExtend, and the ordering ops emit
    `JumpIfCmp(op, src1, src2)` for the per-byte compare-chain
    lowering. Operand narrowing through ZeroExtend folds `(uint8_t)i <
    105` to the three instructions `LDA / CMP / BCS`, and operand
    narrowing through SignExtend, against another sign-extended byte or
    a constant from -128 to 127, compares signed bytes. Every narrowing
    reads the extend's source at the compare, so
    `extend_source_unchanged` requires an
    SSA-renamed source, or else no label, jump, store, call, or write to
    the source between the extend and the compare. `kAndZero` uses the
    same check.
  - `narrow_value_compare_at` (`kNarrowValueCompare`, same module,
    right after `kCmpZero` in the rule set). A comparison whose result
    isn't a jump's condition gets the same operand narrowing, into the
    same dst, so `return x < 10;` on a `uint8_t x` is a 1-byte compare.
  - `narrow_jump_compare_at` (`kNarrowJumpCompare`, same module, after
    it). A `JumpIfCmp` whose operand reached a `ZeroExtend` only after
    the fold, through a `Copy` that copy propagation removed later (`i
    < 40U` converts the promoted `int` to `unsigned`), narrows the same
    way, for an SSA-renamed extend source. Every narrowing looks
    through such a `Copy` to the extend behind it, since copy
    propagation keeps one that changes the signedness while the extend
    has other readers (`i < sizeof a`, with `sizeof` an `unsigned
    int`). The operand and each copy's source must be SSA names, since
    a global's one definition in the function may come after its read.
  - `fold_narrow_and_jump_at` (`kAndZero`) folds `(ZeroExtend(uchar);
    BitwiseAnd(_, 0x80); JumpIf*)` to `JumpIfMasked` when the operand
    narrows to 1 byte, which the asm lowering makes a direct `LDA` and
    `BPL` / `BMI` in place of an 8-bit AND and a 16-bit Z test.
  - `fold_lnot_jump_at` (`kLnot`) folds `Unary(LogicalNot, src, %t);
    JumpIf{True,False}(%t, target)` to a sense-flipped direct JumpIf
    when %t is single-use.
  - `lnot_of_zero_or_one_at` (`kLnotOfZeroOrOne`, same module, right
    after `kLnot`). A `!` that no jump tests, of a value that is 0 or 1
    (an object that `LocalAttr` / `StaticAttr.was_bool` marks as a
    `bool`, or an SSA name from a comparison, a `!`, or an extend or
    copy of one), is `x ^ 1` at x's width, then extended or truncated
    to the result's, so `A = !flag` is `LDA flag; EOR #$01; STA A`.
  - `nonnegative_compare_at` (`kNonnegativeCompare`,
    `nonnegative_compare.h`, last in the rule set). A signed ordering
    `JumpIfCmp` or comparison of two values `value_range.max_value`
    bounds (neither can be negative), each a signed integer of 2 bytes
    or more and no constant 0, is done unsigned. A constant becomes the
    unsigned constant of its width, or the first Var is copied into a
    new unsigned temporary, a copy that copy propagation keeps. `row +
    1 < WNDBTM` on bytes loses its overflow test.
- `dead_loop_elimination.h` — `eliminate_dead_loops`
  (`EliminateDeadLoops`, raw FixedpointPass, with CFG-shaped back-edge
  detection). It finds natural loops (back edges via
  `cfg.natural_loops()`) whose body has no call, store, `Ret`, or
  volatile load and whose every SSA def is loop-local. When the gates
  pass, it rewrites the header to `[Label, Jump(exit)]` so that UCE
  prunes the now-unreachable body on the next sweep. The gate of a
  single exit edge keeps the retagging of Phi arguments at the exit
  unambiguous. It collapses nested empty loops like `do { while(--y);
  } while(--d);` to nothing. A loop marked `[[c6502::keep]]`
  (`c99_to_tac::kKeepLoopMark` in a label of its body) and a loop over
  a `volatile` counter, whose writes aren't SSA defs, are kept.
- `jump_thread.h` — `ThreadConstantJumps` (raw FixedpointPass, right
  before UCE). It looks at a block made of its label, a `Phi` whose
  SSA result only a `JumpIfTrue` / `JumpIfFalse` right after it reads,
  and that jump. An edge whose `Phi` argument is an integer constant
  goes to the successor the constant picks (the predecessor's jump is
  retargeted, or a `Jump` added after its fall-through). An empty
  predecessor, or one that only jumps to the block, reached only by
  jumps, has those jumps retargeted instead, which is what `&&` and
  `||` leave. Each `Phi` at the successor that took a value from the
  block takes it from the new predecessor. Nothing changes when the
  predecessor already has an edge to the successor, or the new edge
  would enter a loop's body past its header. An inlined `return
  false;` that the caller tests then doesn't load 0 and branch on it.
- `unreachable_code_elimination.h` — `EliminateUnreachableCode` (raw
  FixedpointPass, a forward DFS from ENTRY). It prunes dead Phi args,
  folds singleton Phis to Copies, and drops useless jumps and labels.
- `cse.h` — `eliminate_common_subexpressions`
  (`EliminateCommonSubexpressions`, raw FixedpointPass, a walk of the
  dominator tree). It replaces a repeated pure computation (`Binary`,
  `Unary`, extends, `Truncate` on SSA operands) by a Copy from the
  first one whose block dominates it. A repeated non-volatile load is
  replaced only along a chain of single-predecessor blocks with no
  store, call, volatile access, or write to a non-SSA name in between.
  Keys include the dst type and the whole constant node (the FP
  constants keep their value in `bits`), except a constant shift count,
  which is keyed by its value alone, so `i << (uchar)1` from strength
  reduction matches C's `i << 1`. An `IndexedLoad`'s key includes its
  `plane`.
- `licm.h` — `hoist_loop_invariants` (`HoistLoopInvariants`, raw
  FixedpointPass). It moves a loop-invariant extend or `Truncate` to
  the loop's preheader, and a loop-invariant `Binary` or `Unary` that
  costs a helper call or a loop. A 2-byte one moves too, unless it is
  an address plus a constant or the loop makes a call. Any other
  operation, and a `GetAddress`, moves only with a moved reader.
  `hoist_loop_invariants_of`, for a pass that runs after LICM, applies
  the same rules to only the instructions that define the names it's
  given. A named instruction that moves only with a moved reader stays
  unless the reader is named too.
- `page_loops.h` — `make_page_loops` (`PageLoops`, raw
  FixedpointPass, right before `reduce_induction_strength`). A counted
  loop over a 16-bit counter from 0 by 1 (`counted`) becomes a loop
  over 256-byte pages. A constant trip count up to 256 gives a byte
  counter `j` whose extend replaces the old one (`one_page`). A larger
  or variable count, when each value computed from the counter leads
  to an address that `Form` gives as an invariant base plus the
  counter, read by 1-byte loads and stores, gives a pointer for each base that steps
  by 256 once a page, with the partial page first (`page_loop`).
  Before either, two nested counted loops whose every address is a base
  plus `W * y + x`, for an inner loop of W passes, become one loop of
  `H * W` passes (`merge_nest`), which takes a 16-bit counter when it
  makes more than 255. Header Phis that only other such Phis read are
  dropped first (`without_dead_phis`), since dead-store elimination
  removes them only later in the round.
- `induction.h` — `reduce_induction_strength`
  (`ReduceInductionStrength`, raw FixedpointPass). It finds the 16-bit
  values a loop computes as `scale * i + base` from a counter `i` that
  steps by a constant, gives each a Phi of its own that starts at the
  value for the counter's first value and adds `scale * step` on each
  pass, and turns the old computation into a copy of the Phi, or the
  Phi plus a constant from 0 to 255.
- `copy_propagation.h` — `copy_propagate` (`CopyPropagate`, raw
  FixedpointPass, a CFG-shaped forward dataflow). It's SSA-aware, and
  replaces every use of a Copy's dst with its src, through chains too.
  A Copy whose src and dst differ in signedness is the lowering of a
  same-width cast like `(unsigned)s`, and isn't propagated (a Constant
  src is propagated retagged to the dst's variant), because `/`, `%`,
  `>>`, and ordering compares take their signedness from the operand.
- `dead_store_elimination.h` — `EliminateDeadStores` (raw
  FixedpointPass, an SSA-aware liveness over the whole def-use graph).
  It drops pure defs with no reads. A call stays for its side effects,
  and loses its unused dst.
- `read_stored_global.h` — `read_stored_globals`
  (`ReadStoredGlobals`, FixedpointPass, right before
  `FoldCopiesInFixedpoint`). It matches `Binary(..., T); Copy(T, G)`
  with `T` an SSA name and `G` a non-volatile global of the same type,
  and one more read of `T` later in the block (not in a `Phi`, an
  extend, or a `Truncate`, and only as the pointer of a load or store
  through one), with no write of `G`, pointer store, or call between.
  The read then reads `G`, and copy folding then makes the `Binary`
  write `G`. `*++P` on a zero-page `P` is `INC P; BNE; INC P+1; LDA
  (P),Y`.
- `copy_folding.h` — `fold_copies_in_fixedpoint` /
  `fold_copies_post_destruction` (`FoldCopiesInFixedpoint` /
  `FoldCopiesPostDestruction`). They make the instruction that writes
  a single-use temporary write the destination of the `Copy` right
  after it. Both run the fusion as a WindowPass of two instructions
  (`run_window`). The temporary must not be in `observable_names`
  (framework.h). The fusion is made only when the two instructions are adjacent,
  and allowing instructions between them would take an aliasing and
  liveness check that hasn't been written, since no program has needed
  it yet.
- `reassoc_const.h` — `reassoc_constants` (`ReassocConstants`,
  DefUsePass). It rewrites `(v + C2) + C1` as `v + (C1 + C2)`.
- `reassoc_offset.h` — `reassoc_offset_constant`
  (`ReassocOffsetConstant`, raw FixedpointPass). `p + (x + k)` →
  `(p + x) + k` when the offset has one use and every operand has the
  same width, so `dict[n + 1]`, `dict[n + 2]`, ... share `dict + n`
  (CSE) and each `+ k` becomes `LDY #k`. A Constant `p` is left to
  `reassoc_constants`.
- `direct_member_access.h` — `direct_member_access`
  (`DirectMemberAccess`, raw FixedpointPass). A `Load` / `Store` (or
  `IndirectIndexed*` with a constant index) through `GetAddress(obj)`
  plus a constant `k` becomes `IndexedLoad` / `IndexedSymbolStore` of
  `obj` at index `k`, which `tac_to_asm` lowers to `LDA g+k` / `STA
  g+k`, or to the local's own byte. This applies to statics and to
  automatic structs, unions, and arrays that aren't parameters (an
  automatic scalar could be SSA-renamed once its address is gone).
  A local struct whose every access is rewritten is no longer
  address-taken, so the asm regalloc gives it zero-page slots.
  `var_visit.uses_in` returns the name an `IndexedLoad` /
  `IndexedSymbolStore` accesses as a read, so copy folding and DSE
  keep the copy that fills such a struct.
- `recognize_indexed_store.h` / `recognize_indexed_load.h` —
  `recognize_indexed_store` / `recognize_indexed_load`
  (`RecognizeIndexedStore` / `RecognizeIndexedLoad`, DefUsePass, on
  `recognize_extend_add_chain`). They collapse `ZeroExtend(uchar) +
  Binary(Add, C) + Store/Load` chains to `IndexedStore` / `IndexedLoad`
  (absolute,X) when `base` is a Constant in 0..0xFF00, and drop the two
  intermediate defs via the chain's `drop_defs()` (a `DefUseRewrite`'s
  `drop_defs`). `tac_to_asm` lowers an `IndexedStore` to `LDA index;
  TAX; LDA src; STA $C,X`, whose `IndexedData` operand has an empty
  `name`, which `asm_emit` writes as the address in hex.
- `truncate_extend_fold.h` — `fold_truncate_extend`
  (`FoldTruncateExtend`, DefUsePass). It folds `Truncate(SignExtend|
  ZeroExtend(x))` → `Copy(x)` (or a narrower `Truncate`) when the round
  trip is the identity at the destination's width, to the same extend
  of `x` when the destination is between the two widths, and
  `Truncate(Truncate(x))` → `Truncate(x)`. `FoldExtendExtend`, right
  after it, makes an extend of a widening extend one extend.
  `SignExtend(ZeroExtend(x))` is `ZeroExtend(x)`, so `i < sizeof a`
  on a `uint8_t i` narrows to a byte compare.
- `sink_increment.h` — `sink_increments` (`SinkIncrements`, SinkPass).
  It moves `Y = X + c` past the last in-line use of `X` when `Y`'s only
  consumer follows, exposing `recognize_indexed_*` patterns the original
  ordering hid. `X` must be SSA-renamed (a static could be written in
  between), and the scan stops at any write to `X`. A jump on `X`
  right after the step, `X`'s last use, tests `Y` against the
  constant moved by `c` instead (`test_the_step`), so `while (x-- !=
  0)` is `DEX; CPX #$FF; BNE`.
- `sink_and_past_branch.h` — `SinkAndPastBranch` (raw FixedpointPass,
  which duplicates a trio into several successors with SSA renaming,
  a different shape from SinkPass). The original ZeroExtend or AND
  stays when another instruction reads its result.
- `narrow_widened_arith.h` — `apply_narrow_widened_arith`
  (`NarrowWidenedArith`, DefUsePass). It folds `Truncate(Binary(safe_op,
  Extend(a), Extend(b) | Constant), u_n)` → `Binary(safe_op, a, b |
  narrowed_Constant, u_n)` at the narrow width. The ops that are safe
  under wraparound are Add, Subtract, Multiply, BitwiseAnd, BitwiseOr,
  and BitwiseXor, plus LeftShift by a variable count (a loop of one-bit
  shifts at the narrow width) or by a constant below the narrow width.
  Divide, Modulo, and RightShift are excluded because their high bytes
  contribute to the low bytes of the result. An operand may also be any
  wider integer Var (a 16-bit global, say), whose low bytes come from a
  new `Truncate` before the narrow Binary, when the Truncate is the
  wide Binary's only reader (or the narrow Binary would repeat its
  work). The narrow Binary reads its operands at the Truncate, so a
  non-SSA one must be unchanged since the wide Binary or Extend read
  it (same block, no call, store, or write to it in between, and not
  volatile), or `int t = g + 1; h(); (uint8_t)t` would read `g` after
  `h` changed it. The Truncate's position is the one at which the walk
  calls the rewrite, since a global written by several Truncates has
  another one as its last definition. The pass also rewrites `(x >> s) & M`,
  with a constant `s` and `M` from 1 to 255, as the one byte of `x`
  that the mask keeps (or two bytes shifted at 16 bits), extended to
  the AND's width, so a 32-bit BCD's second digit is four `LSR`s of
  its low byte and no `lsr32` (`narrow_masked_shift`). The pass
  removes the dead high-byte arithmetic that C99's `uint8_t op uint8_t`
  integer-promotion-then-truncate idiom otherwise leaves in the IR. It
  runs after `sink_and_past_branch` inside the fixed point, because
  sink's strict trio of four instructions (`ZE; AND; Trunc;
  JumpIfMasked`) wouldn't match the narrow form this pass produces, and
  the AND result would spill across the branch (apply_bobble is one
  instruction longer with the order reversed). A `Truncate` of a
  comparison becomes the comparison with the narrow dst and its
  operands unchanged (`narrow_compare`), since its result is 0 or 1,
  so `bool b = (x & 0x80) != 0;` gets a 1-byte result.
- `narrow_byte_range.h` — `NarrowByteRange` (DefUsePass), right
  after `narrow_widened_arith` in the fixed point. A wide `/` or `%`
  whose dividend `max_value` bounds by 255, by a constant from 1 to
  255 or a value bounded by 255, becomes the unsigned byte operation
  into a new `uchar` and a `ZeroExtend` of it, and so does a wide
  `>>` of such a value (by any count, and a constant count of 8 or more
  is a copy of 0). A 2-byte `*` of two such values reads each operand
  as a `ZeroExtend` of a byte (a `Truncate` of a wide one), so that
  `tac_to_asm` lowers it as an 8-by-8 loop. Without the pass, `pos /
  20` on a byte calls `sdivmod16`, and `price * (((style >> 5) & 3) +
  1)` calls `asr16` and `mul16`. A `<<` by a constant from 0 to 7 of a
  value whose bound shifted that far is at most 255 is a byte shift
  too, so the high byte of `(row / 8) << 3` isn't computed.
- `narrow_byte_bitwise.h` — `NarrowByteBitwise` (DefUsePass), last in
  the fixed point. A wide `&`, `|`, or `^` with an extended byte among
  its operands, whose result's high bytes are zero, becomes the
  operation on the low bytes into a new `uchar` and a `ZeroExtend` of
  it, so that a comparison of `(x & 0x3F)` narrows to one byte.

### After the fixed point, still in SSA form

- `phi_offset.h` — `PhiOffset` (PostFixedpointPass, first). A Phi of
  single-use `p + k_i` (one Var `p`, constants 0-255) whose result's
  one reader is a load or store through it becomes `o = Phi(k_i)`,
  `ZeroExtend(o)`, and `p + that` after the join's Phis, so the access
  is `(p),Y` with the offset in Y. `p` must be unchanged from the
  adds to the join (SSA-renamed, or no store, call, write of `p`, or
  jump out of the range from the first add to the Phi,
  `unchanged_between`), and not `volatile`. `n < 3 ? &E->sword :
  &E->dagger` is `LDY #7` or `LDY #9` and `STA (E),Y`.
- `static_indexed_access.h` — `static_indexed_access`
  (`StaticIndexedAccess`, PostFixedpointPass, before
  `recognize_indirect_indexed`). A `Load` / `Store` (or an
  `IndirectIndexed*` with a constant index) through `GetAddress(o) +
  ZeroExtend(b) [+ k]`, with `o` static and `b` one byte, becomes
  `IndexedLoad(o, b, offset=k)` / `IndexedSymbolStore(o, b, src,
  offset=k)` (`LDA o+k,X`). A pointer value `(GetAddress(o) + z) + k`
  becomes `(GetAddress(o) + k) + z`, whose constant part
  `label_offset_fold` makes one immediate. `c99_to_tac` scales an
  index into an array object of at most 255 bytes at byte width
  (`byte_offset_scale`), which is what makes `b` a byte for
  `o[i].m`. Every pass that rebuilds an `IndexedLoad` or
  `IndexedSymbolStore` keeps its `offset` field. `c99_to_tac` itself
  puts a constant added to an unsigned byte index of a static array
  there (`split_index_addend`), so `t[x + 1]` is `LDA t+1,X`. A
  subscript of a cast of a static object's address, `((uint8_t
  *)&S)[i]` or `*((uint8_t *)&S + i)`, reads `S` as an array
  (`object_view`) and lowers to `IndexedLoad(S, i)` /
  `IndexedSymbolStore(S, i, v)` the same way.
- `recognize_indirect_indexed.h` — `RecognizeIndirectIndexed`
  (PostFixedpointPass wrapping an internal `DefUsePass`, on
  `recognize_extend_add_chain`, one-shot). It collapses
  `ZeroExtend(uchar) + Binary(Add, ptr) + Load` to `IndirectIndexed`
  for the `(zp),Y` lowering when `base` is a pointer Var that doesn't
  resolve to a Constant. A constant byte offset, `Binary(Add, ptr,
  k)` with `0 <= k <= 255` feeding the Load / Store, becomes the same
  node with index `ConstUChar(k)`, which lowers to `LDY #k` (the
  shape of `p[10]` and of a byte struct member through a pointer).
  With such a constant index, a wider value folds too when `k + w -
  1 <= 255` (`fits_constant_offset`), as a 2-byte member `p->gold`
  does, and `tac_to_asm` reads or writes it a byte at a time at
  `k`, `k+1`, and so on.
  Such an address may have several readers when every one is a
  1-byte Load or Store and `p` is unchanged at each
  (`all_byte_accesses`, with `narrow_widened_arith.var_unchanged`),
  as in `p[1]++`, and the Add is then left for the asm byte DCE.
  An access at a constant offset `k >= 1` through `p + ZeroExtend(b)`,
  its one reader, is `(p),Y` with index `b + k` (a new byte
  temporary) when `b`'s largest value (`byte_max`: a left or right
  shift or an AND by a constant) plus `k` fits in a byte
  (`byte_index_sum`), so `p[i + 1]` after `p[i]` at an even `i` is
  `INY`.
  An address `p + ZeroExtend(i)` read by several 1-byte loads and
  stores (`p[i] &= m`) is `(p),Y` with Y = `i` in each, for an
  SSA-renamed `i` (`shared_extend_add_chain`). A reader `(p +
  ZeroExtend(i)) + k` with `k` outside 0-255, read by one 1-byte
  access, is `(t),Y` with `t = p + k` made just before the access
  (`offset_from_extend_chain`), as CSE leaves `background[x]` for
  `background = line + 0x2000`. Each such `t` then moves to its
  loop's preheader as LICM would move it (`licm.h`'s
  `hoist_loop_invariants_of`), since LICM has already run.
  A Load or Store through `%t = Copy(p)` of a pointer that SSA didn't
  rename, which constant folding makes from `p + 0`, is `(p),Y` with
  Y = 0 when `p` is unchanged at the access (`through_copy`).
  It runs after the fixed point so that any pointer that's going to
  fold to a Constant (through the const-static fold) has already done
  so. Running it earlier would lock in `(zp),Y` for a chain that would
  have qualified for the cheaper absolute,X form.
- `compare_subtract.h` — `hoist_subtract_to_compare`
  (`HoistSubtractToCompare`, PostFixedpointPass). It moves `t = a - b`
  from a successor (whose only predecessor is the compare's block) to
  just before the ordering `JumpIfCmp` that compares `a` with `b`,
  for operands of 2 bytes or more. `fused_subtract`
  (cpp/src/tac_to_asm_compare.cpp) then branches on the subtraction's
  flags instead of comparing, with any copies SSA destruction puts
  between them. An operand may be a second read of the same memory as
  the compare's (`ZeroExtend(g)` in both blocks), which it replaces
  with the compare's. 1-byte operands are left to the asm
  `cmp_sbc_fusion`. When `a` is a Phi of the compare's block (the value
  a loop carries) and only the other successor reads it after the
  compare, that successor gets `a.exit = t + b` instead (re-reading `b`
  from memory when it's a read of a global), so `a` dies at the
  subtract and the loop updates it in place.
- `divmod_hoist.h` — `hoist_divmod_pairs` (`HoistDivmodPairs`,
  PostFixedpointPass, after `hoist_subtract_to_compare`). A `/` and a
  `%` of the same operands with a store, a call, or a branch between
  them are computed next to each other, at the first when its block
  dominates the other's and otherwise at the end of their nearest
  common dominator, when every path from there to the exit passes one
  of them. A destination SSA didn't rename gets a new temporary and a
  `Copy` where the instruction was. No operand may be written on the
  way, and for a global one no pointer store, `IndexedStore`, or call
  may come either. `Translator::plan_divmod_pairs`
  (cpp/src/tac_to_asm_arith.cpp) then lowers the pair with one loop or
  one helper call. Ali Baba's `load_scene_from_disk` (`P->sector = s %
  13; P->track = 0x11 + s / 13`) and `render_font_char_direct` (a `/`
  in an `if`, the `%` after it) both have such a pair.
- `count_down.h` — `count_loops_down` (`CountLoopsDown`,
  PostFixedpointPass, after `hoist_divmod_pairs`). A loop's byte
  counter read only by its own test (the first instruction after its
  `Phi`, by `>=` / `==` to leave or `<` / `!=` to stay, with a constant
  bound at least the start, or a loop-invariant SSA bound and a start
  of 0) and by its `+ 1` step holds `n - i` instead. The `Phi` starts
  at `c1 - c0` (or the bound), the step subtracts 1, and the test is
  `== 0` or `!= 0`. The block the loop stays in must have the test's
  as its only predecessor and dominate the step. `for (uint8_t i = 0;
  i < 20; i++) out(0xA0);` ends `DEC i; BNE`.

### After SSA destruction

- `step_on_edge.h` — `move_steps_onto_edges` (`MoveStepsOntoEdges`,
  PostDestructionPass, right after `fold_copies_post_destruction`).
  `T = X op c` (`+`, `-`, `&`, `|`, `^`) whose `T` is written there
  alone and read by one `Copy(T, Z)` alone, in the block its block's
  jump goes to (with that jump its only way in) or falls through to,
  goes in place of the `Copy` as `Z = X op c`, when nothing on the way
  writes `X`. `X` and `T` must be SSA names, and `Z` an SSA version of
  `X`'s variable (`variable_of` strips the `.N`), so the step is in
  place. A copy into another variable stays, since moving it saves
  nothing and made Zork's `instr_sread` 24 bytes longer. `do g(i);
  while (i-- != first);` steps with `DEC i` on the back edge.
- `three_way_compare.h` — `split_three_way_compares`
  (`SplitThreeWayCompares`, PostDestructionPass, after
  `move_steps_onto_edges`). A 2-byte unsigned ordering `JumpIfCmp` and
  an equality `JumpIfCmp` of the same values, in a row or with the
  equality at the ordering one's target, become a `<` and a `!=` of the
  high bytes and then a compare of the low bytes, each outcome going
  where the two compares sent it. The bytes are a constant's, the `h`
  and `l` of a value built as `(ZeroExtend(h) << 8) | ZeroExtend(l)` in
  one block (a load of either moves down to its compare when nothing in
  between writes memory), or new `Truncate(a >> 8)` / `Truncate(a)`
  temporaries. When the equality compare is at the target, the less
  outcome's code must end in a `Ret` or `Jump`, and the low bytes
  branch over it so the asm `tail_merge` can share it. It runs after
  destruction because the new edges would require Phi arguments in SSA
  form. Zork's `match_dictionary_word` compares its word with each
  entry this way.
- `short_circuit_jump_fold.h` — `fold_short_circuit_jump`
  (`FoldShortCircuitJump`, raw PostDestructionFixedpointPass, with a
  multi-block retarget map and its transitive closure). It rewrites the
  0-or-1 tail that `&&` and `||` materialize, followed by a
  `JumpIf{True,False}` that reads it, into direct conditional branches
  (with phi copies that don't touch the temporary allowed in between,
  kept on both paths, the chain's through a stub after the last
  instruction). The chain's short-circuit jumps retarget to the
  consumer's destination, the five-instruction tail and the consumer
  are deleted, and the "flipped" sub-case emits `Jump(T);
  Label(.<fn>@scfold@<N>)` to materialize the fall-through. Copies on
  the short-circuit arm alone (before `Copy(C_sc, %t)`) go first on the
  chain's path. It covers all four combinations of `(C_ft, C_sc)` and
  consumer kind, and nested short-circuits in the style of `(a && b) ||
  c` through the transitive closure. It runs only after destruction,
  because before it the tail is split across two SSA-renamed `%t` defs
  merged by a Phi. After each sweep, `merge_equality_jumps` makes two
  adjacent jumps to one target on `x == a` and `x == b`, with `a` and
  `b` one bit `p` apart, one jump on `(x & ~p) == min(a, b)` (a
  non-volatile integer `x`), so `e == 0 || e == 1` is `AND #$FE; ORA
  hi; BEQ`.
- `known_compare_thread.h` — `thread_known_compares`
  (`ThreadKnownCompares`, PostDestructionFixedpointPass, after
  `FoldShortCircuitJump`). A scan follows the `==` / `!=` facts that
  the conditional jumps it passes give about non-volatile integer Vars
  (`JumpIfCmp` with an integer constant, `JumpIfTrue` / `JumpIfFalse`
  against 0). It drops a Var's facts at a write of it, and all of them
  at a label or at an instruction other than the jumps and those that
  write only their `dst`. A jump goes past the labels, the tests its
  edge decides, and the `Copy`s into locals dead where it lands
  (`compute_liveness`) at its target, to a `.<fn>@cthread@N` label if
  needed, and a conditional jump the code before it decided becomes a
  `Jump` or goes. Then the blocks nothing reaches go, and a conditional
  jump's target block is swapped in front of the block after the
  `Jump` that follows it, when that block ends in a `Jump` to where
  the target falls through, so `branch_invert` makes one branch.
  `if (t == 20 || t == 10) f(t == 20 ? a : b);` tests 20 once
  (Lode Runner's `handle_timers`).

### Program-level passes

These run on the whole program, outside `PhaseDriver`, from
`translate_for_codegen` and `optimized_tac` in
`../translate_for_codegen.cpp`.

- `inline_functions.h` — `inline_functions`. It runs in
  `translate_for_codegen` (and the `--tac -O` stage), right after
  `c99_to_tac` and before `return_pointers_in_zero_page`, so every
  later pass reads only the functions left. A `static` function whose
  address isn't taken, on no call cycle, with no convention or
  placement attribute (`zp_abi`, `section`, `address`,
  `return_bool_in_carry`, `noreturn`, a `register`, `in_*`, or
  `zeropage(addr)` parameter, a `register` local), with scalar
  parameters and result, and with no indirect call,
  `save_hardware_stack` call, address-taken local, or block-scope
  `static` in its body, has all its calls inlined or none. Each call
  becomes copies of the arguments into renamed parameters (`@N.name`
  or `%N` with a fresh N, the symbols copied), the body with its labels
  prefixed `.i<k>_` for a fresh `k`, and each `Ret(v)` as `Copy(v, d);
  Jump(.i<k>@end)`. A call followed by a `Ret` of its result, or by a
  bare `Ret`, keeps the body's `Ret`s. Callers with a `register` local
  are skipped. Candidates go leaves first. `Inliner::pays` compares
  `(n - 1) * kBytesPerCost * cost`, the cost of an optimized copy of
  the callee, plus `kEarlyReturnBytes` for each early return at each
  call not in tail position, with `n * (kCallBytes + kArgumentByteCost
  * a + kResultByteCost * r) + 1`. A function with no call left is
  dropped. The document gives the measurements behind the constants.
- `dead_functions.h` — `drop_dead_functions`. It runs in
  `translate_for_codegen` (and the `--tac -O` stage) right after
  `inline_functions`, also when inlining is off. It keeps each
  function with external linkage, whose address is taken
  (`abi_selection::address_taken`), or with a `section` or `address`
  attribute, then each function a kept function calls, transitively,
  and drops the rest.
- `row_address_tables.h` — `apply_row_address_tables`. It runs at the
  start of `optimized_tac`, before `optimize_program`, on the TAC from
  `c99_to_tac`, since strength reduction would turn the multiply into
  shifts. `GetAddress(A) + (ZeroExtend(i) ± k...) * R`, with A a static
  array (or one at a fixed address) of N rows of R bytes, R not a power
  of two, `i` an unsigned non-volatile byte, `-255 <= k <= N`, and
  every temporary defined and read once, becomes `IndexedLoad(A@rows,
  i, p, offset=k, plane=N+1)` at the `ZeroExtend`'s place. `A@rows`
  holds the low and then the high bytes of the N+1 row addresses
  (numbers for a fixed address, `AddressByteInit`s otherwise), but only
  in the TAC. Its symbol's `StaticAttr.planes` names the objects that
  hold the two halves, `A@lo` and `A@hi`, and `tac_to_asm` emits those
  in its place (`Translator::translate_program`, cpp/src/tac_to_asm.cpp)
  and reads byte j of a lookup from the j-th (`translate_indexed_load`,
  cpp/src/tac_to_asm_calls.cpp). `choose` keeps the set of arrays whose
  accesses save more than their tables cost (`saving`: 40 bytes a
  lookup over two shifts and an add or subtract, 10 over a `mul16`
  call), and arrays with the same row count share a half with the same
  bytes, one object named after the first array, so `LEVEL_MAP` reads
  `LEVEL_BG@lo`. Each half's symbol is `StaticAttr.mergeable`, which
  puts `merge=true` on its `item` line, and the linker keeps one copy
  of the halves several units make with the same bytes
  (`linker.merge_identical`).
- `sret_elision.h` — `elide_sret_copies`. It runs in `optimized_tac`
  right after `optimize_program`, on non-SSA TAC. A call's hidden
  pointer to a temporary that is then copied into a local becomes the
  local's address, and a returned local whose every mention it can
  rewrite moves into the caller's storage, reached through the
  function's own hidden pointer (docs/optimizations/sret_elision.md).
- `dispatch_pointer_array.h` — `dispatch_const_pointer_arrays`. It runs
  right after `elide_sret_copies`, on non-SSA TAC. It
  recognizes the `Binary(LeftShift|Multiply, i, 1|2) + IndexedLoad(arr,
  _, %ptr) + IndirectIndexedLoad(%ptr, j, %v)` chain when `arr` is a
  file-scope `static T * const[N]` (const elements, checked in the
  symbol table) with N ≤ 8 and every element an `AddressInit`, and
  rewrites it to a CMP/BEQ dispatch on `i` with a direct
  `IndexedLoad(target_k, j, %v)` for each case. That removes the DPTR
  staging and the (zp),Y indirection at the cost of a small dispatch
  chain, and frees X and Y from the conflict of two indexes, so loop
  counters can stay pinned to X across the dispatch.
- `split_tables.h` — `apply_split_tables`. It runs right after
  `dispatch_const_pointer_arrays`. A `static const` array of at most
  256 elements of 2 bytes or more, with internal linkage, that the unit
  reads only by a byte index is laid out as the low bytes of every
  element, then the next bytes, and so on (`plane_init`, which
  `row_address_tables` uses too), and each read becomes
  `IndexedLoad(T, i, dst, offset=k, plane=N)`, `LDA T+k,X` and `LDA
  T+k+N,X`. A read is an `IndexedLoad` through `i << log2(w)` (or a
  constant offset), or a `Load` through `GetAddress(T) + (ZeroExtend(i)
  << log2(w))` for a table of more than 255 bytes, each with its chain
  in one block and `i` unchanged up to the load (no write of it, and
  no call or pointer store when it's a static or address-taken). Any
  other reference to the table, an `AddressInit` in another static
  included, leaves it alone. The table's symbol becomes an array of
  `const` bytes whose `Initial` tuple holds the bytes in the new order,
  integers or `AddressByteInit`s, which `constant_folding.fold_plane_load`
  reads.

### `IndexedLoad.plane`

`IndexedLoad.plane` is 0 for an ordinary array. When it isn't, the
index is an element number, and byte k of the value is at `name +
offset + index + k * plane`. Every pass that rebuilds an
`IndexedLoad` keeps it, CSE keys on it, and `tac_to_asm`, `tac_sim`,
and the const-array fold (`fold_plane_load`) read it.

## Per-function pipeline shape

The pipeline is run by the `PhaseDriver` that `tac_driver` returns
(optimizer.cpp). `optimize_function` calls its `apply(fn, ctx,
ssa_storage)`. The names below are the names in the driver's table.

```
fn → rotate_signed_countdown_loops (PreSsaPass, one-shot)
   → noreturn_calls                (PreSsaPass, one-shot)
   → to_ssa                        (owned by PhaseDriver)
   → fold_static_const_reads       (PreFixedpointPass, one-shot)
   → [constant_fold → distribute_constant → fold_into_constant_phi
      → reduce_strength → fold_producer_jumps
      (the seven jump-fold rules, one merged RuleSet)
      → eliminate_dead_loops → thread_constant_jumps
      → eliminate_unreachable_code → cse → hoist_loop_invariants
      → make_page_loops → reduce_induction_strength
      → copy_propagate → eliminate_dead_stores → read_stored_globals
      → fold_copies_in_fixedpoint
      → reassoc_constants
      → reassoc_offset_constant → direct_member_access
      → recognize_indexed_store → recognize_indexed_load
      → fold_truncate_extend → fold_extend_extend → sink_increments
      → sink_and_past_branch → narrow_widened_arith
      → narrow_byte_range → narrow_byte_bitwise]*      (FixedpointPass loop)
   → phi_offset                    (PostFixedpointPass, one-shot)
   → static_indexed_access         (PostFixedpointPass, one-shot)
   → recognize_indirect_indexed    (PostFixedpointPass, one-shot)
   → hoist_subtract_to_compare     (PostFixedpointPass, one-shot)
   → hoist_divmod_pairs            (PostFixedpointPass, one-shot)
   → count_loops_down              (PostFixedpointPass, one-shot)
   → from_ssa                      (owned by PhaseDriver)
   → fold_copies_post_destruction  (PostDestructionPass, one-shot)
   → move_steps_onto_edges         (PostDestructionPass, one-shot)
   → split_three_way_compares      (PostDestructionPass, one-shot)
   → [fold_short_circuit_jump
      → thread_known_compares]*     (PostDestructionFixedpointPass)
   → fn'
```

After the post-destruction fixed point, the function is non-SSA TAC,
ready for `tac_to_asm` in bare-exit mode.

### SSA construction

`to_ssa` (`ssa_construction.h`) renames promotable Vars (a
`LocalAttr`, a scalar, and not address-taken) to `<orig>.<N>`, and
inserts pruned Phi nodes at iterated dominance frontiers (Cytron
1991). Address-taken locals, statics, and aggregates pass through
unchanged. The labels SSA construction makes are scoped per function
(`.<funcname>@ssa_block@N`).

### SSA destruction

`from_ssa` (`ssa_destruction.h`) puts one Copy per PhiArg in the
matching predecessor, before the terminator. Parallel-copy ordering by
topological sort fixes the "lost copy" problem, and a cycle is broken
with a fresh `.<funcname>@cycle_tmp@N`. When the predecessor ends in a
conditional jump, the copies can't go in front of it if they'd change
something the jump or the other successor reads, or if the other edge
has copies too (a do/while's bottom test feeds both the header's and
the exit's Phis). Then they go on the edge, after the jump for the
fall-through successor, or in a new `.<fn>@ssa_split@N` block that the
jump is retargeted to. Each edge finds its predecessor's jump by the
index the jump had before any copies went in, since the fall-through
edge's copies follow the jump once they're placed.

The copies SSA destruction writes are what the post-destruction
[copy folding](../../../../docs/optimizations/copy_folding.md) fuses.
The asm-level SSA round trip writes copies of its own for its Phis,
which no TAC pass reads, and
[move coalescing](../../../../docs/optimizations/coalescing.md) in the
asm optimizer removes those.

## How the constant-address passes compose

Three passes turn reads of `static const` objects into constants. The
[static const fold](../../../../docs/optimizations/static_const_fold.md)
replaces a read of a `static const` scalar, the const-array-subscript
fold in [constant folding](../../../../docs/optimizations/constant_folding.md)
replaces an element of a `const` array read at a constant index, and
[combining added constants](../../../../docs/optimizations/reassoc_const.md)
adds the two constants of `(v + C2) + C1` at compile time. The asm-level
[const-static fold](../../../../docs/optimizations/const_static_fold.md)
drops the storage once nothing reads it.

In code like this, the three leave one constant plus the column.

```c
static uint8_t * const buf = (uint8_t * const)0x2000;
static const uint16_t offsets[N] = {0x100, 0x200, ...};
buf[offsets[2] + col] = value;
```

The static-const reads turn `buf` into `Constant(0x2000)`, the
const-array fold turns `offsets[2]` into `Constant(0x300)`, and
reassociation collapses `0x2000 + (0x300 + col)` to `0x2300 + col`,
one 16-bit add at run time where there were two. The
[indexed store recognizer](../../../../docs/optimizations/recognize_indexed_store.md)
then folds the add and the store into one absolute,X store. For
`buf[100 + col] = value` with `col` a `uchar`, the result is `LDX col;
LDA value; STA $2064,X`, 7 bytes and 11 cycles when `col` and `value`
are in zero page, where the 16-bit pointer arithmetic and the DPTR-staged
indirect-Y store had been estimated at about 19 bytes and 30 cycles.
