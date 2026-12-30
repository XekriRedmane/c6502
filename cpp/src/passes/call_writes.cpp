#include "passes/call_writes.h"

#include <algorithm>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "errors.h"
#include "passes/asm_aliasing.h"
#include "passes/asm_dead_store.h"
#include "passes/asm_liveness.h"
#include "passes/asm_operands.h"
#include "passes/slot_coalescing.h"
#include "passes/slot_prefix.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

// What one function writes by itself, and the functions it calls or
// tail-calls. `known` is clear when the function reaches code outside
// the unit's functions, or writes a byte that no location of the
// caller's names.
struct Own {
  bool known = true;
  std::vector<MemLoc> writes;
  std::set<std::string> callees;
};

void add(std::vector<MemLoc>& into, const MemLoc& loc) {
  if (std::find(into.begin(), into.end(), loc) == into.end()) {
    into.push_back(loc);
  }
}

Own own_writes(const ir::Function& fn, const std::set<std::string, std::less<>>& defined,
               const NameSet& noreturn) {
  Own out;
  const LabelMap labels(fn.instructions);
  // slot_coalescing, which runs after sweeps that read the summaries,
  // can give a local that copies a parameter the parameter's own slot,
  // which adds writes of that slot.
  for (const std::string& param : slot_coalescing::copied_params(fn.instructions, fn.name)) {
    add(out.writes, MemLoc{.kind = MemLoc::Kind::kOperand,
                           .op = ir::Data{.name = param, .offset = 0}});
  }
  const auto callee = [&](const std::string& name) {
    if (noreturn.contains(name)) {
      return;
    }
    if (!defined.contains(name)) {
      out.known = false;
      return;
    }
    out.callees.insert(name);
  };
  for (const auto& ins : fn.instructions) {
    if (isa<ir::JumpIndirect>(ins)) {
      out.known = false;
    } else if (const auto* jump = as<ir::Jump>(ins); jump != nullptr && !labels.contains(jump->target)) {
      callee(jump->target);
    } else if (const auto* table = as<ir::JumpTable>(ins)) {
      for (const std::string& target : table_labels(*table)) {
        if (!labels.contains(target)) {
          callee(target);
        }
      }
    }
    for (const MemLoc& w : memory_effects(ins).writes) {
      switch (w.kind) {
        case MemLoc::Kind::kOperand:
          if (isa<ir::Data, ir::ZP>(w.op)) {
            add(out.writes, w);
          } else if (const auto* x = as<ir::IndexedData>(w.op)) {
            add(out.writes, MemLoc{.kind = MemLoc::Kind::kObject, .op = ir::Data{.name = x->name, .offset = 0}});
          } else {
            out.known = false;
          }
          break;
        case MemLoc::Kind::kObject:
        case MemLoc::Kind::kHardwareStack:
          add(out.writes, w);
          break;
        case MemLoc::Kind::kCallWrite:
          callee(std::get<ir::Data>(w.op).name);
          break;
        case MemLoc::Kind::kCallRead:
        case MemLoc::Kind::kAny:
          out.known = false;
          break;
      }
    }
  }
  return out;
}

}  // namespace

bool is_call_scratch(const ir::Type_operand& op) {
  const auto* d = as<ir::Data>(op);
  return d != nullptr && d->name == "DPTR";
}

CallWrites call_writes(const ir::Program& prog, const NameSet& noreturn) {
  std::map<std::string, const ir::Function*, std::less<>> fns;
  std::set<std::string, std::less<>> defined;
  for (const auto& tl : prog.top_level) {
    if (const auto* fn = as<ir::Function>(tl)) {
      fns[fn->name] = fn;
      defined.insert(fn->name);
    }
  }
  std::map<std::string, Own, std::less<>> own;
  for (const auto& [name, fn] : fns) {
    own[name] = own_writes(*fn, defined, noreturn);
  }
  // A function whose callee has no summary has none either, which takes
  // as many rounds as the longest chain of calls.
  bool changed = true;
  while (changed) {
    changed = false;
    for (auto& [name, o] : own) {
      if (o.known && std::any_of(o.callees.begin(), o.callees.end(),
                                 [&](const std::string& c) { return !own.at(c).known; })) {
        o.known = false;
        changed = true;
      }
    }
  }
  CallWrites out;
  for (const auto& [name, o] : own) {
    if (!o.known) {
      continue;
    }
    // The `JSR` pushes the return address.
    std::vector<MemLoc> writes = {MemLoc{.kind = MemLoc::Kind::kHardwareStack}};
    std::set<std::string, std::less<>> seen;
    std::vector<std::string> stack = {name};
    while (!stack.empty()) {
      const std::string f = std::move(stack.back());
      stack.pop_back();
      if (!seen.insert(f).second) {
        continue;
      }
      const Own& of = own.at(f);
      for (const MemLoc& w : of.writes) {
        add(writes, w);
      }
      stack.insert(stack.end(), of.callees.begin(), of.callees.end());
    }
    out.emplace(name, std::move(writes));
  }
  return out;
}

CallWrites call_writes(const ir::Program& prog, const NameSet& noreturn, SummaryMemo& memo) {
  CallWrites after = call_writes(prog, noreturn);
  if (after == memo.summaries) {
    return after;
  }
  const auto summary = [](const CallWrites& w, const std::string& name) -> const std::vector<MemLoc>* {
    const auto it = w.find(name);
    return it == w.end() ? nullptr : &it->second;
  };
  for (const auto& tl : prog.top_level) {
    const auto* fn = as<ir::Function>(tl);
    if (fn == nullptr) {
      continue;
    }
    const bool affected = std::any_of(fn->instructions.begin(), fn->instructions.end(), [&](const auto& instr) {
      const MemEffects me = memory_effects(instr);
      return std::any_of(me.writes.begin(), me.writes.end(), [&](const MemLoc& w) {
        if (w.kind != MemLoc::Kind::kCallWrite) {
          return false;
        }
        const std::string& callee = std::get<ir::Data>(w.op).name;
        const auto* b = summary(memo.summaries, callee);
        const auto* a = summary(after, callee);
        return (b == nullptr) != (a == nullptr) || (b != nullptr && *b != *a);
      });
    });
    if (affected) {
      memo.unchanged.forget(fn->name);
    }
  }
  memo.summaries = after;
  return after;
}

void narrow_promises(CallWrites& promised, const CallWrites& summaries) {
  for (const auto& [name, writes] : summaries) {
    const auto it = promised.find(name);
    if (it == promised.end()) {
      promised.emplace(name, writes);
      continue;
    }
    std::erase_if(it->second, [&](const MemLoc& loc) {
      return std::find(writes.begin(), writes.end(), loc) == writes.end();
    });
  }
}

void check_call_writes(const ir::Program& prog, const CallWrites& promised) {
  for (const auto& tl : prog.top_level) {
    const auto* fn = as<ir::Function>(tl);
    if (fn == nullptr) {
      continue;
    }
    const auto it = promised.find(fn->name);
    if (it == promised.end()) {
      continue;
    }
    const std::vector<MemLoc>& allowed = it->second;
    const auto object_allowed = [&](const std::string& name) {
      return std::find(allowed.begin(), allowed.end(),
                       MemLoc{.kind = MemLoc::Kind::kObject,
                              .op = ir::Data{.name = name, .offset = 0}}) != allowed.end();
    };
    for (const auto& ins : fn->instructions) {
      for (const MemLoc& w : memory_effects(ins).writes) {
        std::string name;
        bool ok = false;
        if (const auto* d = w.kind == MemLoc::Kind::kOperand ? as<ir::Data>(w.op) : nullptr) {
          name = d->name;
          ok = object_allowed(name) ||
               std::find(allowed.begin(), allowed.end(), w) != allowed.end();
        } else if (const auto* x = w.kind == MemLoc::Kind::kOperand ? as<ir::IndexedData>(w.op)
                                                                     : nullptr) {
          name = x->name;
          ok = object_allowed(name);
        } else if (const auto* o = w.kind == MemLoc::Kind::kObject ? as<ir::Data>(w.op)
                                                                    : nullptr) {
          name = o->name;
          ok = object_allowed(name);
        } else {
          continue;
        }
        if (!ok && name.starts_with("__zpabi_")) {
          std::string text = asdl::dump(ins);
          while (!text.empty() && text.back() == '\n') {
            text.pop_back();
          }
          throw InternalError("function '" + fn->name + "' writes the parameter slot '" + name +
                              "', which its call summary left alone when callers were "
                              "rewritten (" + text + ")");
        }
      }
    }
  }
}

namespace {

// Each function of a unit with the objects (`slot_object`) whose address
// it takes.
using TakenObjects = std::vector<std::pair<std::string, NameSet>>;

// Throws when a call or tail call in `fn` may find one of the callee's
// parameter bytes that `fn` stores changed since the store
// (`check_call_args`).
void check_args_of(const ir::Function& fn, const AsmContext& unit_ctx,
                   const SymbolAddrs& slot_symbols, const CallWrites& summaries,
                   const TakenObjects& taken_objects) {
  const Instrs instrs(fn.instructions);
  const std::string own = zpabi_slot_prefix(fn.name);
  // The other functions' parameter bytes that `fn` stores, other than
  // the bytes of a share, whose holder keeps a value across a call by
  // the rules in slot_sharing.cpp, which the linker checks again.
  const auto in_share = [&](const std::string& name) {
    return unit_ctx.share_users != nullptr && unit_ctx.share_users->contains(name);
  };
  std::vector<std::string> bytes;
  for (const auto& ins : instrs) {
    for (const MemLoc& w : memory_effects(ins).writes) {
      const auto* d = w.kind == MemLoc::Kind::kOperand ? as<ir::Data>(w.op) : nullptr;
      if (d != nullptr && d->offset == 0 && d->name.starts_with("__zpabi_") &&
          !d->name.starts_with(own) && !in_share(d->name) &&
          std::find(bytes.begin(), bytes.end(), d->name) == bytes.end()) {
        bytes.push_back(d->name);
      }
    }
  }
  if (bytes.empty()) {
    return;
  }
  const std::size_t n = bytes.size();
  const NameSet taken = asm_dead_store::collect_address_taken_names(instrs);
  const std::string local_prefix = local_slot_prefix(fn.name);
  const MayAliasOptions options{.zp_slot_symbols = &slot_symbols,
                                .local_prefix = local_prefix,
                                .address_taken = &taken,
                                .call_writes = &summaries};
  // An address that a callee takes of its own parameter is valid only
  // while the callee runs. The callee isn't running while `fn` stores the
  // callee's arguments, since a function with parameter slots is on no
  // cycle of the call graph (abi_selection.cpp checks the unit's graph,
  // and the linker the program's). So a store through a pointer leaves
  // the bytes alone unless another function takes their address. The
  // graph has no edge for a call from hand-written assembly (Limits in
  // docs/calling_conventions.md) or for a call that abandons its caller
  // (call_edges.h), so a cycle through either isn't accounted for.
  NameSet proof;
  for (const std::string& byte : bytes) {
    if (std::none_of(taken_objects.begin(), taken_objects.end(), [&](const auto& entry) {
          const auto& [f, objects] = entry;
          return !byte.starts_with(zpabi_slot_prefix(f)) && objects.contains(slot_object(byte));
        })) {
      proof.insert(byte);
    }
  }
  const AsmContext ctx = unit_ctx.with_pointer_proof(std::move(proof));
  // What each instruction stores and what it may change, by byte.
  std::vector<std::vector<bool>> stores(instrs.size(), std::vector<bool>(n));
  std::vector<std::vector<bool>> changes(instrs.size(), std::vector<bool>(n));
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    for (const MemLoc& w : memory_effects(instrs[k]).writes) {
      const auto* d = w.kind == MemLoc::Kind::kOperand ? as<ir::Data>(w.op) : nullptr;
      for (std::size_t b = 0; b < n; ++b) {
        if (d != nullptr && d->offset == 0 && d->name == bytes[b]) {
          stores[k][b] = true;
        } else if (may_alias(w, ir::Data{.name = bytes[b], .offset = 0}, ctx, options)) {
          changes[k][b] = true;
        }
      }
    }
  }
  const LabelMap label_at(instrs);
  std::vector<std::vector<std::size_t>> preds(instrs.size());
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    for (const std::size_t s : slot_coalescing::successors(instrs, k, label_at)) {
      preds[s].push_back(k);
    }
  }
  // A `JumpTable` goes to each of its targets, and a case comes back to
  // the table's `return_to` through the `RTS` or the `JMP` to a function
  // that ends it (`apply_jump_table_returns`), as a target that is a
  // function does.
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    const auto* table = as<ir::JumpTable>(instrs[k]);
    if (table == nullptr) {
      continue;
    }
    const long back = table->return_to ? label_at.find(*table->return_to) : -1;
    std::vector<std::size_t> work;
    for (const std::string& t : table->targets) {
      if (const long at = label_at.find(t); at >= 0) {
        preds[static_cast<std::size_t>(at)].push_back(k);
        work.push_back(static_cast<std::size_t>(at));
      } else if (back >= 0) {
        preds[static_cast<std::size_t>(back)].push_back(k);
      }
    }
    if (back < 0) {
      continue;
    }
    std::vector<bool> seen(instrs.size());
    while (!work.empty()) {
      const std::size_t j = work.back();
      work.pop_back();
      if (seen[j]) {
        continue;
      }
      seen[j] = true;
      const auto* jump = as<ir::Jump>(instrs[j]);
      if (isa<ir::Return, ir::Ret>(instrs[j]) ||
          (jump != nullptr && !label_at.contains(jump->target))) {
        preds[static_cast<std::size_t>(back)].push_back(j);
        continue;
      }
      for (const std::size_t s : slot_coalescing::successors(instrs, j, label_at)) {
        work.push_back(s);
      }
    }
  }
  // Which bytes hold what `fn` stored, before each instruction, on
  // every path. An instruction that no path reaches holds none.
  std::vector<std::vector<bool>> before(instrs.size(), std::vector<bool>(n, true));
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (k == 0 || preds[k].empty()) {
      before[k].assign(n, false);
    }
  }
  const auto after = [&](std::size_t k) {
    std::vector<bool> out = before[k];
    for (std::size_t b = 0; b < n; ++b) {
      out[b] = stores[k][b] || (out[b] && !changes[k][b]);
    }
    return out;
  };
  bool changed = true;
  while (changed) {
    changed = false;
    for (std::size_t k = 1; k < instrs.size(); ++k) {
      if (preds[k].empty()) {
        continue;
      }
      std::vector<bool> in(n, true);
      for (const std::size_t p : preds[k]) {
        const std::vector<bool> out = after(p);
        for (std::size_t b = 0; b < n; ++b) {
          in[b] = in[b] && out[b];
        }
      }
      if (in != before[k]) {
        before[k] = std::move(in);
        changed = true;
      }
    }
  }
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    const std::string* callee = nullptr;
    if (const auto* call = as<ir::Call>(instrs[k])) {
      // A call of the entry `<f>@in` stores the value arguments from the
      // bytes after the `JSR`, and the callee's other parameters arrive
      // in registers (inline_args.h).
      if (call->inline_args && call->inline_args->entry) {
        continue;
      }
      callee = &call->name;
    } else if (const auto* jump = as<ir::Jump>(instrs[k]);
               jump != nullptr && !label_at.contains(jump->target)) {
      callee = &jump->target;
    }
    if (callee == nullptr) {
      continue;
    }
    const std::string prefix = zpabi_slot_prefix(*callee);
    for (std::size_t b = 0; b < n; ++b) {
      if (bytes[b].starts_with(prefix) && !before[k][b]) {
        throw InternalError("function '" + fn.name + "' calls '" + *callee +
                            "' where an instruction since the last store into the parameter "
                            "byte '" + bytes[b] + "' may have changed it, on some path to "
                            "the call at instruction " + std::to_string(k));
      }
    }
  }
}

}  // namespace

void check_call_args(const ir::Program& prog, const AsmContext& ctx,
                     const SymbolAddrs& slot_symbols, const NameSet& noreturn) {
  const CallWrites summaries = call_writes(prog, noreturn);
  TakenObjects taken_objects;
  for (const auto& tl : prog.top_level) {
    if (const auto* fn = as<ir::Function>(tl)) {
      NameSet objects;
      for (const std::string& name :
           asm_dead_store::collect_address_taken_names(Instrs(fn->instructions))) {
        objects.insert(std::string(slot_object(name)));
      }
      taken_objects.emplace_back(fn->name, std::move(objects));
    }
  }
  for (const auto& tl : prog.top_level) {
    if (const auto* fn = as<ir::Function>(tl)) {
      check_args_of(*fn, ctx, slot_symbols, summaries, taken_objects);
    }
  }
}

}  // namespace c6502::passes
