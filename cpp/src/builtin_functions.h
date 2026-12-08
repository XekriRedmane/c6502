// The names of the compiler's builtins and the number of arguments each
// takes, the packed BCD arithmetic of the 6502's decimal mode, and the
// operations of <stdbit.h>, which constant folding, c99_to_tac, and the
// type checker compute with.
#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "asdl/runtime.h"

namespace c6502::builtin_functions {

inline constexpr std::string_view kBcdAdd = "__c6502_bcd_add";
inline constexpr std::string_view kBcdSub = "__c6502_bcd_sub";
// `ckd_add(result, a, b)` and `ckd_sub` of C23 (§7.20) in packed BCD,
// which store the sum or difference and return the carry or borrow out
// of the top byte.
inline constexpr std::string_view kBcdCkdAdd = "__c6502_bcd_ckd_add";
inline constexpr std::string_view kBcdCkdSub = "__c6502_bcd_ckd_sub";
// C23's checked integer arithmetic (§7.20), which <stdckdint.h> names
// `ckd_add`, `ckd_sub`, and `ckd_mul`. Each stores the exact result,
// wrapped to the type of `*result`, and returns whether that type can't
// hold it.
inline constexpr std::string_view kCkdAdd = "__c6502_ckd_add";
inline constexpr std::string_view kCkdSub = "__c6502_ckd_sub";
inline constexpr std::string_view kCkdMul = "__c6502_ckd_mul";
inline constexpr std::string_view kBinToBcd = "__c6502_bin_to_bcd";
inline constexpr std::string_view kResetStack = "__c6502_reset_stack";
// C23's `unreachable()` (§7.21.1), which <stddef.h> defines as a call
// of it. c99_to_tac lowers it to a `FunctionCall` of its own name and a
// `Ret`, so that the block it ends has no successor, and the TAC
// optimizer drops the paths into it once the value ranges have read
// their jumps (passes/optimization/unreachable_paths.h).
inline constexpr std::string_view kUnreachable = "__c6502_unreachable";

// The builtins that compile to one instruction on the status register:
// SEI, CLI, PHP, and PLP. Each lowers to a TAC `FunctionCall` and an asm
// `Call` of its own name, so every pass takes it for a call it can't
// see into, and `asm_to_asm2` writes the instruction in its place.
inline constexpr std::string_view kSei = "__c6502_sei";
inline constexpr std::string_view kCli = "__c6502_cli";
inline constexpr std::string_view kPhp = "__c6502_php";
inline constexpr std::string_view kPlp = "__c6502_plp";

// Returns whether `name` is one of `kSei`, `kCli`, `kPhp`, and `kPlp`.
bool is_status_builtin(std::string_view name);

// Returns how many bytes the status builtin `name` pushes on the
// hardware stack: 1 for `kPhp`, -1 for `kPlp`, which pulls one, and 0
// for any other name.
int status_stack_change(std::string_view name);

// C23's bit and byte utilities (§7.18), in the standard's order.
const std::vector<std::string_view>& stdbit_operations();

// The suffix of each <stdbit.h> function with a parameter of one type,
// and that type as `type_checking` names it.
const std::vector<std::pair<std::string_view, std::string_view>>& stdbit_suffixes();

// One <stdbit.h> builtin: its operation, and its suffix, which is none
// for the type-generic form.
struct StdbitBuiltin {
  std::string name;
  std::string_view operation;
  std::optional<std::string_view> suffix;
};

// Every <stdbit.h> builtin, `__c6502_stdc_<operation>` and then its
// five forms of one type for each operation in turn.
const std::vector<StdbitBuiltin>& stdbit_builtins();

// Returns the <stdbit.h> builtin named `name`, or null.
const StdbitBuiltin* find_stdbit_builtin(std::string_view name);

// Returns the number of arguments the builtin `name` takes, or none
// when `name` isn't a builtin.
std::optional<int> builtin_arity(std::string_view name);

// Returns whether `name` is a builtin.
bool is_builtin(std::string_view name);

// Returns whether `name` is `kCkdAdd`, `kCkdSub`, or `kCkdMul`.
bool is_ckd_builtin(std::string_view name);

// The accumulator and the carry after a decimal-mode ADC or SBC.
struct ByteResult {
  int a = 0;
  int carry = 0;
};

// Returns A and C after `ADC b` with the decimal flag set, A holding `a`
// and the carry `carry` (0 or 1). This is py65's decimal-mode `opADC`,
// for digits above 9 too.
ByteResult adc_byte(int a, int b, int carry);

// Returns A and C after `SBC b` with the decimal flag set, A holding `a`
// and the carry `carry` (1 for no borrow). This is py65's decimal-mode
// `opSBC`.
ByteResult sbc_byte(int a, int b, int carry);

// Returns `a + b` in packed BCD over `nbytes` bytes, as `CLC` and then
// an `ADC` per byte, low byte first, compute it. The carry out of the
// top byte is dropped.
asdl::Int bcd_add(asdl::Int a, asdl::Int b, int nbytes);

// Returns `a - b` in packed BCD over `nbytes` bytes, as `SEC` and then
// an `SBC` per byte, low byte first, compute it. The borrow out of the
// top byte is dropped.
asdl::Int bcd_sub(asdl::Int a, asdl::Int b, int nbytes);

// Returns whether `bcd_add(a, b, nbytes)` carries out of the top byte.
bool bcd_add_carries(asdl::Int a, asdl::Int b, int nbytes);

// Returns whether `bcd_sub(a, b, nbytes)` borrows out of the top byte,
// which leaves the carry clear.
bool bcd_sub_borrows(asdl::Int a, asdl::Int b, int nbytes);

// Returns the low 16 bits of `value` as five packed BCD digits, the ones
// in bits 0-3 and the ten-thousands in bits 16-19, as the runtime helper
// `bin16_to_bcd` computes them. The result is at most 0x65535.
asdl::Int bin_to_bcd(asdl::Int value);

// Returns the result of the <stdbit.h> `operation` (one of
// `stdbit_operations`) on `value` taken as an unsigned integer of
// `width` bits, from 1 to 64, as C23 §7.18 gives it. The rules for the
// most and least significant indexes, `first_...`, and `bit_ceil` are
// in the comment above the definition. Throws `InternalError` for an
// unknown operation.
asdl::Int stdbit(std::string_view operation, asdl::Int value, int width);

}  // namespace c6502::builtin_functions
