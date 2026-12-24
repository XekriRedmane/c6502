// The range of values a TAC operand can hold, and the queries of integer
// types it is built on. Strength reduction, the narrowing of byte
// ranges, the unsigned compare of nonnegative values, and the jump
// threads read it.
#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "asdl/runtime.h"
#include "c99_ast.h"
#include "passes/asm_context.h"
#include "passes/optimization/framework.h"
#include "passes/type_checking.h"
#include "tac_ast.h"

namespace c6502::passes::value_range {

// Returns the instruction that defines a Var, or null when there is
// none. `max_value` consults it only for the names in `ssa_dsts`.
using DefOf = std::function<const tac_ast::Type_instruction*(const tac_ast::Var&)>;

// The values from `lo` to `hi`, both included, read at the operand's
// own type, so that a signed type's may be negative.
struct Interval {
  asdl::Int lo = 0;
  asdl::Int hi = 0;
  bool operator==(const Interval&) const = default;
};

// The ranges that a function's conditional jumps prove for its SSA
// names in each basic block. A jump on `x < k` with a constant `k`
// bounds `x` in the block it jumps to and in the block it falls into,
// each when the jump's block is its only predecessor, and in every
// block that block dominates, since an SSA name keeps the value the
// jump tested.
// The bound reaches the source of an extend or a copy of `x` too, when
// the conversion keeps every value of the range.
class Guards {
 public:
  // Returns the instruction at an index, or null where there is none
  // (an instruction a pass dropped).
  using At = std::function<const tac_ast::Type_instruction*(std::size_t)>;

  Guards(std::size_t count, const At& at, const SymbolTable* symbols, const NameSet* ssa_dsts);

  // Returns the block of the instruction at `index`, or -1 past the end.
  int block_at(std::size_t index) const;
  // Returns the range the jumps prove for `name` in `block`, or none.
  std::optional<Interval> fact(std::string_view name, int block) const;
  // Returns the block whose instructions define `name`, or -1.
  int def_block(std::string_view name) const;
  // Returns the range the jumps prove for `name` on the edge from the
  // block that starts with the label `pred` into `block`, which is what
  // they prove in `pred` together with what the jump that ends `pred`
  // proves on the edge. Returns none when they prove nothing, and when
  // no such edge exists.
  std::optional<Interval> edge_fact(std::string_view name, std::string_view pred, int block) const;

 private:
  struct Fact {
    std::string name;
    Interval range;
    int next = -1;
  };
  std::optional<Interval> facts_from(std::string_view name, int head) const;

  std::vector<int> block_of_;
  // The head of each block's list in `facts_`, which goes on into the
  // lists of the blocks that dominate it.
  std::vector<int> head_;
  std::vector<Fact> facts_;
  // The blocks that each block jumps to and falls into, or -1, and the
  // heads of the lists that hold on those two edges.
  std::vector<int> taken_;
  std::vector<int> fall_;
  std::vector<int> taken_head_;
  std::vector<int> fall_head_;
  std::map<std::string, int, std::less<>> label_block_;
  std::map<std::string, std::size_t, std::less<>> def_idx_;
};

// Where a query is asked: the guards of the function and the index of
// the instruction that reads the operand.
struct Site {
  const Guards* guards = nullptr;
  std::size_t at = 0;
};

// Returns the guards of a `RuleSet` sweep's instructions, built at the
// first call.
const Guards& guards_of(framework::RuleEnv& env, const framework::PassContext& ctx);

// Returns the byte width of the integer type `t`, or none for any other
// type. A pointer, a floating type, an aggregate, and a bit-precise
// type are none.
std::optional<int> int_width(const c99_ast::Type_data_type& t);

// Returns the largest value of the integer type `t`, or none for a type
// that isn't one.
std::optional<asdl::Int> type_max(const c99_ast::Type_data_type& t);

// Returns whether `t`, without its qualifiers, is `char` or one of the
// unsigned integer types.
bool is_unsigned_type(const c99_ast::Type_data_type& t);

// Returns the range of the integer operand `val`, or none for an
// operand that isn't an integer. A Var is bounded by its type, for a
// name in `ssa_dsts` by the instruction `def_of` gives it, by the rules
// at the top of value_range.cpp, and with a `site` by the jumps that
// guard the site. `symbols`, `ssa_dsts`, and `site` may be null.
std::optional<Interval> range(const tac_ast::Type_val& val, const DefOf& def_of,
                              const SymbolTable* symbols, const NameSet* ssa_dsts,
                              const Site* site = nullptr);

// Returns the range of the result of `ins`, an instruction at `site`
// whose destination has the type `t`, or none.
std::optional<Interval> def_range(const tac_ast::Type_instruction& ins,
                                  const c99_ast::Type_data_type& t, const DefOf& def_of,
                                  const SymbolTable* symbols, const NameSet* ssa_dsts,
                                  const Site* site = nullptr);

// Returns the values that the byte operand `val` holds in its countdown
// reading, or none. That reading is the signed one for a signed byte,
// and for an unsigned byte the unsigned one with 255 read as -1. A loop
// counter that steps down past 0 to 255, and is tested against 255, has
// no interval as its own range, and one from -1 up in this reading. The
// arguments are those of `range`.
std::optional<Interval> countdown_range(const tac_ast::Type_val& val, const DefOf& def_of,
                                        const SymbolTable* symbols, const NameSet* ssa_dsts,
                                        const Site* site = nullptr);

// Returns how many times the walks of this file's queries have computed
// an SSA name's range from its definition since the process started, so
// that a test can bound the work of a compile. A range read from a
// walk's memo isn't counted.
std::uint64_t definition_walks();

// Returns the largest value `val` can hold when `range` proves it is
// never negative, or none.
std::optional<asdl::Int> max_value(const tac_ast::Type_val& val, const DefOf& def_of,
                                   const SymbolTable* symbols, const NameSet* ssa_dsts,
                                   const Site* site = nullptr);

// Returns the bits that may be one in the integer operand `val`, read as
// its bit pattern at its type's width, or none for an operand that isn't
// an integer of 1, 2, 4, or 8 bytes. A bit outside the mask is zero in
// every value `val` can hold. The rules of `bits` below give a
// definition's mask, the range of each SSA name narrows it too, and the
// arguments are those of `range`.
std::optional<std::uint64_t> possible_bits(const tac_ast::Type_val& val, const DefOf& def_of,
                                           const SymbolTable* symbols, const NameSet* ssa_dsts,
                                           const Site* site = nullptr);

// The transfer functions of `possible_bits`. Each takes the masks of the
// bits that may be one in its operands and returns the mask of the bits
// that may be one in the result, at `width` bits, from 1 to 64. Every
// function is monotone: a larger operand mask never gives a smaller
// result.
namespace bits {

// Returns the mask of `width` ones.
std::uint64_t all(int width);
// `a + b`, modulo 2^width. A bit may be one when either operand's may
// be or when a carry may come into it.
std::uint64_t add(std::uint64_t a, std::uint64_t b, int width);
// `a * b`, modulo 2^width, as the sum of `a << j` over the bits `j` of
// `b`. Signed operands give the same bits, since the low `width` bits of
// a product don't depend on signedness.
std::uint64_t multiply(std::uint64_t a, std::uint64_t b, int width);
// `a << k`. A count of `width` or more, which C leaves undefined, gives
// every bit.
std::uint64_t shift_left(std::uint64_t a, int k, int width);
// `a >> k`, which copies the sign bit into the bits it frees when
// `is_signed`. A count of `width` or more gives every bit.
std::uint64_t shift_right(std::uint64_t a, int k, int width, bool is_signed);
// The extend of a `from`-bit value to `to` bits, which copies the sign
// bit into the new bits when `is_signed`.
std::uint64_t extend(std::uint64_t a, int from, int to, bool is_signed);
// The values of `r`, read at `width` bits. A range that may be negative
// gives every bit.
std::uint64_t of_interval(const Interval& r, int width);

}  // namespace bits

}  // namespace c6502::passes::value_range
