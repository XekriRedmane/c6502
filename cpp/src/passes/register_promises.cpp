#include "passes/register_promises.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "builtin_functions.h"
#include "errors.h"
#include "passes/asm_dead_store.h"
#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"
#include "passes/asm_operands.h"
#include "passes/known_state.h"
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

bool contains(const std::vector<std::string>& names, std::string_view name) {
  for (const auto& n : names) {
    if (n == name) {
      return true;
    }
  }
  return false;
}

bool has_frame(const ir::Ret& r) { return r.arg_bytes + r.local_bytes != 0; }

// Whether each function the unit defines may write X and Y by the time
// it returns, once every function keeps its promise.
using Summaries = std::map<std::string, std::array<bool, 2>, std::less<>>;

// The registers whose values have to survive a save or a restore.
struct Live {
  bool a = false;
  bool x = false;
  bool y = false;
};

// Returns what has to survive the restore that `keep_promise` puts
// before `ins`, or none when `ins` doesn't leave the function. A way out
// is a return, or a jump to a function that comes back.
std::optional<Live> exit_live(const ir::Type_instruction& ins, const LabelMap& labels,
                              const NameSet& noreturn) {
  if (const auto* ret = as<ir::Ret>(ins)) {
    return Live{.a = ret->save_a, .x = ret->save_x, .y = ret->save_y};
  }
  if (const auto* r = as<ir::Return>(ins)) {
    return Live{.a = r->save_a, .x = r->save_x, .y = r->save_y};
  }
  if (const auto* jump = as<ir::Jump>(ins);
      jump != nullptr && !labels.contains(jump->target) && !noreturn.contains(jump->target)) {
    return Live{.a = contains(jump->reg_args, "A"),
                .x = contains(jump->reg_args, "X"),
                .y = contains(jump->reg_args, "Y")};
  }
  return std::nullopt;
}

// Returns what has to survive the save at the start of `instrs`.
Live entry_live(Instrs instrs, const LabelMap& labels) {
  return Live{.a = !a_dead_at(instrs, labels, 0),
              .x = !x_dead_at(instrs, labels, 0),
              .y = !y_dead_at(instrs, labels, 0)};
}

// Returns whether a save or a restore of one register, with `live`
// across it, parks A in the other register `t`, which then has to be
// free: nothing reads it, and the function doesn't promise it, since a
// promised register that the function never writes holds the caller's
// value all along.
bool parks_a_in(std::string_view t, const Live& live, const NameSet& promised) {
  return live.a && !(t == "X" ? live.x : live.y) && !promised.contains(t);
}

// Returns whether `keep_promise`, saving the one register that `fn`
// promises, parks A in the other register `t` at the save or at one of
// the restores.
bool save_parks_a_in(const ir::Function& fn, std::string_view t, const NameSet& noreturn) {
  const LabelMap labels(fn.instructions);
  bool any_exit = false;
  bool parks = false;
  for (const auto& ins : fn.instructions) {
    if (const auto live = exit_live(ins, labels, noreturn)) {
      any_exit = true;
      parks = parks || parks_a_in(t, *live, {});
    }
  }
  return any_exit && (parks || parks_a_in(t, entry_live(fn.instructions, labels), {}));
}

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
    // writes a register nowhere is found to keep it. A function that
    // keeps one index register by saving it holds A in the other one
    // across the save or a restore where A is live and the other one
    // isn't (`save`), so there it counts as writing the other one.
    for (bool changed = true; changed;) {
      changed = false;
      for (const ir::Function* fn : fns) {
        for (std::size_t k = 0; k < kRegs.size(); ++k) {
          bool& w = summaries_[fn->name][k];
          const std::string_view other = kRegs[1 - k];
          if (!w && !ctx_.keeps_register(fn->name, kRegs[k]) &&
              (writes(*fn, kRegs[k]) ||
               (ctx_.keeps_register(fn->name, other) && writes(*fn, other) &&
                save_parks_a_in(*fn, kRegs[k], noreturn_)))) {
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
      if ((effects(ins).writes & (r == "X" ? kLocX : kLocY)) != 0) {
        return true;
      }
    }
    return false;
  }

  const NameSet& noreturn() const { return noreturn_; }

 private:
  const AsmContext& ctx_;
  bool optimized_;
  const NameSet& noreturn_;
  Summaries summaries_;
};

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
    if (parks_a_in(t, live, promised)) {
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
    if (parks_a_in(t, live, promised)) {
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
  const auto exit = [&](const ir::Type_instruction& ins) {
    return exit_live(ins, labels, analysis.noreturn());
  };
  bool any_exit = false;
  for (const auto& ins : instrs) {
    any_exit = any_exit || exit(ins).has_value();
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
  Instructions out = save(rs, entry_live(instrs, labels), promised);
  for (const auto& ins : instrs) {
    const std::optional<Live> live = exit(ins);
    if (!live) {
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
      for (auto& i : restore(rs, *live, promised)) {
        out.push_back(std::move(i));
      }
      out.push_back(ins);
      continue;
    }
    bool save_c = false;
    if (const auto* ret = as<ir::Ret>(ins)) {
      save_c = ret->save_c;
      if (has_frame(*ret)) {
        spell_out_ret(*ret, out);
      }
    } else {
      save_c = std::get<ir::Return>(ins).save_c;
    }
    for (auto& i : restore(rs, *live, promised)) {
      out.push_back(std::move(i));
    }
    out.push_back(
        ir::Return{.save_a = live->a, .save_x = live->x, .save_c = save_c, .save_y = live->y});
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

NameSet register_writers(const asm_ast::Program& prog, const AsmContext& ctx,
                         std::string_view reg, bool optimized, const NameSet& noreturn) {
  NameSet out;
  const bool any = ctx.promises == nullptr || ctx.promises->empty();
  const std::optional<Analysis> analysis =
      any ? std::nullopt : std::optional<Analysis>(std::in_place, prog, ctx, optimized, noreturn);
  for (const auto& tl : prog.top_level) {
    if (const auto* fn = as<ir::Function>(tl);
        fn != nullptr && (any || analysis->callee_writes(fn->name, reg, nullptr))) {
      out.insert(fn->name);
    }
  }
  return out;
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

namespace {

// What A, X, Y, and each byte pushed since the function began hold, as
// far as the check follows them: the value X or Y held at the entry, or
// something else. A stack that two paths into one point leave at
// different depths is unknown.
enum Value : std::uint8_t { kOther, kEntryX, kEntryY };

struct State {
  std::array<Value, 3> regs{kOther, kEntryX, kEntryY};
  std::vector<Value> stack;
  bool stack_known = true;

  bool operator==(const State&) const = default;
};

std::size_t reg_slot(const ir::Type_reg& r) {
  return isa<ir::A>(r) ? 0 : isa<ir::X>(r) ? 1 : 2;
}

// Returns `a` with what `b` disagrees on made `kOther`.
State meet(State a, const State& b) {
  for (std::size_t k = 0; k < a.regs.size(); ++k) {
    if (a.regs[k] != b.regs[k]) {
      a.regs[k] = kOther;
    }
  }
  if (!a.stack_known || !b.stack_known || a.stack.size() != b.stack.size()) {
    a.stack.clear();
    a.stack_known = false;
  } else {
    for (std::size_t k = 0; k < a.stack.size(); ++k) {
      if (a.stack[k] != b.stack[k]) {
        a.stack[k] = kOther;
      }
    }
  }
  return a;
}

void push(State& s, Value v) {
  if (s.stack_known) {
    s.stack.push_back(v);
  }
}

Value pop(State& s) {
  if (!s.stack_known || s.stack.empty()) {
    s.stack_known = false;
    s.stack.clear();
    return kOther;
  }
  const Value v = s.stack.back();
  s.stack.pop_back();
  return v;
}

class PromiseCheck {
 public:
  PromiseCheck(const ir::Program& prog, const AsmContext& ctx, const NameSet& noreturn)
      : noreturn_(noreturn), analysis_(prog, ctx, /*optimized=*/true, noreturn) {
    for (const auto& tl : prog.top_level) {
      if (const auto* fn = as<ir::Function>(tl)) {
        functions_.emplace(fn->name, fn);
      }
    }
  }

  // Throws an `InternalError` when `fn` may return, or tail-call, with a
  // register it promises changed.
  void check(const ir::Function& fn, const NameSet& promised) {
    walk(fn, State{}, promised, fn.name, 0);
  }

 private:
  // Follows `fn`'s code from its start in the state `entry`. A tail call
  // of a function of the unit that doesn't promise a register goes on
  // into that function's code, since `shared_tails` can move the end of
  // a promising function, its restore included, into a function of its
  // own.
  //
  // A branch that the known flags always take isn't followed past
  // itself, as when `short_jumps` makes a `BCC` of a `JMP` where C is
  // clear. The code after it can expect a different depth of the stack,
  // and a meet of the two depths would lose the saved registers.
  void walk(const ir::Function& fn, const State& entry, const NameSet& promised,
            const std::string& owner, int depth) {
    const Instructions& instrs = fn.instructions;
    if (instrs.empty()) {
      return;
    }
    const LabelMap labels(instrs);
    const KnownStateAnalysis known(instrs);
    std::vector<std::optional<State>> in(instrs.size());
    std::vector<std::size_t> work{0};
    in[0] = entry;
    while (!work.empty()) {
      const std::size_t i = work.back();
      work.pop_back();
      State s = *in[i];
      const ir::Type_instruction& ins = instrs[i];
      if (!step(fn, i, s, promised, owner, depth, labels)) {
        continue;
      }
      std::vector<std::size_t> next = asm_dead_store::successors(instrs, i, labels);
      if (const auto* call = as<ir::Call>(ins); call != nullptr && noreturn_.contains(call->name)) {
        next.clear();
      }
      if (isa<ir::Branch>(ins) && known.before(i).reached && !known.after(i).reached) {
        std::erase(next, i + 1);
      }
      for (const std::size_t j : next) {
        const State merged = in[j] ? meet(*in[j], s) : s;
        if (!in[j] || !(merged == *in[j])) {
          in[j] = merged;
          work.push_back(j);
        }
      }
    }
  }

  // Applies `fn.instructions[i]` to `s`, checks the promise at an exit,
  // and returns whether the code goes on to the instruction's
  // successors in the function.
  bool step(const ir::Function& fn, std::size_t i, State& s, const NameSet& promised,
            const std::string& owner, int depth, const LabelMap& labels) {
    const ir::Type_instruction& ins = fn.instructions[i];
    if (const auto* m = as<ir::Mov>(ins)) {
      const auto* src = as<ir::Reg>(m->src);
      const auto* dst = as<ir::Reg>(m->dst);
      if (src != nullptr && dst != nullptr) {
        const Value v = s.regs[reg_slot(src->reg)];
        clobber(s, effects(ins).writes);
        s.regs[reg_slot(dst->reg)] = v;
        // A move between X and Y goes through A.
        if ((effects(ins).writes & kLocA) != 0) {
          s.regs[0] = v;
        }
        return true;
      }
    }
    if (const auto* p = as<ir::Push>(ins)) {
      const auto* r = as<ir::Reg>(p->src);
      const Value v = r != nullptr ? s.regs[reg_slot(r->reg)] : kOther;
      clobber(s, effects(ins).writes);
      push(s, v);
      return true;
    }
    if (const auto* p = as<ir::Pop>(ins)) {
      const Value v = pop(s);
      clobber(s, effects(ins).writes);
      if (const auto* r = as<ir::Reg>(p->dst)) {
        s.regs[reg_slot(r->reg)] = v;
      }
      return true;
    }
    if (const auto* call = as<ir::Call>(ins)) {
      const int change = builtin_functions::status_stack_change(call->name);
      if (change > 0) {
        push(s, kOther);
      } else if (change < 0) {
        pop(s);
      }
      const Value x = s.regs[1];
      const Value y = s.regs[2];
      clobber(s, effects(ins).writes | kLocA | kLocX | kLocY);
      if (!analysis_.callee_writes(call->name, "X", &call->preserves)) {
        s.regs[1] = x;
      }
      if (!analysis_.callee_writes(call->name, "Y", &call->preserves)) {
        s.regs[2] = y;
      }
      return true;
    }
    if (const auto* jump = as<ir::Jump>(ins); jump != nullptr && !labels.contains(jump->target)) {
      tail_call(jump->target, s, promised, owner, depth);
      return false;
    }
    if (const auto* table = as<ir::JumpTable>(ins)) {
      for (const std::string& target : table_labels(*table)) {
        if (!labels.contains(target)) {
          tail_call(target, s, promised, owner, depth);
        }
      }
      clobber(s, effects(ins).writes);
      return true;
    }
    clobber(s, effects(ins).writes);
    if (isa<ir::Ret, ir::Return, ir::JumpIndirect>(ins)) {
      exit_with(s, promised, owner, fn.name);
      return false;
    }
    return true;
  }

  static void clobber(State& s, Locs writes) {
    for (const auto [slot, loc] : {std::pair{0, kLocA}, std::pair{1, kLocX}, std::pair{2, kLocY}}) {
      if ((writes & loc) != 0) {
        s.regs[static_cast<std::size_t>(slot)] = kOther;
      }
    }
  }

  void exit_with(const State& s, const NameSet& promised, const std::string& owner,
                 const std::string& where) const {
    for (const auto r : kRegs) {
      const Value want = r == "X" ? kEntryX : kEntryY;
      if (promised.contains(r) && s.regs[r == "X" ? 1 : 2] != want) {
        throw InternalError("function '" + owner + "' promises " + std::string(r) +
                            " and may leave '" + where + "' with it changed");
      }
    }
  }

  void tail_call(const std::string& target, const State& s, const NameSet& promised,
                 const std::string& owner, int depth) {
    if (noreturn_.contains(target)) {
      return;
    }
    // The callee gives back the registers it keeps, so those have to
    // hold the entry's values at the jump, and the others are followed
    // into the callee.
    NameSet kept;
    NameSet rest;
    for (const auto r : kRegs) {
      if (promised.contains(r)) {
        (analysis_.callee_writes(target, r, nullptr) ? rest : kept).insert(std::string(r));
      }
    }
    exit_with(s, kept, owner, target);
    if (rest.empty()) {
      return;
    }
    const auto it = functions_.find(target);
    if (it == functions_.end() || depth >= kMaxDepth) {
      throw InternalError("function '" + owner + "' promises " + *rest.begin() +
                          " and tail-calls '" + target + "', which may change it");
    }
    walk(*it->second, s, rest, owner, depth + 1);
  }

  static constexpr int kMaxDepth = 8;
  const NameSet& noreturn_;
  Analysis analysis_;
  std::map<std::string, const ir::Function*, std::less<>> functions_;
};

}  // namespace

void check_register_promises(const asm_ast::Program& prog, const AsmContext& ctx,
                             const NameSet& noreturn) {
  if (ctx.promises == nullptr || ctx.promises->empty()) {
    return;
  }
  PromiseCheck check(prog, ctx, noreturn);
  for (const auto& tl : prog.top_level) {
    const auto* fn = as<ir::Function>(tl);
    if (fn == nullptr) {
      continue;
    }
    if (const auto it = ctx.promises->find(fn->name); it != ctx.promises->end()) {
      check.check(*fn, it->second);
    }
  }
}

}  // namespace c6502::passes
