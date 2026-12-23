#include "passes/optimization/countdown_test.h"

#include <string>
#include <utility>

#include "bit_precise.h"
#include "c99_ast.h"
#include "passes/keep_loops.h"
#include "passes/optimization/cfg.h"
#include "passes/optimization/value_range.h"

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

// Returns whether the jump at `instrs[i]` is the test of a
// `[[c6502::keep]]` loop, which goes to one of the loop's labels or
// lies in a block that one of them starts. Such a loop keeps its timing.
bool tests_keep_loop(const Instrs& instrs, std::size_t i, const std::string& target) {
  if (keep_loops::anchor_loop(target)) {
    return true;
  }
  for (std::size_t k = i; k-- > 0;) {
    if (const auto* label = std::get_if<ir::Label>(&instrs[k])) {
      return keep_loops::anchor_loop(label->name).has_value();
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
  if (!t || !ctx.ssa_dsts->contains(t->x->name) || tests_keep_loop(instrs, i, t->target)) {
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
  if (!r || r->lo < -1 || r->hi > 127) {
    return std::nullopt;
  }
  return Instrs{ir::JumpIfMasked{
      .val = *tested, .mask = 0x80, .jump_when_nonzero = t->equal, .target = t->target}};
}

}  // namespace c6502::passes::countdown_test
