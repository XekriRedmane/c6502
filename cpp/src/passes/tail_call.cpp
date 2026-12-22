#include "passes/tail_call.h"

#include <algorithm>
#include <cstddef>
#include <string_view>
#include <utility>
#include <vector>

#include "builtin_functions.h"
#include "errors.h"
#include "passes/asm_liveness.h"
#include "passes/inline_string.h"
#include "rtlib/helpers.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

const ir::Return* return_at(const std::vector<ir::Type_instruction>& instrs,
                            const LabelMap& labels, const std::string& target) {
  const long at = labels.find(target);
  if (at < 0) {
    return nullptr;
  }
  std::size_t k = static_cast<std::size_t>(at);
  while (k < instrs.size() && isa<ir::Label>(instrs[k])) {
    k += 1;
  }
  if (k < instrs.size()) {
    return as<ir::Return>(instrs[k]);
  }
  return nullptr;
}

// Returns whether the call `call` comes back with each register of
// `promised` as the caller passed it in, so that a `JMP` to the callee
// keeps the caller's promise (register_promises.h).
bool keeps_promise(const ir::Call& call, const NameSet* promised) {
  if (promised == nullptr) {
    return true;
  }
  for (const auto& r : *promised) {
    if (!call_preserves(call, r) ||
        std::find(call.reg_args.begin(), call.reg_args.end(), r) != call.reg_args.end()) {
      return false;
    }
  }
  return true;
}

// Returns whether the return `ret` after `call` hands back a register
// that the callee preserves, whose value then comes from this function.
// A `JMP` to the callee would hide that read, since liveness takes every
// register but the `reg_args` to be dead at a jump out of the function,
// and a later pass drops the load that set it (c1 of the second loops
// review, whose `LDX #0` for the high byte of the result went).
bool returns_preserved_register(const ir::Call& call, const ir::Return& ret) {
  const auto kept = [&](std::string_view reg) {
    return std::find(call.preserves.begin(), call.preserves.end(), reg) != call.preserves.end();
  };
  return (ret.save_x && kept("X")) || (ret.save_y && kept("Y"));
}

void rewrite_function(ir::Function& fn, const NameSet* promised) {
  const std::vector<ir::Type_instruction>& original = fn.instructions;
  const LabelMap labels(original);
  std::vector<ir::Type_instruction> instrs;
  instrs.reserve(original.size());
  for (const auto& ins : original) {
    if (const auto* jump = as<ir::Jump>(ins)) {
      if (const ir::Return* ret = return_at(original, labels, jump->target)) {
        instrs.push_back(*ret);
        continue;
      }
    }
    instrs.push_back(ins);
  }
  std::vector<ir::Type_instruction> out;
  out.reserve(instrs.size());
  std::size_t i = 0;
  while (i < instrs.size()) {
    if (i + 1 < instrs.size() && isa<ir::Return>(instrs[i + 1])) {
      // A call followed by inline arguments stays a `JSR`, since the
      // callee finds them through the return address it pushes.
      // So does a call of `inline_str_ret`, which finds its caller's
      // return address just above its own, and a status builtin, which
      // is an instruction of its own and nothing to jump to.
      if (auto* call = as<ir::Call>(instrs[i]);
          call != nullptr && !call->inline_args && !rtlib::reads_return_address(call->name) &&
          keeps_promise(*call, promised) && !builtin_functions::is_status_builtin(call->name) &&
          !returns_preserved_register(*call, std::get<ir::Return>(instrs[i + 1]))) {
        out.push_back(ir::Jump{.target = std::move(call->name),
                               .reg_args = std::move(call->reg_args)});
        i += 2;
        continue;
      }
    }
    out.push_back(std::move(instrs[i]));
    i += 1;
  }
  fn.instructions = std::move(out);
}

}  // namespace

asm_ast::Program apply_tail_call(asm_ast::Program prog, const AsmContext& ctx) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      const NameSet* promised = nullptr;
      if (ctx.promises != nullptr) {
        if (const auto it = ctx.promises->find(fn->name); it != ctx.promises->end()) {
          promised = &it->second;
        }
      }
      rewrite_function(*fn, promised);
    }
  }
  return prog;
}

void check_inline_string_jumps(const asm_ast::Program& prog, const AbiLayouts& abi) {
  NameSet takes_string;
  for (const auto& [name, layout] : abi) {
    if (layout && std::any_of(layout->param_registers.begin(), layout->param_registers.end(),
                              [](const auto& r) { return inline_string::is_register(r); })) {
      takes_string.insert(name);
    }
  }
  for (const auto& tl : prog.top_level) {
    const auto* fn = as<ir::Function>(tl);
    if (fn == nullptr) {
      continue;
    }
    for (const auto& ins : fn->instructions) {
      const auto* call = as<ir::Call>(ins);
      if (call != nullptr && !(call->inline_args && call->inline_args->text) &&
          takes_string.contains(call->name)) {
        throw CompileError(
            "AbiSelectionError",
            "function `" + fn->name + "` passes its `inline_arg(text)` parameter on to `" +
                call->name + "`, and the call couldn't become a `JMP` to `" + call->name +
                "`. The string follows the original JSR, so `" + call->name +
                "` has to start with that JSR's return address on top of the hardware stack, "
                "which needs a jump from a function with no soft-stack frame to tear down, and "
                "with nothing between the call and the return");
      }
    }
  }
}

}  // namespace c6502::passes
