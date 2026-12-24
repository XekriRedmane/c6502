#include "passes/optimization/countdown_test.h"

#include <algorithm>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "bit_precise.h"
#include "c99_ast.h"
#include "c99_to_tac.h"
#include "passes/keep_loops.h"
#include "passes/optimization/cfg.h"
#include "passes/optimization/value_range.h"
#include "passes/optimization/var_visit.h"
#include "py_int_set.h"

namespace c6502::passes::countdown_test {

namespace {

namespace ir = ::c6502::tac_ast;
using framework::Instrs;
using framework::PassContext;
using framework::RuleEnv;
using BK = ir::Kind_binary_operator;

// The test `x == end` or, with `equal` false, `x != end`, where `end`
// is the bit pattern 0 or 255, and the jump's target.
struct EndTest {
  const ir::Var* x;
  bool is_zero;
  bool equal;
  std::string target;
};

bool is_byte(const ir::Var& x, const PassContext& ctx) {
  const Symbol* sym = ctx.symbols->find(x.name);
  return sym != nullptr && value_range::int_width(sym->type) == 1;
}

std::optional<EndTest> end_compare(const ir::JumpIfCmp& j, const PassContext& ctx) {
  const ir::Type_val* a = &j.src1;
  const ir::Type_val* b = &j.src2;
  BK op = ir::kind(j.op);
  if (std::holds_alternative<ir::Constant>(*a)) {
    std::swap(a, b);
    switch (op) {
      case BK::LessThan:
        op = BK::GreaterThan;
        break;
      case BK::GreaterThan:
        op = BK::LessThan;
        break;
      case BK::LessOrEqual:
        op = BK::GreaterOrEqual;
        break;
      case BK::GreaterOrEqual:
        op = BK::LessOrEqual;
        break;
      default:
        break;
    }
  }
  const auto* x = std::get_if<ir::Var>(a);
  const auto* k = std::get_if<ir::Constant>(b);
  if (x == nullptr || k == nullptr) {
    return std::nullopt;
  }
  if (!is_byte(*x, ctx)) {
    return std::nullopt;
  }
  const Symbol* sym = ctx.symbols->find(x->name);
  const auto raw = bit_precise::raw_value(k->const_);
  if (!raw) {
    return std::nullopt;
  }
  const asdl::Int v = *raw & 0xFF;
  if (op == BK::Equal || op == BK::NotEqual) {
    if (v != 0 && v != 0xFF) {
      return std::nullopt;
    }
    return EndTest{x, v == 0, op == BK::Equal};
  }
  if (!value_range::is_unsigned_type(sym->type)) {
    return std::nullopt;
  }
  // The unsigned compares that set apart 0 or 255 alone.
  switch (op) {
    case BK::GreaterThan:
      if (v == 0 || v == 0xFE) {
        return EndTest{x, v == 0, v == 0xFE};
      }
      break;
    case BK::GreaterOrEqual:
      if (v == 1 || v == 0xFF) {
        return EndTest{x, v == 1, v == 0xFF};
      }
      break;
    case BK::LessThan:
      if (v == 1 || v == 0xFF) {
        return EndTest{x, v == 1, v == 1};
      }
      break;
    case BK::LessOrEqual:
      if (v == 0 || v == 0xFE) {
        return EndTest{x, v == 0, v == 0};
      }
      break;
    default:
      break;
  }
  return std::nullopt;
}

std::optional<EndTest> end_test(const ir::Type_instruction& ins, const PassContext& ctx) {
  // `JumpIfTrue` of a byte jumps when it isn't 0, and `JumpIfFalse` when
  // it is.
  const ir::Type_val* cond = nullptr;
  bool equal = false;
  std::string target;
  if (const auto* jt = std::get_if<ir::JumpIfTrue>(&ins)) {
    cond = &jt->condition;
    target = jt->target;
  } else if (const auto* jf = std::get_if<ir::JumpIfFalse>(&ins)) {
    cond = &jf->condition;
    equal = true;
    target = jf->target;
  }
  if (cond != nullptr) {
    const auto* x = std::get_if<ir::Var>(cond);
    if (x == nullptr || !is_byte(*x, ctx)) {
      return std::nullopt;
    }
    return EndTest{x, true, equal, target};
  }
  const auto* j = std::get_if<ir::JumpIfCmp>(&ins);
  if (j == nullptr) {
    return std::nullopt;
  }
  std::optional<EndTest> t = end_compare(*j, ctx);
  if (t) {
    t->target = j->target;
  }
  return t;
}

// Returns the SSA name that the block of `instrs[i]` defines as `x - 1`
// before it, or null.
const ir::Var* one_less(const Instrs& instrs, std::size_t i, const ir::Var& x,
                        const PassContext& ctx) {
  for (std::size_t k = i; k-- > 0;) {
    const ir::Type_instruction& ins = instrs[k];
    if (std::holds_alternative<ir::Label>(ins) || tac_cfg::is_terminator(ins)) {
      return nullptr;
    }
    const auto* b = std::get_if<ir::Binary>(&ins);
    if (b == nullptr || !std::holds_alternative<ir::Subtract>(b->op)) {
      continue;
    }
    const auto* src = std::get_if<ir::Var>(&b->src1);
    const auto* one = std::get_if<ir::Constant>(&b->src2);
    const auto* dst = std::get_if<ir::Var>(&b->dst);
    if (src != nullptr && src->name == x.name && one != nullptr &&
        bit_precise::raw_value(one->const_) == 1 && dst != nullptr &&
        ctx.ssa_dsts->contains(dst->name)) {
      return dst;
    }
  }
  return nullptr;
}

// Returns whether `ins` is a start or continue label of a
// `[[c6502::keep]]` loop. The loop's break label lies after the loop,
// and a loop around the keep loop holds it.
bool keep_marked(const ir::Type_instruction& ins) {
  const auto* label = std::get_if<ir::Label>(&ins);
  return label != nullptr && keep_loops::anchor_loop(label->name).has_value();
}

// Returns whether `instrs[i]` lies in a `[[c6502::keep]]` loop, or in a
// loop nested in one, so that a delay loop keeps its timing. A keep
// loop is taken to be the innermost natural loop that holds its start or
// continue label. A keep loop that a `goto` enters past its start label
// isn't a natural loop, so neither it nor a loop nested in it is found.
// When the optimizer has reduced a keep loop to one pass and one of the
// labels is left, the loop around it is taken for the keep loop.
bool in_keep_loop(const Instrs& instrs, std::size_t i) {
  if (std::none_of(instrs.begin(), instrs.end(), keep_marked)) {
    return false;
  }
  const tac_cfg::Cfg cfg = tac_cfg::build_cfg(ir::Function{.instructions = instrs});
  // build_cfg puts every instruction in a block, in order.
  int block = -1;
  std::size_t start = 0;
  for (const int id : cfg.block_order) {
    const std::size_t n = cfg.blocks.at(id).instructions.size();
    if (block < 0 && i < start + n) {
      block = id;
    }
    start += n;
  }
  if (block < 0 || start != instrs.size()) {
    return true;
  }
  const auto loops = tac_cfg::natural_loops(cfg);
  for (const int id : cfg.block_order) {
    const auto& code = cfg.blocks.at(id).instructions;
    if (std::none_of(code.begin(), code.end(), keep_marked)) {
      continue;
    }
    const PyIntSet* innermost = nullptr;
    for (const auto& [header, body] : loops) {
      if (body.contains(id) && (innermost == nullptr || body.size() < innermost->size())) {
        innermost = &body;
      }
    }
    if (innermost != nullptr && innermost->contains(block)) {
      return true;
    }
  }
  return false;
}

}  // namespace

std::optional<Instrs> countdown_test_at(const Instrs& instrs, std::size_t i, RuleEnv& env,
                                        const PassContext& ctx) {
  if (ctx.symbols == nullptr || ctx.ssa_dsts == nullptr) {
    return std::nullopt;
  }
  const auto t = end_test(instrs[i], ctx);
  if (!t || !ctx.ssa_dsts->contains(t->x->name) || in_keep_loop(instrs, i)) {
    return std::nullopt;
  }
  // `x == 0` is `x - 1 == 255`, so both come down to a byte from -1 to
  // 127 in the countdown reading tested for -1, which is its bit 7.
  const ir::Var* tested = t->is_zero ? one_less(instrs, i, *t->x, ctx) : t->x;
  if (tested == nullptr) {
    return std::nullopt;
  }
  const value_range::DefOf def_of = [&](const ir::Var& v) -> const ir::Type_instruction* {
    return env.def_of(ir::Type_val{v});
  };
  const value_range::Site site{.guards = &value_range::guards_of(env, ctx), .at = i};
  const auto r = value_range::countdown_range(*tested, def_of, ctx.symbols, ctx.ssa_dsts, &site);
  // A range that leaves out -1, or holds only -1, decides the test, which
  // is left to the passes that fold a decided test. A test of bit 7 would
  // hide the outcome from them.
  if (!r || r->lo != -1 || r->hi < 0 || r->hi > 127) {
    return std::nullopt;
  }
  return Instrs{ir::JumpIfMasked{
      .val = *tested, .mask = 0x80, .jump_when_nonzero = t->equal, .target = t->target}};
}

}  // namespace c6502::passes::countdown_test

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
using framework::Instrs;
using framework::PassContext;

// Returns the index of the Label that starts the block holding
// `instrs[i]`, or none when the block has none.
std::optional<std::size_t> block_label(const Instrs& instrs, std::size_t i) {
  for (std::size_t k = i; k-- > 0;) {
    if (std::holds_alternative<ir::Label>(instrs[k])) {
      return k;
    }
    if (tac_cfg::is_terminator(instrs[k])) {
      return std::nullopt;
    }
  }
  return std::nullopt;
}

bool is_one(const ir::Type_val& v) {
  const auto* c = std::get_if<ir::Constant>(&v);
  return c != nullptr && bit_precise::raw_value(c->const_) == 1;
}

// Returns `y` when `v` is an SSA byte defined as `y + 1`, where `y` is an
// SSA byte of the same signedness, or null. A moved loop that starts at
// `v - 1` then starts at `y`, as `(c & 7) + 1` in a loop's start makes
// common.
const ir::Var* one_less_than(const ir::Type_val& v, const Instrs& instrs,
                             const std::map<std::string, std::size_t, std::less<>>& def_idx,
                             const PassContext& ctx) {
  const auto* var = std::get_if<ir::Var>(&v);
  const auto it = var != nullptr ? def_idx.find(var->name) : def_idx.end();
  const auto* add = it != def_idx.end() ? std::get_if<ir::Binary>(&instrs[it->second]) : nullptr;
  if (add == nullptr || !std::holds_alternative<ir::Add>(add->op)) {
    return nullptr;
  }
  const ir::Type_val& other = is_one(add->src2) ? add->src1 : add->src2;
  const auto* y = std::get_if<ir::Var>(&other);
  if (y == nullptr || (!is_one(add->src2) && !is_one(add->src1)) || !ctx.is_ssa(y->name) ||
      !countdown_test::is_byte(*y, ctx)) {
    return nullptr;
  }
  const bool y_unsigned = value_range::is_unsigned_type(ctx.symbols->find(y->name)->type);
  const bool v_unsigned = value_range::is_unsigned_type(ctx.symbols->find(var->name)->type);
  return y_unsigned == v_unsigned ? y : nullptr;
}

// A loop that steps its counter down at its top. `phi` is the index of
// the header's Phi `h`, `step` that of the `q = h - 1` after it, and
// `test` that of the `q != 0` that jumps back to the header, which is
// `target`. `entry_arg` is the Phi's argument from outside the loop, and
// `entry_label` the block it comes from.
struct TopStep {
  std::size_t phi = 0;
  std::size_t step = 0;
  std::size_t test = 0;
  std::size_t entry_arg = 0;
  std::string entry_label;
  std::string q;
  std::string target;
};

std::optional<TopStep> match_top_step(const Instrs& instrs, std::size_t test,
                                      const std::map<std::string, std::size_t, std::less<>>& def_idx,
                                      const OrderedMap<std::string, std::size_t>& uses,
                                      const PassContext& ctx) {
  // The test is `q != 0`, or `JumpIfTrue` of the byte `q`.
  const ir::Var* q = nullptr;
  const std::string* target = nullptr;
  if (const auto* j = std::get_if<ir::JumpIfCmp>(&instrs[test])) {
    const auto* zero = std::get_if<ir::Constant>(&j->src2);
    if (std::holds_alternative<ir::NotEqual>(j->op) && zero != nullptr &&
        bit_precise::raw_value(zero->const_) == 0) {
      q = std::get_if<ir::Var>(&j->src1);
      target = &j->target;
    }
  } else if (const auto* jt = std::get_if<ir::JumpIfTrue>(&instrs[test])) {
    q = std::get_if<ir::Var>(&jt->condition);
    target = &jt->target;
  }
  if (q == nullptr || !ctx.is_ssa(q->name) || countdown_test::in_keep_loop(instrs, test)) {
    return std::nullopt;
  }
  const Symbol* sym = ctx.symbols->find(q->name);
  if (sym == nullptr || value_range::int_width(sym->type) != 1) {
    return std::nullopt;
  }
  const auto step_it = def_idx.find(q->name);
  if (step_it == def_idx.end()) {
    return std::nullopt;
  }
  const auto* sub = std::get_if<ir::Binary>(&instrs[step_it->second]);
  const auto* h = sub != nullptr ? std::get_if<ir::Var>(&sub->src1) : nullptr;
  if (h == nullptr || !std::holds_alternative<ir::Subtract>(sub->op) || !is_one(sub->src2)) {
    return std::nullopt;
  }
  const auto phi_it = def_idx.find(h->name);
  const std::size_t* h_uses = uses.find(h->name);
  if (phi_it == def_idx.end() || h_uses == nullptr || *h_uses != 1) {
    return std::nullopt;
  }
  const auto* phi = std::get_if<ir::Phi>(&instrs[phi_it->second]);
  const auto head = block_label(instrs, phi_it->second);
  const auto back = block_label(instrs, test);
  if (phi == nullptr || phi->args.size() != 2 || !head || !back ||
      std::get<ir::Label>(instrs[*head]).name != *target ||
      block_label(instrs, step_it->second) != head) {
    return std::nullopt;
  }
  const std::string& back_label = std::get<ir::Label>(instrs[*back]).name;
  TopStep m{
      .phi = phi_it->second, .step = step_it->second, .test = test, .q = q->name, .target = *target};
  bool stepped = false;
  for (std::size_t a = 0; a < 2; ++a) {
    const auto& arg = std::get<ir::PhiArg>(phi->args[a]);
    const auto* src = std::get_if<ir::Var>(&arg.source);
    if (arg.pred_label == back_label && src != nullptr && src->name == q->name) {
      stepped = true;
    } else {
      m.entry_arg = a;
      m.entry_label = arg.pred_label;
    }
  }
  if (!stepped || m.entry_label.empty() || m.entry_label == back_label) {
    return std::nullopt;
  }
  // After a jump in the body that tests q for 0, as `if (q == 0) return`
  // and `if (q != 0) continue` do, the asm passes track Z on each of the
  // jump's ways and send them past the test of q at the bottom, which
  // they can't do with a test of bit 7.
  for (std::size_t k = m.phi; k < test; ++k) {
    const auto t = countdown_test::end_test(instrs[k], ctx);
    if (t && t->is_zero && t->x->name == m.q) {
      return std::nullopt;
    }
  }
  // After the loop the counter is 0, which the test `q != 0` on the way
  // out shows the passes after this one. Once the test is of `q - 1`,
  // that fact is gone, and `q` and `q - 1` are both live at the end of
  // the loop, so a counter read after its loop keeps its test. So does
  // one whose copy, as `t = q` in the body makes, is read there.
  std::vector<std::string_view> names{m.q};
  for (std::size_t k = m.phi; k <= test; ++k) {
    const auto* c = std::get_if<ir::Copy>(&instrs[k]);
    const auto* src = c != nullptr ? std::get_if<ir::Var>(&c->src) : nullptr;
    const auto* dst = c != nullptr ? std::get_if<ir::Var>(&c->dst) : nullptr;
    if (src != nullptr && dst != nullptr && src->name == m.q) {
      names.push_back(dst->name);
    }
  }
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (k >= m.phi && k <= test) {
      continue;
    }
    for (const std::string_view u : uses_in(instrs[k])) {
      if (std::find(names.begin(), names.end(), u) != names.end()) {
        return std::nullopt;
      }
    }
  }
  return m;
}

// Returns the index of the terminator of the block that the label `name`
// starts, or, for a block with no terminator, the index after the
// block's last instruction.
std::optional<std::size_t> block_end(const Instrs& instrs, std::string_view name) {
  std::size_t k = 0;
  while (k < instrs.size()) {
    const auto* l = std::get_if<ir::Label>(&instrs[k]);
    ++k;
    if (l != nullptr && l->name == name) {
      break;
    }
  }
  if (k == 0 || k > instrs.size()) {
    return std::nullopt;
  }
  for (; k < instrs.size(); ++k) {
    if (std::holds_alternative<ir::Label>(instrs[k]) || tac_cfg::is_terminator(instrs[k])) {
      return k;
    }
  }
  return k;
}

std::string fresh(const PassContext& ctx, const std::string& base, const c99_ast::Type_data_type& t) {
  int k = 0;
  while (ctx.symbols->contains(base + ".dn" + std::to_string(k))) {
    ++k;
  }
  const std::string name = base + ".dn" + std::to_string(k);
  ctx.symbols->insert_or_assign(name, Symbol{.type = t, .attrs = LocalAttr{}});
  ctx.ssa_dsts->insert(name);
  return name;
}

}  // namespace

/* The loop before, with `h` from 1 to 128 at the top, and after.

       E:  ...                         E:  w = W - 1
       H:  h = Phi(E: W, B: q)         H:  q = Phi(E: w, B: d)
           q = h - 1                       ...
           ...                         B:  d = q - 1
       B:  if q != 0 goto H                if (d & 0x80) == 0 goto H

The body sees the same q in each pass, from h - 1 down to 0, and q
keeps its value after the loop. Only the step's place changes, so that
the 6502 ends the loop with `DEY` and `BPL` where it tested the counter
again after the body. */
ir::Function move_countdown_steps_down(ir::Function fn, const PassContext& ctx) {
  if (ctx.symbols == nullptr || ctx.ssa_dsts == nullptr) {
    return fn;
  }
  Instrs instrs = fn.instructions;
  bool changed = false;
  auto def_idx = framework::build_def_idx(instrs);
  auto uses = count_uses(instrs);
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    const auto m = match_top_step(instrs, i, def_idx, uses, ctx);
    if (!m) {
      continue;
    }
    const value_range::DefOf def_of = [&](const ir::Var& v) -> const ir::Type_instruction* {
      const auto it = def_idx.find(v.name);
      return it == def_idx.end() ? nullptr : &instrs[it->second];
    };
    const value_range::Guards guards(
        instrs.size(), [&](std::size_t k) { return &instrs[k]; }, ctx.symbols, ctx.ssa_dsts);
    const value_range::Site site{.guards = &guards, .at = m->step};
    const auto r =
        value_range::countdown_range(ir::Var{.name = m->q}, def_of, ctx.symbols, ctx.ssa_dsts, &site);
    const auto end = block_end(instrs, m->entry_label);
    // A loop whose q is 0 in its first pass runs once, and the move saves
    // nothing there. After the old test the register that held q holds
    // 0, which the code after the loop often reads, and after the new
    // one it holds 255.
    if (!r || r->lo < 0 || r->hi < 1 || r->hi > 127 || !end) {
      continue;
    }
    const c99_ast::Type_data_type type = ctx.symbols->find(m->q)->type;
    auto phi = std::get<ir::Phi>(instrs[m->phi]);
    auto& entry = std::get<ir::PhiArg>(phi.args[m->entry_arg]);
    const std::string d = fresh(ctx, m->q, type);
    std::get<ir::PhiArg>(phi.args[1 - m->entry_arg]).source = ir::Var{.name = d};
    phi.dst = ir::Var{.name = m->q};
    // The start is from 1 to 128, so one less needs no wrap.
    const ir::Type_val one = std::get<ir::Binary>(instrs[m->step]).src2;
    std::optional<ir::Type_instruction> before_entry;
    const auto* c = std::get_if<ir::Constant>(&entry.source);
    if (const auto* u = c != nullptr ? std::get_if<ir::ConstUChar>(&c->const_) : nullptr) {
      entry.source = ir::Constant{.const_ = ir::ConstUChar{.value = u->value - 1}};
    } else if (const auto* s = c != nullptr ? std::get_if<ir::ConstChar>(&c->const_) : nullptr) {
      entry.source = ir::Constant{.const_ = ir::ConstChar{.value = s->value - 1}};
    } else if (const ir::Var* y = one_less_than(entry.source, instrs, def_idx, ctx)) {
      entry.source = *y;
    } else {
      const std::string w = fresh(ctx, m->q, type);
      before_entry =
          ir::Binary{.op = ir::Subtract{}, .src1 = entry.source, .src2 = one, .dst = ir::Var{.name = w}};
      entry.source = ir::Var{.name = w};
    }
    Instrs out;
    out.reserve(instrs.size() + 2);
    for (std::size_t k = 0; k < instrs.size(); ++k) {
      if (before_entry && k == *end) {
        out.push_back(*before_entry);
      }
      if (k == m->phi) {
        out.push_back(phi);
      } else if (k == m->step) {
        continue;
      } else if (k == m->test) {
        out.push_back(ir::Binary{
            .op = ir::Subtract{}, .src1 = ir::Var{.name = m->q}, .src2 = one, .dst = ir::Var{.name = d}});
        out.push_back(ir::JumpIfMasked{
            .val = ir::Var{.name = d}, .mask = 0x80, .jump_when_nonzero = false, .target = m->target});
      } else {
        out.push_back(instrs[k]);
      }
    }
    if (before_entry && *end == instrs.size()) {
      out.push_back(*before_entry);
    }
    instrs = std::move(out);
    def_idx = framework::build_def_idx(instrs);
    uses = count_uses(instrs);
    changed = true;
  }
  return changed ? framework::with_instructions(fn, std::move(instrs)) : fn;
}

ir::Function fold_counter_exit_values(ir::Function fn, const PassContext& ctx) {
  if (ctx.symbols == nullptr || ctx.ssa_dsts == nullptr) {
    return fn;
  }
  // A counter is a Phi, or a step of one, so a function with no Phi has
  // none.
  const auto is_phi = [](const ir::Type_instruction& ins) {
    return std::holds_alternative<ir::Phi>(ins);
  };
  if (std::none_of(fn.instructions.begin(), fn.instructions.end(), is_phi)) {
    return fn;
  }
  const Instrs& instrs = fn.instructions;
  const auto def_idx = framework::build_def_idx(instrs);
  const value_range::DefOf def_of = [&](const ir::Var& v) -> const ir::Type_instruction* {
    const auto it = def_idx.find(v.name);
    return it == def_idx.end() ? nullptr : &instrs[it->second];
  };
  const value_range::Guards guards(
      instrs.size(), [&](std::size_t k) { return &instrs[k]; }, ctx.symbols, ctx.ssa_dsts);
  Instrs out = instrs;
  bool changed = false;
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    // A Phi reads each argument on its edge, where the jumps prove
    // other facts.
    if (std::holds_alternative<ir::Phi>(instrs[k])) {
      continue;
    }
    const int block = guards.block_at(k);
    const value_range::Site site{.guards = &guards, .at = k};
    const auto replaced = rewrite_uses_in(
        instrs[k], [&](const ir::Type_val& v) -> std::optional<ir::Type_val> {
          const auto* var = std::get_if<ir::Var>(&v);
          if (var == nullptr || !ctx.is_ssa(var->name)) {
            return std::nullopt;
          }
          const auto fact = guards.fact(var->name, block);
          if (!fact) {
            return std::nullopt;
          }
          const auto it = def_idx.find(var->name);
          if (it == def_idx.end()) {
            return std::nullopt;
          }
          // Only a counter takes its one value from the countdown rules,
          // and a counter is a Phi or the `x - 1` that steps one.
          const ir::Type_instruction& def = instrs[it->second];
          const auto* sub = std::get_if<ir::Binary>(&def);
          if (!std::holds_alternative<ir::Phi>(def) &&
              (sub == nullptr || !std::holds_alternative<ir::Subtract>(sub->op))) {
            return std::nullopt;
          }
          const Symbol* sym = ctx.symbols->find(var->name);
          if (sym == nullptr || value_range::int_width(sym->type) != 1) {
            return std::nullopt;
          }
          // A counter's value after its loop is known from the jumps on
          // the way out, which show the byte negative, or at 128 or more
          // when it's unsigned. The walk below is skipped for every other
          // use, since most uses have no such jump.
          if (value_range::is_unsigned_type(sym->type) ? fact->lo < 128 : fact->hi > -1) {
            return std::nullopt;
          }
          // A counter ends at -1, which is 255 in an unsigned byte.
          const auto r = value_range::range(v, def_of, ctx.symbols, ctx.ssa_dsts, &site);
          if (!r || r->lo != r->hi || (r->lo != -1 && r->lo != 255)) {
            return std::nullopt;
          }
          return ir::Constant{.const_ = c99_to_tac::tac_const_for(sym->type, r->lo)};
        });
    if (replaced) {
      out[k] = *replaced;
      changed = true;
    }
  }
  return changed ? framework::with_instructions(fn, std::move(out)) : fn;
}

}  // namespace c6502::passes
