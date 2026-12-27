#include "passes/asm_licm.h"

#include <algorithm>
#include <cstddef>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <variant>
#include <vector>

#include "passes/asm_aliasing.h"
#include "passes/asm_dead_store.h"
#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"
#include "passes/keep_loops.h"
#include "passes/slot_prefix.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

using InstrVec = std::vector<ir::Type_instruction>;

// Returns whether a copy from `src` to `dst` stages a byte of a pointer
// that is already in zero page into DPTR.
bool zp_pointer_staging(const ir::Type_operand& src, const ir::Type_operand& dst,
                        const SymbolAddrs& zp_cells) {
  const auto* d = as<ir::Data>(dst);
  if (d == nullptr || d->name != "DPTR") {
    return false;
  }
  if (isa<ir::ZP>(src)) {
    return true;
  }
  const auto* s = as<ir::Data>(src);
  if (s == nullptr) {
    return false;
  }
  const auto it = zp_cells.find(s->name);
  const asdl::Int base = it == zp_cells.end() ? asdl::Int(0x100) : it->second;
  return base + s->offset < 0x100;
}

// Returns the `Data` or `ZP` operand that identifies the cell `op`
// names, with a `ZP` byte's offset folded into its address, or nothing
// for any other operand.
std::optional<ir::Type_operand> operand_key(const ir::Type_operand& op) {
  if (isa<ir::Data, ir::ZP>(op)) {
    return operand_loc(op).op;
  }
  return std::nullopt;
}

// Returns the key of the `Data` or `ZP` byte that the write `w` of
// `memory_effects` names, or nothing for a write through a pointer, with
// an index, or by a call.
std::optional<ir::Type_operand> written_key(const MemLoc& w) {
  if (w.kind == MemLoc::Kind::kOperand && isa<ir::Data, ir::ZP>(w.op)) {
    return w.op;
  }
  return std::nullopt;
}

// Returns the key under which the writes of the byte `key` are counted.
// A slot's name in `zp_slot_symbols` becomes a `ZP` byte at its address,
// since one function can name one byte by two slots. The zero-page plan
// gives slots of functions that never run at once the same bytes, such
// as the parameters the function passes to two callees, and the register
// allocator gives locals that aren't live at once the same byte. A slot
// above zero page is counted by its address too, though no operand of
// the code is a `ZP` byte there.
ir::Type_operand count_key(const ir::Type_operand& key, const SymbolAddrs* zp_slot_symbols) {
  const auto* d = as<ir::Data>(key);
  if (d == nullptr || zp_slot_symbols == nullptr) {
    return key;
  }
  const auto it = zp_slot_symbols->find(d->name);
  if (it == zp_slot_symbols->end()) {
    return key;
  }
  return ir::ZP{.address = it->second + d->offset, .offset = 0};
}

// Returns whether the slot that the written key `w` names may share a
// byte with the slot `cell` in a linked program, though the unit's
// addresses count them apart (`AsmContext::may_share_after_link`).
bool shared_after_link(const MemLoc& w, const ir::Type_operand& cell, const AsmContext& ctx) {
  const auto* a = as<ir::Data>(w.op);
  const auto* b = as<ir::Data>(cell);
  return a != nullptr && b != nullptr && ctx.may_share_after_link(a->name, b->name);
}

// Returns whether `inst` may write `cell` other than as a `Data` or
// `ZP` byte, whose writes are counted by key, or as a slot that the
// linker may put in `cell`'s byte.
bool may_write(const ir::Type_instruction& inst, const ir::Type_operand& cell,
               const AsmContext& ctx, const MayAliasOptions& alias) {
  for (const MemLoc& w : memory_effects(inst).writes) {
    if ((!written_key(w) || shared_after_link(w, cell, ctx)) && may_alias(w, cell, ctx, alias)) {
      return true;
    }
  }
  return false;
}

// A hoistable store found at an index: the number of instructions it
// spans, the key of the cell it writes, the key of the cell it reads
// for a copy of a byte, and the register it stores for a `STX` or
// `STY`. Nothing in the loop may write the cell or the register it
// reads.
struct Candidate {
  std::size_t span_len;
  ir::Type_operand dst_key;
  std::optional<ir::Type_operand> src_key;
  Locs src_reg = 0;
};

// Returns the hoistable store at `instrs[start]`, or nothing.
std::optional<Candidate> match_candidate(Instrs instrs, std::size_t start,
                                         std::size_t last) {
  const auto* inst = as<ir::Mov>(instrs[start]);
  if (inst == nullptr || inst->is_volatile) {
    return std::nullopt;
  }
  if (isa<ir::Imm>(inst->src)) {
    if (auto key = operand_key(inst->dst)) {
      return Candidate{1, *key, std::nullopt};
    }
  }
  if (const auto* r = as<ir::Reg>(inst->src); r != nullptr && isa<ir::X, ir::Y>(r->reg)) {
    if (auto key = operand_key(inst->dst)) {
      return Candidate{1, *key, std::nullopt, loc_of(r->reg)};
    }
  }
  if (is_reg_a(inst->dst) && start + 1 <= last) {
    const auto* nxt = as<ir::Mov>(instrs[start + 1]);
    if (nxt != nullptr && !nxt->is_volatile && is_reg_a(nxt->src)) {
      if (auto dst_key = operand_key(nxt->dst)) {
        if (isa<ir::Imm>(inst->src)) {
          return Candidate{2, *dst_key, std::nullopt};
        }
        if (auto src_key = operand_key(inst->src)) {
          return Candidate{2, *dst_key, *src_key};
        }
      }
    }
  }
  return std::nullopt;
}

// Returns whether `inst` may go on outside the function: a `Jump` or a
// `Branch` to a name that isn't one of the function's labels, which is
// a tail call, or a `JumpTable` or `JumpIndirect`.
bool leaves_function(const ir::Type_instruction& inst, const LabelMap& labels) {
  if (isa<ir::JumpTable, ir::JumpIndirect>(inst)) {
    return true;
  }
  const auto target = asm_licm::branch_or_jump_target(inst);
  return target && labels.find(*target) < 0;
}

// Returns whether moving the store `instrs[k .. k + span_len)` to just
// before the header changes no value that anything reads: not the dst
// inside the loop or after it, and not A or the flags around either
// position.
bool hoist_preserves_values(Instrs instrs, const LabelMap& labels,
                            std::size_t header_idx, std::size_t back_edge_idx,
                            std::size_t k, std::size_t span_len,
                            const std::string& fn_name, const AsmContext& ctx,
                            const MayAliasOptions& alias) {
  const std::size_t last = k + span_len - 1;
  const ir::Type_operand& dst = std::get<ir::Mov>(instrs[last]).dst;
  // A `STX` or `STY` leaves A and the flags alone, so it can move past
  // code that reads them.
  Locs writes = 0;
  for (std::size_t p = k; p <= last; ++p) {
    writes |= effects(instrs[p]).writes;
  }
  // `flags_dead_at` follows N and Z, and no argument of a tail call is
  // passed in them. None of the stores writes C or V.
  if ((writes & (kLocX | kLocY | kLocC | kLocV)) != 0) {
    return false;
  }
  if ((writes & kLocA) != 0 &&
      !(a_dead_at(instrs, labels, header_idx) && a_dead_at(instrs, labels, last + 1))) {
    return false;
  }
  if ((writes & kLocNZ) != 0 &&
      !(flags_dead_at(instrs, labels, header_idx) &&
        flags_dead_at(instrs, labels, last + 1))) {
    return false;
  }
  const auto in_body = [&](std::size_t q) {
    return q >= header_idx && q <= back_edge_idx;
  };
  // done[p - header_idx]: on every path from the header to instrs[p]
  // within one iteration, the store has run. The header's own entry is
  // false, since the first iteration comes from the preheader.
  std::vector<char> done(back_edge_idx - header_idx + 1, 1);
  done[0] = 0;
  bool changed = true;
  while (changed) {
    changed = false;
    for (std::size_t p = header_idx; p <= back_edge_idx; ++p) {
      const bool out = p == last ? true : done[p - header_idx] != 0;
      for (std::size_t q : asm_dead_store::successors(instrs, p, labels)) {
        if (in_body(q) && q != header_idx && done[q - header_idx] && !out) {
          done[q - header_idx] = 0;
          changed = true;
        }
      }
    }
  }
  for (std::size_t p = header_idx; p <= back_edge_idx; ++p) {
    if (k <= p && p <= last) {
      continue;
    }
    const bool done_p = done[p - header_idx] != 0;
    const bool out = p == last ? true : done_p;
    if (!done_p && reads_memory(instrs[p], dst, ctx, alias)) {
      return false;
    }
    if (isa<ir::Ret, ir::Return>(instrs[p])) {
      if (!done_p) {
        return false;
      }
      continue;
    }
    // A tail call, or a table or jump that may reach another function,
    // leaves without a label of this function for the walk below to
    // follow, and the function it reaches may read the dst.
    if (!done_p && leaves_function(instrs[p], labels) &&
        !asm_dead_store::is_dead_at_tail_call(dst, alias.address_taken)) {
      return false;
    }
    if (out) {
      continue;
    }
    for (std::size_t q : asm_dead_store::successors(instrs, p, labels)) {
      if (in_body(q)) {
        continue;
      }
      if (!isa<ir::Label>(instrs[q])) {
        return false;
      }
      if (!asm_dead_store::mem_dead_after(instrs, labels, q, dst, ctx, fn_name,
                                          alias.zp_slot_symbols)) {
        return false;
      }
    }
  }
  return true;
}

// Tries to find one hoistable Mov in `[header_idx, back_edge_idx]`.
// Returns the instructions with the hoist applied, or nothing when no
// hoist is possible.
std::optional<InstrVec> try_hoist_one(const InstrVec& instrs, const LabelMap& labels,
                                      std::size_t header_idx,
                                      std::size_t back_edge_idx,
                                      const std::string& header_name,
                                      const std::string& fn_name,
                                      const SymbolAddrs& zp_cells,
                                      const AsmContext& ctx,
                                      const MayAliasOptions& alias) {
  if (!asm_licm::is_single_entry(instrs, header_idx, back_edge_idx, header_name)) {
    return std::nullopt;
  }
  // A `keep` loop is kept as it's written, since its time is its effect.
  for (std::size_t k = header_idx; k <= back_edge_idx; ++k) {
    if (isa<ir::Call, ir::DecimalArith>(instrs[k])) {
      return std::nullopt;
    }
    if (const auto* label = as<ir::Label>(instrs[k]);
        label != nullptr && keep_loops::anchor_loop(label->name)) {
      return std::nullopt;
    }
  }
  Locs reg_writes = 0;
  for (std::size_t k = header_idx; k <= back_edge_idx; ++k) {
    reg_writes |= effects(instrs[k]).writes;
  }
  std::vector<std::pair<ir::Type_operand, int>> write_count;
  const auto count_of = [&](const ir::Type_operand& key) {
    const ir::Type_operand counted = count_key(key, alias.zp_slot_symbols);
    for (const auto& [k, n] : write_count) {
      if (k == counted) {
        return n;
      }
    }
    return 0;
  };
  for (std::size_t k = header_idx; k <= back_edge_idx; ++k) {
    for (const MemLoc& w : memory_effects(instrs[k]).writes) {
      const auto written = written_key(w);
      if (!written) {
        continue;
      }
      const ir::Type_operand key = count_key(*written, alias.zp_slot_symbols);
      const auto it = std::find_if(write_count.begin(), write_count.end(),
                                   [&](const auto& entry) { return entry.first == key; });
      if (it != write_count.end()) {
        ++it->second;
      } else {
        write_count.emplace_back(key, 1);
      }
    }
  }
  for (std::size_t k = header_idx; k <= back_edge_idx; ++k) {
    const auto candidate = match_candidate(instrs, k, back_edge_idx);
    if (!candidate) {
      continue;
    }
    const std::size_t span_len = candidate->span_len;
    if (count_of(candidate->dst_key) != 1) {
      continue;
    }
    if (candidate->src_key && count_of(*candidate->src_key) != 0) {
      continue;
    }
    if ((reg_writes & candidate->src_reg) != 0) {
      continue;
    }
    const ir::Type_operand& last_dst = std::get<ir::Mov>(instrs[k + span_len - 1]).dst;
    const ir::Type_operand& first_src = std::get<ir::Mov>(instrs[k]).src;
    if (candidate->src_key && zp_pointer_staging(first_src, last_dst, zp_cells)) {
      continue;
    }
    std::vector<ir::Type_operand> cells{last_dst};
    if (candidate->src_key) {
      cells.push_back(first_src);
    }
    bool written = false;
    for (std::size_t j = header_idx; j <= back_edge_idx && !written; ++j) {
      if (j >= k && j < k + span_len) {
        continue;
      }
      for (const auto& cell : cells) {
        if (may_write(instrs[j], cell, ctx, alias)) {
          written = true;
          break;
        }
      }
    }
    if (written) {
      continue;
    }
    if (!hoist_preserves_values(instrs, labels, header_idx, back_edge_idx, k,
                                span_len, fn_name, ctx, alias)) {
      continue;
    }
    // A jump from outside the loop to the header would skip the hoisted
    // code, so it goes to a new label in front of that code. The source
    // isn't written in the loop, so the store writes the same value on
    // every way in.
    std::string pre = header_name + "@licm";
    for (int n = 1; labels.find(pre) >= 0; ++n) {
      pre = header_name + "@licm" + std::to_string(n);
    }
    bool retargeted = false;
    const auto retarget = [&](ir::Type_instruction inst) {
      if (auto* j = std::get_if<ir::Jump>(&inst); j != nullptr && j->target == header_name) {
        j->target = pre;
        retargeted = true;
      } else if (auto* br = std::get_if<ir::Branch>(&inst);
                 br != nullptr && br->target == header_name) {
        br->target = pre;
        retargeted = true;
      }
      return inst;
    };
    InstrVec out;
    out.reserve(instrs.size() + 1);
    for (std::size_t p = 0; p < header_idx; ++p) {
      out.push_back(retarget(instrs[p]));
    }
    const std::size_t pre_at = out.size();
    out.insert(out.end(), instrs.begin() + static_cast<std::ptrdiff_t>(k),
               instrs.begin() + static_cast<std::ptrdiff_t>(k + span_len));
    out.insert(out.end(), instrs.begin() + static_cast<std::ptrdiff_t>(header_idx),
               instrs.begin() + static_cast<std::ptrdiff_t>(k));
    out.insert(out.end(), instrs.begin() + static_cast<std::ptrdiff_t>(k + span_len),
               instrs.begin() + static_cast<std::ptrdiff_t>(back_edge_idx + 1));
    for (std::size_t p = back_edge_idx + 1; p < instrs.size(); ++p) {
      out.push_back(retarget(instrs[p]));
    }
    if (retargeted) {
      out.insert(out.begin() + static_cast<std::ptrdiff_t>(pre_at), ir::Label{.name = pre});
    }
    return out;
  }
  return std::nullopt;
}

// A branch or jump at `jump_idx` back to the label `header_name` at
// `header_idx`, which is before it.
struct BackEdge {
  std::size_t header_idx = 0;
  std::size_t jump_idx = 0;
  std::string header_name;
};

// Finds one hoistable Mov in the innermost loop that has one and
// performs the hoist. Returns the new instructions, or nothing when no
// hoist fires.
std::optional<InstrVec> one_pass(const InstrVec& instrs, const std::string& fn_name,
                                 const SymbolAddrs& zp_cells,
                                 const SymbolAddrs* zp_slot_symbols, const AsmContext& ctx) {
  const LabelMap labels(instrs);
  const std::string local_prefix = local_slot_prefix(fn_name);
  const NameSet address_taken = asm_dead_store::collect_address_taken_names(instrs);
  const MayAliasOptions alias{.zp_slot_symbols = zp_slot_symbols,
                              .local_prefix = local_prefix,
                              .address_taken = &address_taken};
  std::vector<BackEdge> back_edges;
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    const auto target = asm_licm::branch_or_jump_target(instrs[k]);
    if (!target) {
      continue;
    }
    const long header_idx = labels.find(*target);
    if (header_idx < 0) {
      continue;
    }
    if (static_cast<std::size_t>(header_idx) < k) {
      back_edges.push_back(BackEdge{.header_idx = static_cast<std::size_t>(header_idx),
                                    .jump_idx = k,
                                    .header_name = *target});
    }
  }
  std::stable_sort(back_edges.begin(), back_edges.end(),
                   [](const auto& a, const auto& b) {
                     return a.jump_idx - a.header_idx < b.jump_idx - b.header_idx;
                   });
  for (const BackEdge& edge : back_edges) {
    if (auto hoisted = try_hoist_one(instrs, labels, edge.header_idx, edge.jump_idx,
                                     edge.header_name, fn_name, zp_cells, ctx, alias)) {
      return hoisted;
    }
  }
  return std::nullopt;
}

}  // namespace

namespace asm_licm {

std::optional<std::string> branch_or_jump_target(const ir::Type_instruction& inst) {
  if (const auto* j = as<ir::Jump>(inst)) {
    return j->target;
  }
  if (const auto* b = as<ir::Branch>(inst)) {
    return b->target;
  }
  return std::nullopt;
}

bool is_single_entry(Instrs instrs, std::size_t begin, std::size_t end,
                     const std::string& header_name) {
  std::set<std::string, std::less<>> body_label_names;
  for (std::size_t k = begin; k <= end; ++k) {
    if (const auto* label = as<ir::Label>(instrs[k])) {
      body_label_names.insert(label->name);
    }
  }
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (k >= begin && k <= end) {
      continue;
    }
    const auto target = branch_or_jump_target(instrs[k]);
    if (!target) {
      continue;
    }
    if (body_label_names.contains(*target) && *target != header_name) {
      return false;
    }
  }
  return true;
}

}  // namespace asm_licm

asm_ast::Program apply_licm(asm_ast::Program prog, const AsmContext& ctx,
                            const SymbolAddrs* zp_cells,
                            const SymbolAddrs* zp_slot_symbols) {
  static const SymbolAddrs kEmpty;
  const SymbolAddrs& cells = zp_cells != nullptr ? *zp_cells : kEmpty;
  for (auto& tl : prog.top_level) {
    auto* fn = as<ir::Function>(tl);
    if (fn == nullptr) {
      continue;
    }
    while (auto next = one_pass(fn->instructions, fn->name, cells, zp_slot_symbols, ctx)) {
      fn->instructions = std::move(*next);
    }
  }
  return prog;
}

}  // namespace c6502::passes
