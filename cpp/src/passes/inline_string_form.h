// The two forms of a function that reads the string after its caller's
// JSR (docs/attributes.md, "inline_arg"). In the helper form the
// function calls the runtime helper `inline_str_arg` as it starts and
// `inline_str_ret` before each return, which scans the string a second
// time to find its NUL. In the self-contained form the function pulls
// the return address off the hardware stack as it starts, walks the
// string with the parameter, and pushes the parameter back before each
// return, when it points at the NUL.
//
// The self-contained form is correct when the parameter points at the
// NUL at every return, which `self_contained_failure` proves from the
// C source. Under `-O`, `apply_self_contained` gives each function that
// takes the form a TAC `PullReturnAddress` and `PushReturnAddress`
// (tac.asdl), whose read of the parameter at each return keeps every
// pass from changing the value it has there.
#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "c99_ast.h"
#include "ordered_map.h"
#include "passes/asm_context.h"
#include "tac_ast.h"

namespace c6502::passes::inline_string {

// The bytes each form adds to a function, beyond the code that would
// take the same pointer in A and X, for a pointer in zero page. The
// helper form adds the `JSR inline_str_arg` as it starts and a
// `JSR inline_str_ret` before each return. The self-contained form adds
// the two `PLA`s and the `INC; BNE; INC` that steps from the return
// address to the string as it starts, and `LDA; PHA; LDA; PHA` before
// each return. The `STA`s after the `PLA`s take the place of the `STA`
// and `STX` that store a pointer from A and X, so they aren't counted.
// The helpers themselves, `inline_str_arg` and `inline_str_ret`
// (rtlib/helpers.cpp), take `kHelperBytes`, once in a program.
inline constexpr long kHelperEntryBytes = 3;
inline constexpr long kHelperExitBytes = 3;
inline constexpr long kSelfEntryBytes = 8;
inline constexpr long kSelfExitBytes = 6;
inline constexpr long kHelperBytes = 16 + 39;

// Returns how many returns the body `block` has, counting the fall off
// its end when its last statement isn't a `return`.
long returns_of(const c99_ast::Type_block& block);

// Returns whether `fd`, a function definition with an inline-string
// parameter at `index`, has a form at all: whether it reads the string
// other than to pass it on, or reaches a return that doesn't pass it on,
// or the end of its body. A function that only passes the string on
// leaves the return address to the function it passes it to, and needs
// neither the helpers nor the self-contained form. `inline_params`
// gives the inline-string parameter of each function declared in the
// unit.
bool has_form(const c99_ast::Type_function_decl& fd, std::size_t index,
              const OrderedMap<std::string, std::size_t>& inline_params);

// Returns none when the self-contained form is correct for `fd`, a
// function definition with an inline-string parameter `text` at
// `index`, and otherwise a sentence that says which part of the rule
// the body breaks. The rule is that the body changes `text` only with
// `++`, never takes its address or passes it on to another function's
// inline-string parameter, and reaches each `return`, and the end of
// the body when control can reach it, only on paths where the last
// thing that happened to `text` was a test that found `*text` zero.
// `noreturn` holds the functions declared `[[noreturn]]`, whose calls
// end a path.
std::optional<std::string> self_contained_failure(
    const c99_ast::Type_function_decl& fd, std::size_t index,
    const OrderedMap<std::string, std::size_t>& inline_params, const NameSet& noreturn);

// The bytes a function with a form adds in the helper form and in the
// self-contained form, by the constants above, and whether it meets the
// rule of the self-contained form.
struct FormBytes {
  long helper = 0;
  long self = 0;
  bool meets_rule = false;
};

FormBytes form_bytes(const c99_ast::Type_function_decl& fd, std::size_t index,
                     const OrderedMap<std::string, std::size_t>& inline_params,
                     const NameSet& noreturn);

// Returns the bytes that `fns`, the functions of a unit with a form that
// `self_contained` doesn't require, add together, the helpers' bytes
// included when they take the helper form, and sets `*self` to whether
// they take the self-contained form. They take it together when every
// one of them meets the rule and that adds fewer bytes, since the unit
// then calls neither helper. Otherwise they all take the helper form,
// which is the smaller one whenever another function calls the helpers
// anyway. The compiler compiles one unit at a time, so whether another
// unit links the helpers in is unknown here.
long unit_form_bytes(const std::vector<FormBytes>& fns, bool* self = nullptr);

// The functions declared `[[noreturn]]` in `prog`, and those that some
// declaration marks `[[c6502::inline_arg(text, self_contained)]]`.
NameSet noreturn_functions(const c99_ast::Program& prog);
NameSet required_functions(const c99_ast::Program& prog);

// Throws TypeCheckError for a function that `prog` defines and that a
// declaration marks `[[c6502::inline_arg(text, self_contained)]]`, when
// `self_contained_failure` gives a reason. It runs in both pipelines,
// so that a program the unoptimized pipeline takes is also one `-O`
// takes.
void check_self_contained(const c99_ast::Program& prog);

// Returns the functions `prog` defines that take the self-contained
// form under `-O`: each function that `self_contained` requires, and
// the others with a form when `unit_form_bytes` chooses that form for
// them.
NameSet self_contained_functions(const c99_ast::Program& prog);

// Gives each function of `tac` in `chosen` a `PullReturnAddress` as its
// first instruction, and a `PushReturnAddress` of the parameter before
// each `Ret`. `prog` is the c99 program `tac` comes from.
void apply_self_contained(tac_ast::Program& tac, const c99_ast::Program& prog,
                          const NameSet& chosen);

}  // namespace c6502::passes::inline_string
