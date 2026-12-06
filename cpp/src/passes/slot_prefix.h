// The part of a zero-page slot symbol that names the function owning
// the slot. zp_slot_naming.cpp implements these.
#pragma once

#include <string>
#include <string_view>

namespace c6502::passes {

// Returns the text that every zero-page slot symbol of the function
// `fn_name` starts with: `__zpabi_<fn>__` for its parameter bytes and
// `__local_<fn>__` for its pool bytes. A function name that holds `__`
// or ends with `_` is spelled with each `_` turned into `@`, which no C
// identifier holds. The spelling then never holds `__` or ends with
// `_`, so the first `__` after `__zpabi_` or `__local_` ends the
// function's part of any slot symbol, and two functions' prefixes never
// start each other's symbols. Without the escape, `f`'s parameter
// `g__x` and `f__g`'s parameter `x` would both be `__zpabi_f__g__x`.
std::string zpabi_slot_prefix(std::string_view fn_name);
std::string local_slot_prefix(std::string_view fn_name);

// Returns the start of a slot symbol up to and including the first `__`
// after `__zpabi_` or `__local_`, which is the owning function's
// `zpabi_slot_prefix` or `local_slot_prefix`, or "" for any other name.
std::string_view slot_owner_prefix(std::string_view name);

}  // namespace c6502::passes
