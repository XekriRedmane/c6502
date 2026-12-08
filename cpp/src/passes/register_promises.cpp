#include "passes/register_promises.h"

#include <array>
#include <cstddef>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "errors.h"
#include "passes/asm_liveness.h"
#include "rtlib/helpers.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;
using Instructions = std::vector<ir::Type_instruction>;

constexpr std::array<std::string_view, 2> kRegs{"X", "Y"};

ir::Type_operand reg(std::string_view r) {
  if (r == "A") {
    return ir::Reg{.reg = ir::A{}};
  }
  if (r == "X") {
    return ir::Reg{.reg = ir::X{}};
  }
  return ir::Reg{.reg = ir::Y{}};
}

ir::Type_operand data(const char* name, asdl::Int offset) {
  return ir::Data{.name = name, .offset = offset};
}

bool is_reg(const ir::Type_operand& op, std::string_view r) {
  return r == "X" ? is_reg_x(op) : is_reg_y(op);
}

bool contains(const std::vector<std::string>& names, std::string_view name) {
  for (const auto& n : names) {
    if (n == name) {
      return true;
    }
  }
  return false;
}

bool has_frame(const ir::Ret& r) { return r.arg_bytes + r.local_bytes != 0; }

// Returns whether `ins`, which isn't a call or a jump, may write `r`.
bool writes_itself(const ir::Type_instruction& ins, std::string_view r) {
  const bool x = r == "X";
  if (const auto* ret = as<ir::Ret>(ins)) {
    // The teardown reads the frame through `(FP),Y` and carries FP's low
    // byte in X, and it gives X back only when X holds a result's high
    // byte.
    return has_frame(*ret) && (!x || !ret->save_x);
  }
  if (const auto* p = as<ir::FunctionPrologue>(ins)) {
    return !x && p->arg_bytes + p->local_bytes != 0;
  }
  if (const auto* inc = as<ir::Inc>(ins); inc != nullptr && is_reg(inc->dst, r)) {
    return true;
  }
  if (const auto* dec = as<ir::Dec>(ins); dec != nullptr && is_reg(dec->dst, r)) {
    return true;
  }
  if (const auto* t = as<ir::JumpTable>(ins)) {
    return t->index == r;
  }
  if (isa<ir::StackPointerToX>(ins)) {
    return x;
  }
  return x ? kills_x(ins) : kills_y(ins) || sets_up_y(ins);
}

// Whether each function the unit defines may write X and Y by the time
// it returns, once every function keeps its promise.
using Summaries = std::map<std::string, std::array<bool, 2>, std::less<>>;

class Analysis {
 public:
  Analysis(const ir::Program& prog, const AsmContext& ctx, bool optimized,
           const NameSet& noreturn)
      : ctx_(ctx), optimized_(optimized), noreturn_(noreturn) {
    std::vector<const ir::Function*> fns;
    for (const auto& tl : prog.top_level) {
      if (const auto* fn = as<ir::Function>(tl)) {
        fns.push_back(fn);
        summaries_[fn->name] = {false, false};
      }
    }
    // The summaries only grow, from all false, so a cycle of calls that
    // writes a register nowhere is found to keep it.
    for (bool changed = true; changed;) {
      changed = false;
      for (const ir::Function* fn : fns) {
        for (std::size_t k = 0; k < kRegs.size(); ++k) {
          bool& w = summaries_[fn->name][k];
          if (!w && !ctx_.keeps_register(fn->name, kRegs[k]) && writes(*fn, kRegs[k])) {
            w = true;
            changed = true;
          }
        }
      }
    }
  }

  // Returns whether a call or a tail call of `name` may come back with
  // `r` changed. `preserves` is the call's list, or null for a jump.
  bool callee_writes(const std::string& name, std::string_view r,
                     const std::vector<std::string>* preserves) const {
    if (noreturn_.contains(name)) {
      return false;
    }
    if (preserves != nullptr ? contains(*preserves, r)
                             : trusted_promise(ctx_, name, r, optimized_)) {
      return false;
    }
    if (const auto it = summaries_.find(name); it != summaries_.end()) {
      return it->second[r == "X" ? 0 : 1];
    }
    return true;
  }

  // Returns whether `fn` may write `r` anywhere, its callees included.
  // A function of `nz_returns` may get a `TAX` before a return from
  // `apply_nz_returns`, which runs later, or a `TAY` when it promises X,
  // or an `ORA #0` when it promises both.
  bool writes(const ir::Function& fn, std::string_view r) const {
    const bool keeps_x = ctx_.keeps_register(fn.name, "X");
    if (ctx_.returns_nz(fn.name) && !ctx_.keeps_register(fn.name, r) &&
        r == (keeps_x ? std::string_view("Y") : "X")) {
      return true;
    }
    const LabelMap labels(fn.instructions);
    for (const auto& ins : fn.instructions) {
      if (const auto* call = as<ir::Call>(ins)) {
        if (callee_writes(call->name, r, &call->preserves)) {
          return true;
        }
        continue;
      }
      if (const auto* jump = as<ir::Jump>(ins)) {
        if (!labels.contains(jump->target) && callee_writes(jump->target, r, nullptr)) {
          return true;
        }
        continue;
      }
      if (writes_itself(ins, r)) {
        return true;
      }
    }
    return false;
  }

  bool is_noreturn(const std::string& name) const { return noreturn_.contains(name); }

 private:
  const AsmContext& ctx_;
  bool optimized_;
  const NameSet& noreturn_;
  Summaries summaries_;
};

// The registers whose values have to survive a save or a restore.
struct Live {
  bool a = false;
  bool x = false;
  bool y = false;
};

// Returns whether `t` can hold A while the other index register goes to
// or comes from the stack: nothing reads it, and the function doesn't
// promise it, since a promised register that the function never writes
// holds the caller's value all along.
bool free_temp(std::string_view t, const Live& live, const NameSet& promised) {
  return !(t == "X" ? live.x : live.y) && !promised.contains(t);
}

Instructions save(const std::vector<std::string_view>& rs, const Live& live,
                  const NameSet& promised) {
  Instructions out;
  const auto push = [&out](std::string_view r) {
    out.push_back(ir::Mov{.src = reg(r), .dst = reg("A")});
    out.push_back(ir::Push{.src = reg("A")});
  };
  if (!live.a) {
    for (const auto r : rs) {
      push(r);
    }
    return out;
  }
  if (rs.size() == 1) {
    const std::string_view t = rs[0] == "X" ? "Y" : "X";
    if (free_temp(t, live, promised)) {
      out.push_back(ir::Mov{.src = reg("A"), .dst = reg(t)});
      push(rs[0]);
      out.push_back(ir::Mov{.src = reg(t), .dst = reg("A")});
      return out;
    }
  }
  out.push_back(ir::Mov{.src = reg("A"), .dst = data("DPTR", 0)});
  for (const auto r : rs) {
    push(r);
  }
  out.push_back(ir::Mov{.src = data("DPTR", 0), .dst = reg("A")});
  return out;
}

Instructions restore(const std::vector<std::string_view>& rs, const Live& live,
                     const NameSet& promised) {
  Instructions out;
  const auto pull = [&out](std::string_view r) {
    out.push_back(ir::Pop{.dst = reg("A")});
    out.push_back(ir::Mov{.src = reg("A"), .dst = reg(r)});
  };
  if (!live.a) {
    for (auto it = rs.rbegin(); it != rs.rend(); ++it) {
      pull(*it);
    }
    return out;
  }
  if (rs.size() == 1) {
    const std::string_view t = rs[0] == "X" ? "Y" : "X";
    if (free_temp(t, live, promised)) {
      out.push_back(ir::Mov{.src = reg("A"), .dst = reg(t)});
      pull(rs[0]);
      out.push_back(ir::Mov{.src = reg(t), .dst = reg("A")});
      return out;
    }
  }
  out.push_back(ir::Mov{.src = reg("A"), .dst = data("DPTR", 0)});
  for (auto it = rs.rbegin(); it != rs.rend(); ++it) {
    pull(*it);
  }
  out.push_back(ir::Mov{.src = data("DPTR", 0), .dst = reg("A")});
  return out;
}

// Appends the frame teardown of `r` without its `RTS`, as asm_to_asm2.cpp
// expands a `Ret`, except that the carry of a carry return waits on the
// stack as the byte `LDA #0; ROL` makes and comes back with `PLA; LSR`,
// since asm_ast has no `PHP`.
void spell_out_ret(const ir::Ret& r, Instructions& out) {
  const ir::Type_operand a = reg("A");
  const asdl::Int m = r.local_bytes;
  const asdl::Int rewind = r.arg_bytes + r.local_bytes + 2;
  if (r.save_x) {
    out.push_back(ir::Push{.src = a});
    out.push_back(ir::Mov{.src = reg("X"), .dst = a});
    out.push_back(ir::Push{.src = a});
  } else if (r.save_a) {
    out.push_back(ir::Push{.src = a});
  }
  if (r.save_y) {
    out.push_back(ir::Mov{.src = reg("Y"), .dst = a});
    out.push_back(ir::Push{.src = a});
  }
  if (r.save_c) {
    out.push_back(ir::Mov{.src = ir::Imm{.value = 0}, .dst = a});
    out.push_back(ir::RotateLeft{.dst = a});
    out.push_back(ir::Push{.src = a});
  }
  for (std::size_t i = 0; i < r.callee_saved_addrs.size(); ++i) {
    out.push_back(ir::Mov{.src = ir::Frame{.offset = static_cast<asdl::Int>(i) + 1}, .dst = a});
    out.push_back(
        ir::Mov{.src = a, .dst = ir::ZP{.address = r.callee_saved_addrs[i], .offset = 0}});
  }
  out.push_back(ir::ClearCarry{});
  out.push_back(ir::Mov{.src = data("FP", 0), .dst = a});
  out.push_back(ir::Add{.src = ir::Imm{.value = rewind & 0xFF}, .dst = a});
  out.push_back(ir::Mov{.src = a, .dst = data("SSP", 0)});
  out.push_back(ir::Mov{.src = data("FP", 1), .dst = a});
  out.push_back(ir::Add{.src = ir::Imm{.value = (rewind >> 8) & 0xFF}, .dst = a});
  out.push_back(ir::Mov{.src = a, .dst = data("SSP", 1)});
  out.push_back(ir::Mov{.src = ir::Frame{.offset = m + 1}, .dst = a});
  out.push_back(ir::Mov{.src = a, .dst = reg("X")});
  out.push_back(ir::Mov{.src = ir::Frame{.offset = m + 2}, .dst = a});
  out.push_back(ir::Mov{.src = a, .dst = data("FP", 1)});
  out.push_back(ir::Mov{.src = reg("X"), .dst = a});
  out.push_back(ir::Mov{.src = a, .dst = data("FP", 0)});
  if (r.save_c) {
    out.push_back(ir::Pop{.dst = a});
    out.push_back(ir::LogicalShiftRight{.dst = a});
  }
  if (r.save_y) {
    out.push_back(ir::Pop{.dst = a});
    out.push_back(ir::Mov{.src = a, .dst = reg("Y")});
  }
  if (r.save_x) {
    out.push_back(ir::Pop{.dst = a});
    out.push_back(ir::Mov{.src = a, .dst = reg("X")});
    out.push_back(ir::Pop{.dst = a});
  } else if (r.save_a) {
    out.push_back(ir::Pop{.dst = a});
  }
}

std::string promise_names(const std::vector<std::string_view>& rs) {
  std::string out;
  for (const auto r : rs) {
    if (!out.empty()) {
      out += " and ";
    }
    out += r == "X" ? "`preserves_x`" : "`preserves_y`";
  }
  return out;
}

// Turns each `JSR g ; RTS` of a function that keeps its promise without
// a save into `JMP g`. Every callee of such a function gives the
// promised registers back, so apply_tail_call refused these calls only
// because it can't tell that from a callee's declaration. An `RTS` that
// a label also reaches stays for the branches to it.
void restore_tail_calls(ir::Function& fn) {
  Instructions& instrs = fn.instructions;
  Instructions out;
  out.reserve(instrs.size());
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    auto* call = as<ir::Call>(instrs[i]);
    std::size_t k = i + 1;
    while (k < instrs.size() && isa<ir::Label>(instrs[k])) {
      k += 1;
    }
    if (call != nullptr && k < instrs.size() && isa<ir::Return>(instrs[k]) &&
        !call->inline_args && !rtlib::reads_return_address(call->name)) {
      out.push_back(
          ir::Jump{.target = std::move(call->name), .reg_args = std::move(call->reg_args)});
      if (k == i + 1) {
        i += 1;
      }
      continue;
    }
    out.push_back(std::move(instrs[i]));
  }
  instrs = std::move(out);
}

void keep_promise(ir::Function& fn, const NameSet& promised, const Analysis& analysis,
                  bool takes_string) {
  std::vector<std::string_view> rs;
  for (const auto r : kRegs) {
    if (promised.contains(r) && analysis.writes(fn, r)) {
      rs.push_back(r);
    }
  }
  if (rs.empty()) {
    restore_tail_calls(fn);
    return;
  }
  if (takes_string) {
    throw CompileError(
        "RegisterPromiseError",
        "function '" + fn.name + "' has " + promise_names(rs) +
            " and an `inline_arg(text)` parameter, and it changes the register, so the "
            "compiler would save the register on the hardware stack, where it would hide "
            "the return address that the function finds its string through");
  }
  const Instructions& instrs = fn.instructions;
  const LabelMap labels(instrs);
  const auto is_exit = [&](const ir::Type_instruction& ins) {
    if (isa<ir::Return, ir::Ret>(ins)) {
      return true;
    }
    const auto* jump = as<ir::Jump>(ins);
    return jump != nullptr && !labels.contains(jump->target) &&
           !analysis.is_noreturn(jump->target);
  };
  bool any_exit = false;
  for (const auto& ins : instrs) {
    any_exit = any_exit || is_exit(ins);
    if (const auto* t = as<ir::JumpTable>(ins); t != nullptr && !t->return_to) {
      for (const auto& target : t->targets) {
        if (!labels.contains(target)) {
          throw InternalError("function '" + fn.name + "' leaves through a jump table to '" +
                              target + "', which can't give back the register it promises");
        }
      }
    }
  }
  if (!any_exit) {
    return;
  }
  const Live at_entry{.a = !a_dead_at(instrs, labels, 0),
                      .x = !x_dead_at(instrs, labels, 0),
                      .y = !y_dead_at(instrs, labels, 0)};
  Instructions out = save(rs, at_entry, promised);
  for (const auto& ins : instrs) {
    if (!is_exit(ins)) {
      out.push_back(ins);
      continue;
    }
    if (const auto* jump = as<ir::Jump>(ins)) {
      for (const auto r : rs) {
        if (contains(jump->reg_args, r) || analysis.callee_writes(jump->target, r, nullptr)) {
          throw InternalError("function '" + fn.name + "' promises " + std::string(r) +
                              " and tail-calls '" + jump->target +
                              "', which doesn't give it back");
        }
      }
      const Live live{.a = contains(jump->reg_args, "A"),
                      .x = contains(jump->reg_args, "X"),
                      .y = contains(jump->reg_args, "Y")};
      for (auto& i : restore(rs, live, promised)) {
        out.push_back(std::move(i));
      }
      out.push_back(ins);
      continue;
    }
    bool save_a = false;
    bool save_x = false;
    bool save_c = false;
    bool save_y = false;
    if (const auto* ret = as<ir::Ret>(ins)) {
      save_a = ret->save_a;
      save_x = ret->save_x;
      save_c = ret->save_c;
      save_y = ret->save_y;
      if (has_frame(*ret)) {
        spell_out_ret(*ret, out);
      }
    } else {
      const auto& r = std::get<ir::Return>(ins);
      save_a = r.save_a;
      save_x = r.save_x;
      save_c = r.save_c;
      save_y = r.save_y;
    }
    for (auto& i : restore(rs, Live{.a = save_a, .x = save_x, .y = save_y}, promised)) {
      out.push_back(std::move(i));
    }
    out.push_back(
        ir::Return{.save_a = save_a, .save_x = save_x, .save_c = save_c, .save_y = save_y});
  }
  fn.instructions = std::move(out);
}

}  // namespace

RegisterPromises register_promises(const SymbolTable& symbols) {
  RegisterPromises out;
  for (const auto& [name, sym] : symbols) {
    const auto* fun = std::get_if<FunAttr>(&sym.attrs);
    if (fun != nullptr && !fun->preserves.empty()) {
      out[name] = fun->preserves;
    }
  }
  return out;
}

bool trusted_promise(const AsmContext& ctx, std::string_view name, std::string_view reg,
                     bool optimized) {
  return ctx.keeps_register(name, reg) && (optimized || ctx.fixed_address(name) != nullptr);
}

asm_ast::Program apply_register_promises(asm_ast::Program prog, const AsmContext& ctx,
                                         bool optimized, const NameSet& noreturn,
                                         const NameSet& takes_text) {
  if (ctx.promises == nullptr || ctx.promises->empty()) {
    return prog;
  }
  const Analysis analysis(prog, ctx, optimized, noreturn);
  for (auto& tl : prog.top_level) {
    auto* fn = std::get_if<ir::Function>(&tl);
    if (fn == nullptr) {
      continue;
    }
    if (const auto it = ctx.promises->find(fn->name); it != ctx.promises->end()) {
      keep_promise(*fn, it->second, analysis, takes_text.contains(fn->name));
    }
  }
  return prog;
}

}  // namespace c6502::passes
