/*
The calls whose value arguments follow the JSR, and the entries that
read them (passes/inline_args.h).

A call of `f` whose value arguments are all constants ends, after
register allocation and the peepholes, in writes of constants into
`f`'s value slots, such as

    LDA  #$0F
    STA  __zpabi_f__count
    LDA  #<names
    STA  __zpabi_f__names
    LDA  #>names
    STA  __zpabi_f__names+1
    JSR  f

`apply_inline_values` walks back from the `JSR` over the moves that set
up arguments, follows the constants that A, X, and Y hold through them,
and finds the last write of each value slot. When every value slot is
written with a known constant, the writes go, the loads that only fed
them go too, and the call carries the constants:

    JSR  f@in
    DC.B $0F, <names, >names

The walk stops at anything but a move between registers, zero-page
bytes, and memory, or a push or pull of A, and at any read of a value
slot, so no write it drops is read before the call. A store at an
offset into a slot symbol stops it too, so every write it drops is
named exactly.

In the helper form `f@in` is

    f@in:
       JSR   inline_args
       DC.B  n, <slot1, <slot2, ..., <slotn
       JMP   f

and `inline_args` (rtlib/helpers.cpp) copies the n bytes after the
caller's JSR into the slots its descriptor names, steps that return
address past them and its own past the descriptor, and keeps A, X, and
Y. In the self-contained form the entry does the copy itself.

       STA   HARGS          ; when a parameter arrives in A
       STY   HARGS+1        ; when one arrives in Y
       PLA
       STA   DPTR
       PLA
       STA   DPTR+1
       LDY   #n
       LDA   (DPTR),Y
       STA   slotn
       DEY
       ...                  ; down to slot1, with no DEY after it
       LDA   DPTR
       CLC
       ADC   #n
       STA   DPTR
       LDA   DPTR+1
       ADC   #0
       PHA
       LDA   DPTR
       PHA
       LDY   HARGS+1
       LDA   HARGS
       JMP   f

X is left alone. DPTR and HARGS hold nothing across a call, so an entry
may use them. The return address that the caller's `JSR` pushed points
at the JSR's last byte, so the value bytes are at 1 to n past it, and
the address n past it leaves the next byte, a string or the caller's
next instruction, where `f` expects it.
*/
#include "passes/inline_args.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <map>
#include <optional>
#include <set>
#include <utility>

#include "passes/asm_liveness.h"
#include "rtlib/helpers.h"
#include "sim/assembler.h"

namespace c6502::passes::inline_args {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

ir::Type_operand reg_a() { return ir::Reg{.reg = ir::A{}}; }
ir::Type_operand reg_y() { return ir::Reg{.reg = ir::Y{}}; }
ir::Type_operand imm(int v) { return ir::Imm{.value = v}; }
ir::Type_operand dptr(int k) { return ir::Data{.name = "DPTR", .offset = k}; }
ir::Type_operand hargs(int k) { return ir::Data{.name = "HARGS", .offset = k}; }
ir::Mov mov(ir::Type_operand src, ir::Type_operand dst) {
  return ir::Mov{.src = std::move(src), .dst = std::move(dst)};
}

// The index of a register in `Consts`, or none for any other operand.
std::optional<std::size_t> reg_index(const ir::Type_operand& op) {
  const auto* r = as<ir::Reg>(op);
  if (r == nullptr) {
    return std::nullopt;
  }
  return static_cast<std::size_t>(r->reg.index());
}

constexpr std::array<const char*, 3> kRegNames = {"A", "X", "Y"};

// The constant byte each of A, X, and Y holds, where it's known.
using Consts = std::array<std::optional<ir::Type_static_init>, 3>;

// Returns the constant byte `op` reads, an immediate or a byte of an
// address, or the one its register holds.
std::optional<ir::Type_static_init> constant(const ir::Type_operand& op, const Consts& regs) {
  if (const auto* i = as<ir::Imm>(op)) {
    return ir::CharInit{.value = i->value & 0xFF};
  }
  if (const auto* lo = as<ir::ImmLabelLow>(op)) {
    return ir::AddressByteInit{.name = lo->name, .offset = lo->offset, .high = false};
  }
  if (const auto* hi = as<ir::ImmLabelHigh>(op)) {
    return ir::AddressByteInit{.name = hi->name, .offset = hi->offset, .high = true};
  }
  if (const auto r = reg_index(op)) {
    return regs[*r];
  }
  return std::nullopt;
}

bool is_constant_operand(const ir::Type_operand& op) {
  return isa<ir::Imm>(op) || isa<ir::ImmLabelLow>(op) || isa<ir::ImmLabelHigh>(op);
}

// Returns the index in `slots` of the slot `op` names at offset 0, or
// none. `named` is set when `op` names one of `slots` at all.
std::optional<std::size_t> slot_of(const ir::Type_operand& op,
                                   const std::vector<std::string>& slots, bool* named) {
  const auto* d = as<ir::Data>(op);
  if (d == nullptr) {
    return std::nullopt;
  }
  const auto it = std::find(slots.begin(), slots.end(), d->name);
  if (it == slots.end()) {
    return std::nullopt;
  }
  *named = true;
  if (d->offset != 0) {
    return std::nullopt;
  }
  return static_cast<std::size_t>(it - slots.begin());
}

// Returns whether the walk back from a call may step over `instr`: a
// move whose operands are registers, constants, or bytes named
// directly, that reads no value slot and writes one only at offset 0,
// or a push or pull of A.
bool steps_over(const ir::Type_instruction& instr, const std::vector<std::string>& slots) {
  if (const auto* p = as<ir::Push>(instr)) {
    return isa<ir::Reg>(p->src) && std::get<ir::Reg>(p->src).reg.index() == 0;
  }
  if (const auto* p = as<ir::Pop>(instr)) {
    return isa<ir::Reg>(p->dst) && std::get<ir::Reg>(p->dst).reg.index() == 0;
  }
  const auto* m = as<ir::Mov>(instr);
  if (m == nullptr) {
    return false;
  }
  const auto plain = [](const ir::Type_operand& op) {
    return is_constant_operand(op) || isa<ir::Reg>(op) || isa<ir::Data>(op) || isa<ir::ZP>(op);
  };
  if (!plain(m->src) || !plain(m->dst)) {
    return false;
  }
  bool named = false;
  slot_of(m->src, slots, &named);
  if (named) {
    return false;
  }
  return slot_of(m->dst, slots, &named).has_value() || !named;
}

bool reads(const ir::Type_instruction& instr, std::size_t r) {
  return r == 0 ? reads_a(instr)
                : r == 1 ? reads_x(instr) : reads_y(instr);
}

bool kills(const ir::Type_instruction& instr, std::size_t r) {
  return r == 0 ? kills_a(instr)
                : r == 1 ? kills_x(instr) : kills_y(instr);
}

// A call that can take its value arguments after the JSR: the
// instructions to drop, the bytes, and the bytes the change saves.
struct Plan {
  std::size_t fn = 0;
  std::size_t at = 0;
  std::set<std::size_t> drop;
  std::map<std::size_t, ir::Type_instruction> replace;
  std::vector<ir::Type_static_init> values;
  long saved = 0;
};

std::optional<Plan> plan_call(const std::vector<ir::Type_instruction>& instrs, std::size_t at,
                              const Callee& callee) {
  const auto& call = std::get<ir::Call>(instrs[at]);
  const std::vector<std::string>& slots = callee.slots;
  std::size_t start = at;
  while (start > 0 && steps_over(instrs[start - 1], slots)) {
    --start;
  }
  Consts regs;
  std::vector<std::optional<ir::Type_static_init>> values(slots.size());
  std::set<std::size_t> drop;
  for (std::size_t k = start; k < at; ++k) {
    const auto& instr = instrs[k];
    std::optional<ir::Type_static_init> value;
    std::optional<std::size_t> dst_reg;
    if (const auto* m = as<ir::Mov>(instr)) {
      value = constant(m->src, regs);
      dst_reg = reg_index(m->dst);
      bool named = false;
      if (const auto j = slot_of(m->dst, slots, &named)) {
        if (m->is_volatile) {
          return std::nullopt;
        }
        values[*j] = value;
        drop.insert(k);
      }
    }
    for (std::size_t r = 0; r < regs.size(); ++r) {
      if (dst_reg == r) {
        regs[r] = value;
      } else if (kills(instr, r)) {
        regs[r].reset();
      }
    }
    // `asm_emit` writes a constant into memory with `LDA` and a store,
    // so A holds it afterward.
    if (const auto* m = as<ir::Mov>(instr); m != nullptr && !dst_reg && is_constant_operand(m->src)) {
      regs[0] = value;
    }
  }
  if (std::any_of(values.begin(), values.end(), [](const auto& v) { return !v.has_value(); })) {
    return std::nullopt;
  }
  // A load of a constant into a register that only the dropped writes
  // read goes too. The call clobbers the registers it doesn't keep, so
  // a register is dead after it unless the callee reads it.
  for (std::size_t k = start; k < at; ++k) {
    const auto* m = as<ir::Mov>(instrs[k]);
    if (m == nullptr || drop.contains(k) || !is_constant_operand(m->src)) {
      continue;
    }
    const auto r = reg_index(m->dst);
    if (!r) {
      continue;
    }
    bool live = std::find(call.reg_args.begin(), call.reg_args.end(), kRegNames[*r]) !=
                    call.reg_args.end() ||
                (*r != 0 && call_preserves(instrs[at], kRegNames[*r]));
    for (std::size_t j = k + 1; j < at; ++j) {
      if (drop.contains(j)) {
        continue;
      }
      if (reads(instrs[j], *r)) {
        live = true;
        break;
      }
      if (kills(instrs[j], *r)) {
        live = false;
        break;
      }
    }
    if (!live) {
      drop.insert(k);
    }
  }
  // A dropped write of a constant into a slot also loaded A, so where
  // the code after it reads A before setting it, the write becomes a
  // load of A. The walk goes from the last write back, so a write that
  // stays a load counts as setting A for the writes before it.
  std::map<std::size_t, ir::Type_instruction> replace;
  for (auto it = drop.rbegin(); it != drop.rend(); ++it) {
    const auto* m = as<ir::Mov>(instrs[*it]);
    if (m == nullptr || !is_constant_operand(m->src) || isa<ir::Reg>(m->dst)) {
      continue;
    }
    bool live = std::find(call.reg_args.begin(), call.reg_args.end(), "A") != call.reg_args.end();
    for (std::size_t j = *it + 1; j < at; ++j) {
      if (replace.contains(j)) {
        live = false;
        break;
      }
      if (drop.contains(j)) {
        continue;
      }
      if (reads(instrs[j], 0)) {
        live = true;
        break;
      }
      if (kills(instrs[j], 0)) {
        live = false;
        break;
      }
    }
    if (live) {
      replace.emplace(*it, mov(m->src, reg_a()));
    }
  }
  for (const auto& [k, instr] : replace) {
    drop.erase(k);
  }
  Plan plan;
  plan.at = at;
  plan.drop = std::move(drop);
  plan.replace = std::move(replace);
  for (auto& v : values) {
    plan.values.push_back(std::move(*v));
  }
  for (const std::size_t k : plan.drop) {
    plan.saved += sim::instruction_size(instrs[k]);
  }
  for (const auto& [k, instr] : plan.replace) {
    plan.saved += sim::instruction_size(instrs[k]) - sim::instruction_size(instr);
  }
  plan.saved -= static_cast<long>(slots.size());
  return plan;
}

bool saves_a(const Callee& callee) {
  return std::find(callee.reg_args.begin(), callee.reg_args.end(), "A") !=
         callee.reg_args.end();
}

bool saves_y(const Callee& callee) {
  return callee.keeps_y ||
         std::find(callee.reg_args.begin(), callee.reg_args.end(), "Y") !=
             callee.reg_args.end();
}

long saves_of(const Callee& callee) {
  return (saves_a(callee) ? 1 : 0) + (saves_y(callee) ? 1 : 0);
}

std::vector<ir::Type_instruction> helper_entry(const Callee& callee) {
  std::vector<ir::Type_static_init> descriptor{
      ir::CharInit{.value = static_cast<asdl::Int>(callee.slots.size())}};
  for (const std::string& s : callee.slots) {
    descriptor.push_back(ir::AddressByteInit{.name = s, .offset = 0, .high = false});
  }
  return {ir::Call{.name = rtlib::kInlineArgs,
                   .inline_args = ir::Type_inline_args{.values = std::move(descriptor)}}};
}

std::vector<ir::Type_instruction> self_entry(const Callee& callee) {
  const bool save_a = saves_a(callee);
  const bool save_y = saves_y(callee);
  const int n = static_cast<int>(callee.slots.size());
  std::vector<ir::Type_instruction> out;
  if (save_a) {
    out.push_back(mov(reg_a(), hargs(0)));
  }
  if (save_y) {
    out.push_back(mov(reg_y(), hargs(1)));
  }
  out.push_back(ir::Pop{.dst = reg_a()});
  out.push_back(mov(reg_a(), dptr(0)));
  out.push_back(ir::Pop{.dst = reg_a()});
  out.push_back(mov(reg_a(), dptr(1)));
  out.push_back(mov(imm(n), reg_y()));
  for (int k = n; k >= 1; --k) {
    out.push_back(mov(ir::IndirectY{}, reg_a()));
    out.push_back(
        mov(reg_a(), ir::Data{.name = callee.slots[static_cast<std::size_t>(k - 1)], .offset = 0}));
    if (k > 1) {
      out.push_back(ir::Dec{.dst = reg_y()});
    }
  }
  out.push_back(mov(dptr(0), reg_a()));
  out.push_back(ir::ClearCarry{});
  out.push_back(ir::Add{.src = imm(n), .dst = reg_a()});
  out.push_back(mov(reg_a(), dptr(0)));
  out.push_back(mov(dptr(1), reg_a()));
  out.push_back(ir::Add{.src = imm(0), .dst = reg_a()});
  out.push_back(ir::Push{.src = reg_a()});
  out.push_back(mov(dptr(0), reg_a()));
  out.push_back(ir::Push{.src = reg_a()});
  if (save_y) {
    out.push_back(mov(hargs(1), reg_y()));
  }
  if (save_a) {
    out.push_back(mov(hargs(0), reg_a()));
  }
  return out;
}

}  // namespace

long helper_entry_bytes(long n) { return 3 + 1 + n; }

long self_entry_bytes(long n, long saves) { return 22 + 5 * n + 4 * saves; }

ir::Program apply_inline_values(ir::Program prog, const Callees& callees, Entries* entries) {
  std::vector<Plan> plans;
  // The functions the unit defines, by name, with whether each has
  // external linkage.
  OrderedMap<std::string, bool> defined;
  for (std::size_t f = 0; f < prog.top_level.size(); ++f) {
    const auto* fn = as<ir::Function>(prog.top_level[f]);
    if (fn == nullptr) {
      continue;
    }
    defined.insert_or_assign(fn->name, fn->is_global);
    for (std::size_t k = 0; k < fn->instructions.size(); ++k) {
      const auto* call = as<ir::Call>(fn->instructions[k]);
      if (call == nullptr || (call->inline_args && !call->inline_args->values.empty())) {
        continue;
      }
      const Callee* callee = callees.find(call->name);
      // A call of a function that takes text without the text passes
      // the caller's own string on, and becomes a `JMP`.
      if (callee == nullptr || callee->slots.empty() ||
          (callee->takes_text && !(call->inline_args && call->inline_args->text))) {
        continue;
      }
      if (auto plan = plan_call(fn->instructions, k, *callee)) {
        plan->fn = f;
        plans.push_back(std::move(*plan));
      }
    }
  }
  OrderedMap<std::string, long> saved;
  for (const Plan& p : plans) {
    const auto& call = std::get<ir::Call>(std::get<ir::Function>(prog.top_level[p.fn]).instructions[p.at]);
    long* s = saved.find(call.name);
    if (s == nullptr) {
      saved.insert_or_assign(call.name, p.saved);
    } else {
      *s += p.saved;
    }
  }
  struct Choice {
    long bytes = 0;
    Entries entries;
  };
  const auto choose = [&](bool self) {
    Choice c;
    bool helper_used = false;
    for (const auto& [name, callee] : callees) {
      const bool* global = defined.find(name);
      if (global == nullptr || callee.slots.empty()) {
        continue;
      }
      const bool form = self || callee.self_required;
      const long n = static_cast<long>(callee.slots.size());
      const long cost = form ? self_entry_bytes(n, saves_of(callee)) : helper_entry_bytes(n);
      const long* s = saved.find(name);
      const long gain = s != nullptr ? *s : 0;
      if (!*global && gain <= cost) {
        continue;
      }
      c.bytes += cost - gain;
      c.entries.emplace_back(name, form);
      helper_used = helper_used || !form;
    }
    if (helper_used) {
      c.bytes += kHelperBytes;
    }
    return c;
  };
  const Choice helper = choose(false);
  const Choice self = choose(true);
  Choice chosen = helper.bytes < self.bytes ? helper : self;
  // The calls of a function whose entry isn't made, a static one whose
  // calls save too little, stay as they were.
  std::set<std::string> entered;
  for (const auto& [name, form] : chosen.entries) {
    entered.insert(name);
  }
  std::map<std::size_t, std::vector<const Plan*>> by_fn;
  for (const Plan& p : plans) {
    const auto& call = std::get<ir::Call>(std::get<ir::Function>(prog.top_level[p.fn]).instructions[p.at]);
    if (defined.find(call.name) == nullptr || entered.contains(call.name)) {
      by_fn[p.fn].push_back(&p);
    }
  }
  for (auto& [f, fn_plans] : by_fn) {
    auto& instrs = std::get<ir::Function>(prog.top_level[f]).instructions;
    std::set<std::size_t> drop;
    for (const Plan* p : fn_plans) {
      auto& call = std::get<ir::Call>(instrs[p->at]);
      if (!call.inline_args) {
        call.inline_args = ir::Type_inline_args{};
      }
      call.inline_args->values = p->values;
      call.inline_args->entry = true;
      drop.insert(p->drop.begin(), p->drop.end());
      for (const auto& [k, instr] : p->replace) {
        instrs[k] = instr;
      }
    }
    std::vector<ir::Type_instruction> kept;
    kept.reserve(instrs.size());
    for (std::size_t k = 0; k < instrs.size(); ++k) {
      if (!drop.contains(k)) {
        kept.push_back(std::move(instrs[k]));
      }
    }
    instrs = std::move(kept);
  }
  if (entries != nullptr) {
    *entries = std::move(chosen.entries);
  }
  return prog;
}

ir::Program apply_inline_entries(ir::Program prog, const Callees& callees, const Entries& entries,
                                 std::vector<NewFunction>* made) {
  for (const auto& [name, self] : entries) {
    const Callee* callee = callees.find(name);
    auto at = std::find_if(prog.top_level.begin(), prog.top_level.end(), [&](const auto& tl) {
      const auto* fn = as<ir::Function>(tl);
      return fn != nullptr && fn->name == name;
    });
    if (callee == nullptr || at == prog.top_level.end()) {
      continue;
    }
    const bool is_global = std::get<ir::Function>(*at).is_global;
    std::vector<ir::Type_instruction> body = self ? self_entry(*callee) : helper_entry(*callee);
    body.push_back(ir::Jump{.target = name, .reg_args = callee->reg_args});
    const std::string entry = name + std::string(kEntrySuffix);
    prog.top_level.insert(at, ir::Function{.name = entry, .is_global = is_global,
                                           .instructions = std::move(body)});
    if (made != nullptr) {
      made->push_back(NewFunction{.name = entry, .owner = name, .merge = false});
    }
  }
  return prog;
}

}  // namespace c6502::passes::inline_args
