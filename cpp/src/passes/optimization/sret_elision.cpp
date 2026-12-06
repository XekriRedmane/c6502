// Removes the copies of a struct or union that comes back through the
// hidden sret pointer (docs/calling_conventions.md, "Returning a struct
// or union"). c99_to_tac lowers `s = f(...)` as a call that writes a
// temporary of the caller's, whose address is the hidden first
// argument, and then a copy of the temporary into `s`. This pass
// removes that copy from the optimized TAC.
//
// - Caller's copy. `GetAddress(T, A); call(A, ...); Copy(T, s)`, where
//   the temporary `T` and the address `A` appear nowhere else, becomes
//   `GetAddress(s, A); call(A, ...)`, so the callee writes `s` itself.
//   `s` has to be an automatic local of the caller that isn't a
//   parameter, isn't volatile, and whose address the function never
//   takes otherwise. No other name can then reach `s`, so the callee
//   can't read `s` while it writes its result there. C requires that
//   of `s = f(...)`, since the store into `s` is sequenced after the
//   call computes its value (C23 §6.5.16p3). A struct argument is
//   copied into the callee's own parameter before the call, so
//   `s = f(s)` reads that copy. `s` then has its address taken like
//   the temporary had, which puts it in the caller's pool of zero
//   page, away from the bytes of every function the call reaches. A
//   call that saves the caller's locals around a recursive call
//   (`hw_stack_save`) is left alone, since the saved `s` would be
//   restored over the result.

#include "passes/optimization/sret_elision.h"

#include <algorithm>
#include <cstddef>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#include "passes/optimization/var_visit.h"
#include "passes/replace_pseudoregisters.h"
#include "passes/type_checking_types.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using ::c6502::asdl::as;
using Instrs = std::vector<ir::Type_instruction>;
using Counts = std::unordered_map<std::string, int>;

const ir::Var* var_of(const ir::Type_val& v) { return std::get_if<ir::Var>(&v); }

bool names(const ir::Type_val& v, std::string_view name) {
  const ir::Var* var = var_of(v);
  return var != nullptr && var->name == name;
}

// Returns how many times each name appears in `instrs`: as an operand,
// read or written, as the operand of a `GetAddress`, and as the object
// an `IndexedLoad` or `IndexedSymbolStore` names.
Counts mentions(const Instrs& instrs) {
  Counts out;
  for (const auto& ins : instrs) {
    for (const ir::Type_val* v : vals_in(ins)) {
      if (const ir::Var* var = var_of(*v)) {
        out[var->name] += 1;
      }
    }
    if (const auto* l = as<ir::IndexedLoad>(ins)) {
      out[l->name] += 1;
    } else if (const auto* s = as<ir::IndexedSymbolStore>(ins)) {
      out[s->name] += 1;
    }
  }
  return out;
}

int count_of(const Counts& counts, const std::string& name) {
  const auto it = counts.find(name);
  return it == counts.end() ? 0 : it->second;
}

bool returns_aggregate(const std::string& fn_name, const SymbolTable& symbols) {
  const Symbol* sym = symbols.find(fn_name);
  if (sym == nullptr) {
    return false;
  }
  const auto* ft = std::get_if<c99::FunType>(&sym->type);
  return ft != nullptr && type_checking::is_struct_or_union(*ft->ret);
}

// Returns the arguments of a call that returns no value, or null for
// any other instruction, for a direct call of a function that doesn't
// return a struct or union, and for a call that saves its caller's
// locals around a recursive call.
std::vector<ir::Type_val>* sret_call_args(ir::Type_instruction& ins, const SymbolTable& symbols) {
  if (auto* call = std::get_if<ir::FunctionCall>(&ins)) {
    if (call->dst || call->hw_stack_save || call->args.empty() ||
        !returns_aggregate(call->name, symbols)) {
      return nullptr;
    }
    return &call->args;
  }
  if (auto* call = std::get_if<ir::IndirectCall>(&ins)) {
    if (call->dst || call->args.empty()) {
      return nullptr;
    }
    return &call->args;
  }
  return nullptr;
}

bool is_volatile_type(const c99::Type_data_type& t) {
  const c99::Type_data_type* p = &t;
  while (true) {
    if (std::holds_alternative<c99::Volatile>(*p)) {
      return true;
    }
    const auto* c = std::get_if<c99::Const>(p);
    if (c == nullptr) {
      return false;
    }
    p = &*c->referenced_type;
  }
}

// Returns whether `name` is an automatic struct or union of `fn` that
// isn't a parameter or volatile.
bool automatic_aggregate(const std::string& name, const ir::Function& fn,
                         const SymbolTable& symbols) {
  if (std::find(fn.params.begin(), fn.params.end(), name) != fn.params.end()) {
    return false;
  }
  const Symbol* sym = symbols.find(name);
  if (sym == nullptr) {
    return false;
  }
  const auto* local = std::get_if<LocalAttr>(&sym->attrs);
  if (local == nullptr || local->register_ || is_volatile_type(sym->type)) {
    return false;
  }
  return type_checking::is_struct_or_union(sym->type);
}

std::set<std::string> address_operands(const Instrs& instrs) {
  std::set<std::string> out;
  for (const auto& ins : instrs) {
    if (const auto* g = as<ir::GetAddress>(ins)) {
      if (const ir::Var* v = var_of(g->operand)) {
        out.insert(v->name);
      }
    }
  }
  return out;
}

// Returns the index of the `GetAddress` that defines `addr` in the
// block that ends at the call `call`, or none.
std::optional<std::size_t> address_def(const Instrs& instrs, std::size_t call,
                                       const std::string& addr) {
  for (std::size_t k = call; k-- > 0;) {
    const auto& ins = instrs[k];
    if (std::holds_alternative<ir::Label>(ins) || std::holds_alternative<ir::Jump>(ins) ||
        std::holds_alternative<ir::JumpIfTrue>(ins) ||
        std::holds_alternative<ir::JumpIfFalse>(ins) ||
        std::holds_alternative<ir::JumpIfCmp>(ins) ||
        std::holds_alternative<ir::JumpIfMasked>(ins) || std::holds_alternative<ir::Ret>(ins)) {
      return std::nullopt;
    }
    if (const auto* g = as<ir::GetAddress>(ins); g != nullptr && names(g->dst, addr)) {
      return k;
    }
  }
  return std::nullopt;
}

// The caller's copy: the call's hidden argument becomes the address of
// the local the result is copied into.
void elide_caller_copies(ir::Function& fn, const SymbolTable& symbols, const TypeTable* types) {
  Instrs& instrs = fn.instructions;
  const Counts counts = mentions(instrs);
  const std::set<std::string> taken = address_operands(instrs);
  std::vector<bool> drop(instrs.size(), false);
  bool changed = false;
  for (std::size_t j = 0; j + 1 < instrs.size(); ++j) {
    std::vector<ir::Type_val>* args = sret_call_args(instrs[j], symbols);
    if (args == nullptr) {
      continue;
    }
    const ir::Var* addr = var_of(args->front());
    const auto* copy = as<ir::Copy>(instrs[j + 1]);
    if (addr == nullptr || copy == nullptr) {
      continue;
    }
    // The slot is a temporary of c99_to_tac's, `%N`, which C can't
    // name, so no pointer to it can be kept anywhere.
    const ir::Var* slot = var_of(copy->src);
    const ir::Var* local = var_of(copy->dst);
    if (slot == nullptr || local == nullptr || !slot->name.starts_with('%') ||
        count_of(counts, slot->name) != 2 ||
        count_of(counts, addr->name) != 2 || taken.contains(local->name) ||
        !automatic_aggregate(local->name, fn, symbols)) {
      continue;
    }
    const std::optional<std::size_t> def = address_def(instrs, j, addr->name);
    if (!def || !names(std::get<ir::GetAddress>(instrs[*def]).operand, slot->name)) {
      continue;
    }
    if (size_of_name(slot->name, &symbols, types) != size_of_name(local->name, &symbols, types)) {
      continue;
    }
    std::get<ir::GetAddress>(instrs[*def]).operand = ir::Var{.name = local->name};
    drop[j + 1] = true;
    changed = true;
  }
  if (!changed) {
    return;
  }
  Instrs out;
  out.reserve(instrs.size());
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (!drop[k]) {
      out.push_back(std::move(instrs[k]));
    }
  }
  instrs = std::move(out);
}

}  // namespace

tac_ast::Program elide_sret_copies(tac_ast::Program prog, const SymbolTable* symbols,
                                   const TypeTable* types) {
  if (symbols == nullptr) {
    return prog;
  }
  for (auto& tl : prog.top_level) {
    if (auto* fn = std::get_if<ir::Function>(&tl)) {
      elide_caller_copies(*fn, *symbols, types);
    }
  }
  return prog;
}

}  // namespace c6502::passes
