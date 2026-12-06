// Removes the copies of a struct or union that comes back through the
// hidden sret pointer (docs/calling_conventions.md, "Returning a struct
// or union"). c99_to_tac lowers `s = f(...)` as a call that writes a
// temporary of the caller's, whose address is the hidden first
// argument, and then a copy of the temporary into `s`, and it lowers
// `return s;` as a copy of `s` through the function's own hidden
// pointer. This pass makes two rewrites of the optimized TAC.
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
//
// - Return slot. In a function with the hidden pointer `P`, a local
//   `s` that some `return s;` returns can live in the caller's storage
//   `*P` for the whole function. Each `Store(s, P)` then goes, each
//   member access `IndexedLoad(s, k)` or `IndexedSymbolStore(s, k)`
//   becomes the same access through `P` (`IndirectIndexedLoad`,
//   `IndirectIndexedStore`), a whole copy into or out of `s` becomes a
//   `Store` or `Load` through `P`, and a call that returned into `s`
//   by the rewrite above gets `P` as its hidden argument. The caller
//   passes the address of a temporary of its own, or of a local that
//   the rule above keeps out of every other name's reach, so no other
//   name in this function or in its callees reaches `*P`. A `return t;`
//   of anything else writes `*P` when `s` is no longer read, since a
//   `Ret` follows it.
//
//   `P` may only be the pointer of the `Store`s before each `Ret`, and
//   every mention of `s` has to be one of the forms above. A member
//   access through `P` takes `LDY #k; LDA (P),Y`, 2 bytes more than
//   `LDA s+k`, and a copy through it about a byte more per byte, so
//   the rewrite is made only when the copies of `s` at the returns,
//   about 4 bytes per byte of `s` each, outweigh that. `s` also has to
//   be filled whole by a call or a copy, since the asm optimizer already
//   stores the values of a local that only member stores fill straight
//   through `P`, and the function has to keep its parameters in zero
//   page, since a soft-stack function loads `P` from its frame for
//   each access.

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

// Returns the bytes `v` occupies, or none for a constant of a kind this
// pass doesn't size.
std::optional<asdl::Int> width_of(const ir::Type_val& v, const SymbolTable& symbols,
                                  const TypeTable* types) {
  const auto* c = std::get_if<ir::Constant>(&v);
  if (c == nullptr) {
    return size_of_name(std::get<ir::Var>(v).name, &symbols, types);
  }
  using CK = ir::Kind_const;
  switch (ir::kind(c->const_)) {
    case CK::ConstChar:
    case CK::ConstUChar:
      return 1;
    case CK::ConstInt:
    case CK::ConstUInt:
      return 2;
    case CK::ConstLong:
    case CK::ConstULong:
    case CK::ConstFloat:
      return 4;
    case CK::ConstLongLong:
    case CK::ConstULongLong:
    case CK::ConstDouble:
      return 8;
    default:
      return std::nullopt;
  }
}

bool is_ret(const Instrs& instrs, std::size_t k) {
  return k < instrs.size() && std::holds_alternative<ir::Ret>(instrs[k]);
}

// Returns the index operand of a member access of `width` bytes at
// `index` plus `offset` through a pointer, or none when the
// `IndirectIndexed` forms can't express it: their index is a byte, and
// a value wider than a byte needs a constant index that reaches each
// of its bytes.
std::optional<ir::Type_val> indirect_index(const ir::Type_val& index, asdl::Int offset,
                                           asdl::Int width) {
  if (const auto* c = std::get_if<ir::Constant>(&index)) {
    const auto* u = std::get_if<ir::ConstUChar>(&c->const_);
    if (u == nullptr) {
      return std::nullopt;
    }
    const asdl::Int k = u->value + offset;
    if (k < 0 || k + width - 1 > 255) {
      return std::nullopt;
    }
    return ir::Constant{.const_ = ir::ConstUChar{.value = k}};
  }
  if (offset != 0 || width != 1) {
    return std::nullopt;
  }
  return index;
}

// Returns the estimated bytes that keeping `local` in the return slot
// `ret` saves, or none when some mention of `local` can't be rewritten
// to go through `ret`.
std::optional<asdl::Int> slot_saving(const Instrs& instrs, const std::string& local,
                                     const std::string& ret, const Counts& counts,
                                     const std::set<std::string>& hidden_args,
                                     const SymbolTable& symbols, const TypeTable* types) {
  const asdl::Int size = size_of_name(local, &symbols, types);
  asdl::Int saved = 0;
  asdl::Int cost = 0;
  int seen = 0;
  // Whether a call or a whole copy fills `local`. The asm optimizer
  // already sends the values stored into the members of a local that
  // only member stores fill straight through the pointer at the return,
  // so moving such a local saves nothing.
  bool filled_whole = false;
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    const auto& ins = instrs[k];
    int here = 0;
    if (const auto* l = as<ir::IndexedLoad>(ins)) {
      if (l->name == local) {
        const auto w = width_of(l->dst, symbols, types);
        if (l->is_volatile || l->plane != 0 || names(l->index, local) || names(l->dst, local) ||
            !w || !indirect_index(l->index, l->offset, *w)) {
          return std::nullopt;
        }
        cost += 2 * *w;
        here = 1;
      }
    } else if (const auto* s = as<ir::IndexedSymbolStore>(ins)) {
      if (s->name == local) {
        const auto w = width_of(s->src, symbols, types);
        if (s->is_volatile || names(s->index, local) || names(s->src, local) || !w ||
            !indirect_index(s->index, s->offset, *w)) {
          return std::nullopt;
        }
        cost += 2 * *w;
        here = 1;
      }
    } else if (const auto* c = as<ir::Copy>(ins)) {
      if (names(c->src, local) != names(c->dst, local)) {
        cost += size;
        filled_whole = filled_whole || names(c->dst, local);
        here = 1;
      }
    } else if (const auto* st = as<ir::Store>(ins)) {
      if (names(st->src, local) && names(st->dst_ptr, ret) && is_ret(instrs, k + 1)) {
        saved += 4 * size;
        here = 1;
      }
    } else if (const auto* g = as<ir::GetAddress>(ins)) {
      // A call that returns into `local`, from `elide_caller_copies`.
      if (names(g->operand, local)) {
        const ir::Var* addr = var_of(g->dst);
        if (addr == nullptr || count_of(counts, addr->name) != 2 ||
            !hidden_args.contains(addr->name)) {
          return std::nullopt;
        }
        filled_whole = true;
        here = 1;
      }
    }
    seen += here;
  }
  if (!filled_whole || seen != count_of(counts, local) || saved <= cost) {
    return std::nullopt;
  }
  return saved - cost;
}

// The return slot: keeps the local that saves the most in the caller's
// storage, reached through the function's hidden pointer.
void keep_in_return_slot(ir::Function& fn, const SymbolTable& symbols, const TypeTable* types) {
  if (fn.params.empty() || !fn.params.front().starts_with(".sret.")) {
    return;
  }
  const std::string& ret = fn.params.front();
  Instrs& instrs = fn.instructions;
  const Counts counts = mentions(instrs);
  int stores = 0;
  std::set<std::string> candidates;
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    const auto& ins = instrs[k];
    if (const auto* call = as<ir::FunctionCall>(ins); call != nullptr && call->hw_stack_save) {
      return;
    }
    const auto* st = as<ir::Store>(ins);
    if (st == nullptr || !names(st->dst_ptr, ret)) {
      continue;
    }
    if (!is_ret(instrs, k + 1) || names(st->src, ret)) {
      return;
    }
    stores += 1;
    if (const ir::Var* v = var_of(st->src); v != nullptr && automatic_aggregate(v->name, fn, symbols)) {
      candidates.insert(v->name);
    }
  }
  // The pointer may appear only in the `Store`s before the returns.
  if (count_of(counts, ret) != stores) {
    return;
  }
  std::set<std::string> hidden_args;
  for (auto& ins : instrs) {
    if (std::vector<ir::Type_val>* args = sret_call_args(ins, symbols)) {
      if (const ir::Var* a = var_of(args->front())) {
        hidden_args.insert(a->name);
      }
    }
  }
  std::optional<std::string> best;
  asdl::Int best_saving = 0;
  for (const std::string& local : candidates) {
    const auto saving = slot_saving(instrs, local, ret, counts, hidden_args, symbols, types);
    if (saving && *saving > best_saving) {
      best = local;
      best_saving = *saving;
    }
  }
  if (!best) {
    return;
  }
  const std::string& local = *best;
  const ir::Var ptr{.name = ret};
  std::set<std::string> addrs;
  Instrs out;
  out.reserve(instrs.size());
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    auto& ins = instrs[k];
    if (const auto* l = as<ir::IndexedLoad>(ins); l != nullptr && l->name == local) {
      const asdl::Int w = *width_of(l->dst, symbols, types);
      out.push_back(ir::IndirectIndexedLoad{
          .ptr = ptr, .index = *indirect_index(l->index, l->offset, w), .dst = l->dst});
      continue;
    }
    if (const auto* s = as<ir::IndexedSymbolStore>(ins); s != nullptr && s->name == local) {
      const asdl::Int w = *width_of(s->src, symbols, types);
      out.push_back(ir::IndirectIndexedStore{
          .ptr = ptr, .index = *indirect_index(s->index, s->offset, w), .src = s->src});
      continue;
    }
    if (const auto* c = as<ir::Copy>(ins)) {
      if (names(c->dst, local) && !names(c->src, local)) {
        out.push_back(ir::Store{.src = c->src, .dst_ptr = ptr});
        continue;
      }
      if (names(c->src, local) && !names(c->dst, local)) {
        out.push_back(ir::Load{.src_ptr = ptr, .dst = c->dst});
        continue;
      }
    }
    if (const auto* st = as<ir::Store>(ins); st != nullptr && names(st->src, local)) {
      continue;
    }
    if (const auto* g = as<ir::GetAddress>(ins); g != nullptr && names(g->operand, local)) {
      addrs.insert(std::get<ir::Var>(g->dst).name);
      continue;
    }
    if (std::vector<ir::Type_val>* args = sret_call_args(ins, symbols)) {
      if (const ir::Var* a = var_of(args->front()); a != nullptr && addrs.contains(a->name)) {
        args->front() = ptr;
      }
    }
    out.push_back(std::move(ins));
  }
  instrs = std::move(out);
}

}  // namespace

tac_ast::Program elide_sret_copies(tac_ast::Program prog, const SymbolTable* symbols,
                                   const TypeTable* types,
                                   const std::set<std::string, std::less<>>& zp_functions) {
  if (symbols == nullptr) {
    return prog;
  }
  for (auto& tl : prog.top_level) {
    if (auto* fn = std::get_if<ir::Function>(&tl)) {
      elide_caller_copies(*fn, *symbols, types);
      if (zp_functions.contains(fn->name)) {
        keep_in_return_slot(*fn, *symbols, types);
      }
    }
  }
  return prog;
}

}  // namespace c6502::passes
