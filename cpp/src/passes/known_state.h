// A forward dataflow analysis of what A, X, Y, and the flags N, Z, C,
// and V hold before each instruction of a function's asm IR, as the
// code that `asm_to_asm2` and `asm_emit` write for it runs.
//
// The transfer function of an instruction first forgets every fact
// about a register or flag that `effects` (asm_effects.h) says the
// instruction's code writes, and then adds the facts it can show about
// the values written. A case the transfer function leaves out therefore
// loses facts and never makes one up. At a label the facts are those
// that hold on every way into it. cpp/tests/test_known_state.cpp proves
// the transfer function, the branch refinement, and the join on the
// emitted code of every instruction form, for every starting state that
// satisfies the facts before it.
//
// Memory isn't followed. The facts are about registers and flags only.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"

namespace c6502::passes {

// A byte a register is known to hold: `kUnknownByte`, a constant from 0
// to 255, or 256 plus the index of a symbol's byte in `SymbolBytes`.
using KnownByte = std::int16_t;
inline constexpr KnownByte kUnknownByte = -1;

// The `ImmLabelLow` and `ImmLabelHigh` operands that the known bytes of
// one analysis name, numbered in the order they're met.
class SymbolBytes {
 public:
  // Returns the known byte of an `ImmLabelLow` or `ImmLabelHigh`
  // operand, adding it to the table when it's new.
  KnownByte intern(const asm_ast::Type_operand& op);
  // Returns the known byte of `op` when the table has it, and
  // `kUnknownByte` otherwise.
  KnownByte find(const asm_ast::Type_operand& op) const;
  // Returns the operand of a known byte of 256 or more.
  const asm_ast::Type_operand& operand(KnownByte b) const { return ops_.at(b - 256); }

 private:
  std::vector<asm_ast::Type_operand> ops_;
};

// What is known at one point of a function.
struct KnownState {
  // Whether some path from the function's entry reaches the point. A
  // point no path reaches has every fact, so the fields below say
  // nothing there.
  bool reached = false;
  // The bytes A, X, and Y hold, indexed by `reg_index`.
  std::array<KnownByte, 3> reg = {kUnknownByte, kUnknownByte, kUnknownByte};
  // The pairs of registers that hold the same value, as `kSameAX`,
  // `kSameAY`, and `kSameXY`.
  std::uint8_t same = 0;
  // The values of N, Z, C, and V: 0, 1, or -1 when unknown.
  std::int8_t n = -1;
  std::int8_t z = -1;
  std::int8_t c = -1;
  std::int8_t v = -1;
  // The registers whose value N and Z were set from: N is the value's
  // bit 7, and Z is set if and only if the value is 0.
  Locs nz = 0;
  // The registers r for which Z is set if and only if r holds `cmp_k`,
  // as a `CMP #cmp_k`, `CPX`, or `CPY` leaves it. `cmp_k` is 0 when
  // `cmp` is empty.
  Locs cmp = 0;
  std::uint8_t cmp_k = 0;

  bool operator==(const KnownState&) const = default;
};

inline constexpr std::uint8_t kSameAX = 1;
inline constexpr std::uint8_t kSameAY = 2;
inline constexpr std::uint8_t kSameXY = 4;

// Returns 0 for A, 1 for X, and 2 for Y.
int reg_index(Locs reg);

// Returns the state of the function's entry, where nothing is known.
KnownState entry_state();

// The calling conventions the analysis takes, beyond what the emitted
// code of each instruction shows.
struct KnownStateOptions {
  // The functions whose N and Z reflect A when they return, which
  // `apply_nz_returns` makes them do, so that N and Z reflect A after a
  // call of one. Null before that pass has run.
  const NameSet* nz_returns = nullptr;
};

// Returns the state after `instr`, which falls through, from the state
// `s` before it. `symbols` takes the symbols' bytes that `instr` loads.
KnownState transfer(const asm_ast::Type_instruction& instr, const KnownState& s,
                    SymbolBytes& symbols, const KnownStateOptions& options = {});

// Returns the state on the way out of a branch on `cond` in the state
// `s`, where the branch is taken when `taken` is set and falls through
// otherwise. A way that the facts of `s` rule out isn't reached.
KnownState refine(const KnownState& s, const asm_ast::Type_condition& cond, bool taken);

// Returns the facts that hold in both `s` and `t`.
KnownState join(const KnownState& s, const KnownState& t);

// The states of one function. It keeps a view of the instructions, which
// have to outlive it and stay unchanged while it's used.
class KnownStateAnalysis {
 public:
  explicit KnownStateAnalysis(Instrs instrs, KnownStateOptions options = {});

  // Returns the state before `instrs[i]`.
  const KnownState& before(std::size_t i) const { return before_.at(i); }
  // Returns the state on the way from `instrs[i]` to `instrs[i + 1]`,
  // which no path reaches after a jump or a return.
  KnownState after(std::size_t i) const;
  // Returns the state on the way from the `Branch` or `Jump` at
  // `instrs[i]` to its target.
  KnownState taken(std::size_t i) const;

  // Returns the constant byte that `reg` holds in `s`.
  std::optional<int> constant(const KnownState& s, Locs reg) const;
  // Returns the byte that `reg` holds in `s`, as an `Imm`, an
  // `ImmLabelLow`, or an `ImmLabelHigh`.
  std::optional<asm_ast::Type_operand> value(const KnownState& s, Locs reg) const;
  // Returns whether `reg` holds the value of `op` in `s`, where `op` is
  // an `Imm`, an `ImmLabelLow`, an `ImmLabelHigh`, or a register.
  bool holds(const KnownState& s, Locs reg, const asm_ast::Type_operand& op) const;

 private:
  Instrs instrs_;
  KnownStateOptions options_;
  // `after` adds no symbol, since the sweeps met every one, but goes
  // through the same `transfer`.
  mutable SymbolBytes symbols_;
  std::vector<KnownState> before_;
};

}  // namespace c6502::passes
