#include "passes/optimization/dead_functions.h"

#include <string>
#include <utility>
#include <vector>

#include "passes/abi_selection.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;

// A function placed in a named section or at an address may be entered
// by a loader or by the hardware with no call in the unit, as an
// interrupt handler is entered through the address a vector holds.
bool placed(const std::string& name, const SymbolTable& symbols) {
  const Symbol* sym = symbols.find(name);
  const auto* a = sym == nullptr ? nullptr : std::get_if<FunAttr>(&sym->attrs);
  return a != nullptr && (a->section || a->address);
}

}  // namespace

ir::Program drop_dead_functions(ir::Program tac, const SymbolTable& symbols) {
  OrderedMap<std::string, const ir::Function*> functions;
  for (const auto& tl : tac.top_level) {
    if (const auto* fn = std::get_if<ir::Function>(&tl)) {
      functions.insert_or_assign(fn->name, fn);
    }
  }
  const NameSet taken = abi_selection::address_taken(tac);
  NameSet live;
  std::vector<std::string> work;
  for (const auto& [name, fn] : functions) {
    if (fn->is_global || taken.contains(name) || placed(name, symbols)) {
      live.insert(name);
      work.push_back(name);
    }
  }
  while (!work.empty()) {
    const std::string name = std::move(work.back());
    work.pop_back();
    for (const auto& ins : (*functions.find(name))->instructions) {
      const auto* call = std::get_if<ir::FunctionCall>(&ins);
      if (call != nullptr && functions.contains(call->name) && live.insert(call->name).second) {
        work.push_back(call->name);
      }
    }
  }
  if (live.size() == functions.size()) {
    return tac;
  }
  ir::Program out;
  for (auto& tl : tac.top_level) {
    const auto* fn = std::get_if<ir::Function>(&tl);
    if (fn == nullptr || live.contains(fn->name)) {
      out.top_level.push_back(std::move(tl));
    }
  }
  return out;
}

}  // namespace c6502::passes
