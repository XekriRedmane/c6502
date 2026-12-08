// The parameter whose string literal argument follows the caller's JSR,
// marked `[[c6502::inline_arg(text)]]` or chosen for a `static` function by
// `-O` (docs/attributes.md, "inline_arg", and
// docs/calling_conventions.md, "Strings after the JSR").
//
// The parser records the attribute as the marker `kInlineStringMarker`
// in the parameter's entry of `function_decl.param_registers`, which
// holds "" for a plain parameter, "auto" for a `register` one, the
// letters of named registers, and "@addr" for `zeropage(addr)`. ABI
// selection gives the two bytes of such a parameter the register
// `kInlineStringRegister` in the zp_abi layout, so that every pass that
// steps through a layout by the parameters' sizes stays in step, while
// no caller writes a byte of it.
#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>

#include "c99_ast.h"
#include "ordered_map.h"

namespace c6502::passes::inline_string {

// The marker of the attribute, the marker of
// `[[c6502::inline_arg(text, self_contained)]]`, and the marker `-O` gives
// the parameter of a `static` function it chooses
// (passes/inline_string_choice.h). The inferred one differs from the
// attribute's in what happens when the function can't have zp_abi: the
// attribute's is an error, and the chosen one takes the pointer on the
// soft stack. The self-contained one requires the form of
// passes/inline_string_form.h, and is otherwise the attribute's.
inline constexpr std::string_view kInlineStringMarker = "inline";
inline constexpr std::string_view kSelfContainedMarker = "inline-self";
inline constexpr std::string_view kInferredMarker = "inline-chosen";
inline constexpr std::string_view kInlineStringRegister = "S";

// The markers of a value parameter, `[[c6502::inline_arg]]` and
// `[[c6502::inline_arg(self_contained)]]` on an integer or a pointer.
// ABI selection gives its bytes zero-page slots like any parameter's,
// and a call whose arguments for them are constants places the
// bytes after a JSR to the entry that copies them into the slots
// (passes/inline_args.h).
inline constexpr std::string_view kValueMarker = "inline-value";
inline constexpr std::string_view kValueSelfMarker = "inline-value-self";

// Returns whether a `param_registers` marker is any inline-string one.
bool is_marker(std::string_view marker);

// Returns whether a `param_registers` marker is a value one.
bool is_value_marker(std::string_view marker);

// Returns whether a marker names a register or a zero-page address,
// which is any marker but "" and the inline-string and value ones.
bool names_arrival(std::string_view marker);

// Returns whether a layout's register entry is the inline-string one.
bool is_register(const std::optional<std::string>& reg);

// Returns the index of `fn`'s inline-string parameter, or none.
std::optional<std::size_t> param_index(const c99_ast::Type_function_decl& fn);

// Returns the index of each function's inline-string parameter, by name,
// for the functions of `prog` that have one.
OrderedMap<std::string, std::size_t> param_indexes(const c99_ast::Program& prog);

// Returns whether `name` is the name string lifting gives a string
// literal (`str@N`). No name in the source can contain `@`.
bool is_lifted_literal(std::string_view name);

// Returns the lifted name of the string literal that `arg` is, after the
// type checker's array-to-pointer conversion and any casts to a pointer
// type, or none when `arg` is anything else.
std::optional<std::string> literal_argument(const c99_ast::Type_exp& arg);

// Returns whether `t` is a pointer to a const-qualified `char`,
// `signed char`, or `unsigned char`, the type an inline-string parameter
// has to have.
bool is_parameter_type(const c99_ast::Type_data_type& t);

}  // namespace c6502::passes::inline_string
