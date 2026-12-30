# Test status

This file lists every program of the chapter\_N corpora from
nlsandler/writing-a-c-compiler-tests that c6502 doesn't handle as its
bucket says, with the reason. Every other program of a `valid/` bucket
compiles, and every other program of an `invalid_*` bucket is rejected
with a one-line error.

golden/unopt.txt and golden/O.txt hold each program's exit status and
message, so `c6502cpp check-golden` reports a change in any of them,
and a change made on purpose is taken with `check-golden --update`.

The `libraries/` programs are halves of programs of two units.
golden/ compiles each half alone, and the ones listed below fail for
the reasons given.

## Locally adapted tests

Many upstream files were locally rewritten to fit c6502's narrow
integer and 253-byte frame model. The adaptations substitute c6502's
wider types for upstream's:

- upstream `int`     (4 B) → c6502 `long`     (4 B)
- upstream `long`    (8 B) → c6502 `long long` (8 B)
- upstream `unsigned int`  → c6502 `unsigned long`
- upstream `unsigned long` → c6502 `unsigned long long`

Literal magnitudes scale accordingly. Some files were also
restructured to split a large frame across helper functions, since
c6502's soft-stack frame is capped at 253 bytes by the `LDY #offset`
of each access.

chapter_19's programs are run in the TAC interpreter, and
golden/tacsim.txt holds `main`'s value for each. 132 of them equal
upstream's tests/chapter_19/expected_results.json, 20 equal the values
c6502's narrower types give, and 15 call into libc (`putchar`, `copysign`,
`double_isnan`) or `exit_wrapper` of `helper_libs/exit.c`. Fourteen of
those stop at the call, and
`whole_pipeline/all_types/fold_cast_to_double.c` returns 4 before it
reaches its call of `copysign`.

The simulator also runs the 153 programs that return a value in the
TAC interpreter, in both pipelines, and checks each against that value
(`expected_returns()` in cpp/tests/sim_chapters.cpp). Three of them
aren't run, and `sim_skips()` gives the reason for each.
`copy_propagation/all_types/store_doesnt_kill.c` and
`fold_cast_to_double.c` call a function that nothing defines, and
`whole_pipeline/all_types/extra_credit/nan.c` depends on IEEE 754's
`==`, where c6502 compares the bit patterns. Two more,
`constant_folding/int_only/fold_binary.c` and
`dead_store_elimination/all_types/dont_elim/recognize_all_uses.c`,
need a frame larger than 253 bytes without `-O`, so only their
optimized runs are checked.

---

## Frame larger than 253 bytes (`valid`, rejected)

`replace_pseudoregisters` lays out a frame larger than `LDY`
immediate addressing can reach, and the compile stops with "its locals
need N bytes on the soft stack, but a frame holds at most 253". The
literals were already adapted to c6502's integer widths, so splitting
`main` across helper functions is the only change left.

- chapter_15: `extra_credit/compound_bitwise_subscript.c`
- chapter_16: `char_constants/char_constant_operations.c`,
  `chars/convert_by_assignment.c`, `chars/explicit_casts.c`
- chapter_17: `void_pointer/conversion_by_assignment.c`
- chapter_18: `extra_credit/other_features/compound_assign_struct_members.c`,
  `extra_credit/other_features/incr_struct_members.c`,
  `no_structure_parameters/scalar_member_access/arrow.c`,
  `no_structure_parameters/scalar_member_access/nested_struct.c`,
  `no_structure_parameters/size_and_offset_calculations/member_offsets.c`

## An array too large for the address space (chapter_15 and chapter_17 `valid`, rejected)

The type checker rejects an array type of more than 65535 bytes, the
largest value of c6502's 16-bit `size_t`.

- chapter_15: `initialization/static_nested.c` declares `long
  long_arr[30][50][40]`, 240000 bytes.
- chapter_17: `libraries/sizeof_extern.c` and
  `libraries/sizeof_extern_client.c` declare `double
  large_array[1000][2000]`, 16000000 bytes.
- chapter_17: `sizeof/sizeof_derived_types.c` takes
  `sizeof(int[4294967297L][100000000])`, whose element type
  `int[100000000]` is already 200000000 bytes.

## Valid in C23 (chapters 9, 10, and 18, compiled)

Upstream's corpus is written for C17, which has neither the empty
initializer `{}` (C23 §6.7.11) nor a second definition of the same type
in one scope (C23 §6.7.3.4p1). Two structs or unions defined in
different scopes of one unit are never compatible in C17, and C23 makes
them compatible when their tags and members are the same (C23
§6.2.7p1). C17 allows only automatic objects in the first clause of a
`for` (C17 §6.8.5p3), and C23 has no such constraint.

- chapter_9: `invalid_parse/fun_decl_for_loop.c`
- chapter_10: `invalid_types/static_for_loop_counter.c`
- chapter_18: `invalid_parse/empty_initializer_list.c`,
  `invalid_parse/extra_credit/union_empty_initializer.c`,
  `invalid_types/extra_credit/incompatible_union_types/return_type_mismatch.c`,
  `invalid_types/extra_credit/union_tag_resolution/address_of_wrong_union_type.c`,
  `invalid_types/extra_credit/union_type_declarations/duplicate_union_def.c`,
  `invalid_types/tag_resolution/address_of_wrong_type.c`,
  `invalid_types/tag_resolution/mismatched_return_type.c`,
  `invalid_types/tag_resolution/shadowed_tag_branch_mismatch.c`

## The halves of two-unit programs (chapter_18 `libraries/`, rejected alone)

- Frames larger than 253 bytes: `extra_credit/libraries/param_passing_client.c`,
  `extra_credit/libraries/union_retvals.c`,
  `extra_credit/libraries/union_retvals_client.c`,
  `no_structure_parameters/libraries/initializers/nested_auto_struct_initializers.c`,
  `no_structure_parameters/libraries/initializers/nested_static_struct_initializers.c`,
  `parameters/libraries/struct_sizes_client.c`,
  `params_and_returns/libraries/access_retval_members_client.c`,
  `params_and_returns/libraries/return_calling_conventions_client.c`,
  `params_and_returns/libraries/retval_struct_sizes_client.c`
- A frame offset past 255: `parameters/libraries/struct_sizes.c`
- Frames larger than 253 bytes without `-O`, which compile with it:
  `extra_credit/libraries/classify_unions_client.c`,
  `no_structure_parameters/libraries/initializers/nested_auto_struct_initializers_client.c`,
  `parameters/libraries/param_calling_conventions_client.c`
