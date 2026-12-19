#pragma once

#include <functional>
#include <map>
#include <optional>
#include <string>
#include <string_view>

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// The functions that one pass of the peephole sweep left as they were,
// kept from one run of the pass to the next, so that the pass skips a
// function that nothing has changed since. Only a pass whose result for
// a function follows from the function, the options the sweep made the
// pass with, and the pointer proof (`unreachable_by_pointer`) may use
// it, or a pass that calls `forget` for a function when anything else
// its result follows from changes.
class UnchangedFunctions {
 public:
  // Returns whether the last run of the pass left all of `prog`, as it
  // is now, as it was. A run on `prog` would then leave it too, so the
  // run is skipped before the pointer proof is computed.
  bool unchanged(const asm_ast::Program& prog) const { return program_ && *program_ == prog; }
  // Starts a run under the pointer proof `proof`. A proof that differs
  // from the last run's forgets the functions.
  void start(const NameSet& proof);
  // Returns whether a run under the current proof left `fn`, as it is
  // now, as it was.
  bool unchanged(const asm_ast::Function& fn) const;
  // Records that this run leaves `fn` as it was.
  void keep(const asm_ast::Function& fn);
  // Forgets the function named `name`, so that the next run of the pass
  // doesn't skip it.
  void forget(std::string_view name);
  // Ends the run, whose result is `prog`, and which changed something
  // when `changed` is set.
  void finish(const asm_ast::Program& prog, bool changed);

 private:
  std::optional<asm_ast::Program> program_;
  NameSet proof_;
  std::map<std::string, asm_ast::Function, std::less<>> functions_;
};

// Rewrites each function of `prog` with `rewrite`, which returns whether
// it changed the function. `unchanged`, when not null, holds the
// functions that earlier runs of the same pass left as they were, which
// this run skips, and takes the functions this run leaves.
asm_ast::Program rewrite_functions(asm_ast::Program prog, UnchangedFunctions* unchanged,
                                   const std::function<bool(asm_ast::Function&)>& rewrite);

// Rewrites each function of `prog` as the overload above does, and
// gives `rewrite` `ctx` with the pointer proof of `prog`.
asm_ast::Program rewrite_functions(
    asm_ast::Program prog, const AsmContext& ctx, UnchangedFunctions* unchanged,
    const std::function<bool(asm_ast::Function&, const AsmContext&)>& rewrite);

}  // namespace c6502::passes
