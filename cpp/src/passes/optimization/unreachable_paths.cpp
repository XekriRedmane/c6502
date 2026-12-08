#include "passes/optimization/unreachable_paths.h"

#include <cstddef>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "builtin_functions.h"
#include "passes/optimization/cfg.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;

bool is_unreachable_call(const ir::Type_instruction& ins) {
  const auto* call = std::get_if<ir::FunctionCall>(&ins);
  return call != nullptr && call->name == builtin_functions::kUnreachable;
}

// Returns whether the block that starts at `i`, after any labels, starts
// with the call.
bool starts_unreachable(const std::vector<ir::Type_instruction>& ins, std::size_t i) {
  while (i < ins.size() && std::holds_alternative<ir::Label>(ins[i])) {
    ++i;
  }
  return i < ins.size() && is_unreachable_call(ins[i]);
}

}  // namespace

ir::Function drop_unreachable_paths(ir::Function fn, const framework::PassContext&) {
  const std::vector<ir::Type_instruction>& ins = fn.instructions;
  std::set<std::string, std::less<>> unreachable;
  for (std::size_t i = 0; i < ins.size(); ++i) {
    if (const auto* label = std::get_if<ir::Label>(&ins[i]); label != nullptr && starts_unreachable(ins, i)) {
      unreachable.insert(label->name);
    }
  }
  std::vector<ir::Type_instruction> out;
  out.reserve(ins.size());
  for (std::size_t i = 0; i < ins.size(); ++i) {
    const ir::Type_instruction& in = ins[i];
    if (is_unreachable_call(in)) {
      continue;
    }
    const std::string* target = tac_cfg::jump_target(in);
    if (target == nullptr || std::holds_alternative<ir::Jump>(in)) {
      out.push_back(in);
      continue;
    }
    if (unreachable.contains(*target)) {
      continue;
    }
    if (starts_unreachable(ins, i + 1)) {
      out.push_back(ir::Jump{.target = *target});
      continue;
    }
    out.push_back(in);
  }
  if (out == ins) {
    return fn;
  }
  return framework::with_instructions(fn, std::move(out));
}

}  // namespace c6502::passes
