#include "passes/optimization/page_loops.h"

#include <algorithm>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "bit_precise.h"
#include "passes/optimization/cfg.h"
#include "passes/optimization/narrow_widened_arith.h"
#include "passes/optimization/var_visit.h"
#include "passes/type_checking_types.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using framework::PassContext;
using narrow_widened_arith::byte_width;
using narrow_widened_arith::is_unsigned;
using narrow_widened_arith::narrow_constant;
using tac_cfg::BasicBlock;
using tac_cfg::Cfg;
using BK = ir::Kind_binary_operator;
using Instrs = std::vector<ir::Type_instruction>;

constexpr const char* kLabelPrefix = "pageloop@";

// The most pointers a page loop steps. Each one takes two bytes of zero
// page for the whole loop.
constexpr std::size_t kMaxBases = 4;

// A coefficient this large means the value is no simple address.
constexpr std::int64_t kCoefficientLimit = std::int64_t{1} << 24;

std::optional<std::int64_t> const_value(const ir::Type_val& v) {
  const auto* c = std::get_if<ir::Constant>(&v);
  if (c == nullptr) {
    return std::nullopt;
  }
  const std::optional<asdl::Int> raw = bit_precise::raw_value(c->const_);
  if (!raw || *raw < INT32_MIN || *raw > INT32_MAX) {
    return std::nullopt;
  }
  return static_cast<std::int64_t>(*raw);
}

std::optional<int> const_width(const ir::Constant& c) {
  if (asdl::isa<ir::ConstChar, ir::ConstUChar>(c.const_)) {
    return 1;
  }
  if (asdl::isa<ir::ConstInt, ir::ConstUInt>(c.const_)) {
    return 2;
  }
  return std::nullopt;
}

std::optional<std::string> label_of(const BasicBlock& b) {
  if (b.instructions.empty()) {
    return std::nullopt;
  }
  if (const auto* l = std::get_if<ir::Label>(&b.instructions.front())) {
    return l->name;
  }
  return std::nullopt;
}

// Returns the prefix that names a new SSA version of the variable whose
// version `name` is, such as `@1.i.` for `@1.i.2`, so that the byte
// counter's zero-page slot takes the source variable's name
// (`parse_pseudo_name` in ../zp_slot_naming.cpp). A temporary's name
// gets `.pl` instead.
std::string version_base(const std::string& name) {
  const std::size_t dot = name.rfind('.');
  const bool versioned = name.starts_with("@") && dot != std::string::npos && dot + 1 < name.size() &&
                         std::all_of(name.begin() + static_cast<std::ptrdiff_t>(dot) + 1, name.end(),
                                     [](char c) { return c >= '0' && c <= '9'; });
  return versioned ? name.substr(0, dot + 1) : name + ".pl";
}

BK negated(BK op) {
  switch (op) {
    case BK::LessThan:
      return BK::GreaterOrEqual;
    case BK::GreaterOrEqual:
      return BK::LessThan;
    case BK::GreaterThan:
      return BK::LessOrEqual;
    case BK::LessOrEqual:
      return BK::GreaterThan;
    case BK::Equal:
      return BK::NotEqual;
    case BK::NotEqual:
      return BK::Equal;
    default:
      return op;
  }
}

BK swapped(BK op) {
  switch (op) {
    case BK::LessThan:
      return BK::GreaterThan;
    case BK::GreaterThan:
      return BK::LessThan;
    case BK::LessOrEqual:
      return BK::GreaterOrEqual;
    case BK::GreaterOrEqual:
      return BK::LessOrEqual;
    default:
      return op;
  }
}

bool is_compare(BK op) {
  switch (op) {
    case BK::LessThan:
    case BK::GreaterThan:
    case BK::LessOrEqual:
    case BK::GreaterOrEqual:
    case BK::Equal:
    case BK::NotEqual:
      return true;
    default:
      return false;
  }
}

// Returns whether `instr` computes its dst from its operands alone,
// with no access to memory and no effect but the dst.
bool pure(const ir::Type_instruction& instr) {
  return asdl::isa<ir::ZeroExtend, ir::SignExtend, ir::Truncate, ir::Copy, ir::Unary, ir::Binary,
                   ir::GetAddress>(instr);
}

// A value of the form `constant + sum(c * iv) + sum(c * term)`, where
// each `iv` is a loop counter and each term is loop-invariant: an SSA
// value defined outside the loop, keyed by its name, or an object's
// address, keyed by `&` and the object's name. The coefficients are
// exact integers. A value of two bytes holds the form modulo 2^16, and
// a value of one byte holds it exactly, which the evaluator checks from
// the counters' ranges.
struct Form {
  std::int64_t constant = 0;
  std::map<std::string, std::int64_t, std::less<>> ivs;
  std::map<std::string, std::int64_t, std::less<>> terms;

  void add(const Form& o, std::int64_t sign) {
    constant += sign * o.constant;
    for (const auto& [k, c] : o.ivs) {
      ivs[k] += sign * c;
    }
    for (const auto& [k, c] : o.terms) {
      terms[k] += sign * c;
    }
    prune();
  }
  void times(std::int64_t k) {
    constant *= k;
    for (auto& [_, c] : ivs) {
      c *= k;
    }
    for (auto& [_, c] : terms) {
      c *= k;
    }
    prune();
  }
  void prune() {
    std::erase_if(ivs, [](const auto& e) { return e.second == 0; });
    std::erase_if(terms, [](const auto& e) { return e.second == 0; });
  }
  bool too_big() const {
    const auto big = [](std::int64_t c) { return c > kCoefficientLimit || c < -kCoefficientLimit; };
    if (big(constant)) {
      return true;
    }
    for (const auto& [_, c] : ivs) {
      if (big(c)) {
        return true;
      }
    }
    for (const auto& [_, c] : terms) {
      if (big(c)) {
        return true;
      }
    }
    return false;
  }
  // The address part with the counters left out, reduced modulo 2^16,
  // as a key that two equal bases share.
  std::pair<std::uint16_t, std::map<std::string, std::uint16_t, std::less<>>> base_key() const {
    std::map<std::string, std::uint16_t, std::less<>> t;
    for (const auto& [k, c] : terms) {
      if (const auto m = static_cast<std::uint16_t>(c); m != 0) {
        t.insert_or_assign(k, m);
      }
    }
    return {static_cast<std::uint16_t>(constant), std::move(t)};
  }
};

// A counted loop: a header whose one Phi is a counter `iv` that starts
// at 0 and steps by 1 on each pass, and whose test, the header's last
// instruction, leaves the loop for `exit` once the counter reaches the
// trip count. The header's other instructions only compute the test.
struct Counted {
  int header = 0;
  int pre = 0;
  int latch = 0;
  int exit = 0;
  std::string header_label;
  std::string pre_label;
  std::string latch_label;
  std::string exit_label;
  std::string iv;
  int iv_width = 0;
  // The names of the step's add and of the copies that carry it to the
  // Phi, all in the latch.
  std::set<std::string, std::less<>> step_chain;
  // The trip count, a constant from 1 up, or a loop-invariant 16-bit
  // value that may be 0.
  std::optional<std::int64_t> trips;
  std::optional<ir::Var> trips_var;
};

class PageLoops {
 public:
  PageLoops(const ir::Function& fn, const PassContext& ctx, int& label_counter)
      : fn_(fn), ctx_(ctx), symbols_(*ctx.symbols), label_counter_(label_counter) {
    cfg_ = tac_cfg::build_cfg(fn);
    for (const int bid : cfg_.block_order) {
      const auto& instrs = cfg_.blocks.at(bid).instructions;
      for (std::size_t i = 0; i < instrs.size(); ++i) {
        for (const std::string_view d : defs_in(instrs[i])) {
          def_at_.emplace(std::string(d), std::pair{bid, i});
        }
        for (const std::string_view u : uses_in(instrs[i])) {
          uses_[std::string(u)].emplace_back(bid, i);
        }
      }
    }
  }

  // Rewrites one loop, and returns the function, or none when no loop
  // qualifies.
  std::optional<ir::Function> run();

 private:
  const ir::Type_instruction* def_of(std::string_view name) const {
    const auto it = def_at_.find(name);
    if (it == def_at_.end()) {
      return nullptr;
    }
    return &cfg_.blocks.at(it->second.first).instructions[it->second.second];
  }
  std::optional<int> def_block(std::string_view name) const {
    const auto it = def_at_.find(name);
    return it == def_at_.end() ? std::nullopt : std::optional(it->second.first);
  }
  std::optional<int> width(const ir::Type_val& v) const {
    if (const auto* c = std::get_if<ir::Constant>(&v)) {
      return const_width(*c);
    }
    return byte_width(std::get<ir::Var>(v), &symbols_);
  }
  const std::vector<std::pair<int, std::size_t>>& uses(std::string_view name) const {
    static const std::vector<std::pair<int, std::size_t>> none;
    const auto it = uses_.find(name);
    return it == uses_.end() ? none : it->second;
  }
  std::string fresh(const std::string& base, const c99::Type_data_type& type) {
    int k = 0;
    while (symbols_.contains(base + std::to_string(k))) {
      ++k;
    }
    std::string name = base + std::to_string(k);
    symbols_.insert_or_assign(name, Symbol{.type = type, .attrs = LocalAttr{}});
    ctx_.ssa_dsts->insert(name);
    return name;
  }
  std::string fresh_label() {
    return "." + fn_.name + "@" + kLabelPrefix + std::to_string(label_counter_++);
  }
  int new_block(std::string label, Instrs rest) {
    int id = 0;
    for (const auto& [k, _] : cfg_.blocks) {
      id = std::max(id, k + 1);
    }
    Instrs instrs{ir::Label{.name = std::move(label)}};
    instrs.insert(instrs.end(), std::make_move_iterator(rest.begin()),
                  std::make_move_iterator(rest.end()));
    cfg_.blocks.insert_or_assign(id, BasicBlock{.id = id, .instructions = std::move(instrs)});
    return id;
  }

  // Returns whether `name` is a static object that is `const` and not
  // `volatile`, such as `static uint8_t *const p = ...`, whose value no
  // write in the loop can change.
  bool fixed_static(std::string_view name) const {
    const Symbol* sym = symbols_.find(name);
    if (sym == nullptr || !std::holds_alternative<StaticAttr>(sym->attrs)) {
      return false;
    }
    bool is_const = false;
    for (const c99::Type_data_type* t = &sym->type;;) {
      if (const auto* c = std::get_if<c99::Const>(t)) {
        is_const = true;
        t = &*c->referenced_type;
      } else if (std::holds_alternative<c99::Volatile>(*t)) {
        return false;
      } else {
        return is_const;
      }
    }
  }
  std::optional<Counted> counted(int header, const PyIntSet& body) const;
  bool invariant(const ir::Type_val& v);
  std::optional<Form> form_of(const ir::Type_val& v);
  std::optional<Form> form_of_def(const std::string& name);
  std::optional<std::pair<std::int64_t, std::int64_t>> interval(const Form& f) const;
  std::optional<ir::Type_val> clone(const std::string& name, Instrs& out);
  std::optional<ir::Type_val> emit_sum(const Form& f, const c99::Type_data_type& type,
                                       const std::string& like, Instrs& out);
  void close_loop(const Counted& loop, const std::string& j, const std::string& jn,
                  const ir::Type_val& end);
  void one_page(const Counted& loop);
  bool page_loop(int header, const PyIntSet& body);

  const ir::Function& fn_;
  const PassContext& ctx_;
  SymbolTable& symbols_;
  int& label_counter_;
  Cfg cfg_;
  std::map<std::string, std::pair<int, std::size_t>, std::less<>> def_at_;
  std::map<std::string, std::vector<std::pair<int, std::size_t>>, std::less<>> uses_;

  // The state of the loop being rewritten: its blocks, the range of each
  // counter (none when unknown), and the evaluator's memos.
  const PyIntSet* region_ = nullptr;
  std::map<std::string, std::optional<std::pair<std::int64_t, std::int64_t>>, std::less<>> ranges_;
  std::map<std::string, std::optional<Form>, std::less<>> forms_;
  std::map<std::string, bool, std::less<>> invariant_;
  std::map<std::string, ir::Type_val, std::less<>> cloned_;
};

std::optional<Counted> PageLoops::counted(int header, const PyIntSet& body) const {
  Counted c{.header = header};
  int pre = -1;
  int latch = -1;
  for (const int p : cfg_.blocks.at(header).predecessors) {
    int& slot = body.contains(p) ? latch : pre;
    if (slot != -1) {
      return std::nullopt;
    }
    slot = p;
  }
  if (pre == -1 || latch == -1 || latch == header) {
    return std::nullopt;
  }
  c.pre = pre;
  c.latch = latch;
  const BasicBlock& h = cfg_.blocks.at(header);
  const BasicBlock& pb = cfg_.blocks.at(pre);
  const BasicBlock& lb = cfg_.blocks.at(latch);
  const std::optional<std::string> hl = label_of(h);
  const std::optional<std::string> pl = label_of(pb);
  const std::optional<std::string> ll = label_of(lb);
  if (!hl || !pl || !ll || pb.successors != std::vector<int>{header} || h.instructions.size() < 3) {
    return std::nullopt;
  }
  c.header_label = *hl;
  c.pre_label = *pl;
  c.latch_label = *ll;
  // The preheader must be the block laid out just before the header, so
  // that new blocks between the two are reached from it alone.
  const auto at = std::find(cfg_.block_order.begin(), cfg_.block_order.end(), header);
  if (at == cfg_.block_order.begin() || *(at - 1) != pre || at + 1 == cfg_.block_order.end()) {
    return std::nullopt;
  }
  if (!pb.instructions.empty() && tac_cfg::is_terminator(pb.instructions.back())) {
    const auto* j = std::get_if<ir::Jump>(&pb.instructions.back());
    if (j == nullptr || j->target != c.header_label) {
      return std::nullopt;
    }
  }
  const auto* back = lb.instructions.empty() ? nullptr : std::get_if<ir::Jump>(&lb.instructions.back());
  if (back == nullptr || back->target != c.header_label) {
    return std::nullopt;
  }
  // Every block of the loop but the header stays in the loop.
  for (const auto bid : body.items()) {
    if (bid == header) {
      continue;
    }
    for (const int s : cfg_.blocks.at(static_cast<int>(bid)).successors) {
      if (!body.contains(s)) {
        return std::nullopt;
      }
    }
  }
  int in_loop = -1;
  int out = -1;
  for (const int s : h.successors) {
    int& slot = body.contains(s) ? in_loop : out;
    if (slot != -1) {
      return std::nullopt;
    }
    slot = s;
  }
  if (in_loop == -1 || out == -1 || in_loop != *(at + 1) || out < 2) {
    return std::nullopt;
  }
  const BasicBlock& eb = cfg_.blocks.at(out);
  const std::optional<std::string> el = label_of(eb);
  if (!el || eb.predecessors != std::vector<int>{header} ||
      (eb.instructions.size() > 1 && std::holds_alternative<ir::Phi>(eb.instructions[1]))) {
    return std::nullopt;
  }
  c.exit = out;
  c.exit_label = *el;

  const auto* phi = std::get_if<ir::Phi>(&h.instructions[1]);
  if (phi == nullptr || std::holds_alternative<ir::Phi>(h.instructions[2]) || phi->args.size() != 2) {
    return std::nullopt;
  }
  const auto* dst = std::get_if<ir::Var>(&phi->dst);
  if (dst == nullptr || !ctx_.is_ssa(dst->name)) {
    return std::nullopt;
  }
  c.iv = dst->name;
  const std::optional<int> ivw = byte_width(*dst, &symbols_);
  if (!ivw || (*ivw != 1 && *ivw != 2)) {
    return std::nullopt;
  }
  c.iv_width = *ivw;
  const ir::Type_val* init = nullptr;
  const ir::Type_val* next = nullptr;
  for (const auto& a : phi->args) {
    const auto& arg = std::get<ir::PhiArg>(a);
    if (arg.pred_label == c.pre_label) {
      init = &arg.source;
    } else if (arg.pred_label == c.latch_label) {
      next = &arg.source;
    }
  }
  if (init == nullptr || next == nullptr) {
    return std::nullopt;
  }
  for (const ir::Type_val* v = init;;) {
    if (const auto k = const_value(*v)) {
      if (*k != 0) {
        return std::nullopt;
      }
      break;
    }
    const ir::Type_instruction* d = def_of(std::get<ir::Var>(*v).name);
    const auto* copy = d != nullptr ? std::get_if<ir::Copy>(d) : nullptr;
    if (copy == nullptr) {
      return std::nullopt;
    }
    v = &copy->src;
  }
  // The step: copies back to an add of 1, each in the latch and read
  // only by the next.
  std::string user = "";
  for (const ir::Type_val* v = next;;) {
    const auto* var = std::get_if<ir::Var>(v);
    if (var == nullptr || def_block(var->name) != latch) {
      return std::nullopt;
    }
    const auto& us = uses(var->name);
    if (us.size() != 1) {
      return std::nullopt;
    }
    if (user.empty() ? us[0] != std::pair{header, std::size_t{1}}
                     : us[0] != def_at_.at(user)) {
      return std::nullopt;
    }
    c.step_chain.insert(var->name);
    const ir::Type_instruction* d = def_of(var->name);
    if (const auto* copy = std::get_if<ir::Copy>(d)) {
      user = var->name;
      v = &copy->src;
      continue;
    }
    const auto* b = std::get_if<ir::Binary>(d);
    if (b == nullptr || ir::kind(b->op) != BK::Add) {
      return std::nullopt;
    }
    const auto is_iv = [&](const ir::Type_val& x) {
      const auto* xv = std::get_if<ir::Var>(&x);
      return xv != nullptr && xv->name == c.iv;
    };
    if (!((is_iv(b->src1) && const_value(b->src2) == 1) || (is_iv(b->src2) && const_value(b->src1) == 1))) {
      return std::nullopt;
    }
    break;
  }

  // The header's instructions between the Phi and the test only compute
  // the test.
  for (std::size_t i = 2; i + 1 < h.instructions.size(); ++i) {
    const auto& ins = h.instructions[i];
    const std::optional<std::string_view> d = framework::dst_name(ins);
    if (!pure(ins) || !d) {
      return std::nullopt;
    }
    for (const auto& [ub, _] : uses(*d)) {
      if (ub != header) {
        return std::nullopt;
      }
    }
  }
  const ir::Type_instruction& term = h.instructions.back();
  BK leave{};
  const ir::Type_val* a = nullptr;
  const ir::Type_val* b = nullptr;
  const auto compare_in_header = [&](const ir::Type_val& cond) -> const ir::Binary* {
    const auto* v = std::get_if<ir::Var>(&cond);
    if (v == nullptr || def_block(v->name) != header) {
      return nullptr;
    }
    const auto* bin = std::get_if<ir::Binary>(def_of(v->name));
    return bin != nullptr && is_compare(ir::kind(bin->op)) ? bin : nullptr;
  };
  if (const auto* j = std::get_if<ir::JumpIfCmp>(&term)) {
    if (j->target != c.exit_label) {
      return std::nullopt;
    }
    leave = ir::kind(j->op);
    a = &j->src1;
    b = &j->src2;
  } else if (const auto* t = std::get_if<ir::JumpIfTrue>(&term)) {
    const ir::Binary* cmp = compare_in_header(t->condition);
    if (t->target != c.exit_label || cmp == nullptr) {
      return std::nullopt;
    }
    leave = ir::kind(cmp->op);
    a = &cmp->src1;
    b = &cmp->src2;
  } else if (const auto* f = std::get_if<ir::JumpIfFalse>(&term)) {
    const ir::Binary* cmp = compare_in_header(f->condition);
    if (f->target != c.exit_label || cmp == nullptr) {
      return std::nullopt;
    }
    leave = negated(ir::kind(cmp->op));
    a = &cmp->src1;
    b = &cmp->src2;
  } else {
    return std::nullopt;
  }
  BK stay = negated(leave);
  // Returns whether `v` holds the counter, through copies and zero
  // extends, and sets `direct` when no extend widens it.
  const auto holds_iv = [&](const ir::Type_val& v, bool& direct) {
    direct = true;
    for (const ir::Type_val* cur = &v;;) {
      const auto* var = std::get_if<ir::Var>(cur);
      if (var == nullptr) {
        return false;
      }
      if (var->name == c.iv) {
        return true;
      }
      const ir::Type_instruction* d = def_of(var->name);
      if (const auto* cp = d != nullptr ? std::get_if<ir::Copy>(d) : nullptr) {
        cur = &cp->src;
      } else if (const auto* z = d != nullptr ? std::get_if<ir::ZeroExtend>(d) : nullptr) {
        direct = false;
        cur = &z->src;
      } else {
        return false;
      }
    }
  };
  bool direct = true;
  if (!holds_iv(*a, direct)) {
    std::swap(a, b);
    stay = swapped(stay);
    if (!holds_iv(*a, direct)) {
      return std::nullopt;
    }
  }
  const std::optional<int> cw = width(*a);
  const std::optional<bool> cu = is_unsigned(std::get<ir::Var>(*a), &symbols_);
  if (!cw || !cu || *cw > 2 || *cw < c.iv_width) {
    return std::nullopt;
  }
  if (std::optional<std::int64_t> n = const_value(*b)) {
    const std::int64_t modulus = std::int64_t{1} << (8 * *cw);
    *n = ((*n % modulus) + modulus) % modulus;
    if (!*cu && *n >= modulus / 2) {
      *n -= modulus;
    }
    std::int64_t t = 0;
    switch (stay) {
      case BK::LessThan:
      case BK::NotEqual:
        t = *n;
        break;
      case BK::LessOrEqual:
        t = *n + 1;
        break;
      default:
        return std::nullopt;
    }
    // The counter takes the values 0 to t, each of which the compare
    // has to read as itself, and must not wrap before t.
    const std::int64_t limit = std::min((std::int64_t{1} << (8 * c.iv_width)) - 1,
                                        *cu ? modulus - 1 : modulus / 2 - 1);
    if (t < 1 || t > limit) {
      return std::nullopt;
    }
    c.trips = t;
    return c;
  }
  const auto* bound = std::get_if<ir::Var>(b);
  if (bound == nullptr || !direct || *cw != 2 || c.iv_width != 2 || width(*b) != 2 ||
      !ctx_.is_ssa(bound->name) || (def_block(bound->name) && body.contains(*def_block(bound->name)))) {
    return std::nullopt;
  }
  if (!(stay == BK::NotEqual || (stay == BK::LessThan && *cu))) {
    return std::nullopt;
  }
  c.trips_var = *bound;
  return c;
}

// A value is invariant in the loop when it is a constant, an SSA name
// defined outside the loop, or the result of a pure instruction in the
// loop whose operands are invariant.
bool PageLoops::invariant(const ir::Type_val& v) {
  if (std::holds_alternative<ir::Constant>(v)) {
    return true;
  }
  const auto& name = std::get<ir::Var>(v).name;
  if (fixed_static(name)) {
    return true;
  }
  if (!ctx_.is_ssa(name) || ranges_.contains(name)) {
    return false;
  }
  const std::optional<int> b = def_block(name);
  if (!b || !region_->contains(*b)) {
    return true;
  }
  if (const auto it = invariant_.find(name); it != invariant_.end()) {
    return it->second;
  }
  invariant_[name] = false;
  const ir::Type_instruction* def = def_of(name);
  bool result = pure(*def);
  if (result) {
    for (const std::string_view u : uses_in(*def)) {
      result = result && invariant(ir::Var{.name = std::string(u)});
    }
  }
  invariant_[name] = result;
  return result;
}

std::optional<std::pair<std::int64_t, std::int64_t>> PageLoops::interval(const Form& f) const {
  if (!f.terms.empty()) {
    return std::nullopt;
  }
  std::int64_t lo = f.constant;
  std::int64_t hi = f.constant;
  for (const auto& [iv, c] : f.ivs) {
    const auto it = ranges_.find(iv);
    if (it == ranges_.end() || !it->second) {
      return std::nullopt;
    }
    const auto [a, b] = *it->second;
    lo += std::min(c * a, c * b);
    hi += std::max(c * a, c * b);
  }
  return std::pair{lo, hi};
}

std::optional<Form> PageLoops::form_of(const ir::Type_val& v) {
  if (const auto k = const_value(v)) {
    return Form{.constant = *k};
  }
  if (std::holds_alternative<ir::Constant>(v)) {
    return std::nullopt;
  }
  const std::string& name = std::get<ir::Var>(v).name;
  if (ranges_.contains(name)) {
    return Form{.ivs = {{name, 1}}};
  }
  if (fixed_static(name)) {
    return Form{.terms = {{name, 1}}};
  }
  if (!ctx_.is_ssa(name)) {
    return std::nullopt;
  }
  const ir::Type_instruction* def = def_of(name);
  if (const auto* g = def != nullptr ? std::get_if<ir::GetAddress>(def) : nullptr) {
    if (const auto* obj = std::get_if<ir::Var>(&g->operand)) {
      return Form{.terms = {{"&" + obj->name, 1}}};
    }
  }
  if (invariant(v)) {
    return Form{.terms = {{name, 1}}};
  }
  if (const auto it = forms_.find(name); it != forms_.end()) {
    return it->second;
  }
  forms_[name] = std::nullopt;
  std::optional<Form> f = form_of_def(name);
  if (f) {
    const std::optional<int> w = width(ir::Var{.name = name});
    if (f->too_big() || !w || *w > 2) {
      f.reset();
    } else if (*w == 1) {
      // A byte holds the value exactly only when it lies from 0 to 255.
      const auto iv = interval(*f);
      if (!iv || iv->first < 0 || iv->second > 255) {
        f.reset();
      }
    }
  }
  forms_[name] = f;
  return f;
}

std::optional<Form> PageLoops::form_of_def(const std::string& name) {
  const ir::Type_instruction* def = def_of(name);
  const std::optional<int> w = width(ir::Var{.name = name});
  if (def == nullptr || !w) {
    return std::nullopt;
  }
  if (const auto* c = std::get_if<ir::Copy>(def)) {
    return width(c->src) == w ? form_of(c->src) : std::nullopt;
  }
  if (const auto* z = std::get_if<ir::ZeroExtend>(def)) {
    const std::optional<int> sw = width(z->src);
    return sw && *sw < *w ? form_of(z->src) : std::nullopt;
  }
  if (const auto* t = std::get_if<ir::Truncate>(def)) {
    return form_of(t->src);
  }
  const auto* b = std::get_if<ir::Binary>(def);
  if (b == nullptr) {
    return std::nullopt;
  }
  const BK op = ir::kind(b->op);
  if (op == BK::LeftShift) {
    const std::optional<std::int64_t> k = const_value(b->src2);
    std::optional<Form> f = width(b->src1) == w ? form_of(b->src1) : std::nullopt;
    if (!f || !k || *k < 0 || *k > 15) {
      return std::nullopt;
    }
    f->times(std::int64_t{1} << *k);
    return f;
  }
  if (width(b->src1) != w || width(b->src2) != w) {
    return std::nullopt;
  }
  std::optional<Form> f1 = form_of(b->src1);
  std::optional<Form> f2 = form_of(b->src2);
  if (!f1 || !f2) {
    return std::nullopt;
  }
  switch (op) {
    case BK::Add:
      f1->add(*f2, 1);
      return f1;
    case BK::Subtract:
      f1->add(*f2, -1);
      return f1;
    case BK::Multiply:
      if (const auto k = const_value(b->src2)) {
        f1->times(*k);
        return f1;
      }
      if (const auto k = const_value(b->src1)) {
        f2->times(*k);
        return f2;
      }
      return std::nullopt;
    default:
      return std::nullopt;
  }
}

// Appends to `out` a copy of the pure instructions in the loop that
// compute the invariant `name`, and returns the copy's value.
std::optional<ir::Type_val> PageLoops::clone(const std::string& name, Instrs& out) {
  const std::optional<int> b = def_block(name);
  if (!b || !region_->contains(*b)) {
    return ir::Var{.name = name};
  }
  if (const auto it = cloned_.find(name); it != cloned_.end()) {
    return it->second;
  }
  const ir::Type_instruction* def = def_of(name);
  if (!pure(*def)) {
    return std::nullopt;
  }
  std::map<std::string, ir::Type_val, std::less<>> operands;
  for (const std::string_view u : uses_in(*def)) {
    std::optional<ir::Type_val> v = clone(std::string(u), out);
    if (!v) {
      return std::nullopt;
    }
    operands.insert_or_assign(std::string(u), *v);
  }
  ir::Type_instruction copy =
      rewrite_uses_in(*def, [&](const ir::Type_val& v) -> std::optional<ir::Type_val> {
        const auto* var = std::get_if<ir::Var>(&v);
        if (var == nullptr) {
          return std::nullopt;
        }
        return operands.at(var->name);
      }).value_or(*def);
  const ir::Var dst{.name = fresh(name + ".pl", symbols_.at(name).type)};
  std::visit(
      [&](auto& i) {
        if constexpr (requires { i.dst; }) {
          i.dst = dst;
        }
      },
      copy);
  out.push_back(std::move(copy));
  cloned_.insert_or_assign(name, dst);
  return dst;
}

// Appends to `out` the instructions that compute the terms and the
// constant of `f`, leaving out its counters, into temporaries of `type`
// named after `like`, and returns the sum.
std::optional<ir::Type_val> PageLoops::emit_sum(const Form& f, const c99::Type_data_type& type,
                                                const std::string& like, Instrs& out) {
  const c99::Type_data_type uint_type = c99::UInt{};
  const auto uconst = [](std::int64_t k) {
    return ir::Type_val{ir::Constant{.const_ = ir::ConstUInt{static_cast<std::uint16_t>(k)}}};
  };
  std::optional<ir::Type_val> acc;
  const auto add = [&](ir::Type_val v, std::int64_t c) {
    const auto m = static_cast<std::uint16_t>(c);
    if (m != 1 && m != 0xFFFF) {
      const ir::Var p{.name = fresh(like + ".pl", uint_type)};
      out.push_back(ir::Binary{.op = ir::Multiply{}, .src1 = std::move(v), .src2 = uconst(m), .dst = p});
      v = p;
    }
    if (!acc && m == 0xFFFF) {
      const ir::Var n{.name = fresh(like + ".pl", uint_type)};
      out.push_back(ir::Binary{.op = ir::Subtract{}, .src1 = uconst(0), .src2 = std::move(v), .dst = n});
      acc = n;
    } else if (!acc) {
      acc = std::move(v);
    } else {
      const ir::Var s{.name = fresh(like + ".pl", type)};
      out.push_back(ir::Binary{
          .op = m == 0xFFFF ? ir::Type_binary_operator{ir::Subtract{}} : ir::Type_binary_operator{ir::Add{}},
          .src1 = *acc,
          .src2 = std::move(v),
          .dst = s});
      acc = s;
    }
  };
  // The addresses go first, so that the sum starts from a pointer.
  for (const bool addresses : {true, false}) {
    for (const auto& [key, c] : f.terms) {
      if ((key.front() == '&') != addresses) {
        continue;
      }
      if (addresses) {
        const ir::Var g{.name = fresh(like + ".pl", type)};
        out.push_back(ir::GetAddress{.operand = ir::Var{.name = key.substr(1)}, .dst = g});
        add(g, c);
        continue;
      }
      std::optional<ir::Type_val> v = clone(key, out);
      if (!v) {
        return std::nullopt;
      }
      add(*v, c);
    }
  }
  const auto k = static_cast<std::uint16_t>(f.constant);
  if (!acc) {
    const ir::Var d{.name = fresh(like + ".pl", type)};
    out.push_back(ir::Copy{.src = uconst(k), .dst = d});
    acc = d;
  } else if (k != 0) {
    const ir::Var s{.name = fresh(like + ".pl", type)};
    out.push_back(ir::Binary{.op = ir::Add{}, .src1 = *acc, .src2 = uconst(k), .dst = s});
    acc = s;
  }
  return acc;
}

// Replaces the step of `loop`'s counter in its latch with `jn = j + 1`
// and the latch's jump with a jump back to the header while `jn` isn't
// `end`, adds the block after the latch that goes to the exit, and
// gives the counter's readers after the loop the trip count.
void PageLoops::close_loop(const Counted& loop, const std::string& j, const std::string& jn,
                           const ir::Type_val& end) {
  const ir::Type_val one{ir::Constant{.const_ = ir::ConstUChar{1}}};
  BasicBlock& latch = *cfg_.blocks.find(loop.latch);
  Instrs out;
  for (std::size_t i = 0; i < latch.instructions.size(); ++i) {
    auto& ins = latch.instructions[i];
    const std::optional<std::string_view> d = framework::dst_name(ins);
    if (d && loop.step_chain.contains(*d)) {
      continue;
    }
    if (i + 1 == latch.instructions.size()) {
      out.push_back(ir::Binary{.op = ir::Add{}, .src1 = ir::Var{.name = j}, .src2 = one, .dst = ir::Var{.name = jn}});
      out.push_back(ir::JumpIfCmp{.op = ir::NotEqual{}, .src1 = ir::Var{.name = jn}, .src2 = end, .target = loop.header_label});
      continue;
    }
    out.push_back(std::move(ins));
  }
  latch.instructions = std::move(out);

  const bool iv_unsigned = is_unsigned(ir::Var{.name = loop.iv}, &symbols_).value_or(true);
  const ir::Type_val trips =
      loop.trips ? ir::Type_val{*narrow_constant(ir::Constant{.const_ = ir::ConstInt{*loop.trips}}, 2, iv_unsigned)}
                 : ir::Type_val{*loop.trips_var};
  for (const auto& [ub, at] : uses(loop.iv)) {
    if (region_->contains(ub)) {
      continue;
    }
    auto& ins = cfg_.blocks.find(ub)->instructions[at];
    ins = rewrite_uses_in(ins, [&](const ir::Type_val& v) -> std::optional<ir::Type_val> {
            const auto* var = std::get_if<ir::Var>(&v);
            if (var != nullptr && var->name == loop.iv) {
              return trips;
            }
            return std::nullopt;
          }).value_or(ins);
  }
}

// Rewrites the counted loop `loop`, whose trip count is a constant from
// 1 to 256, with a byte counter `j` in place of its 16-bit counter. The
// 16-bit counter is `ZeroExtend(j)` in every pass, so its readers in the
// loop stay as they are. The test moves to the end of the loop, which
// leaves when the step makes `j` the trip count's low byte.
void PageLoops::one_page(const Counted& loop) {
  const c99::Type_data_type uchar = c99::UChar{};
  const std::string j = fresh(version_base(loop.iv), uchar);
  const std::string jn = fresh(version_base(loop.iv), uchar);
  BasicBlock& h = *cfg_.blocks.find(loop.header);
  Instrs head{h.instructions.front(),
              ir::Phi{.dst = ir::Var{.name = j},
                      .args = {ir::PhiArg{.pred_label = loop.pre_label, .source = ir::Constant{.const_ = ir::ConstUChar{0}}},
                               ir::PhiArg{.pred_label = loop.latch_label, .source = ir::Var{.name = jn}}}},
              ir::ZeroExtend{.src = ir::Var{.name = j}, .dst = ir::Var{.name = loop.iv}}};
  h.instructions = std::move(head);
  close_loop(loop, j, jn, ir::Constant{.const_ = ir::ConstUChar{static_cast<std::uint8_t>(*loop.trips & 0xFF)}});
  const int exit_jump = new_block(fresh_label(), {ir::Jump{.target = loop.exit_label}});
  auto& order = cfg_.block_order;
  order.insert(std::find(order.begin(), order.end(), loop.latch) + 1, exit_jump);
}

// Rewrites the counted loop with `header` as a loop over pages, when
// its 16-bit counter is read only as the offset of byte accesses from
// loop-invariant addresses (and after the loop, where it holds the trip
// count). A trip count from 1 to 256 takes one page (`one_page`).
//
// A larger or variable trip count `n` takes `(n + 255) / 256` pages.
// The first page is the partial one: `j` starts at `-n & 0xFF`, and
// each base pointer starts that far below its base, so the first byte
// accessed is still the base's. `j` wraps to 0 at the end of each page,
// where each pointer steps by 256 and the count of pages steps down.
//
//         [n == 0 goto exit]                 ; a variable n only
//         s = -(uint8_t)n                    ; the first page's start
//         pages = (n >> 8) + (s != 0)        ; 0 for 256 pages
//         q = base - s                       ; one for each base
//   outer:
//         j' = Phi(s, j'')
//   header:
//         j = Phi(j', j'')
//         ... the body, with q + ZeroExtend(j) for base + i ...
//   latch:
//         j'' = j + 1
//         if (j'' != 0) goto header
//         q = q + 256
//         pages = pages - 1
//         if (pages != 0) goto outer
//         goto exit
bool PageLoops::page_loop(int header, const PyIntSet& body) {
  const std::optional<Counted> loop = counted(header, body);
  if (!loop || loop->iv_width != 2) {
    return false;
  }
  region_ = &body;
  ranges_.clear();
  forms_.clear();
  invariant_.clear();
  cloned_.clear();
  if (loop->trips && *loop->trips <= 256) {
    one_page(*loop);
    return true;
  }
  ranges_.emplace(loop->iv, loop->trips ? std::optional(std::pair<std::int64_t, std::int64_t>{0, *loop->trips - 1})
                                        : std::nullopt);

  // The values that depend on the counter, other than the step and the
  // test, and the loads and stores through them.
  std::set<std::string, std::less<>> derived{loop->iv};
  std::set<std::pair<int, std::size_t>> skip;
  for (std::size_t i = 0; i < cfg_.blocks.at(header).instructions.size(); ++i) {
    skip.emplace(header, i);
  }
  for (const auto& n : loop->step_chain) {
    skip.insert(def_at_.at(n));
  }
  std::set<std::string, std::less<>> roots;
  for (bool grew = true; grew;) {
    grew = false;
    for (const auto bid : body.items()) {
      const auto& instrs = cfg_.blocks.at(static_cast<int>(bid)).instructions;
      for (std::size_t i = 0; i < instrs.size(); ++i) {
        if (skip.contains({static_cast<int>(bid), i})) {
          continue;
        }
        const auto& ins = instrs[i];
        bool reads = false;
        for (const std::string_view u : uses_in(ins)) {
          reads = reads || derived.contains(u);
        }
        if (!reads) {
          continue;
        }
        if (asdl::isa<ir::Load, ir::Store>(ins)) {
          continue;
        }
        const std::optional<std::string_view> d = framework::dst_name(ins);
        if (!d || !pure(ins)) {
          return false;
        }
        if (derived.insert(std::string(*d)).second) {
          grew = true;
        }
      }
    }
  }
  for (const auto bid : body.items()) {
    const auto& instrs = cfg_.blocks.at(static_cast<int>(bid)).instructions;
    for (std::size_t i = 0; i < instrs.size(); ++i) {
      if (skip.contains({static_cast<int>(bid), i})) {
        continue;
      }
      const auto& ins = instrs[i];
      const auto in_derived = [&](const ir::Type_val& v) {
        const auto* var = std::get_if<ir::Var>(&v);
        return var != nullptr && derived.contains(var->name);
      };
      if (const auto* l = std::get_if<ir::Load>(&ins)) {
        if (in_derived(l->src_ptr)) {
          if (width(l->dst) != 1) {
            return false;
          }
          roots.insert(std::get<ir::Var>(l->src_ptr).name);
        }
      } else if (const auto* s = std::get_if<ir::Store>(&ins)) {
        if (in_derived(s->src)) {
          return false;
        }
        if (in_derived(s->dst_ptr)) {
          if (width(s->src) != 1) {
            return false;
          }
          roots.insert(std::get<ir::Var>(s->dst_ptr).name);
        }
      }
    }
  }
  if (roots.empty() || roots.contains(loop->iv)) {
    return false;
  }
  // Each value derived from the counter is read only in the loop, and
  // each address is a base plus the counter.
  for (const auto& n : derived) {
    if (n == loop->iv) {
      continue;
    }
    for (const auto& [ub, _] : uses(n)) {
      if (!body.contains(ub)) {
        return false;
      }
    }
    const std::optional<Form> f = form_of(ir::Var{.name = n});
    if (!f) {
      return false;
    }
    if (roots.contains(n)) {
      if (width(ir::Var{.name = n}) != 2 || f->ivs.size() != 1 ||
          static_cast<std::uint16_t>(f->ivs.begin()->second) != 1) {
        return false;
      }
    }
  }
  using Key = decltype(Form{}.base_key());
  std::map<Key, std::size_t> base_index;
  std::vector<std::pair<Form, std::string>> bases;  // with a root named for it
  std::map<std::string, std::size_t, std::less<>> base_of;
  for (const auto& r : roots) {
    Form f = *form_of(ir::Var{.name = r});
    f.ivs.clear();
    const Key key = f.base_key();
    const auto [it, added] = base_index.emplace(key, bases.size());
    if (added) {
      bases.emplace_back(f, r);
    }
    base_of.insert_or_assign(r, it->second);
  }
  if (bases.size() > kMaxBases) {
    return false;
  }

  const c99::Type_data_type uchar = c99::UChar{};
  const c99::Type_data_type uint_type = c99::UInt{};
  const auto uc = [](std::int64_t k) {
    return ir::Type_val{ir::Constant{.const_ = ir::ConstUChar{static_cast<std::uint8_t>(k)}}};
  };
  const auto ui = [](std::int64_t k) {
    return ir::Type_val{ir::Constant{.const_ = ir::ConstUInt{static_cast<std::uint16_t>(k)}}};
  };

  Instrs init;
  std::vector<ir::Type_val> base_vals;
  for (const auto& [f, r] : bases) {
    const std::optional<ir::Type_val> v = emit_sum(f, symbols_.at(r).type, r, init);
    if (!v) {
      return false;
    }
    base_vals.push_back(*v);
  }

  const std::string j = fresh(version_base(loop->iv), uchar);
  const std::string jn = fresh(version_base(loop->iv), uchar);
  const std::string init_label = fresh_label();
  const std::string outer_label = fresh_label();
  const std::string next_label = fresh_label();
  std::optional<std::string> guard_label;
  Instrs guard;
  ir::Type_val s;
  ir::Type_val pages;
  ir::Type_val s_wide;
  if (loop->trips) {
    const std::int64_t t = *loop->trips;
    s = uc((-t) & 0xFF);
    pages = uc(((t + 255) >> 8) & 0xFF);
    s_wide = ui((-t) & 0xFF);
  } else {
    const ir::Var& n = *loop->trips_var;
    guard_label = fresh_label();
    guard.push_back(ir::JumpIfCmp{.op = ir::Equal{}, .src1 = n, .src2 = ui(0), .target = loop->exit_label});
    const ir::Var lo{.name = fresh(loop->iv + ".pl", uchar)};
    const ir::Var sv{.name = fresh(loop->iv + ".pl", uchar)};
    const ir::Var hw{.name = fresh(loop->iv + ".pl", uint_type)};
    const ir::Var hi{.name = fresh(loop->iv + ".pl", uchar)};
    const ir::Var nz{.name = fresh(loop->iv + ".pl", uchar)};
    const ir::Var pg{.name = fresh(loop->iv + ".pl", uchar)};
    const ir::Var sw{.name = fresh(loop->iv + ".pl", uint_type)};
    init.push_back(ir::Truncate{.src = n, .dst = lo});
    init.push_back(ir::Binary{.op = ir::Subtract{}, .src1 = uc(0), .src2 = lo, .dst = sv});
    init.push_back(ir::Binary{.op = ir::RightShift{}, .src1 = n, .src2 = ir::Constant{.const_ = ir::ConstInt{8}}, .dst = hw});
    init.push_back(ir::Truncate{.src = hw, .dst = hi});
    init.push_back(ir::Binary{.op = ir::NotEqual{}, .src1 = sv, .src2 = uc(0), .dst = nz});
    init.push_back(ir::Binary{.op = ir::Add{}, .src1 = hi, .src2 = nz, .dst = pg});
    init.push_back(ir::ZeroExtend{.src = sv, .dst = sw});
    s = sv;
    pages = pg;
    s_wide = sw;
  }
  const std::string jo = fresh(version_base(loop->iv), uchar);
  const std::string po = fresh(loop->iv + ".pl", uchar);
  const std::string pn = fresh(loop->iv + ".pl", uchar);
  Instrs outer;
  Instrs next;
  outer.push_back(ir::Phi{.dst = ir::Var{.name = jo},
                          .args = {ir::PhiArg{.pred_label = init_label, .source = s},
                                   ir::PhiArg{.pred_label = next_label, .source = ir::Var{.name = jn}}}});
  outer.push_back(ir::Phi{.dst = ir::Var{.name = po},
                          .args = {ir::PhiArg{.pred_label = init_label, .source = pages},
                                   ir::PhiArg{.pred_label = next_label, .source = ir::Var{.name = pn}}}});
  // The pointer each base's addresses are read through in the loop.
  std::vector<ir::Var> pointers;
  for (std::size_t k = 0; k < bases.size(); ++k) {
    const std::string& r = bases[k].second;
    const c99::Type_data_type& type = symbols_.at(r).type;
    ir::Type_val start = base_vals[k];
    if (const auto sk = const_value(s_wide); !sk || *sk != 0) {
      const ir::Var biased{.name = fresh(r + ".pl", type)};
      init.push_back(ir::Binary{.op = ir::Subtract{}, .src1 = start, .src2 = s_wide, .dst = biased});
      start = biased;
    }
    const ir::Var q{.name = fresh(r + ".pl", type)};
    const ir::Var qn{.name = fresh(r + ".pl", type)};
    outer.push_back(ir::Phi{.dst = q,
                            .args = {ir::PhiArg{.pred_label = init_label, .source = start},
                                     ir::PhiArg{.pred_label = next_label, .source = qn}}});
    next.push_back(ir::Binary{.op = ir::Add{}, .src1 = q, .src2 = ui(256), .dst = qn});
    pointers.push_back(q);
  }
  next.push_back(ir::Binary{.op = ir::Subtract{}, .src1 = ir::Var{.name = po}, .src2 = uc(1), .dst = ir::Var{.name = pn}});
  next.push_back(ir::JumpIfCmp{.op = ir::NotEqual{}, .src1 = ir::Var{.name = pn}, .src2 = uc(0), .target = outer_label});

  // The new header: its label and the byte counter's Phi.
  BasicBlock& h = *cfg_.blocks.find(header);
  Instrs head{h.instructions.front(),
              ir::Phi{.dst = ir::Var{.name = j},
                      .args = {ir::PhiArg{.pred_label = outer_label, .source = ir::Var{.name = jo}},
                               ir::PhiArg{.pred_label = loop->latch_label, .source = ir::Var{.name = jn}}}}};
  h.instructions = std::move(head);

  // The body: each address is its pointer plus the byte counter, and
  // the other values derived from the counter go.
  for (const auto bid : body.items()) {
    if (static_cast<int>(bid) == header) {
      continue;
    }
    BasicBlock& b = *cfg_.blocks.find(static_cast<int>(bid));
    Instrs out;
    for (auto& ins : b.instructions) {
      const std::optional<std::string_view> d = framework::dst_name(ins);
      if (d && roots.contains(*d)) {
        const std::string r(*d);
        const ir::Var z{.name = fresh(r + ".pl", uint_type)};
        out.push_back(ir::ZeroExtend{.src = ir::Var{.name = j}, .dst = z});
        out.push_back(ir::Binary{.op = ir::Add{}, .src1 = pointers[base_of.at(r)], .src2 = z, .dst = ir::Var{.name = r}});
        continue;
      }
      if (d && derived.contains(*d)) {
        continue;
      }
      out.push_back(std::move(ins));
    }
    b.instructions = std::move(out);
  }
  close_loop(*loop, j, jn, uc(0));

  // The preheader falls into the new blocks.
  BasicBlock& pre = *cfg_.blocks.find(loop->pre);
  if (!pre.instructions.empty() && std::holds_alternative<ir::Jump>(pre.instructions.back())) {
    pre.instructions.pop_back();
  }
  std::vector<int> before_header;
  if (guard_label) {
    before_header.push_back(new_block(*guard_label, std::move(guard)));
  }
  before_header.push_back(new_block(init_label, std::move(init)));
  before_header.push_back(new_block(outer_label, std::move(outer)));
  const std::vector<int> after_latch{new_block(next_label, std::move(next)),
                                     new_block(fresh_label(), {ir::Jump{.target = loop->exit_label}})};
  auto& order = cfg_.block_order;
  order.insert(std::find(order.begin(), order.end(), header), before_header.begin(), before_header.end());
  order.insert(std::find(order.begin(), order.end(), loop->latch) + 1, after_latch.begin(), after_latch.end());
  return true;
}

std::optional<ir::Function> PageLoops::run() {
  for (const auto& [header, body] : tac_cfg::natural_loops(cfg_)) {
    if (page_loop(header, body)) {
      return tac_cfg::cfg_to_function(fn_, cfg_);
    }
  }
  return std::nullopt;
}

int first_label_number(const ir::Function& fn) {
  const std::string prefix = "." + fn.name + "@" + kLabelPrefix;
  int next = 0;
  for (const auto& ins : fn.instructions) {
    const auto* l = std::get_if<ir::Label>(&ins);
    if (l != nullptr && l->name.starts_with(prefix)) {
      next = std::max(next, std::stoi(l->name.substr(prefix.size())) + 1);
    }
  }
  return next;
}

}  // namespace

tac_ast::Function make_page_loops(tac_ast::Function fn, const PassContext& ctx) {
  if (ctx.ssa_dsts == nullptr || ctx.ssa_dsts->empty() || ctx.symbols == nullptr) {
    return fn;
  }
  int label_counter = first_label_number(fn);
  // Each rewrite moves blocks and instructions, so the analysis starts
  // again from the new function after each one. A rewritten loop no
  // longer has a 16-bit counter, so the loop ends.
  for (int round = 0; round < 64; ++round) {
    PageLoops pass(fn, ctx, label_counter);
    std::optional<ir::Function> out = pass.run();
    if (!out) {
      break;
    }
    fn = std::move(*out);
  }
  return fn;
}

}  // namespace c6502::passes
