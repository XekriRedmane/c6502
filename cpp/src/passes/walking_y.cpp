// Keeps Y at 0 through a loop, and walks a pointer with Y.
//
// The code for a loop that reads through a zero-page pointer has an
// `LDY #0` in front of each access, because `asm_emit` gives each
// `IndirectZp(p, 0)` operand its own setup, and `y_peephole` keeps the
// first one after each label. A pointer stepped by one is incremented
// in memory.
//
//     .loop:                     LDY #0
//     LDY #0                     .loop:
//     LDA (p),Y                  LDA (p),Y
//     INC p           ->         INY
//     BNE .done                  BNE .done
//     INC p+1                    INC p+1
//     .done:                     .done:
//     ...                        ...
//     BNE .loop                  BNE .loop
//
// The pass takes two steps on each loop, innermost first.
//
// Step 1 keeps Y at 0. In a loop where every write of Y sets it to 0,
// which is an `LDY #0` or the setup of an `Indirect(0)` or
// `IndirectZp(p, 0)` operand, Y holds 0 wherever the loop reads it, as
// long as the loop reads no Y that came from before it. One `LDY #0` on
// each way into the loop then replaces the explicit loads, and the
// operands become `IndirectY` and `IndirectZpY(p)`. The step is taken
// only when
//
//   * every way into the loop from outside reaches one label of it,
//     either by falling into the header or by a `JMP` with no register
//     arguments, so that the new load goes before the header or before
//     each such `JMP`;
//   * the loop has no other write of Y, and no call that doesn't
//     preserve Y;
//   * Y is dead at that label, so nothing reads a Y from before the
//     loop, and dead at every exit, since after step 2 Y holds the
//     pointer's offset there;
//   * N and Z are dead at that label, where the new load sets them, and
//     after each removed `LDY #0` and each store whose setup is gone,
//     since those left N and Z from the load of Y.
//
// Each `LDY #0` removed or added is 2 bytes, and each `INC p` that step
// 2 turns into an `INY` saves 1. The pass rewrites the loop when the
// bytes saved are positive, or zero with at least one load removed. A
// load counts as removed only when `y_peephole` would have kept it,
// which it does for the first load after a call, and after a label
// unless `y_peephole` follows Y into the label and every way in
// carries a 0. Without step 2,
// the accesses after the loop's fall-through exit, up to the
// next label, also lose their setups and read the 0 that the loop
// leaves in Y. `y_peephole` would drop those setups by following Y from
// the last load in the loop, and step 1 removes that load.
//
// Step 2 walks a pointer. After step 1, when the only reads of Y in the
// loop are accesses through one zero-page pointer `p` with Y = 0, and
// the loop changes `p` only by the chain `INC p; BNE l; INC p+1; l:`,
// the chain can step Y instead: `INY; BNE l; INC p+1; l:`. The address
// the loop reads is then `p + Y`, the same as before. `(p),Y` adds Y to
// all 16 bits of `p`, so a page crossing of `p + Y` takes no code, and
// when `INY` wraps Y from 255 to 0, `INC p+1` adds back the 256 that Y
// lost. A walk of any length therefore reads the same addresses. The
// step is taken only when
//
//   * both bytes of `p` are compiler slots (`__local_*`, `__zpabi_*`, or
//     `ZP` bytes), so that their value after a return doesn't matter;
//   * the loop has no other read or write of either byte of `p`, and no
//     access through a pointer that overlaps it;
//   * both bytes of `p` are dead at every exit, since `p` no longer
//     holds the address the loop reached;
//   * N and Z are dead at each chain's label, since `INY` sets them from
//     Y where `INC p` set them from `p`.
//
// A loop whose pointer is read after the loop would need `p + Y` added
// back into `p` at each exit, 10 bytes, which costs more than the step
// saves in the loops seen so far, so that case is left alone.
#include "passes/walking_y.h"

#include <algorithm>
#include <cstddef>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "passes/asm_aliasing.h"
#include "passes/asm_effects.h"
#include "passes/asm_licm.h"
#include "passes/asm_liveness.h"
#include "passes/asm_operands.h"
#include "passes/operand_rewrite.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::Int;
using ::c6502::asdl::isa;

using InstrVec = std::vector<ir::Type_instruction>;

const ir::Type_operand kRegY = ir::Reg{.reg = ir::Y{}};

bool is_zero_load_y(const ir::Type_instruction& ins) {
  const auto* mov = as<ir::Mov>(ins);
  if (mov == nullptr || !is_reg_y(mov->dst)) {
    return false;
  }
  const auto* imm = as<ir::Imm>(mov->src);
  return imm != nullptr && imm->value == 0;
}

// Returns whether `op` is lowered with an `LDY #0` setup.
bool zero_setup(const ir::Type_operand& op) {
  if (const auto* ind = as<ir::Indirect>(op)) {
    return ind->offset == 0;
  }
  if (const auto* z = as<ir::IndirectZp>(op)) {
    return z->offset == 0;
  }
  return false;
}

bool has_setup(const ir::Type_operand& op) {
  return isa<ir::Indirect, ir::IndirectZp, ir::Frame, ir::Stack>(op);
}

// What an instruction of the loop does to Y.
enum class YUse {
  kNone,       // leaves Y alone
  kZeroLoad,   // `LDY #0`
  kZeroSetup,  // has operands lowered with `LDY #0`, and no other write of Y
  kOther,      // writes Y some other way, or can't be followed
};

YUse y_use(const ir::Type_instruction& ins) {
  if (is_zero_load_y(ins)) {
    return YUse::kZeroLoad;
  }
  if (isa<ir::FunctionPrologue, ir::AllocateStack, ir::JumpTable, ir::Phi, ir::DecimalArith>(
          ins)) {
    return YUse::kOther;
  }
  if (const auto* pop = as<ir::Pop>(ins); pop != nullptr && is_reg_y(pop->dst)) {
    return YUse::kOther;
  }
  if (const auto* inc = as<ir::Inc>(ins); inc != nullptr && is_reg_y(inc->dst)) {
    return YUse::kOther;
  }
  if (const auto* dec = as<ir::Dec>(ins); dec != nullptr && is_reg_y(dec->dst)) {
    return YUse::kOther;
  }
  if (isa<ir::Call>(ins)) {
    return call_preserves(ins, "Y") ? YUse::kNone : YUse::kOther;
  }
  if (const auto* mov = as<ir::Mov>(ins); mov != nullptr && is_reg_y(mov->dst)) {
    return is_reg_y(mov->src) ? YUse::kNone : YUse::kOther;
  }
  bool zero = false;
  bool other = false;
  for_each_operand<true>(ins, [&](const ir::Type_operand& op) {
    if (zero_setup(op)) {
      zero = true;
    } else if (has_setup(op)) {
      other = true;
    }
  });
  if (other) {
    return YUse::kOther;
  }
  if (!zero) {
    return YUse::kNone;
  }
  // The pass follows the setup of these kinds only, since `asm_emit`
  // writes each of them with the setup right in front of its one access.
  if (!isa<ir::Mov, ir::Compare, ir::Add, ir::Sub, ir::And, ir::Or, ir::Xor>(ins)) {
    return YUse::kOther;
  }
  return YUse::kZeroSetup;
}

void drop_setups(ir::Type_instruction& ins) {
  for_each_operand_mut(ins, [](ir::Type_operand& op) {
    if (const auto* ind = as<ir::Indirect>(op); ind != nullptr && ind->offset == 0) {
      op = ir::IndirectY{};
    } else if (const auto* z = as<ir::IndirectZp>(op); z != nullptr && z->offset == 0) {
      op = ir::IndirectZpY{.address = z->address};
    }
  });
}

// Returns whether `drop_setups` changes the N and Z that `ins` leaves,
// by the effects of the code `asm_emit` writes for each. They change
// for a store, whose `LDY #0` is the last write of N and Z.
bool flags_from_setup(const ir::Type_instruction& ins) {
  ir::Type_instruction stepped = ins;
  drop_setups(stepped);
  const Effects before = effects(ins);
  const Effects after = effects(stepped);
  return (before.writes & kLocNZ) != (after.writes & kLocNZ) || before.nz != after.nz;
}

}  // namespace

namespace walking_y {

std::optional<Int> zp_byte(const ir::Type_operand& op, const SymbolAddrs* zp_symbols) {
  if (const auto* z = as<ir::ZP>(op)) {
    return z->address + z->offset;
  }
  if (const auto* d = as<ir::Data>(op); d != nullptr && zp_symbols != nullptr) {
    if (const auto it = zp_symbols->find(d->name); it != zp_symbols->end()) {
      return it->second + d->offset;
    }
  }
  return std::nullopt;
}

bool is_slot_byte(const ir::Type_operand& op) {
  if (isa<ir::ZP>(op)) {
    return true;
  }
  const auto* d = as<ir::Data>(op);
  return d != nullptr && (d->name.starts_with("__local_") || d->name.starts_with("__zpabi_"));
}

}  // namespace walking_y

namespace {

using walking_y::is_slot_byte;
using walking_y::zp_byte;

// Returns a mask of the bytes of the pointer at `p` that `op` may name,
// or reach through a pointer that overlaps them, with bit 0 for `p` and
// bit 1 for `p+1`.
unsigned pointer_bytes(const ir::Type_operand& op, Int p, const SymbolAddrs* zp_symbols) {
  const auto pair_at = [&](Int a) {
    return (a == p - 1 || a == p ? 1U : 0U) | (a == p || a == p + 1 ? 2U : 0U);
  };
  if (const auto* z = as<ir::IndirectZp>(op)) {
    return pair_at(z->address);
  }
  if (const auto* z = as<ir::IndirectZpY>(op)) {
    return pair_at(z->address);
  }
  if (const auto addr = zp_byte(op, zp_symbols)) {
    return (*addr == p ? 1U : 0U) | (*addr == p + 1 ? 2U : 0U);
  }
  // A slot that `zp_symbols` doesn't resolve may be either byte.
  if (const auto* d = as<ir::Data>(op); d != nullptr && is_zp_symbol(d->name)) {
    return 3U;
  }
  return 0U;
}

bool touches_pointer(const ir::Type_operand& op, Int p, const SymbolAddrs* zp_symbols) {
  return pointer_bytes(op, p, zp_symbols) != 0U;
}

}  // namespace

namespace walking_y {

// A byte is dead when, on every path forward, a `Mov` writes it before
// anything reads it, or the function returns. A call doesn't read the
// caller's slots, so the walk goes past it.
bool pointer_dead_at(Instrs instrs, const LabelMap& labels, std::size_t start, Int p,
                     const SymbolAddrs* zp_symbols, bool high_only) {
  std::vector<std::pair<std::size_t, unsigned>> stack{{start, high_only ? 1U : 0U}};
  std::set<std::pair<std::size_t, unsigned>> seen;
  while (!stack.empty()) {
    auto [idx, written] = stack.back();
    stack.pop_back();
    for (; idx < instrs.size(); ++idx) {
      if (!seen.insert({idx, written}).second) {
        break;
      }
      const auto& ins = instrs[idx];
      if (isa<ir::Ret, ir::Return>(ins)) {
        break;
      }
      if (isa<ir::JumpTable>(ins)) {
        return false;
      }
      const auto read = [&](const ir::Type_operand& op) {
        return (pointer_bytes(op, p, zp_symbols) & ~written) != 0U;
      };
      if (const auto* mov = as<ir::Mov>(ins)) {
        if (read(mov->src)) {
          return false;
        }
        const auto addr = zp_byte(mov->dst, zp_symbols);
        if (addr && (*addr == p || *addr == p + 1)) {
          written |= *addr == p ? 1U : 2U;
          if (written == 3U) {
            break;
          }
          continue;
        }
        if (read(mov->dst)) {
          return false;
        }
        continue;
      }
      bool touched = false;
      for_each_operand<true>(ins, [&](const ir::Type_operand& op) { touched = touched || read(op); });
      if (touched) {
        return false;
      }
      if (const auto* jump = as<ir::Jump>(ins)) {
        const long tgt = labels.find(jump->target);
        if (tgt < 0) {
          // A tail call leaves the function, as a return does.
          break;
        }
        stack.emplace_back(static_cast<std::size_t>(tgt), written);
        break;
      }
      if (const auto* branch = as<ir::Branch>(ins)) {
        const long tgt = labels.find(branch->target);
        if (tgt < 0) {
          return false;
        }
        stack.emplace_back(static_cast<std::size_t>(tgt), written);
      }
    }
  }
  return true;
}

}  // namespace walking_y

namespace {

using walking_y::pointer_dead_at;

struct Loop {
  std::size_t h = 0;
  std::size_t b = 0;
  // The index of the label every way in from outside reaches.
  std::size_t entry = 0;
  bool falls_in = false;
  // The `JMP`s outside the loop to `entry`.
  std::vector<std::size_t> entry_jumps;
  // The index of the first instruction on each way out of the loop.
  std::vector<std::size_t> exits;
};

std::optional<Loop> shape(const InstrVec& instrs, const LabelMap& labels, std::size_t h,
                          std::size_t b) {
  Loop loop{.h = h, .b = b};
  std::optional<std::string> entry;
  const auto inside = [&](long idx) {
    return idx >= static_cast<long>(h) && idx <= static_cast<long>(b);
  };
  loop.falls_in =
      h > 0 && !isa<ir::Jump, ir::Ret, ir::Return, ir::JumpTable>(instrs[h - 1]);
  if (loop.falls_in) {
    entry = std::get<ir::Label>(instrs[h]).name;
  }
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (inside(static_cast<long>(k))) {
      if (isa<ir::JumpTable>(instrs[k])) {
        return std::nullopt;
      }
      if (const auto target = asm_licm::branch_or_jump_target(instrs[k])) {
        const long t = labels.find(*target);
        if (t < 0) {
          // A branch out of the function is refused, and so is a tail call
          // with register arguments, since those could read Y.
          const auto* jump = as<ir::Jump>(instrs[k]);
          if (jump == nullptr || !jump->reg_args.empty()) {
            return std::nullopt;
          }
        } else if (!inside(t)) {
          loop.exits.push_back(static_cast<std::size_t>(t));
        }
      }
      continue;
    }
    if (const auto* table = as<ir::JumpTable>(instrs[k])) {
      for (const auto& name : table_labels(*table)) {
        if (inside(labels.find(name))) {
          return std::nullopt;
        }
      }
      continue;
    }
    const auto target = asm_licm::branch_or_jump_target(instrs[k]);
    if (!target || !inside(labels.find(*target))) {
      continue;
    }
    const auto* jump = as<ir::Jump>(instrs[k]);
    if (jump == nullptr || !jump->reg_args.empty() || (entry && *entry != *target)) {
      return std::nullopt;
    }
    entry = *target;
    loop.entry_jumps.push_back(k);
  }
  if (!entry) {
    return std::nullopt;
  }
  loop.entry = static_cast<std::size_t>(labels.find(*entry));
  if (isa<ir::Branch>(instrs[b]) && b + 1 < instrs.size()) {
    loop.exits.push_back(b + 1);
  }
  return loop;
}

// Returns the index of the first instruction of each
// `INC p; BNE l; INC p+1; l:` chain of the pointer at `p` in the loop, or
// nothing when an `INC p` starts no such chain, N or Z is live at a
// chain's label, or a byte of `p` isn't a compiler slot.
std::optional<std::vector<std::size_t>> pointer_chains(const InstrVec& instrs,
                                                       const LabelMap& labels, const Loop& loop,
                                                       Int p, const SymbolAddrs* zp_symbols) {
  std::vector<std::size_t> chains;
  bool slot = true;
  for (std::size_t k = loop.h; k <= loop.b; ++k) {
    const auto* inc = as<ir::Inc>(instrs[k]);
    const auto lo = inc != nullptr ? zp_byte(inc->dst, zp_symbols) : std::nullopt;
    if (!lo || *lo != p) {
      continue;
    }
    if (k + 3 > loop.b) {
      return std::nullopt;
    }
    const auto* branch = as<ir::Branch>(instrs[k + 1]);
    const auto* inc_hi = as<ir::Inc>(instrs[k + 2]);
    const auto* label = as<ir::Label>(instrs[k + 3]);
    const auto hi = inc_hi != nullptr ? zp_byte(inc_hi->dst, zp_symbols) : std::nullopt;
    if (branch == nullptr || !isa<ir::NE>(branch->cond) || !hi || *hi != p + 1 ||
        label == nullptr || label->name != branch->target ||
        !flags_dead_at(instrs, labels, k + 3)) {
      return std::nullopt;
    }
    slot = slot && is_slot_byte(inc->dst) && is_slot_byte(inc_hi->dst);
    chains.push_back(k);
    k += 3;
  }
  if (chains.empty() || !slot) {
    return std::nullopt;
  }
  return chains;
}

// Returns the chains that step 2 turns into `INY`, given the loop after
// step 1, or nothing when step 2 doesn't apply.
std::optional<std::vector<std::size_t>> walk(const InstrVec& instrs, const LabelMap& labels,
                                             const Loop& loop, const SymbolAddrs* zp_symbols) {
  std::optional<Int> p;
  for (std::size_t k = loop.h; k <= loop.b; ++k) {
    if (!reads_y(instrs[k])) {
      continue;
    }
    bool ok = true;
    bool through = false;
    for_each_operand<true>(instrs[k], [&](const ir::Type_operand& op) {
      if (const auto* z = as<ir::IndirectZpY>(op)) {
        if (p && *p != z->address) {
          ok = false;
        }
        p = z->address;
        through = true;
      } else if (is_reg_y(op) || isa<ir::IndirectY>(op)) {
        ok = false;
      } else if (const auto* d = as<ir::IndexedData>(op); d != nullptr && isa<ir::Y>(d->index)) {
        ok = false;
      }
    });
    if (!ok || !through) {
      return std::nullopt;
    }
  }
  if (!p) {
    return std::nullopt;
  }
  const auto chains = pointer_chains(instrs, labels, loop, *p, zp_symbols);
  if (!chains) {
    return std::nullopt;
  }
  for (std::size_t k = loop.h; k <= loop.b; ++k) {
    const bool in_chain = std::any_of(chains->begin(), chains->end(), [&](std::size_t c) {
      return k == c || k == c + 2;
    });
    if (in_chain) {
      continue;
    }
    bool bad = false;
    for_each_operand<true>(instrs[k], [&](const ir::Type_operand& op) {
      if (const auto* z = as<ir::IndirectZpY>(op); z != nullptr && z->address == *p) {
        return;
      }
      bad = bad || touches_pointer(op, *p, zp_symbols);
    });
    if (bad) {
      return std::nullopt;
    }
  }
  for (std::size_t e : loop.exits) {
    if (!pointer_dead_at(instrs, labels, e, *p, zp_symbols)) {
      return std::nullopt;
    }
  }
  return chains;
}

// Returns whether `y_peephole` follows Y into the label at `instrs[k]`,
// which it does for a `.` label defined once that only branches and
// jumps before it name (passes/y_peephole.h).
bool y_peephole_follows(const InstrVec& instrs, std::size_t k) {
  const std::string& name = std::get<ir::Label>(instrs[k]).name;
  if (!name.starts_with('.')) {
    return false;
  }
  for (std::size_t j = 0; j < instrs.size(); ++j) {
    const auto& ins = instrs[j];
    if (const auto* label = as<ir::Label>(ins)) {
      if (j != k && label->name == name) {
        return false;
      }
    } else if (const auto* branch = as<ir::Branch>(ins)) {
      if (branch->target == name && j > k) {
        return false;
      }
    } else if (const auto* jump = as<ir::Jump>(ins)) {
      if (jump->target == name && j > k) {
        return false;
      }
    } else if (const auto* table = as<ir::JumpTable>(ins)) {
      const auto entries = table_labels(*table);
      if (std::find(entries.begin(), entries.end(), name) != entries.end()) {
        return false;
      }
    }
    bool named = false;
    for_each_operand<true>(ins, [&](const ir::Type_operand& op) {
      if (const auto* low = as<ir::ImmLabelLow>(op)) {
        named = named || low->name == name;
      } else if (const auto* high = as<ir::ImmLabelHigh>(op)) {
        named = named || high->name == name;
      }
    });
    if (named) {
      return false;
    }
  }
  return true;
}

std::optional<InstrVec> rewrite_loop(const InstrVec& instrs, const LabelMap& labels,
                                     std::size_t h, std::size_t b,
                                     const SymbolAddrs* zp_symbols) {
  const auto loop = shape(instrs, labels, h, b);
  if (!loop) {
    return std::nullopt;
  }
  std::vector<std::size_t> zero_loads;
  std::vector<std::size_t> zero_setups;
  int removed = 0;
  // `known` is whether `y_peephole`'s record of Y holds 0, as it does
  // after a load or setup of Y = 0, and at a label it follows when every
  // way in carries the 0. For each label that a branch or jump above
  // names, `ways` holds whether every way in so far carries the 0.
  // `reached` is whether the instruction before falls into this one.
  bool known = false;
  bool reached = true;
  std::map<std::string, bool> ways;
  for (std::size_t k = h; k <= b; ++k) {
    const auto& ins = instrs[k];
    if (const auto* label = as<ir::Label>(ins)) {
      const auto it = ways.find(label->name);
      if (k != h && y_peephole_follows(instrs, k) && (reached || it != ways.end())) {
        known = (!reached || known) && (it == ways.end() || it->second);
      } else {
        known = false;
      }
      reached = true;
    } else if (const auto* branch = as<ir::Branch>(ins); branch != nullptr && reached) {
      ways.emplace(branch->target, true).first->second &= known;
    } else if (const auto* jump = as<ir::Jump>(ins); jump != nullptr && reached) {
      ways.emplace(jump->target, true).first->second &= known;
    }
    if (isa<ir::Jump, ir::Return, ir::Ret, ir::JumpTable>(ins)) {
      reached = false;
    }
    switch (y_use(ins)) {
      case YUse::kNone:
        if (isa<ir::Call>(ins)) {
          known = false;
        }
        break;
      case YUse::kZeroLoad:
        zero_loads.push_back(k);
        removed += known ? 0 : 1;
        known = true;
        break;
      case YUse::kZeroSetup:
        zero_setups.push_back(k);
        removed += known ? 0 : 1;
        known = true;
        break;
      case YUse::kOther:
        return std::nullopt;
    }
  }
  if (zero_loads.empty() && zero_setups.empty()) {
    return std::nullopt;
  }
  if (!y_dead_at(instrs, labels, loop->entry) || !flags_dead_at(instrs, labels, loop->entry)) {
    return std::nullopt;
  }
  for (std::size_t e : loop->exits) {
    if (!y_dead_at(instrs, labels, e)) {
      return std::nullopt;
    }
  }
  for (std::size_t k : zero_loads) {
    if (!flags_dead_at(instrs, labels, k + 1)) {
      return std::nullopt;
    }
  }
  for (std::size_t k : zero_setups) {
    if (flags_from_setup(instrs[k]) && !flags_dead_at(instrs, labels, k + 1)) {
      return std::nullopt;
    }
  }
  // Step 1 works on a copy that keeps the removed loads until the output is
  // built, so that step 2 reads the same indices as `labels`.
  InstrVec stepped = instrs;
  for (std::size_t k : zero_setups) {
    drop_setups(stepped[k]);
  }
  const auto chains = walk(stepped, labels, *loop, zp_symbols);
  const int added = static_cast<int>(loop->entry_jumps.size()) + (loop->falls_in ? 1 : 0);
  const int saved = 2 * (removed - added) + (chains ? static_cast<int>(chains->size()) : 0);
  if (saved < 0 || (saved == 0 && removed == 0)) {
    return std::nullopt;
  }
  if (chains) {
    for (std::size_t c : *chains) {
      stepped[c] = ir::Inc{.dst = kRegY};
    }
  } else if (isa<ir::Branch>(instrs[b])) {
    // Y is 0 where the loop falls out, as the comment at the top says.
    for (std::size_t k = b + 1; k < instrs.size() && !isa<ir::Label>(instrs[k]); ++k) {
      const YUse use = y_use(instrs[k]);
      if (use == YUse::kZeroSetup) {
        if (flags_from_setup(instrs[k]) && !flags_dead_at(instrs, labels, k + 1)) {
          break;
        }
        drop_setups(stepped[k]);
      } else if (use != YUse::kNone || isa<ir::Call>(instrs[k])) {
        break;
      }
    }
  }
  const auto is_entry_jump = [&](std::size_t k) {
    return std::find(loop->entry_jumps.begin(), loop->entry_jumps.end(), k) !=
           loop->entry_jumps.end();
  };
  InstrVec out;
  out.reserve(instrs.size() + loop->entry_jumps.size() + 1);
  const ir::Type_instruction load = ir::Mov{.src = ir::Imm{.value = 0}, .dst = kRegY};
  for (std::size_t k = 0; k < stepped.size(); ++k) {
    if ((k == h && loop->falls_in) || is_entry_jump(k)) {
      out.push_back(load);
    }
    if (std::binary_search(zero_loads.begin(), zero_loads.end(), k)) {
      continue;
    }
    out.push_back(std::move(stepped[k]));
  }
  return out;
}

std::optional<InstrVec> one_loop(const InstrVec& instrs, const SymbolAddrs* zp_symbols) {
  const LabelMap labels(instrs);
  std::vector<std::pair<std::size_t, std::size_t>> loops;
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    const auto target = asm_licm::branch_or_jump_target(instrs[k]);
    if (!target) {
      continue;
    }
    const long h = labels.find(*target);
    if (h >= 0 && static_cast<std::size_t>(h) < k) {
      loops.emplace_back(static_cast<std::size_t>(h), k);
    }
  }
  std::stable_sort(loops.begin(), loops.end(), [](const auto& x, const auto& y) {
    return x.second - x.first < y.second - y.first;
  });
  for (const auto& [h, b] : loops) {
    if (auto out = rewrite_loop(instrs, labels, h, b, zp_symbols)) {
      return out;
    }
  }
  return std::nullopt;
}

}  // namespace

asm_ast::Program apply_walking_y(asm_ast::Program prog, const SymbolAddrs* zp_symbols) {
  for (auto& tl : prog.top_level) {
    auto* fn = as<ir::Function>(tl);
    if (fn == nullptr) {
      continue;
    }
    // Each rewrite moves the loads of Y out of one loop, so the rewrites
    // come to an end. The cap bounds them in case that argument misses
    // a shape.
    for (std::size_t n = fn->instructions.size(); n > 0; --n) {
      auto changed = one_loop(fn->instructions, zp_symbols);
      if (!changed) {
        break;
      }
      fn->instructions = std::move(*changed);
    }
  }
  return prog;
}

}  // namespace c6502::passes
