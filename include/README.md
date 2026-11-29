# include

These are the C standard headers in c6502's flavor, and two headers
for the Apple II Monitor. `<limits.h>` and `<stdint.h>` are C99's,
with C23's `BITINT_MAXWIDTH` added to `<limits.h>`, and `<stdbool.h>`,
`<stddef.h>`, and `<stdbit.h>` are C23's. A program can `#include
<stdint.h>` or `#include <limits.h>` and get the fixed-width types and
the limit macros of c6502's integer model.

`c6502cpp compile` finds this directory by itself, so no `-I` flag is
needed. It looks for it above the executable, in the checkout that
holds cpp/CMakeLists.txt and include/stdint.h, and then in the source
tree the compiler was built from (`find_include_dir` in
cpp/src/compile_command.cpp). The preprocessor
(`preprocessor::preprocess`, cpp/src/preprocessor.h) adds it to its
search path.

[docs/language.md](../docs/language.md) describes the C that c6502
compiles, including the integer types these headers name.

## The headers

- `limits.h` (C99 §7.10) defines `CHAR_BIT`, `INT_MIN` / `INT_MAX`,
  and the rest for c6502's integer model. The values reflect c6502's
  widths, which are 16 bits for `int`, 32 for `long`, and 64 for `long
  long`, with `char` unsigned and 8 bits. `BITINT_MAXWIDTH` (C23
  §5.2.5.3.2) is 64, the widest N of `_BitInt(N)` and `unsigned
  _BitInt(N)`. That's the least C23 allows, the width of `unsigned
  long long`.
- `stdint.h` (C99 §7.18) defines the `int8_t` / `uint8_t` / `int16_t`
  / `uint16_t` / `int32_t` / `uint32_t` / `int64_t` / `uint64_t`
  typedefs mapping to c6502's integer model, with the `_least` and
  `_fast` types, `intptr_t`, and `intmax_t`, plus the C99 limit and
  literal-suffix macros (`INT8_MAX`, `INT8_C`, etc.). It also defines
  the limits of the types `<stddef.h>` declares, which are
  `PTRDIFF_MIN` / `PTRDIFF_MAX` (an `int`'s), `SIZE_MAX` (an
  `unsigned int`'s), and `WCHAR_MIN` / `WCHAR_MAX` (an `int`'s).
- `stddef.h` (C23 §7.21) makes `ptrdiff_t` an `int` and `size_t` an
  `unsigned int`, the types the subtraction of two pointers and
  `sizeof` give. `max_align_t` is `char`, since nothing in c6502 has
  an alignment above 1, and `wchar_t` is `int`. `nullptr_t` is
  `typeof_unqual(nullptr)`, as C23 declares it. `NULL` is `((void
  *)0)`, which compares equal to `0` and to `nullptr` and can't be
  assigned to an integer. `offsetof(type, member)` is
  `((size_t)&((type *)0)->member)`, which the type checker folds to a
  constant (`null_based_offset` in
  cpp/src/passes/type_checker_init.cpp). It works in static
  initializers and case labels, but not in array sizes or enumeration
  values, which the parser folds before any struct layout exists.
  `unreachable()` is `((void)0)`, and `__STDC_VERSION_STDDEF_H__` is
  `202311L`.
- `stdbit.h` (C23 §7.18) holds the bit and byte utilities. Each of the
  14 operations (`stdc_leading_zeros` through `stdc_bit_ceil`) is
  declared as a function in its forms of one type, `_uc`, `_us`,
  `_ui`, `_ul`, and `_ull`, each of which is also a macro for the
  builtin `__c6502_stdc_<op>_<suffix>`, and its type-generic form
  `stdc_<op>` is a macro for `__c6502_stdc_<op>`
  (cpp/src/builtin_functions.h). The compiler folds a constant
  argument and writes a loop in place for any other. A unit that takes
  a function's address, or calls it with the macro suppressed, gets a
  definition of it with internal linkage
  (cpp/src/passes/stdbit_functions.h), which also drops the
  declarations a unit doesn't refer to. The parameter names are
  `__value`, which a program's macros can't touch.
  `__STDC_VERSION_STDBIT_H__` is `202311L`, `__STDC_ENDIAN_LITTLE__`
  1234, `__STDC_ENDIAN_BIG__` 4321, and `__STDC_ENDIAN_NATIVE__` the
  little one. As §7.18.1p1 specifies, it declares `size_t` and the
  exact- and minimum-width integer types too, the same typedefs as
  `<stddef.h>` and `<stdint.h>` (C23 allows a typedef to be repeated),
  and nothing else of theirs. [docs/stdbit.md](../docs/stdbit.md) is
  the user guide.
- `stdbool.h` (C23 §7.19) defines only `__bool_true_false_are_defined`,
  as 1. `bool`, `true`, and `false` are keywords in C23 (§6.4.1), so
  the header no longer defines them as macros, and including it
  doesn't warn the way a `_Bool` does.
- `apple2/monitor_io.h` declares the Apple II Monitor ROM routines a
  program calls. `HOME`, `CLREOL`, `RDKEY`, `COUT`, `COUT1`, `WAIT`,
  `VTAB`, and `GETLN1` are `zp_abi` routines with `address`. All but
  `COUT`, `VTAB`, and `GETLN1` carry the `preserves_x` /
  `preserves_y` that the ROM and 80-column firmware listings support.
  `COUT` promises nothing, since what it preserves depends on where
  `CSW` points. GETLN1 returns its length in X, which C can't read, so
  a caller looks for the `$8D` it stores after the line. The header
  also declares, as `extern` objects with `address`, the zero-page
  bytes those listings show its text, keyboard, line-input, lo-res
  graphics, and delay routines, the IRQ entry, INIT, and the
  firmware's KEYIN using (`$1F`-`$2E`, `$30`, `$32`-`$33`,
  `$35`-`$39`, `$45`, `$48`, `$4E`-`$4F`). A program that includes it
  therefore keeps the runtime's zero-page block off them
  (cpp/src/passes/runtime_layout.h). Zero-page objects can't overlap,
  so the bytes are split into named objects (`CH`, `CV`, `CSW`, `RND`,
  ...) and `__monitor_*` objects. [docs/attributes.md](../docs/attributes.md)
  is the user guide.
- `apple2/interactive_monitor.h` includes `monitor_io.h` and adds the
  bytes only the Monitor's interactive part uses (the command loop and
  memory tools, the disassembler, register display and BRK, cassette
  I/O, and the power-up slot scan), which are `$00`-`$01`, `$2F`,
  `$31`, `$34`, `$3A`-`$44`, `$46`-`$47`, and `$49`.
