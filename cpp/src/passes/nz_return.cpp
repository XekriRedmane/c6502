// The N/Z return promise (nz_return.h).
//
// A forward walk over each function's asm finds, before each
// instruction, whether N and Z were set from the value A holds. An
// instruction that loads A or computes in A sets them so, and so do
// `TAX` and `TAY`, whose flags come from the copy. A store leaves them
// unless its operand is reached with an `LDY #off` setup, and a call or
// a tail call leaves them so when the callee keeps the promise. Anything
// else, and anything the walk doesn't know, counts as setting them from
// something else. A label meets the states of every way in, and a label
// that a jump table or an address reaches is taken to come from
// anywhere. A function of the unit is walked from both states at its
// entry, since a shared tail or an outlined run may read or pass on the
// flags its caller set, and a call or a tail call of it uses the result
// for the caller's state there.
#include "passes/nz_return.h"

#include <algorithm>
#include <array>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "errors.h"
#include "passes/asm_dead_store.h"
#include "passes/asm_effects.h"
#include "passes/asm_operands.h"
#include "passes/inline_string.h"
#include "passes/replace_pseudoregisters.h"
#include "passes/type_checking_types.h"

namespace c6502::passes {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

namespace {

// The state before an instruction: whether N and Z were set from A's
// value, with none for a point no path reaches.
using State = std::optional<bool>;

State meet(State a, State b) {
  if (!a) {
    return b;
  }
  if (!b) {
    return a;
  }
  return *a && *b;
}

// Returns the state after `ins`, an instruction that falls through, from
// the state `in` before it. `callee_ok(name, in)` tells whether a callee
// entered in the state `in` returns with N and Z from A.
template <typename CalleeOk>
bool transfer(const ir::Type_instruction& ins, bool in, const CalleeOk& callee_ok) {
  if (const auto* c = as<ir::Call>(ins)) {
    return callee_ok(c->name, in);
  }
  return nz_from_after(ins, kLocA, in);
}

// What a walk of one function finds: whether every return leaves N and
// Z from A, and the index of each return and tail call that doesn't.
struct Walk {
  bool ok = true;
  std::vector<std::size_t> bad;
};

// Returns what a walk of `fn` finds when it is entered in the state
// `entry`. A function of the unit can be entered with N and Z set from
// A, as a shared tail that starts with a branch is. A call or a jump to
// a function of `noreturn` ends the path. With `states`, the walk also
// writes the state before each instruction there, and at a label the
// state after the label meets the ways into it.
template <typename CalleeOk>
Walk walk(const ir::Function& fn, bool entry, const CalleeOk& callee_ok,
          const NameSet& noreturn, std::vector<State>* states = nullptr) {
  const auto& instrs = fn.instructions;
  std::map<std::string, std::size_t, std::less<>> labels;
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    if (const auto* l = as<ir::Label>(instrs[i])) {
      labels.emplace(l->name, i);
    }
  }
  // Labels a jump table or an address reaches, which the walk takes to
  // be reached from anywhere.
  std::map<std::string, bool, std::less<>> anywhere;
  for (const auto& ins : instrs) {
    if (const auto* t = as<ir::JumpTable>(ins)) {
      for (const auto& target : t->targets) {
        anywhere[target] = true;
      }
    }
    for_each_operand<true>(ins, [&](const ir::Type_operand& op) {
      if (const auto* lo = as<ir::ImmLabelLow>(op)) {
        anywhere[lo->name] = true;
      } else if (const auto* hi = as<ir::ImmLabelHigh>(op)) {
        anywhere[hi->name] = true;
      }
    });
  }
  // The state each jump and branch brings to its label, from the sweep
  // before, starting from none. Each sweep can only lower a label's
  // state, so the sweeps end.
  std::map<std::string, State, std::less<>> at_label;
  Walk out;
  for (;;) {
    std::map<std::string, State, std::less<>> next;
    out = Walk{};
    if (states != nullptr) {
      states->assign(instrs.size(), std::nullopt);
    }
    State cur = entry;
    for (std::size_t i = 0; i < instrs.size(); ++i) {
      const auto& ins = instrs[i];
      if (const auto* l = as<ir::Label>(ins)) {
        if (anywhere.contains(l->name)) {
          cur = false;
        } else if (const auto it = at_label.find(l->name); it != at_label.end()) {
          cur = meet(cur, it->second);
        }
        if (states != nullptr) {
          (*states)[i] = cur;
        }
        continue;
      }
      if (states != nullptr) {
        (*states)[i] = cur;
      }
      if (!cur) {
        continue;
      }
      if (const auto* b = as<ir::Branch>(ins)) {
        next[b->target] = meet(next[b->target], cur);
        continue;
      }
      if (const auto* j = as<ir::Jump>(ins)) {
        if (labels.contains(j->target)) {
          next[j->target] = meet(next[j->target], cur);
        } else if (!noreturn.contains(j->target) && !callee_ok(j->target, *cur)) {
          out.ok = false;
          out.bad.push_back(i);
        }
        cur.reset();
        continue;
      }
      if (isa<ir::Return, ir::Ret>(ins)) {
        if (!nz_from_after(ins, kLocA, *cur)) {
          out.ok = false;
          out.bad.push_back(i);
        }
        cur.reset();
        continue;
      }
      if (isa<ir::JumpTable>(ins)) {
        cur.reset();
        continue;
      }
      if (const auto* c = as<ir::Call>(ins); c != nullptr && noreturn.contains(c->name)) {
        cur.reset();
        continue;
      }
      cur = transfer(ins, *cur, callee_ok);
    }
    if (next == at_label) {
      return out;
    }
    at_label = std::move(next);
  }
}

// For each function `prog` defines, whether every return of it leaves N
// and Z from A, when it is entered with them set from something else
// (`[0]`) and when it is entered with them set from A (`[1]`).
using Statuses = std::map<std::string, std::array<bool, 2>, std::less<>>;

// Returns the `callee_ok` of the walks. A call of a function of the unit
// keeps the promise when `ok` says it does from the caller's state, and
// a call of any other function does when `promised` holds it. With
// `trust`, a call of any function of `promised` keeps it.
auto oracle(const Statuses& ok, const NameSet& promised, bool trust) {
  return [&ok, &promised, trust](std::string_view name, bool in) {
    if (trust && promised.contains(name)) {
      return true;
    }
    const auto it = ok.find(name);
    return it != ok.end() ? it->second[in ? 1 : 0] : promised.contains(name);
  };
}

// Returns the statuses of `prog`'s functions, with the calls counted as
// `oracle` counts them. The functions are first all taken to keep the
// promise, and each one found not to is dropped until none changes, so
// a tail call between two functions doesn't count against either.
Statuses statuses(const ir::Program& prog, const NameSet& promised, const NameSet& noreturn,
                  bool trust) {
  Statuses ok;
  for (const auto& tl : prog.top_level) {
    if (const auto* fn = as<ir::Function>(tl)) {
      ok[fn->name] = {true, true};
    }
  }
  const auto callee_ok = oracle(ok, promised, trust);
  for (bool changed = true; changed;) {
    changed = false;
    for (const auto& tl : prog.top_level) {
      const auto* fn = as<ir::Function>(tl);
      if (fn == nullptr) {
        continue;
      }
      for (const int entry : {0, 1}) {
        if (ok[fn->name][entry] && !walk(*fn, entry == 1, callee_ok, noreturn).ok) {
          ok[fn->name][entry] = false;
          changed = true;
        }
      }
    }
  }
  return ok;
}


// Returns the `static` functions some call of which in `prog` stores its
// result in a variable that a conditional jump reads or that the caller
// returns. A test of such a result after the call is what the promise
// saves, and a returned result may be tested by the caller's callers.
NameSet results_tested(const tac_ast::Program& prog) {
  namespace tac = ::c6502::tac_ast;
  NameSet out;
  for (const auto& tl : prog.top_level) {
    const auto* fn = std::get_if<tac::Function>(&tl);
    if (fn == nullptr) {
      continue;
    }
    std::map<std::string, std::string, std::less<>> callee_of;
    for (const auto& ins : fn->instructions) {
      if (const auto* call = as<tac::FunctionCall>(ins); call != nullptr && call->dst) {
        if (const auto* v = as<tac::Var>(*call->dst)) {
          callee_of[v->name] = call->name;
        }
      }
    }
    const auto mark = [&](const tac::Type_val& val) {
      if (const auto* v = as<tac::Var>(val)) {
        if (const auto it = callee_of.find(v->name); it != callee_of.end()) {
          out.insert(it->second);
        }
      }
    };
    for (const auto& ins : fn->instructions) {
      if (const auto* jt = as<tac::JumpIfTrue>(ins)) {
        mark(jt->condition);
      } else if (const auto* jf = as<tac::JumpIfFalse>(ins)) {
        mark(jf->condition);
      } else if (const auto* jc = as<tac::JumpIfCmp>(ins)) {
        mark(jc->src1);
        mark(jc->src2);
      } else if (const auto* jm = as<tac::JumpIfMasked>(ins)) {
        mark(jm->val);
      } else if (const auto* r = as<tac::Ret>(ins); r != nullptr && r->val) {
        mark(*r->val);
      }
    }
  }
  return out;
}

ir::Type_operand reg_a() { return ir::Reg{.reg = ir::A{}}; }
ir::Type_operand reg_x() { return ir::Reg{.reg = ir::X{}}; }
ir::Type_operand reg_y() { return ir::Reg{.reg = ir::Y{}}; }

}  // namespace

NameSet choose_nz_returns(const tac_ast::Program& prog, const c99_ast::Program& c99,
                          const SymbolTable& symbols, const Abi& abi, const TypeTable* types) {
  NameSet out;
  const NameSet tested = results_tested(prog);
  NameSet spelled_out;
  for (const auto& d : c99.declaration) {
    const auto* fd = std::get_if<c99_ast::FunctionDecl>(&d);
    if (fd == nullptr) {
      continue;
    }
    const auto& markers = fd->function_decl->param_registers;
    if (std::any_of(markers.begin(), markers.end(),
                    [](const auto& m) { return inline_string::names_arrival(m); })) {
      spelled_out.insert(fd->function_decl->name);
    }
  }
  for (const auto& [name, layout] : abi) {
    if (name == "main" || !std::holds_alternative<ZpLayout>(layout) ||
        spelled_out.contains(name)) {
      continue;
    }
    const Symbol* sym = symbols.find(name);
    const auto* fun = sym != nullptr ? std::get_if<FunAttr>(&sym->attrs) : nullptr;
    const auto* ft = sym != nullptr ? as<c99_ast::FunType>(sym->type) : nullptr;
    if (fun == nullptr || ft == nullptr || fun->carry_return || fun->address || fun->noreturn ||
        (!fun->is_global && !tested.contains(name))) {
      continue;
    }
    const auto& ret = type_checking::strip_quals(*ft->ret);
    if (type_checking::is_integer_type(ret) && sizeof_type(ret, types) == 1) {
      out.insert(name);
    }
  }
  return out;
}

asm_ast::Program apply_nz_returns(asm_ast::Program prog, const NameSet& promised,
                                  const NameSet& noreturn, const NameSet& keeps_x,
                                  const NameSet& keeps_y) {
  // Each promised function will keep the promise once this pass is
  // done, so a call of one counts as keeping it.
  const Statuses ok = statuses(prog, promised, noreturn, /*trust=*/true);
  const auto callee_ok = oracle(ok, promised, /*trust=*/true);
  for (auto& tl : prog.top_level) {
    auto* fn = std::get_if<ir::Function>(&tl);
    if (fn == nullptr || !promised.contains(fn->name)) {
      continue;
    }
    const Walk w = walk(*fn, false, callee_ok, noreturn);
    const bool x = keeps_x.contains(fn->name);
    const bool y = keeps_y.contains(fn->name);
    const ir::Type_instruction set_nz =
        x && y ? ir::Type_instruction(ir::Or{.src = ir::Imm{.value = 0}, .dst = reg_a()})
               : ir::Mov{.src = reg_a(), .dst = x ? reg_y() : reg_x()};
    // From the last, so that each index still names its instruction.
    for (auto it = w.bad.rbegin(); it != w.bad.rend(); ++it) {
      const auto pos = fn->instructions.begin() + static_cast<std::ptrdiff_t>(*it);
      if (const auto* j = as<ir::Jump>(*pos)) {
        ir::Call call{.name = j->target, .reg_args = j->reg_args, .preserves = {}};
        *pos = ir::Return{.save_a = true};
        fn->instructions.insert(pos, {std::move(call), set_nz});
        continue;
      }
      if (!nz_from_after(*pos, kLocA, true)) {
        throw InternalError("function '" + fn->name +
                            "' returns its byte with N and Z set from it, but its frame "
                            "teardown doesn't keep the byte in A");
      }
      fn->instructions.insert(pos, set_nz);
    }
  }
  return prog;
}

std::map<std::string, NzStates, std::less<>> nz_states(const asm_ast::Program& prog,
                                                       const NameSet& promised,
                                                       const NameSet& noreturn) {
  std::map<std::string, NzStates, std::less<>> out;
  if (promised.empty()) {
    return out;
  }
  const Statuses ok = statuses(prog, promised, noreturn, /*trust=*/false);
  const auto callee_ok = oracle(ok, promised, false);
  for (const auto& tl : prog.top_level) {
    const auto* fn = as<ir::Function>(tl);
    if (fn == nullptr) {
      continue;
    }
    NzStates& fn_states = out[fn->name];
    fn_states.assign(fn->instructions.size(), {});
    for (const int entry : {0, 1}) {
      std::vector<State> states;
      walk(*fn, entry == 1, callee_ok, noreturn, &states);
      for (std::size_t i = 0; i < states.size(); ++i) {
        fn_states[i][static_cast<std::size_t>(entry)] = states[i];
      }
    }
  }
  return out;
}

std::optional<std::string> broken_nz_return(const asm_ast::Program& prog,
                                            const NameSet& promised, const NameSet& noreturn) {
  const Statuses ok = statuses(prog, promised, noreturn, /*trust=*/false);
  for (const auto& tl : prog.top_level) {
    const auto* fn = as<ir::Function>(tl);
    if (fn != nullptr && promised.contains(fn->name) && !ok.at(fn->name)[0]) {
      return fn->name;
    }
  }
  return std::nullopt;
}

bool nz_reach_return(std::span<const asm_ast::Type_instruction> instrs, const LabelMap& labels,
                     std::size_t idx, const NameSet& defined, const NameSet& noreturn) {
  std::vector<char> seen(instrs.size(), 0);
  std::vector<std::size_t> work{idx};
  while (!work.empty()) {
    const std::size_t p = work.back();
    work.pop_back();
    if (p >= instrs.size() || seen[p] != 0) {
      continue;
    }
    seen[p] = 1;
    const ir::Type_instruction& ins = instrs[p];
    if (isa<ir::Ret, ir::Return>(ins)) {
      return true;
    }
    if (const auto* j = as<ir::Jump>(ins); j != nullptr && !labels.contains(j->target)) {
      if (!noreturn.contains(j->target)) {
        return true;
      }
      continue;
    }
    if (const auto* t = as<ir::JumpTable>(ins)) {
      for (const std::string& target : t->targets) {
        if (!labels.contains(target) && !noreturn.contains(target)) {
          return true;
        }
      }
    }
    if (const auto* c = as<ir::Call>(ins)) {
      if (noreturn.contains(c->name)) {
        continue;
      }
      if (defined.contains(c->name)) {
        work.push_back(p + 1);
        continue;
      }
    }
    if ((effects(ins).writes & kLocNZ) == kLocNZ) {
      continue;
    }
    for (const std::size_t q : asm_dead_store::successors(instrs, p, labels)) {
      work.push_back(q);
    }
  }
  return false;
}

NameSet nz_returns_read(const asm_ast::Program& prog, const NameSet& promised,
                        const NameSet& noreturn) {
  std::map<std::string, const ir::Function*, std::less<>> functions;
  NameSet defined;
  for (const auto& tl : prog.top_level) {
    if (const auto* fn = as<ir::Function>(tl)) {
      functions.emplace(fn->name, fn);
      defined.insert(fn->name);
    }
  }
  NameSet out;
  std::vector<const ir::Function*> work;
  const auto read = [&](const std::string& name) {
    const auto it = functions.find(name);
    if (it != functions.end() && !noreturn.contains(name) && out.insert(name).second) {
      work.push_back(it->second);
    }
  };
  for (const auto& [name, fn] : functions) {
    if (promised.contains(name)) {
      read(name);
    }
  }
  while (!work.empty()) {
    const ir::Function& fn = *work.back();
    work.pop_back();
    const LabelMap labels(fn.instructions);
    for (std::size_t i = 0; i < fn.instructions.size(); ++i) {
      const ir::Type_instruction& ins = fn.instructions[i];
      if (const auto* j = as<ir::Jump>(ins); j != nullptr && !labels.contains(j->target)) {
        read(j->target);
      } else if (const auto* t = as<ir::JumpTable>(ins)) {
        for (const std::string& target : t->targets) {
          if (!labels.contains(target)) {
            read(target);
          }
        }
      } else if (const auto* c = as<ir::Call>(ins);
                 c != nullptr && nz_reach_return(fn.instructions, labels, i + 1, defined, noreturn)) {
        read(c->name);
      }
    }
  }
  return out;
}

void check_nz_returns(const asm_ast::Program& prog, const NameSet& promised,
                      const NameSet& noreturn) {
  if (const auto name = broken_nz_return(prog, promised, noreturn)) {
    throw InternalError("function '" + *name +
                        "' promises to return its byte with N and Z set from it, and one of "
                        "its returns doesn't");
  }
}

}  // namespace c6502::passes
