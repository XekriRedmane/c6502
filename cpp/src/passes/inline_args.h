// The calls whose `[[c6502::inline_arg]]` value arguments follow the
// JSR, and the entry `<f>@in` that copies those arguments into the
// zero-page slots of `<f>` (docs/calling_conventions.md, "Values after
// the JSR").
//
// A function with value parameters is compiled as if they were
// ordinary zero-page parameters. `apply_inline_values` finds each call
// whose value slots are all written from constants just before it,
// drops those writes, and gives the call the constants as its
// `inline_args`, so that the emitter writes `JSR <f>@in` and the bytes
// after it. Any other call still writes the slots and calls `<f>`.
// `apply_inline_entries` then puts `<f>@in` before each function of
// the unit that needs one, ending in a `JMP <f>` that
// `apply_fall_through_order` drops.
#pragma once

#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "asm_ast.h"
#include "ordered_map.h"
#include "passes/shared_tails.h"

namespace c6502::passes::inline_args {

// The suffix of an entry's name. No C name holds an `@`.
inline constexpr std::string_view kEntrySuffix = "@in";

// A function with value parameters, by the zp_abi layout of the
// declaration the unit sees. `slots` holds the slot symbol of each
// value byte, in the order of the bytes after the JSR, the parameters
// in their order and each one's low byte first. `reg_args` holds the
// registers its other parameters arrive in, which the entry keeps.
// `takes_text` is set when it also has an `inline_arg(text)` parameter,
// whose string follows the value bytes, `self_required` when a
// value parameter is `inline_arg(self_contained)`, and `keeps_y` when
// the function has `preserves_y`, which the self-contained entry keeps
// by saving Y as it saves a parameter that arrives in Y.
struct Callee {
  std::vector<std::string> slots;
  std::vector<std::string> reg_args;
  bool takes_text = false;
  bool self_required = false;
  bool keeps_y = false;
  bool operator==(const Callee&) const = default;
};
using Callees = OrderedMap<std::string, Callee>;

// The entries to make, each with whether it takes the self-contained
// form.
using Entries = std::vector<std::pair<std::string, bool>>;

// The bytes of the two forms of an entry for `n` value bytes, before
// the `JMP` that `apply_fall_through_order` drops. `saves` counts the
// registers that the self-contained form keeps in HARGS while Y
// indexes the bytes, A for a parameter in A and Y for a parameter in
// Y or a `preserves_y`. The helper form also takes
// `inline_args` (rtlib/helpers.h), `kHelperBytes`, once in a program.
long helper_entry_bytes(long n);
long self_entry_bytes(long n, long saves);
inline constexpr long kHelperBytes = 88;

// Returns `prog` with the calls of `callees` whose value arguments are
// constants given those arguments as their `inline_args`, and sets
// `entries` to the entries the unit makes. A function the unit defines
// with external linkage gets an entry whatever its calls, since another
// unit may call it. A `static` one gets an entry only when its calls
// save more bytes than the entry costs, and otherwise its calls are
// left as they were. The entries that a declaration doesn't require to
// be self-contained take the form that adds fewer bytes to the unit.
asm_ast::Program apply_inline_values(asm_ast::Program prog, const Callees& callees,
                                     Entries* entries);

// Returns `prog` with the entry of each of `entries` placed right
// before its function, and appends each one to `made`.
asm_ast::Program apply_inline_entries(asm_ast::Program prog, const Callees& callees,
                                      const Entries& entries, std::vector<NewFunction>* made);

}  // namespace c6502::passes::inline_args
