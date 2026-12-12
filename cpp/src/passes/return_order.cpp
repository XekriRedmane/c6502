#include "passes/return_order.h"

#include <algorithm>
#include <utility>

#include "asdl/runtime.h"
#include "passes/abi_selection.h"
#include "passes/inline_string.h"
#include "passes/type_checker.h"

namespace c6502::passes {

namespace tac = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;

std::vector<ReturnOrderCandidate> return_order_candidates(const tac::Program& prog,
                                                          const c99::Program& c99_prog,
                                                          const SymbolTable& symbols,
                                                          const TypeTable* types) {
  const NameSet taken = abi_selection::address_taken(prog);
  const auto strings = inline_string::param_indexes(c99_prog);
  std::vector<ReturnOrderCandidate> out;
  for (const auto& tl : prog.top_level) {
    const auto* fn = std::get_if<tac::Function>(&tl);
    if (fn == nullptr || fn->is_global || taken.contains(fn->name) ||
        strings.contains(fn->name)) {
      continue;
    }
    const Symbol* sym = symbols.find(fn->name);
    const auto* attrs = sym != nullptr ? std::get_if<FunAttr>(&sym->attrs) : nullptr;
    const auto* ftype = sym != nullptr ? asdl::as<c99::FunType>(sym->type) : nullptr;
    if (attrs == nullptr || ftype == nullptr || attrs->is_global || attrs->carry_return ||
        attrs->address || attrs->noreturn) {
      continue;
    }
    const int bytes = type_checking::register_return_bytes(*ftype->ret, types);
    if (bytes >= 2) {
      out.push_back(ReturnOrderCandidate{.name = fn->name, .bytes = bytes});
    }
  }
  return out;
}

std::vector<std::string> return_orders_of(int bytes) {
  std::string order = std::string("AXY").substr(0, static_cast<std::size_t>(bytes));
  const std::string field_order = order;
  std::sort(order.begin(), order.end());
  std::vector<std::string> out{field_order};
  do {
    if (order != field_order) {
      out.push_back(order);
    }
  } while (std::next_permutation(order.begin(), order.end()));
  return out;
}

std::vector<std::vector<std::string>> return_order_groups(
    const tac::Program& prog, const std::vector<ReturnOrderCandidate>& candidates) {
  OrderedMap<std::string, int> bytes;
  OrderedMap<std::string, std::string> parent;
  for (const auto& c : candidates) {
    bytes.insert_or_assign(c.name, c.bytes);
    parent.insert_or_assign(c.name, c.name);
  }
  const auto root = [&](std::string n) {
    while (parent.at(n) != n) {
      n = parent.at(n);
    }
    return n;
  };
  for (const auto& tl : prog.top_level) {
    const auto* fn = std::get_if<tac::Function>(&tl);
    if (fn == nullptr || !bytes.contains(fn->name)) {
      continue;
    }
    NameSet returned;
    for (const auto& ins : fn->instructions) {
      if (const auto* ret = asdl::as<tac::Ret>(ins); ret != nullptr && ret->val) {
        if (const auto* v = std::get_if<tac::Var>(&*ret->val)) {
          returned.insert(v->name);
        }
      }
    }
    for (const auto& ins : fn->instructions) {
      const auto* call = asdl::as<tac::FunctionCall>(ins);
      if (call == nullptr || !call->dst || !bytes.contains(call->name) ||
          bytes.at(call->name) != bytes.at(fn->name)) {
        continue;
      }
      const auto* dst = std::get_if<tac::Var>(&*call->dst);
      if (dst != nullptr && returned.contains(dst->name)) {
        const std::string a = root(fn->name);
        const std::string b = root(call->name);
        if (a != b) {
          parent.insert_or_assign(b, a);
        }
      }
    }
  }
  OrderedMap<std::string, std::vector<std::string>> by_root;
  for (const auto& c : candidates) {
    by_root[root(c.name)].push_back(c.name);
  }
  std::vector<std::vector<std::string>> out;
  for (auto& [r, members] : by_root) {
    if (members.size() >= 2) {
      out.push_back(std::move(members));
    }
  }
  return out;
}

tac_to_asm::ReturnOrders choose_return_orders(const std::vector<ReturnOrderCandidate>& candidates,
                                              const std::vector<std::vector<std::string>>& groups,
                                              const MeasureOrders& measure) {
  OrderedMap<std::string, int> bytes;
  for (const auto& c : candidates) {
    bytes.insert_or_assign(c.name, c.bytes);
  }
  tac_to_asm::ReturnOrders best;
  long best_size = measure(best);
  // Sets each member's order in `orders`, leaving out the default so that
  // equal choices compare equal.
  const auto with = [](tac_to_asm::ReturnOrders orders, const std::vector<std::string>& members,
                       const std::string& order) {
    for (const auto& m : members) {
      if (order == return_orders_of(static_cast<int>(order.size())).front()) {
        orders.erase(m);
      } else {
        orders.insert_or_assign(m, order);
      }
    }
    return orders;
  };
  const auto try_orders = [&](const std::vector<std::string>& members, int n) {
    for (const auto& order : return_orders_of(n)) {
      tac_to_asm::ReturnOrders trial = with(best, members, order);
      if (trial == best) {
        continue;
      }
      const long size = measure(trial);
      if (size < best_size) {
        best = std::move(trial);
        best_size = size;
      }
    }
  };
  for (const auto& group : groups) {
    try_orders(group, bytes.at(group.front()));
  }
  for (const auto& c : candidates) {
    try_orders({c.name}, c.bytes);
  }
  return best;
}

}  // namespace c6502::passes
