#include "passes/call_writes.h"

#include <algorithm>
#include <optional>
#include <set>
#include <utility>

#include "passes/asm_liveness.h"
#include "passes/asm_operands.h"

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

}  // namespace c6502::passes
