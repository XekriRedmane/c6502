#include "passes/unchanged_functions.h"

#include <utility>

namespace c6502::passes {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;

void UnchangedFunctions::start(const NameSet& proof) {
  if (proof != proof_) {
    proof_ = proof;
    functions_.clear();
  }
}

bool UnchangedFunctions::unchanged(const ir::Function& fn) const {
  const auto it = functions_.find(fn.name);
  return it != functions_.end() && it->second == fn;
}

void UnchangedFunctions::keep(const ir::Function& fn) {
  if (!unchanged(fn)) {
    functions_.insert_or_assign(fn.name, fn);
  }
}

void UnchangedFunctions::forget(std::string_view name) {
  if (const auto it = functions_.find(name); it != functions_.end()) {
    functions_.erase(it);
  }
}

void UnchangedFunctions::finish(const ir::Program& prog, bool changed) {
  if (changed) {
    program_.reset();
  } else if (!unchanged(prog)) {
    program_ = prog;
  }
}

namespace {

// Rewrites the functions of a run that `unchanged->start` has begun.
ir::Program rewrite_each(ir::Program prog, UnchangedFunctions* unchanged,
                         const std::function<bool(ir::Function&)>& rewrite) {
  bool changed = false;
  for (auto& tl : prog.top_level) {
    auto* fn = as<ir::Function>(tl);
    if (fn == nullptr || (unchanged != nullptr && unchanged->unchanged(*fn))) {
      continue;
    }
    if (rewrite(*fn)) {
      changed = true;
    } else if (unchanged != nullptr) {
      unchanged->keep(*fn);
    }
  }
  if (unchanged != nullptr) {
    unchanged->finish(prog, changed);
  }
  return prog;
}

}  // namespace

ir::Program rewrite_functions(ir::Program prog, UnchangedFunctions* unchanged,
                              const std::function<bool(ir::Function&)>& rewrite) {
  if (unchanged != nullptr) {
    if (unchanged->unchanged(prog)) {
      return prog;
    }
    unchanged->start(NameSet{});
  }
  return rewrite_each(std::move(prog), unchanged, rewrite);
}

ir::Program rewrite_functions(
    ir::Program prog, const AsmContext& ctx, UnchangedFunctions* unchanged,
    const std::function<bool(ir::Function&, const AsmContext&)>& rewrite) {
  if (unchanged != nullptr && unchanged->unchanged(prog)) {
    return prog;
  }
  const AsmContext inner = ctx.with_pointer_proof_of(prog);
  if (unchanged != nullptr) {
    unchanged->start(*inner.pointer_proof);
  }
  return rewrite_each(std::move(prog), unchanged,
                      [&](ir::Function& fn) { return rewrite(fn, inner); });
}

}  // namespace c6502::passes
