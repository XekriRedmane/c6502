// The part of a zero-page slot symbol that names the function owning
// the slot. zp_slot_naming.cpp implements these.
#pragma once

#include <string>
#include <string_view>
#include <utility>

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

// Returns the part of a parameter slot symbol that every byte of the
// parameter shares: `__zpabi_f__v` for `__zpabi_f__v_1`, since each
// byte of a parameter of more than one byte has a symbol of its own
// with a `_<k>` suffix (`param_slot_symbols`). Returns `name` itself
// for any other name, whose object is the one symbol and its offsets.
std::string_view slot_object(std::string_view name);

// Returns the symbol and offset that name the byte `offset` bytes past
// `name`. For a byte of a parameter of more than one byte, that is the
// symbol of the parameter byte it reaches and 0, such as
// `__zpabi_f__v_3` for `__zpabi_f__v_1` and 2, so that one byte always
// has one name. Any other name comes back with `offset`. An offset past
// the parameter's last byte gives a symbol that doesn't exist, but C
// gives such an access no meaning.
std::pair<std::string, long long> slot_byte(std::string_view name, long long offset);

}  // namespace c6502::passes
