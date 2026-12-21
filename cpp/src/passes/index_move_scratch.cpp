#include "passes/index_move_scratch.h"

#include <cstddef>
#include <iterator>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "passes/asm_dead_store.h"
#include "passes/asm_liveness.h"
#include "passes/asm_operands.h"
#include "passes/known_state.h"
#include "passes/slot_prefix.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;
using Instructions = std::vector<ir::Type_instruction>;

// Returns the register `op` names when it's X or Y, as a `Locs` bit.
Locs index_reg(const ir::Type_operand& op) {
  if (is_reg_x(op)) {
    return kLocX;
  }
  if (is_reg_y(op)) {
    return kLocY;
  }
  return 0;
}

ir::Type_operand reg_operand(Locs reg) {
  if (reg == kLocX) {
    return ir::Reg{.reg = ir::X{}};
  }
  return ir::Reg{.reg = ir::Y{}};
}

// A move of an index between X and Y around a value in A, in the `size`
// instructions from `instrs[i]`.
struct Window {
  std::size_t size = 0;
  // The register the index moves from.
  Locs from = 0;
  // The byte A is parked in, or none when it's parked on the stack.
  std::optional<ir::Type_operand> parked;
};

const ir::Mov* plain_mov(const ir::Type_instruction& instr) {
  const auto* m = as<ir::Mov>(instr);
  return m != nullptr && !m->is_volatile ? m : nullptr;
}

// Returns the source register of the move between X and Y that starts at
// `instrs[j]`, and the number of its instructions: one `Mov` between the
// two, which `asm_emit` writes through A, or a `TXA` and a `TAY` (`TYA`
// and `TAX`).
std::optional<std::pair<Locs, std::size_t>> index_move_at(const Instructions& instrs,
                                                         std::size_t j) {
  const ir::Mov* first = j < instrs.size() ? plain_mov(instrs[j]) : nullptr;
  if (first == nullptr) {
    return std::nullopt;
  }
  const Locs from = index_reg(first->src);
  if (from == 0) {
    return std::nullopt;
  }
  if (const Locs to = index_reg(first->dst); to != 0) {
    if (to == from) {
      return std::nullopt;
    }
    return std::pair{from, std::size_t{1}};
  }
  const ir::Mov* second = j + 1 < instrs.size() ? plain_mov(instrs[j + 1]) : nullptr;
  if (!is_reg_a(first->dst) || second == nullptr || !is_reg_a(second->src)) {
    return std::nullopt;
  }
  const Locs to = index_reg(second->dst);
  if (to == 0 || to == from) {
    return std::nullopt;
  }
  return std::pair{from, std::size_t{2}};
}

// Returns the window `PHA; <move>; PLA` or `STA s; <move>; LDA s` that
// starts at `instrs[i]`.
std::optional<Window> window_at(const Instructions& instrs, std::size_t i) {
  const auto move = index_move_at(instrs, i + 1);
  if (!move) {
    return std::nullopt;
  }
  const auto [from, move_size] = *move;
  const std::size_t end = i + 1 + move_size;
  if (end >= instrs.size()) {
    return std::nullopt;
  }
  const auto* push = as<ir::Push>(instrs[i]);
  const auto* pop = as<ir::Pop>(instrs[end]);
  if (push != nullptr && is_reg_a(push->src) && pop != nullptr && is_reg_a(pop->dst)) {
    return Window{.size = move_size + 2, .from = from};
  }
  const ir::Mov* store = plain_mov(instrs[i]);
  const ir::Mov* load = plain_mov(instrs[end]);
  if (store != nullptr && is_reg_a(store->src) && isa<ir::Data, ir::ZP>(store->dst) &&
      load != nullptr && is_reg_a(load->dst) && load->src == store->dst) {
    return Window{.size = move_size + 2, .from = from, .parked = store->dst};
  }
  return std::nullopt;
}

// Returns whether `instrs[i]` loads A from a byte of memory, which
// `dead_pha_pla` moves after a `PHA; ...; PLA` that follows it.
bool loads_a_from_memory(const Instructions& instrs, std::size_t i) {
  if (i == 0) {
    return false;
  }
  const auto* load = as<ir::Mov>(instrs[i - 1]);
  return load != nullptr && is_reg_a(load->dst) && !load->is_volatile &&
         isa<ir::Data, ir::ZP>(load->src);
}

// Returns the bytes of the function's own `__local_` slots that it
// names as a whole `Data` operand, leaving out those whose address it
// takes and those a volatile access names. They come in the order the
// function first names them.
std::vector<ir::Type_operand> own_slot_bytes(const Instructions& instrs,
                                             std::string_view local_prefix) {
  const NameSet address_taken = asm_dead_store::collect_address_taken_names(instrs);
  std::set<std::string> volatile_names;
  for (const auto& instr : instrs) {
    const auto* m = as<ir::Mov>(instr);
    if (m == nullptr || !m->is_volatile) {
      continue;
    }
    for (const ir::Type_operand* op : {&m->src, &m->dst}) {
      if (const auto* d = as<ir::Data>(*op)) {
        volatile_names.insert(d->name);
      }
    }
  }
  std::vector<ir::Type_operand> out;
  std::set<std::pair<std::string, asdl::Int>> seen;
  for (const auto& instr : instrs) {
    for_each_operand<false>(instr, [&](const ir::Type_operand& op) {
      const auto* d = as<ir::Data>(op);
      if (d == nullptr || d->name.substr(0, local_prefix.size()) != local_prefix ||
          address_taken.contains(d->name) || volatile_names.contains(d->name) ||
          !seen.emplace(d->name, d->offset).second) {
        return;
      }
      out.push_back(op);
    });
  }
  return out;
}

// Returns the constant that `from` holds before `instrs[i]`, or a byte
// of memory that holds the same value, of those that `accept` takes.
template <class Accept>
std::optional<ir::Type_operand> known_copy(const KnownStateAnalysis& known, std::size_t i,
                                           Locs from, Accept accept) {
  const KnownState& s = known.before(i);
  if (!s.reached) {
    return std::nullopt;
  }
  if (auto v = known.value(s, from); v && accept(*v)) {
    return v;
  }
  for (const MemFact& f : s.mem) {
    if ((f.regs & from) == 0) {
      continue;
    }
    const MemLoc& loc = known.names().loc(f.loc);
    if (loc.kind == MemLoc::Kind::kOperand && isa<ir::Data, ir::ZP>(loc.op) &&
        accept(loc.op)) {
      return loc.op;
    }
  }
  return std::nullopt;
}

// Returns whether a load of `op` takes 2 bytes: an immediate, a `ZP`
// byte, or a slot that `zp_slot_symbols` (which may be null) places.
bool two_byte_load(const ir::Type_operand& op, const SymbolAddrs* zp_slot_symbols) {
  if (isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh, ir::ZP>(op)) {
    return true;
  }
  const auto* d = as<ir::Data>(op);
  return d != nullptr && zp_slot_symbols != nullptr && zp_slot_symbols->contains(d->name);
}

bool rewrite_function(ir::Function& fn, const AsmContext& ctx,
                      const SymbolAddrs* zp_slot_symbols) {
  Instructions& instrs = fn.instructions;
  struct Edit {
    std::size_t start;
    std::size_t size;
    Instructions replacement;
  };
  std::vector<Edit> edits;
  {
    // Built at the first window, since most functions have none.
    std::optional<LabelMap> labels;
    std::optional<KnownStateAnalysis> known;
    std::optional<std::vector<ir::Type_operand>> slots;
    for (std::size_t i = 0; i < instrs.size(); ++i) {
      const std::optional<Window> w = window_at(instrs, i);
      if (!w || (!w->parked && loads_a_from_memory(instrs, i))) {
        continue;
      }
      const Locs from = w->from;
      const Locs to = from == kLocX ? kLocY : kLocX;
      const std::size_t last = i + w->size - 1;
      const auto replace = [&](Instructions replacement) {
        edits.push_back(Edit{i, w->size, std::move(replacement)});
        i = last;
      };
      if (!labels) {
        labels.emplace(instrs);
      }
      // A parked byte has to be dead after the window, since every
      // rewrite drops the store of A into it.
      const auto dead_after = [&](const ir::Type_operand& t) {
        return asm_dead_store::mem_dead_after(instrs, *labels, last, t, ctx, fn.name,
                                              zp_slot_symbols);
      };
      if (w->parked && !dead_after(*w->parked)) {
        continue;
      }
      if (!known) {
        known.emplace(instrs, KnownStateOptions{.ctx = &ctx,
                                                .alias = MayAliasOptions{
                                                    .zp_slot_symbols = zp_slot_symbols}});
      }
      // When A holds a constant or a copy of a byte, the move keeps its
      // transfers and A is loaded again after it, which sets N and Z as
      // the `PLA` or `LDA s` did. The transfers stay where
      // `copied_y_index` and the other passes that read them find them.
      // In place of a `PLA`, only a load of 2 bytes keeps the size.
      const auto reload = [&](const ir::Type_operand& v) {
        return w->parked ? v != *w->parked : two_byte_load(v, zp_slot_symbols);
      };
      if (auto copy = known_copy(*known, i, kLocA, reload)) {
        Instructions replacement(instrs.begin() + static_cast<std::ptrdiff_t>(i + 1),
                                 instrs.begin() + static_cast<std::ptrdiff_t>(last));
        replacement.push_back(ir::Mov{.src = *copy, .dst = ir::Reg{.reg = ir::A{}}});
        replace(std::move(replacement));
        continue;
      }
      if (!flags_dead_at(instrs, *labels, last + 1)) {
        continue;
      }
      if (known->holds(known->before(i), to, reg_operand(from))) {
        replace({});
        continue;
      }
      if (auto copy = known_copy(*known, i, from, [](const ir::Type_operand&) { return true; })) {
        replace({ir::Mov{.src = *copy, .dst = reg_operand(to)}});
        continue;
      }
      // DPTR comes first, so that a parked slot whose store goes may
      // leave the function's pool.
      std::optional<ir::Type_operand> through;
      for (const asdl::Int offset : {0, 1}) {
        const ir::Type_operand dptr = ir::Data{.name = "DPTR", .offset = offset};
        if (dead_after(dptr)) {
          through = dptr;
          break;
        }
      }
      if (!through) {
        through = w->parked;
      }
      if (!through) {
        if (!slots) {
          slots = own_slot_bytes(instrs, local_slot_prefix(fn.name));
        }
        for (const ir::Type_operand& t : *slots) {
          if (dead_after(t)) {
            through = t;
            break;
          }
        }
      }
      if (through) {
        replace({ir::Mov{.src = reg_operand(from), .dst = *through},
                 ir::Mov{.src = *through, .dst = reg_operand(to)}});
      }
    }
  }
  for (auto it = edits.rbegin(); it != edits.rend(); ++it) {
    const auto at = instrs.begin() + static_cast<std::ptrdiff_t>(it->start);
    instrs.erase(at, at + static_cast<std::ptrdiff_t>(it->size));
    instrs.insert(instrs.begin() + static_cast<std::ptrdiff_t>(it->start),
                  std::make_move_iterator(it->replacement.begin()),
                  std::make_move_iterator(it->replacement.end()));
  }
  return !edits.empty();
}

}  // namespace

asm_ast::Program apply_index_move_scratch(asm_ast::Program prog, const AsmContext& ctx,
                                          const SymbolAddrs* zp_slot_symbols) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      rewrite_function(*fn, ctx, zp_slot_symbols);
    }
  }
  return prog;
}

}  // namespace c6502::passes
