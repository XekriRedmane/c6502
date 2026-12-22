// A forward dataflow analysis of what A, X, Y, the flags N, Z, C, and
// V, and bytes of memory hold before each instruction of a function's
// asm IR, as the code that `asm_to_asm2` and `asm_emit` write for it
// runs.
//
// The transfer function of an instruction first forgets every fact
// about a register or flag that `effects` (asm_effects.h) says the
// instruction's code writes, every fact about a byte that
// `memory_effects` says it may write by the alias query of
// asm_aliasing.h, and every fact about a byte whose address it may
// change. Then it adds the facts it can show about the values written.
// A case the transfer function leaves out therefore loses facts and
// never makes one up. At a label the facts are those that hold on every
// way into it. cpp/tests/test_known_state.cpp proves the transfer
// function, the branch refinement, and the join on the emitted code of
// every instruction form, for every starting state that satisfies the
// facts before it and the conventions the alias query takes.
//
// A volatile access can find a byte changed since the last access, so
// the analysis forgets every fact about a byte that a volatile `Mov`
// may reach, before the move and after it. The move then makes the
// facts a non-volatile one makes about its other operand and the
// registers. The `is_volatile` bit doesn't say which operand is
// volatile, which may be a `register volatile` variable in Y or one byte
// of a move between two bytes of memory. The analysis takes an operand
// to be ordinary memory when it's a byte of a pseudo, the frame, the soft
// stack, or a zero-page slot, and a non-volatile access of the function
// names it. Those bytes hold automatic objects and temporaries, never a
// device's register, and the compiler marks every access of a volatile
// one.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <vector>

#include "asm_ast.h"
#include "passes/asm_aliasing.h"
#include "passes/asm_context.h"
#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"

namespace c6502::passes {

// A byte a register is known to hold: `kUnknownByte`, a constant from 0
// to 255, or 256 plus the index of a symbol's byte in `StateNames`.
using KnownByte = std::int16_t;
inline constexpr KnownByte kUnknownByte = -1;

// The location of a byte of memory that a fact is about, as its number
// in `StateNames`.
using LocId = std::uint16_t;

// The operands that the states of one analysis name by number. These
// are the `ImmLabelLow` and `ImmLabelHigh` operands of the known bytes
// and the locations of the bytes of memory that facts are about. Each
// is numbered in the order it's met, which keeps a state free of
// strings and cheap to copy.
class StateNames {
 public:
  // Returns the known byte of an `ImmLabelLow` or `ImmLabelHigh`
  // operand, adding it to the table when it's new.
  KnownByte intern(const asm_ast::Type_operand& op);
  // Returns the known byte of `op` when the table has it, and
  // `kUnknownByte` otherwise.
  KnownByte find(const asm_ast::Type_operand& op) const;
  // Returns the operand of a known byte of 256 or more.
  const asm_ast::Type_operand& operand(KnownByte b) const { return ops_.at(b - 256); }

  // Returns the number of a location that `fact_loc` gives, adding it to
  // the table when it's new.
  LocId intern_loc(const MemLoc& loc);
  // Returns the number of `loc` when the table has it.
  std::optional<LocId> find_loc(const MemLoc& loc) const;
  const MemLoc& loc(LocId id) const { return locs_[id]; }
  // Returns the place of location `id` in the order of the locations'
  // operands, which is the order of `KnownState::mem`. Numbering a new
  // location moves the places of others but keeps their order.
  std::uint16_t rank(LocId id) const { return rank_[id]; }

 private:
  std::vector<asm_ast::Type_operand> ops_;
  std::vector<MemLoc> locs_;
  // `sorted_` holds the numbers of `locs_` in the order of their
  // operands, and `rank_` holds the place of each number in `sorted_`.
  std::vector<LocId> sorted_;
  std::vector<std::uint16_t> rank_;
};

// The bit of a byte's value that C holds, as `ASL A` or `ROL A` (bit
// 7) and `LSR A` or `ROR A` (bit 0) of A holding the byte leave it.
inline constexpr std::uint8_t kCarryBit0 = 1;
inline constexpr std::uint8_t kCarryBit7 = 2;

// Bounds the constants a byte is known to differ from, which keeps
// `Excluded` to eight bytes. A chain `CMP #1; BEQ; CMP #2; BEQ; ...`
// that falls through adds one for each compare.
inline constexpr std::size_t kMaxExcluded = 7;

// The constants that a byte whose value isn't known differs from, in
// increasing order. On the way where Z is clear, the byte differs from
// k after a `CMP #k` of it, and from 0 after an instruction whose N and
// Z reflect it. Adding one to a full set drops the largest, which loses
// a fact and never makes a wrong one.
struct Excluded {
  std::array<std::uint8_t, kMaxExcluded> values{};
  std::uint8_t count = 0;

  bool empty() const { return count == 0; }
  bool contains(int k) const;
  void add(int k);
  void add(const Excluded& other);
  void remove(int k);
  // Keeps the constants that `other` holds too.
  void keep_common(const Excluded& other);

  bool operator==(const Excluded&) const = default;
};

// What is known of one byte of memory. A fact names the byte by the
// number in `StateNames` of the location `operand_loc` gives its
// operand, so that `ZP($80)+1` and `ZP($81)` name one byte, and the byte
// is the one the location names with the registers and memory as they
// are at the point.
struct MemFact {
  LocId loc = 0;
  // The byte's value.
  KnownByte value = kUnknownByte;
  // The registers that hold the byte's value.
  Locs regs = 0;
  // Whether N and Z were set from the byte's value.
  bool nz = false;
  // The bit of the byte's value that C holds: 0, `kCarryBit0`, or
  // `kCarryBit7`.
  std::uint8_t carry = 0;
  // Whether the byte holds 0 when C is clear, as an `SBC #0` of A
  // holding the byte leaves C. The `SBC #0` clears C only when C was
  // clear before it and A held 0.
  bool zero_if_cc = false;
  // The facts with the same class, when it isn't 0, are of bytes that
  // hold the same value.
  std::uint8_t cls = 0;
  // The constants the byte differs from. The set is empty when `value`
  // is a constant.
  Excluded ne;

  bool operator==(const MemFact&) const = default;
};

// What is known at one point of a function.
struct KnownState {
  // Whether some path from the function's entry reaches the point. A
  // point no path reaches has every fact, so the fields below say
  // nothing there.
  bool reached = false;
  // The bytes A, X, and Y hold, indexed by `reg_index`.
  std::array<KnownByte, 3> reg = {kUnknownByte, kUnknownByte, kUnknownByte};
  // The constants A, X, and Y differ from, indexed by `reg_index`. The
  // set of a register that holds a constant is empty.
  std::array<Excluded, 3> reg_ne{};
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
  // Whether A holds $FF when C is clear, as an `SBC #0` leaves them.
  bool a_ff_if_cc = false;
  // The bytes of memory something is known of, in the order of their
  // locations, at most `kMaxMemFacts` of them. A fact says what its byte
  // holds and which registers and other bytes hold the same value, and
  // the facts of one value all say the same about it.
  std::vector<MemFact> mem;

  bool operator==(const KnownState&) const = default;
};

// Bounds the memory facts a state keeps, since mem_const_prop builds
// the analysis for every function a peephole sweep changes and each
// state is copied at every instruction. A fact over the cap is dropped,
// which loses a rewrite and never makes a wrong one.
inline constexpr std::size_t kMaxMemFacts = 64;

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
  // The context and the options of the alias query that the analysis
  // forgets the facts about memory by. Without a context, memory isn't
  // followed.
  const AsmContext* ctx = nullptr;
  MayAliasOptions alias;
  // The locations (`fact_loc`) of the bytes that the analysis treats as
  // ordinary memory at a volatile `Mov`, as the comment at the top
  // describes. With null, the transfer function treats every byte a
  // volatile `Mov` names as volatile. `KnownStateAnalysis` fills it in
  // from the function's instructions.
  const std::vector<MemLoc>* plain = nullptr;
};

// Returns the location a fact about the byte that `op` names has, or
// none when `op` isn't a byte the analysis follows.
std::optional<MemLoc> fact_loc(const asm_ast::Type_operand& op);

// Returns whether `op` names a byte of a pseudo, of the frame or the
// soft stack, or of a zero-page slot, which hold the program's automatic
// objects and the compiler's temporaries and are never a device's
// register. The analysis can keep facts about such a byte across a
// volatile `Mov` (`KnownStateOptions::plain`).
bool compiler_owned(const asm_ast::Type_operand& op);

// Returns the fact of `s` about the byte that `op` names, or null.
const MemFact* find_fact(const KnownState& s, const asm_ast::Type_operand& op,
                         const StateNames& names);

// Returns the state after `instr`, which falls through, from the state
// `s` before it. `names` numbers the symbols' bytes and the locations of
// `s` and of the result, and takes those that `instr` adds.
KnownState transfer(const asm_ast::Type_instruction& instr, const KnownState& s,
                    StateNames& names, const KnownStateOptions& options = {});

// Returns the same, with the instruction's effects and memory effects
// given.
KnownState transfer(const asm_ast::Type_instruction& instr, const Effects& e,
                    const MemEffects& me, const KnownState& s, StateNames& names,
                    const KnownStateOptions& options);

// Returns the state on the way out of a branch on `cond` in the state
// `s`, where the branch is taken when `taken` is set and falls through
// otherwise. A way that the facts of `s` rule out isn't reached.
KnownState refine(const KnownState& s, const asm_ast::Type_condition& cond, bool taken,
                  const StateNames& names);

// Returns the facts that hold in both `s` and `t`.
KnownState join(const KnownState& s, const KnownState& t, const StateNames& names);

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
  // Returns the state after `instr`, which falls through, from the state
  // `s`, with the symbols' bytes and the locations numbered as in this
  // analysis's states.
  // `instr` needn't be one of the function's instructions.
  KnownState step(const asm_ast::Type_instruction& instr, const KnownState& s) const;
  // Returns the state after `instrs[i]`, which falls through, from the
  // state `s` in place of the one before it.
  KnownState step_at(std::size_t i, const KnownState& s) const;

  // Returns the constant byte that `reg` holds in `s`.
  std::optional<int> constant(const KnownState& s, Locs reg) const;
  // Returns the byte that `reg` holds in `s`, as an `Imm`, an
  // `ImmLabelLow`, or an `ImmLabelHigh`.
  std::optional<asm_ast::Type_operand> value(const KnownState& s, Locs reg) const;
  // Returns whether `reg` holds the value of `op` in `s`, where `op` is
  // an `Imm`, an `ImmLabelLow`, an `ImmLabelHigh`, a register, or a byte
  // of memory.
  bool holds(const KnownState& s, Locs reg, const asm_ast::Type_operand& op) const;

  // Returns the value the byte of memory `byte` holds in `s`, as an
  // `Imm`, an `ImmLabelLow`, or an `ImmLabelHigh`.
  std::optional<asm_ast::Type_operand> mem_value(const KnownState& s,
                                                 const asm_ast::Type_operand& byte) const;
  // Returns whether the byte of memory `byte` holds the value of `op` in
  // `s`, where `op` is what `holds` takes.
  bool mem_holds(const KnownState& s, const asm_ast::Type_operand& byte,
                 const asm_ast::Type_operand& op) const;
  // Returns the other bytes of memory that hold the same value as
  // `byte` in `s`, as operands.
  std::vector<asm_ast::Type_operand> same_bytes(const KnownState& s,
                                                const asm_ast::Type_operand& byte) const;
  // Returns whether N and Z were set from the value the byte of memory
  // `byte` holds in `s`.
  bool nz_from(const KnownState& s, const asm_ast::Type_operand& byte) const;
  // Returns the bit of the value of the byte of memory `byte` that C
  // holds in `s`: 0, `kCarryBit0`, or `kCarryBit7`.
  std::uint8_t carry_bit(const KnownState& s, const asm_ast::Type_operand& byte) const;

  // Returns the effects and the memory effects of `instrs[i]`.
  const Effects& effects_of(std::size_t i) const { return effects_.at(i); }
  const MemEffects& memory_of(std::size_t i) const { return memory_.at(i); }

  // Returns the table that this analysis's states name their symbols'
  // bytes and locations by, for `join` and `refine`.
  const StateNames& names() const { return names_; }

 private:
  Instrs instrs_;
  KnownStateOptions options_;
  // The list `options_.plain` points at when the analysis made it.
  std::shared_ptr<const std::vector<MemLoc>> plain_;
  mutable StateNames names_;
  std::vector<Effects> effects_;
  std::vector<MemEffects> memory_;
  std::vector<KnownState> before_;
};

}  // namespace c6502::passes
