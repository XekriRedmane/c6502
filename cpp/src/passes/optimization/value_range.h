// The range of values a TAC operand can hold, and the queries of integer
// types it is built on. Strength reduction, the narrowing of byte
// ranges, the unsigned compare of nonnegative values, and the jump
// threads read it.
#pragma once

#include <cstddef>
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

 private:
  struct Fact {
    std::string name;
    Interval range;
    int next = -1;
  };
  std::vector<int> block_of_;
  // The head of each block's list in `facts_`, which goes on into the
  // lists of the blocks that dominate it.
  std::vector<int> head_;
  std::vector<Fact> facts_;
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

// Returns the largest value `val` can hold when `range` proves it is
// never negative, or none.
std::optional<asdl::Int> max_value(const tac_ast::Type_val& val, const DefOf& def_of,
                                   const SymbolTable* symbols, const NameSet* ssa_dsts,
                                   const Site* site = nullptr);

}  // namespace c6502::passes::value_range
