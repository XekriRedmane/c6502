#include "passes/zp_local_allocation.h"

#include <algorithm>
#include <deque>
#include <initializer_list>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "asdl/runtime.h"
#include "errors.h"
#include "passes/call_edges.h"
#include "passes/slot_prefix.h"
#include "passes/slot_sharing.h"
#include "pyrepr.h"

namespace c6502::passes {

namespace tac = ::c6502::tac_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

namespace zp_local_allocation {

NameSet determine_eligibility(const tac::Program& prog, const Abi& abi, const CallGraph& callgraph) {
  NameSet has_indirect;
  NameSet has_non_zp_abi_extern_callee;
  for (const auto& tl : prog.top_level) {
    const auto* fn = std::get_if<tac::Function>(&tl);
    if (fn == nullptr) {
      continue;
    }
    for (const auto& instr : fn->instructions) {
      if (isa<tac::IndirectCall>(instr)) {
        has_indirect.insert(fn->name);
      } else if (const auto* call = graph_call(instr)) {
        if (callgraph.count(call->name) != 0) {
          continue;
        }
        const ParamLayout* layout = abi.find(call->name);
        if (layout == nullptr || !std::holds_alternative<ZpLayout>(*layout)) {
          has_non_zp_abi_extern_callee.insert(fn->name);
        }
      }
    }
  }
  NameSet ineligible = has_indirect;
  ineligible.insert(has_non_zp_abi_extern_callee.begin(), has_non_zp_abi_extern_callee.end());
  const Cycles all_cycles = cycles(callgraph);
  const Cycles saved = hw_stack_cycles(prog);
  for (const auto& [n, members] : all_cycles) {
    if (!saved.contains(n)) {
      ineligible.insert(n);
    }
  }
  const CallGraph callers_of = invert(callgraph);
  std::deque<std::string> queue(ineligible.begin(), ineligible.end());
  while (!queue.empty()) {
    const std::string n = queue.front();
    queue.pop_front();
    const auto it = callers_of.find(n);
    if (it == callers_of.end()) {
      continue;
    }
    for (const auto& caller : it->second) {
      if (ineligible.insert(caller).second) {
        queue.push_back(caller);
      }
    }
  }
  NameSet out;
  for (const auto& [n, callees] : callgraph) {
    if (ineligible.count(n) == 0) {
      out.insert(n);
    }
  }
  return out;
}

CallGraph invert(const CallGraph& callgraph) {
  CallGraph out;
  for (const auto& [n, callees] : callgraph) {
    out[n];
  }
  for (const auto& [caller, callees] : callgraph) {
    for (const auto& callee : callees) {
      out[callee].insert(caller);
    }
  }
  return out;
}

}  // namespace zp_local_allocation

NameSet pool_eligible(const tac::Program& prog, const Abi& abi) {
  return zp_local_allocation::determine_eligibility(prog, abi, call_graph(prog));
}

Cycles recursive_pool_functions(const tac::Program& prog, const Abi& abi) {
  const NameSet eligible = zp_local_allocation::determine_eligibility(prog, abi, call_graph(prog));
  Cycles out;
  for (const auto& [n, members] : hw_stack_cycles(prog)) {
    if (eligible.count(n) != 0) {
      out.insert_or_assign(n, members);
    }
  }
  return out;
}


namespace {

using asdl::Int;
using Component = NameSet;

CallGraph direct_extern_callees(const tac::Program& prog, const CallGraph& callgraph) {
  CallGraph out;
  for (const auto& [n, callees] : callgraph) {
    out[n];
  }
  for (const auto& tl : prog.top_level) {
    const auto* fn = std::get_if<tac::Function>(&tl);
    if (fn == nullptr) {
      continue;
    }
    for (const auto* call : graph_calls(*fn)) {
      if (!callgraph.contains(call->name)) {
        out[fn->name].insert(call->name);
      }
    }
  }
  return out;
}

bool is_zp(const Abi& abi, std::string_view name) {
  const ParamLayout* layout = abi.find(name);
  return layout != nullptr && std::holds_alternative<ZpLayout>(*layout);
}

NameSet coexisting_zp_functions(const std::string& fn, const CallGraph& full_callgraph,
                                const CallGraph& callers_of, const CallGraph& extern_callees,
                                const Abi& abi) {
  NameSet out;
  NameSet seen_anc;
  std::vector<std::string> stack;
  if (const auto it = callers_of.find(fn); it != callers_of.end()) {
    stack.assign(it->second.begin(), it->second.end());
  }
  while (!stack.empty()) {
    std::string n = std::move(stack.back());
    stack.pop_back();
    if (!seen_anc.insert(n).second) {
      continue;
    }
    if (is_zp(abi, n)) {
      out.insert(n);
    }
    if (const auto it = callers_of.find(n); it != callers_of.end()) {
      stack.insert(stack.end(), it->second.begin(), it->second.end());
    }
  }
  NameSet seen_desc{fn};
  stack = {fn};
  while (!stack.empty()) {
    std::string n = std::move(stack.back());
    stack.pop_back();
    if (const auto it = full_callgraph.find(n); it != full_callgraph.end()) {
      for (const auto& callee : it->second) {
        if (!seen_desc.insert(callee).second) {
          continue;
        }
        if (is_zp(abi, callee)) {
          out.insert(callee);
        }
        stack.push_back(callee);
      }
    }
    if (const auto it = extern_callees.find(n); it != extern_callees.end()) {
      for (const auto& ext : it->second) {
        if (is_zp(abi, ext)) {
          out.insert(ext);
        }
      }
    }
  }
  return out;
}

Component component_of(const std::string& n, const Cycles& cyc) {
  if (const NameSet* members = cyc.find(n)) {
    return *members;
  }
  return Component{n};
}

std::vector<std::string> topological_order(const CallGraph& callgraph, const Cycles& cyc) {
  std::map<Component, std::set<Component>> succs;
  for (const auto& [n, cs] : callgraph) {
    succs[component_of(n, cyc)];
  }
  for (const auto& [n, cs] : callgraph) {
    const Component from = component_of(n, cyc);
    for (const auto& c : cs) {
      if (!callgraph.contains(c)) {
        continue;
      }
      Component to = component_of(c, cyc);
      if (to != from) {
        succs[from].insert(std::move(to));
      }
    }
  }
  std::map<Component, Int> in_degree;
  for (const auto& [c, ss] : succs) {
    in_degree.emplace(c, 0);
  }
  for (const auto& [c, ss] : succs) {
    for (const auto& s : ss) {
      in_degree[s] += 1;
    }
  }
  const auto by_least = [](const Component* a, const Component* b) {
    return *a->begin() < *b->begin();
  };
  std::deque<const Component*> queue;
  {
    std::vector<const Component*> ready;
    for (const auto& [c, d] : in_degree) {
      if (d == 0) {
        ready.push_back(&c);
      }
    }
    std::sort(ready.begin(), ready.end(), by_least);
    queue.assign(ready.begin(), ready.end());
  }
  std::vector<std::string> out;
  while (!queue.empty()) {
    const Component* c = queue.front();
    queue.pop_front();
    out.insert(out.end(), c->begin(), c->end());
    std::vector<const Component*> next;
    for (const auto& s : succs.at(*c)) {
      next.push_back(&in_degree.find(s)->first);
    }
    std::sort(next.begin(), next.end(), by_least);
    for (const Component* s : next) {
      if (--in_degree[*s] == 0) {
        queue.push_back(s);
      }
    }
  }
  return out;
}

CallGraph ancestors(const CallGraph& callgraph, const Cycles& cyc) {
  const CallGraph callers_of = zp_local_allocation::invert(callgraph);
  CallGraph out;
  for (const auto& [n, cs] : callgraph) {
    NameSet seen;
    std::vector<std::string> stack;
    if (const auto it = callers_of.find(n); it != callers_of.end()) {
      stack.assign(it->second.begin(), it->second.end());
    }
    while (!stack.empty()) {
      std::string m = std::move(stack.back());
      stack.pop_back();
      if (!seen.insert(m).second) {
        continue;
      }
      if (const auto it = callers_of.find(m); it != callers_of.end()) {
        stack.insert(stack.end(), it->second.begin(), it->second.end());
      }
    }
    for (const auto& member : component_of(n, cyc)) {
      seen.erase(member);
    }
    out[n] = std::move(seen);
  }
  return out;
}

}  // namespace

LocalPools allocate_function_locals(const tac::Program& prog, const Abi& abi,
                                    const OrderedMap<std::string, Int>& local_bytes,
                                    const ZpAllocationOptions& options) {
  using zp_slot_allocation::find_free_range;
  const Range zp_window = options.window ? *options.window : options.pool.caller_saved();
  const Int zp_start = zp_window.start;
  const Int zp_end = zp_window.stop;

  const CallGraph callgraph = call_graph(prog);
  const CallGraph extern_callees = direct_extern_callees(prog, callgraph);
  const NameSet eligible = zp_local_allocation::determine_eligibility(prog, abi, callgraph);

  CallGraph eligible_cg;
  for (const auto& n : eligible) {
    NameSet& out = eligible_cg[n];
    for (const auto& c : callgraph.at(n)) {
      if (eligible.contains(c)) {
        out.insert(c);
      }
    }
  }
  const Cycles cyc = cycles(eligible_cg);
  const CallGraph ancestors_of = ancestors(eligible_cg, cyc);
  const std::vector<std::string> order = topological_order(eligible_cg, cyc);

  std::map<std::string, std::set<Int>, std::less<>> zp_param_addrs;
  std::map<std::string, Int, std::less<>> slot_addr;
  for (const auto& [n, layout] : abi) {
    const auto* zp = std::get_if<ZpLayout>(&layout);
    if (zp == nullptr) {
      continue;
    }
    auto& addrs = zp_param_addrs[n];
    for (std::size_t i = 0; i < zp->addrs.size(); ++i) {
      if (zp->addrs[i]) {
        addrs.insert(*zp->addrs[i]);
        if (i < zp->slot_symbols.size()) {
          slot_addr.insert_or_assign(zp->slot_symbols[i], *zp->addrs[i]);
        }
      }
    }
  }
  const ReachSets reach = reach_sets(prog);
  const CallGraph callers_of = zp_local_allocation::invert(callgraph);

  CallGraph descendants_of;
  for (const auto& [fn, ancestors] : ancestors_of) {
    for (const auto& anc : ancestors) {
      descendants_of[anc].insert(fn);
    }
  }

  // Gives each function of `in_order` its pool. A function keeps clear
  // of the pools already given to the functions that call it, directly
  // or not, and to those it calls. Neither set holds the other members of
  // its own cycle of calls. In the call graph's order a function comes
  // before every other function it calls, so the functions it calls have
  // no pools yet, and the second set matters only for the order below.
  const auto allocate = [&](const std::vector<std::string>& in_order) {
    LocalPools local_pools;
    for (const auto& fn : in_order) {
      const Int* wanted = local_bytes.find(fn);
      const Int size = wanted == nullptr ? 0 : *wanted;
      if (size == 0) {
        local_pools.insert_or_assign(fn, {});
        continue;
      }
      std::set<Int> forbidden = options.reserved;
      for (const CallGraph* related : std::initializer_list<const CallGraph*>{&ancestors_of, &descendants_of}) {
        if (const auto it = related->find(fn); it != related->end()) {
          for (const auto& other : it->second) {
            if (const auto* pool = local_pools.find(other)) {
              forbidden.insert(pool->begin(), pool->end());
            }
          }
        }
      }
      for (const auto& other :
           coexisting_zp_functions(fn, callgraph, callers_of, extern_callees, abi)) {
        if (const auto it = zp_param_addrs.find(other); it != zp_param_addrs.end()) {
          forbidden.insert(it->second.begin(), it->second.end());
        }
      }
      if (const auto it = zp_param_addrs.find(fn); it != zp_param_addrs.end()) {
        forbidden.insert(it->second.begin(), it->second.end());
      }
      for (const std::size_t s : share_conflicts(fn, options.shares, reach)) {
        for (const auto& sym : options.shares[s].slots()) {
          if (const auto it = slot_addr.find(sym); it != slot_addr.end()) {
            forbidden.insert(it->second);
          }
        }
      }
      if (options.apart) {
        for (const auto& [other, pool] : local_pools) {
          if (options.apart(fn, other)) forbidden.insert(pool.begin(), pool.end());
        }
        for (const auto& [other, addrs] : zp_param_addrs) {
          if (options.apart(fn, other)) forbidden.insert(addrs.begin(), addrs.end());
        }
        for (std::size_t s = 0; s < options.shares.size(); ++s) {
          const NameSet fns = options.shares[s].functions();
          if (std::none_of(fns.begin(), fns.end(),
                           [&](const std::string& f) { return options.apart(fn, f); })) {
            continue;
          }
          for (const auto& sym : options.shares[s].slots()) {
            if (const auto it = slot_addr.find(sym); it != slot_addr.end()) {
              forbidden.insert(it->second);
            }
          }
        }
      }

      std::optional<std::vector<Int>> addrs = find_free_range(forbidden, size, zp_start, zp_end);
      if (!addrs && options.fallback) {
        addrs = find_free_range(forbidden, size, options.fallback->start, options.fallback->stop);
      }
      if (!addrs) {
        addrs = find_free_range(forbidden, size, options.spill_start, options.spill_end);
      }
      if (!addrs) {
        throw CompileError(
            "ZpLocalAllocationError",
            "can't allocate " + pyrepr::integer(size) + "-byte local pool for function `" + fn +
                "`: no contiguous gap in either ZP ($" + pyrepr::hex(zp_start, 2) + "-$" +
                pyrepr::hex(zp_end - 1, 2) + ") or spill region ($" +
                pyrepr::hex(options.spill_start, 4) + "-$" + pyrepr::hex(options.spill_end - 1, 4) +
                ") avoids the " + std::to_string(forbidden.size()) + " forbidden bytes");
      }
      local_pools.insert_or_assign(fn, std::move(*addrs));
    }
    return local_pools;
  };

  // Returns how many of the pools in `options.pointer_pools` `pools`
  // puts out of zero page.
  const auto spilled_pointers = [&](const LocalPools& pools) {
    return std::count_if(pools.begin(), pools.end(), [&](const auto& e) {
      return options.pointer_pools.contains(e.first) && !e.second.empty() && e.second.front() > 0xFF;
    });
  };
  LocalPools local_pools = allocate(order);
  if (spilled_pointers(local_pools) == 0) {
    return local_pools;
  }
  // A pool that holds a pointer can't leave zero page, where a pool
  // whose bytes are only read and written can, with its accesses made
  // absolute. So the pointers' pools go first, and the others take
  // what's left.
  std::vector<std::string> pointers_first;
  for (const bool pointer : {true, false}) {
    for (const auto& fn : order) {
      if (options.pointer_pools.contains(fn) == pointer) {
        pointers_first.push_back(fn);
      }
    }
  }
  LocalPools again = allocate(pointers_first);
  return spilled_pointers(again) < spilled_pointers(local_pools) ? again : local_pools;
}

OrderedMap<std::string, Int> build_local_slot_symbols(
    const LocalPools& local_pools,
    const OrderedMap<std::string, std::vector<std::string>>* slot_names_by_fn) {
  OrderedMap<std::string, Int> out;
  for (const auto& [fn_name, pool] : local_pools) {
    const std::vector<std::string>* names =
        slot_names_by_fn == nullptr ? nullptr : slot_names_by_fn->find(fn_name);
    if (names != nullptr && names->size() != pool.size()) {
      throw InternalError("function `" + fn_name + "` has " + std::to_string(names->size()) +
                          " slot names for a pool of " + std::to_string(pool.size()) +
                          " bytes");
    }
    for (std::size_t k = 0; k < pool.size(); ++k) {
      if (names != nullptr) {
        out.insert_or_assign((*names)[k], pool[k]);
      } else {
        out.insert_or_assign(local_slot_prefix(fn_name) + std::to_string(k), pool[k]);
      }
    }
  }
  return out;
}

}  // namespace c6502::passes
