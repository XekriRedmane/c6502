#include "passes/optimization/licm.h"

#include <algorithm>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "bit_precise.h"
#include "passes/optimization/cfg.h"
#include "passes/optimization/narrow_widened_arith.h"
#include "passes/optimization/var_visit.h"
#include "passes/shift_cost.h"
#include "passes/type_checking_types.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
using framework::PassContext;
using narrow_widened_arith::byte_width;
using narrow_widened_arith::is_unsigned;
using tac_cfg::BasicBlock;
using tac_cfg::Cfg;
using BK = ir::Kind_binary_operator;

// What moving an instruction out of its loop is worth on its own.
enum class Gain {
  // An extend or `Truncate` whose operand isn't a value that moves only
  // with a reader. It lowers to byte copies, plus a fill byte for an
  // extend, so a moved one never costs more than it did in the loop.
  kAlways,
  // A value that costs a helper call or a shift loop, or a 2-byte value
  // that isn't an address plus a constant.
  kWorth,
  // Any other operation, a `GetAddress`, or an address plus a constant.
  // A byte result can stay in A between its computation and its one
  // reader, an address plus a constant is an immediate operand, and a
  // wider value would take its width in zero page across the loop, so
  // one moved by itself costs more than it saves. It moves when a moved
  // instruction reads it.
  kWithReader,
};

// An instruction that may move out of its loop.
struct Candidate {
  std::vector<const ir::Type_val*> operands;
  const ir::Type_val* dst = nullptr;
  Gain gain = Gain::kWithReader;
  // Whether the instruction lowers to a helper call or a loop.
  bool costly = false;
};

// Returns whether `b` lowers to a helper call or a loop: a multiply,
// a divide or modulo, a shift by a variable, or a shift by a constant
// for which `inline_shift_ok` returns false.
bool costly_binary(const ir::Binary& b, const SymbolTable* symbols, int width) {
  switch (ir::kind(b.op)) {
    case BK::Multiply:
    case BK::Divide:
    case BK::Modulo:
      return true;
    case BK::LeftShift:
    case BK::RightShift: {
      const auto* c = std::get_if<ir::Constant>(&b.src2);
      const std::optional<asdl::Int> count = c != nullptr ? bit_precise::raw_value(c->const_)
                                                          : std::nullopt;
      if (!count) {
        return true;
      }
      const auto* src = std::get_if<ir::Var>(&b.src1);
      const bool signed_right = ir::kind(b.op) == BK::RightShift &&
                                (src == nullptr || is_unsigned(*src, symbols) != std::optional(true));
      return !inline_shift_ok(width, static_cast<int>(*count), signed_right);
    }
    default:
      return false;
  }
}

std::optional<Candidate> candidate(const ir::Type_instruction& instr, const SymbolTable* symbols) {
  if (const auto* z = std::get_if<ir::ZeroExtend>(&instr)) {
    return Candidate{{&z->src}, &z->dst, Gain::kAlways};
  }
  if (const auto* s = std::get_if<ir::SignExtend>(&instr)) {
    return Candidate{{&s->src}, &s->dst, Gain::kAlways};
  }
  if (const auto* t = std::get_if<ir::Truncate>(&instr)) {
    return Candidate{{&t->src}, &t->dst, Gain::kAlways};
  }
  // Without the symbol table the width of a value is unknown.
  if (symbols == nullptr) {
    return std::nullopt;
  }
  if (const auto* g = std::get_if<ir::GetAddress>(&instr)) {
    return Candidate{{}, &g->dst, Gain::kWithReader};
  }
  // A 2-byte value is a pointer or an `int`, which the loop stores to
  // memory wherever it computes it. A wider value that costs no helper
  // takes as many bytes of zero page across the whole loop, and its
  // computation is as long as the loads that would read it back.
  const auto two_bytes = [&](const ir::Type_val& dst) {
    const auto* v = std::get_if<ir::Var>(&dst);
    return v != nullptr && byte_width(*v, symbols) == std::optional(2);
  };
  const auto floating = [&](const ir::Type_val& dst) {
    const auto* v = std::get_if<ir::Var>(&dst);
    const Symbol* sym = v != nullptr ? symbols->find(v->name) : nullptr;
    return sym != nullptr && type_checking::is_floating_type(sym->type);
  };
  if (const auto* u = std::get_if<ir::Unary>(&instr)) {
    const bool costly = ir::kind(u->op) == ir::Kind_unary_operator::BinToBcd || floating(u->dst);
    const bool worth = costly || two_bytes(u->dst);
    return Candidate{{&u->src}, &u->dst, worth ? Gain::kWorth : Gain::kWithReader, costly};
  }
  if (const auto* b = std::get_if<ir::Binary>(&instr)) {
    const auto* v = std::get_if<ir::Var>(&b->dst);
    const int width = v != nullptr ? byte_width(*v, symbols).value_or(2) : 2;
    const bool costly = floating(b->dst) || costly_binary(*b, symbols, width);
    const bool worth = costly || two_bytes(b->dst);
    return Candidate{{&b->src1, &b->src2}, &b->dst, worth ? Gain::kWorth : Gain::kWithReader, costly};
  }
  return std::nullopt;
}

// Moves the loop invariants of `fn`. When `only` isn't null, only the
// invariants that define a name in `only` move.
tac_ast::Function hoist(tac_ast::Function fn, const PassContext& ctx, const NameSet* only) {
  if (ctx.ssa_dsts == nullptr || ctx.ssa_dsts->empty()) {
    return fn;
  }
  const NameSet& ssa = *ctx.ssa_dsts;
  Cfg cfg = tac_cfg::build_cfg(fn);
  bool changed = false;
  // Inner loops go first, so that what moves out of an inner loop into
  // its preheader can move on out of the loop around it.
  auto loops = tac_cfg::natural_loops(cfg);
  std::stable_sort(loops.begin(), loops.end(),
                   [](const auto& a, const auto& b) { return a.second.size() < b.second.size(); });
  for (const auto& [header, body] : loops) {
    std::vector<int> outside;
    for (const int p : cfg.blocks.at(header).predecessors) {
      if (!body.contains(p)) {
        outside.push_back(p);
      }
    }
    if (outside.size() != 1) {
      continue;
    }
    BasicBlock& pre = *cfg.blocks.find(outside.front());
    if (pre.successors != std::vector<int>{header} || pre.instructions.empty()) {
      continue;
    }
    std::set<std::string, std::less<>> defined_in_loop;
    for (const auto bid : body.items()) {
      for (const auto& instr : cfg.blocks.at(static_cast<int>(bid)).instructions) {
        for (const std::string_view v : defs_in(instr)) {
          defined_in_loop.emplace(v);
        }
      }
    }
    const auto invariant = [&](const ir::Type_val& v) {
      if (std::holds_alternative<ir::Constant>(v)) {
        return true;
      }
      const auto& name = std::get<ir::Var>(v).name;
      return ssa.contains(name) && !defined_in_loop.contains(name);
    };

    // Every instruction whose operands are invariant once the ones
    // found before it have moved, in an order that puts each
    // definition before its readers.
    struct Found {
      int block;
      std::size_t index;
      Candidate cand;
    };
    std::vector<Found> found;
    std::set<std::pair<int, std::size_t>> seen;
    bool progress = true;
    while (progress) {
      progress = false;
      for (const auto bid : body.sorted()) {
        const int b = static_cast<int>(bid);
        const auto& instrs = cfg.blocks.at(b).instructions;
        for (std::size_t i = 0; i < instrs.size(); ++i) {
          if (seen.contains({b, i})) {
            continue;
          }
          std::optional<Candidate> c = candidate(instrs[i], ctx.symbols);
          const auto* dst = c ? std::get_if<ir::Var>(c->dst) : nullptr;
          if (dst == nullptr || !ssa.contains(dst->name) ||
              (only != nullptr && !only->contains(dst->name)) ||
              !std::all_of(c->operands.begin(), c->operands.end(),
                           [&](const ir::Type_val* v) { return invariant(*v); })) {
            continue;
          }
          defined_in_loop.erase(dst->name);
          seen.insert({b, i});
          found.push_back({b, i, std::move(*c)});
          progress = true;
        }
      }
    }

    // A value kept across a call in the loop has to sit in bytes that
    // the callee leaves alone, or be saved and restored, which costs
    // more than computing a 2-byte value again.
    bool calls = false;
    for (const auto bid : body.items()) {
      for (const auto& instr : cfg.blocks.at(static_cast<int>(bid)).instructions) {
        calls = calls || asdl::isa<ir::FunctionCall, ir::IndirectCall>(instr);
      }
    }
    std::set<std::string, std::less<>> addresses;
    std::set<std::string, std::less<>> needs_reader;
    for (Found& f : found) {
      if (calls && f.cand.gain == Gain::kWorth && !f.cand.costly) {
        f.cand.gain = Gain::kWithReader;
      }
      // An extend of a value that moves only with a reader would take
      // that computation out of the loop with it, whatever it costs.
      if (f.cand.gain == Gain::kAlways) {
        for (const ir::Type_val* v : f.cand.operands) {
          const auto* var = std::get_if<ir::Var>(v);
          if (var != nullptr && needs_reader.contains(var->name)) {
            f.cand.gain = Gain::kWithReader;
          }
        }
      }
      const ir::Type_instruction& instr = cfg.blocks.at(f.block).instructions[f.index];
      const auto& dst = std::get<ir::Var>(*f.cand.dst).name;
      const auto constant_part = [&](const ir::Type_val& v) {
        const auto* var = std::get_if<ir::Var>(&v);
        return var == nullptr || addresses.contains(var->name);
      };
      // An address plus or minus constants is a link-time constant,
      // which the loop reads as immediate operands.
      const auto* b = std::get_if<ir::Binary>(&instr);
      if (std::holds_alternative<ir::GetAddress>(instr) ||
          (b != nullptr && asdl::isa<ir::Add, ir::Subtract>(b->op) && constant_part(b->src1) &&
           constant_part(b->src2))) {
        addresses.insert(dst);
        f.cand.gain = Gain::kWithReader;
      }
      if (f.cand.gain == Gain::kWithReader) {
        needs_reader.insert(dst);
      }
    }

    // An instruction moves when it gains by itself, or when an
    // instruction that moves reads it. Walking from the last found to
    // the first visits every reader before the definitions it reads.
    std::set<std::string, std::less<>> read_by_moved;
    std::vector<bool> moves(found.size(), false);
    for (std::size_t k = found.size(); k-- > 0;) {
      const Candidate& c = found[k].cand;
      const auto& dst = std::get<ir::Var>(*c.dst).name;
      if (c.gain == Gain::kWithReader && !read_by_moved.contains(dst)) {
        continue;
      }
      moves[k] = true;
      for (const ir::Type_val* v : c.operands) {
        if (const auto* var = std::get_if<ir::Var>(v)) {
          read_by_moved.insert(var->name);
        }
      }
    }

    std::vector<ir::Type_instruction> hoisted;
    std::set<std::pair<int, std::size_t>> taken;
    for (std::size_t k = 0; k < found.size(); ++k) {
      if (moves[k]) {
        hoisted.push_back(cfg.blocks.at(found[k].block).instructions[found[k].index]);
        taken.insert({found[k].block, found[k].index});
      }
    }
    if (hoisted.empty()) {
      continue;
    }
    for (const auto bid : body.items()) {
      const int b = static_cast<int>(bid);
      BasicBlock& blk = *cfg.blocks.find(b);
      std::vector<ir::Type_instruction> keep;
      for (std::size_t i = 0; i < blk.instructions.size(); ++i) {
        if (!taken.contains({b, i})) {
          keep.push_back(std::move(blk.instructions[i]));
        }
      }
      blk.instructions = std::move(keep);
    }
    auto& instrs = pre.instructions;
    auto at = instrs.end();
    if (tac_cfg::is_terminator(instrs.back())) {
      --at;
    }
    instrs.insert(at, std::make_move_iterator(hoisted.begin()), std::make_move_iterator(hoisted.end()));
    changed = true;
  }
  if (!changed) {
    return fn;
  }
  return tac_cfg::cfg_to_function(fn, cfg);
}

}  // namespace

tac_ast::Function hoist_loop_invariants(tac_ast::Function fn, const PassContext& ctx) {
  return hoist(std::move(fn), ctx, nullptr);
}

tac_ast::Function hoist_loop_invariants_of(tac_ast::Function fn, const PassContext& ctx,
                                           const NameSet& names) {
  return hoist(std::move(fn), ctx, &names);
}

}  // namespace c6502::passes
