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
// trip count. The header's other instructions are pure
// (`PageLoops::pure`).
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
  // The positions in the header of the instructions that only compute
  // the test. The header's other instructions after the Phi stay.
  std::set<std::size_t> test;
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
        // Only an SSA name's one definition is its value everywhere. A
        // global's definition may come after a read of it, and two
        // copies such as `b0 = g1; g1 = b0` would send a walk through
        // the copies around the pair forever.
        for (const std::string_view d : defs_in(instrs[i])) {
          if (ctx.ssa_dsts->contains(d)) {
            def_at_.emplace(std::string(d), std::pair{bid, i});
          }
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
  bool pure(const ir::Type_instruction& instr) const;
  std::optional<Counted> counted(int header, const PyIntSet& body) const;
  bool invariant(const ir::Type_val& v);
  std::optional<Form> form_of(const ir::Type_val& v);
  std::optional<Form> form_of_def(const std::string& name);
  std::optional<std::pair<std::int64_t, std::int64_t>> interval(const Form& f) const;
  std::optional<ir::Type_val> clone(const std::string& name, Instrs& out);
  std::optional<ir::Type_val> emit_sum(const Form& f, c99::Type_data_type type,
                                       const std::string& like, Instrs& out);
  void rebuild_header(const Counted& loop, Instrs head, const std::set<std::string, std::less<>>& drop);
  std::set<std::pair<int, std::size_t>> control_of(const Counted& loop) const;
  void start_loop(const PyIntSet& body);
  bool find_addresses(const PyIntSet& body, const std::set<std::pair<int, std::size_t>>& skip,
                      std::set<std::string, std::less<>>& derived,
                      std::set<std::string, std::less<>>& roots);
  void replace_after(const std::string& iv, const ir::Type_val& value);
  void close_loop(const Counted& loop, const std::string& j, const std::string& jn,
                  const ir::Type_val& end);
  void one_page(const Counted& loop);
  bool page_loop(int header, const PyIntSet& body);
  bool merge_nest(int header, const PyIntSet& body);
  // A byte that a fusable loop reads or writes on each pass. A store
  // writes either `value`, which is invariant, or the byte that the
  // access numbered `loaded` read earlier in the same pass.
  struct Access {
    std::pair<int, std::size_t> at;
    bool store = false;
    Form address;
    std::optional<ir::Type_val> value;
    std::optional<std::size_t> loaded;
  };
  void enter_counted(const Counted& loop, const PyIntSet& body);
  std::optional<std::vector<Access>> fusable_accesses(const Counted& loop, const PyIntSet& body,
                                                      std::set<std::string, std::less<>>& derived);
  std::optional<std::int64_t> fixed_address(const std::string& obj) const;
  Form resolved(Form f) const;
  bool fuse_next(int header, const PyIntSet& body);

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

// Returns whether `instr` computes an SSA name from constants, SSA
// names, `const` statics (`fixed_static`), and objects' addresses. Its
// result then depends on the values of its SSA operands alone, and its
// one effect is to set its dst. A global, a `volatile` local, or a local
// whose address is taken isn't an SSA name, so `h++` on one of them
// isn't pure.
bool PageLoops::pure(const ir::Type_instruction& instr) const {
  if (!asdl::isa<ir::ZeroExtend, ir::SignExtend, ir::Truncate, ir::Copy, ir::Unary, ir::Binary,
                 ir::GetAddress>(instr)) {
    return false;
  }
  const std::optional<std::string_view> dst = framework::dst_name(instr);
  if (!dst || !ctx_.is_ssa(std::string(*dst))) {
    return false;
  }
  if (std::holds_alternative<ir::GetAddress>(instr)) {
    return true;
  }
  return std::ranges::all_of(uses_in(instr), [&](const std::string_view u) {
    const std::string name(u);
    return ctx_.is_ssa(name) || fixed_static(name);
  });
}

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
  // Only the header leaves the loop.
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
  // The Phi's value from the latch comes from an add of 1 to the
  // counter, through copies. Each of these is in the latch and is read
  // only by the next, and the last only by the Phi.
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

  // The header's instructions between the Phi and the test are pure. An
  // instruction read only by the test, or by others read only by the
  // test, belongs to the test. CSE can leave one that the body reads
  // too, such as the `ZeroExtend(y)` of a row's address, and that one is
  // kept with the loop's code. A value read after the loop is the one
  // that the last test computes. The rewritten code may not compute it,
  // because a page loop tests at its end and a guard may skip it, and
  // because `merge_nest` and `fuse_next` change how many times a header
  // runs.
  const std::size_t term_at = h.instructions.size() - 1;
  for (std::size_t i = term_at - 1; i >= 2; --i) {
    const auto& ins = h.instructions[i];
    const std::optional<std::string_view> d = framework::dst_name(ins);
    if (!pure(ins) || !d) {
      return std::nullopt;
    }
    bool test_only = true;
    for (const auto& [ub, pos] : uses(*d)) {
      if (!body.contains(ub)) {
        return std::nullopt;
      }
      test_only = test_only && ub == header && (pos == term_at || c.test.contains(pos));
    }
    if (test_only) {
      c.test.insert(i);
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
  } else if (const auto* m = std::get_if<ir::JumpIfMasked>(&term)) {
    // A byte counter leaving the loop once any of its top bits is set,
    // which is how the jump folds write `i < 2^n`: `i < 128` tests bit
    // 7, and `i < 8` tests `i & 0xF8`.
    const auto* v = std::get_if<ir::Var>(&m->val);
    if (m->target != c.exit_label || !m->jump_when_nonzero || v == nullptr || v->name != c.iv ||
        c.iv_width != 1 || m->mask < 0x80 || m->mask > 0xFE) {
      return std::nullopt;
    }
    const std::int64_t low = 256 - static_cast<std::int64_t>(m->mask);
    if ((low & (low - 1)) != 0) {
      return std::nullopt;
    }
    c.trips = low;
    return c;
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

// A value is invariant in the loop when it is a constant, a `const`
// static (`fixed_static`), an SSA name defined outside the loop that
// isn't a counter, or the result of a pure instruction in the loop
// whose operands are invariant.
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
// named after `like`, and returns the sum. `type` is taken by value,
// since a temporary that `fresh` adds can move the symbol table's
// entries, which leaves a reference to one of their types dangling.
std::optional<ir::Type_val> PageLoops::emit_sum(const Form& f, c99::Type_data_type type,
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
  replace_after(loop.iv, trips);
}

// Replaces each read of the counter `iv` outside the loop being
// rewritten with `value`, the counter's value when the loop leaves.
void PageLoops::replace_after(const std::string& iv, const ir::Type_val& value) {
  for (const auto& [ub, at] : uses(iv)) {
    if (region_->contains(ub)) {
      continue;
    }
    auto& ins = cfg_.blocks.find(ub)->instructions[at];
    ins = rewrite_uses_in(ins, [&](const ir::Type_val& v) -> std::optional<ir::Type_val> {
            const auto* var = std::get_if<ir::Var>(&v);
            if (var != nullptr && var->name == iv) {
              return value;
            }
            return std::nullopt;
          }).value_or(ins);
  }
}

// Replaces the header of `loop` with its label, then `head`, then the
// instructions after its Phi that the test doesn't own (`Counted::test`)
// and that don't define a name in `drop`. The test and the Phi go.
void PageLoops::rebuild_header(const Counted& loop, Instrs head,
                               const std::set<std::string, std::less<>>& drop) {
  BasicBlock& h = *cfg_.blocks.find(loop.header);
  Instrs out{h.instructions.front()};
  out.insert(out.end(), std::make_move_iterator(head.begin()), std::make_move_iterator(head.end()));
  for (std::size_t i = 2; i + 1 < h.instructions.size(); ++i) {
    const std::optional<std::string_view> d = framework::dst_name(h.instructions[i]);
    if (!loop.test.contains(i) && !(d && drop.contains(*d))) {
      out.push_back(std::move(h.instructions[i]));
    }
  }
  h.instructions = std::move(out);
}

// Returns the positions in `loop`'s header and latch that the rewrite
// replaces: the header's Phi, its test, and the step of the counter.
std::set<std::pair<int, std::size_t>> PageLoops::control_of(const Counted& loop) const {
  std::set<std::pair<int, std::size_t>> skip{{loop.header, 0}, {loop.header, 1}};
  skip.emplace(loop.header, cfg_.blocks.at(loop.header).instructions.size() - 1);
  for (const std::size_t i : loop.test) {
    skip.emplace(loop.header, i);
  }
  for (const auto& n : loop.step_chain) {
    skip.insert(def_at_.at(n));
  }
  return skip;
}

// Clears the state of the last loop and makes `body` the loop being
// rewritten.
void PageLoops::start_loop(const PyIntSet& body) {
  region_ = &body;
  ranges_.clear();
  forms_.clear();
  invariant_.clear();
  cloned_.clear();
}

// Finds the values in `body` that depend on the counters in `ranges_`,
// leaving out the instructions at `skip` (the tests and the steps), and
// among them the addresses that a 1-byte `Load` or `Store` reads, into
// `derived` and `roots`. It returns false when such a value is read in
// any other way, is read outside `body`, or has no `Form`.
bool PageLoops::find_addresses(const PyIntSet& body, const std::set<std::pair<int, std::size_t>>& skip,
                               std::set<std::string, std::less<>>& derived,
                               std::set<std::string, std::less<>>& roots) {
  for (const auto& [iv, _] : ranges_) {
    derived.insert(iv);
  }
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
        if (!reads || asdl::isa<ir::Load, ir::Store>(ins)) {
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
  const auto in_derived = [&](const ir::Type_val& v) {
    const auto* var = std::get_if<ir::Var>(&v);
    return var != nullptr && derived.contains(var->name);
  };
  for (const auto bid : body.items()) {
    const auto& instrs = cfg_.blocks.at(static_cast<int>(bid)).instructions;
    for (std::size_t i = 0; i < instrs.size(); ++i) {
      if (skip.contains({static_cast<int>(bid), i})) {
        continue;
      }
      if (const auto* l = std::get_if<ir::Load>(&instrs[i]); l != nullptr && in_derived(l->src_ptr)) {
        if (width(l->dst) != 1) {
          return false;
        }
        roots.insert(std::get<ir::Var>(l->src_ptr).name);
      } else if (const auto* s = std::get_if<ir::Store>(&instrs[i])) {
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
  if (roots.empty()) {
    return false;
  }
  for (const auto& n : derived) {
    if (ranges_.contains(n)) {
      if (roots.contains(n)) {
        return false;
      }
      continue;
    }
    for (const auto& [ub, _] : uses(n)) {
      if (!body.contains(ub)) {
        return false;
      }
    }
    if (!form_of(ir::Var{.name = n})) {
      return false;
    }
  }
  return true;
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
  rebuild_header(loop,
                 {ir::Phi{.dst = ir::Var{.name = j},
                          .args = {ir::PhiArg{.pred_label = loop.pre_label, .source = ir::Constant{.const_ = ir::ConstUChar{0}}},
                                   ir::PhiArg{.pred_label = loop.latch_label, .source = ir::Var{.name = jn}}}},
                  ir::ZeroExtend{.src = ir::Var{.name = j}, .dst = ir::Var{.name = loop.iv}}},
                 {});
  close_loop(loop, j, jn, ir::Constant{.const_ = ir::ConstUChar{static_cast<std::uint8_t>(*loop.trips & 0xFF)}});
  const int exit_jump = new_block(fresh_label(), {ir::Jump{.target = loop.exit_label}});
  auto& order = cfg_.block_order;
  order.insert(std::find(order.begin(), order.end(), loop.latch) + 1, exit_jump);
}

// Rewrites the counted loop with `header` as a loop over pages. A
// constant trip count from 1 to 256 takes one page (`one_page`), however
// the counter is read.
//
// A larger or variable trip count `n` takes `(n + 255) / 256` pages,
// when the 16-bit counter is read only as the offset of byte accesses
// from loop-invariant addresses (and after the loop, where it holds the
// trip count). The first page is the partial one. `j` starts at
// `-n & 0xFF`, and each base pointer starts that far below its base, so
// the first byte accessed is still the base's. `j` wraps to 0 at the end of each page,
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
//   next:
//         q = q + 256
//         pages = pages - 1
//         if (pages != 0) goto outer
//         goto exit
bool PageLoops::page_loop(int header, const PyIntSet& body) {
  const std::optional<Counted> loop = counted(header, body);
  if (!loop || loop->iv_width != 2) {
    return false;
  }
  start_loop(body);
  if (loop->trips && *loop->trips <= 256) {
    one_page(*loop);
    return true;
  }
  ranges_.emplace(loop->iv, loop->trips ? std::optional(std::pair<std::int64_t, std::int64_t>{0, *loop->trips - 1})
                                        : std::nullopt);
  std::set<std::string, std::less<>> derived;
  std::set<std::string, std::less<>> roots;
  if (!find_addresses(body, control_of(*loop), derived, roots)) {
    return false;
  }
  // Each address must be a base plus the counter, computed in a block
  // after the header.
  for (const auto& r : roots) {
    const Form f = *form_of(ir::Var{.name = r});
    if (width(ir::Var{.name = r}) != 2 || f.ivs.size() != 1 ||
        static_cast<std::uint16_t>(f.ivs.begin()->second) != 1 || def_block(r) == header) {
      return false;
    }
  }
  using Key = decltype(Form{}.base_key());
  std::map<Key, std::size_t> base_index;
  // Each base, with the first root at it, whose type and name the
  // base's new values take.
  std::vector<std::pair<Form, std::string>> bases;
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
    // A copy, since `fresh` adds symbols, which can move the entries of
    // the table.
    const c99::Type_data_type type = symbols_.at(r).type;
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

  rebuild_header(*loop,
                 {ir::Phi{.dst = ir::Var{.name = j},
                          .args = {ir::PhiArg{.pred_label = outer_label, .source = ir::Var{.name = jo}},
                                   ir::PhiArg{.pred_label = loop->latch_label, .source = ir::Var{.name = jn}}}}},
                 derived);

  // In the body, each address becomes its pointer plus the byte counter,
  // and the other values derived from the counter are dropped.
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

// Merges the loop with `header` and the one loop nested in it into one
// loop, when together they walk a run of addresses one after another:
// the inner counter `x` runs from 0 to W - 1, the outer counter `y`
// from 0 to H - 1, and each address in the inner loop is a base plus
// `W * y + x`, as `a[y][x]` is for an array of rows of W bytes. The
// addresses then take the values base + k for k from 0 to H * W - 1 in
// order, so one counter `k` makes the same accesses in the same order.
// The inner loop becomes the merged loop, with `k` in place of `x` and
// `H * W` as its trip count, and the outer loop runs its body once.
//
// Around the inner loop, the outer loop may hold only straight-line
// code whose one effect is the values it computes, such as the address
// of a row, since that code now runs once. A merged loop of more than
// 255 passes has a 16-bit `k`, which `page_loop` takes next.
bool PageLoops::merge_nest(int header, const PyIntSet& body) {
  const std::vector<std::pair<int, PyIntSet>> loops = tac_cfg::natural_loops(cfg_);
  const PyIntSet* inner_body = nullptr;
  int inner_header = -1;
  for (const auto& [h, b] : loops) {
    if (h == header || !body.contains(h)) {
      continue;
    }
    if (inner_body != nullptr) {
      return false;
    }
    inner_header = h;
    inner_body = &b;
  }
  if (inner_body == nullptr) {
    return false;
  }
  const std::optional<Counted> outer = counted(header, body);
  const std::optional<Counted> inner = counted(inner_header, *inner_body);
  if (!outer || !inner || !outer->trips || !inner->trips || !body.contains(inner->exit) ||
      !body.contains(inner->pre) || *outer->trips * *inner->trips > 0xFFFF) {
    return false;
  }
  const std::int64_t rows = *outer->trips;
  const std::int64_t cols = *inner->trips;
  const std::int64_t total = rows * cols;
  for (const auto bid : body.items()) {
    const int b = static_cast<int>(bid);
    if (b == header || inner_body->contains(b)) {
      continue;
    }
    const BasicBlock& blk = cfg_.blocks.at(b);
    if (blk.successors.size() != 1) {
      return false;
    }
    for (const auto& ins : blk.instructions) {
      if (!pure(ins) && !asdl::isa<ir::Label, ir::Jump>(ins)) {
        return false;
      }
    }
  }

  start_loop(body);
  ranges_.emplace(outer->iv, std::pair<std::int64_t, std::int64_t>{0, rows - 1});
  ranges_.emplace(inner->iv, std::pair<std::int64_t, std::int64_t>{0, cols - 1});
  std::set<std::pair<int, std::size_t>> skip = control_of(*outer);
  skip.merge(control_of(*inner));
  std::set<std::string, std::less<>> derived;
  std::set<std::string, std::less<>> roots;
  if (!find_addresses(body, skip, derived, roots)) {
    return false;
  }
  for (const auto& r : roots) {
    const Form f = *form_of(ir::Var{.name = r});
    const auto coefficient = [&](const std::string& iv) {
      const auto it = f.ivs.find(iv);
      return it == f.ivs.end() ? std::uint16_t{0} : static_cast<std::uint16_t>(it->second);
    };
    if (width(ir::Var{.name = r}) != 2 || f.ivs.size() != 2 ||
        coefficient(outer->iv) != static_cast<std::uint16_t>(cols) || coefficient(inner->iv) != 1 ||
        !inner_body->contains(*def_block(r)) || def_block(r) == inner_header) {
      return false;
    }
  }

  const bool byte_counter = total <= 255;
  const c99::Type_data_type k_type = byte_counter ? c99::Type_data_type{c99::UChar{}} : c99::Type_data_type{c99::UInt{}};
  const auto k_const = [&](std::int64_t v) {
    return byte_counter ? ir::Type_val{ir::Constant{.const_ = ir::ConstUChar{static_cast<std::uint8_t>(v)}}}
                        : ir::Type_val{ir::Constant{.const_ = ir::ConstUInt{static_cast<std::uint16_t>(v)}}};
  };
  // Each base is computed once, before the merged loop.
  Instrs init;
  std::map<std::string, std::pair<ir::Type_val, std::uint16_t>, std::less<>> base_of;
  for (const auto& r : roots) {
    Form f = *form_of(ir::Var{.name = r});
    f.ivs.clear();
    // A static object's address plus a constant stays apart, so that the
    // access is `o+c,X`.
    std::uint16_t offset = 0;
    if (byte_counter && f.terms.size() == 1 && f.terms.begin()->first.front() == '&' &&
        f.terms.begin()->second == 1) {
      offset = static_cast<std::uint16_t>(f.constant);
      f.constant = 0;
    }
    const std::optional<ir::Type_val> v = emit_sum(f, symbols_.at(r).type, r, init);
    if (!v) {
      return false;
    }
    base_of.insert_or_assign(r, std::pair{*v, offset});
  }

  const std::string k = fresh(version_base(inner->iv), k_type);
  const std::string kn = fresh(version_base(inner->iv), k_type);
  rebuild_header(*inner,
                 {ir::Phi{.dst = ir::Var{.name = k},
                          .args = {ir::PhiArg{.pred_label = inner->pre_label, .source = k_const(0)},
                                   ir::PhiArg{.pred_label = inner->latch_label, .source = ir::Var{.name = kn}}}}},
                 derived);
  cfg_.blocks.find(inner_header)
      ->instructions.push_back(ir::JumpIfCmp{.op = ir::GreaterOrEqual{},
                                             .src1 = ir::Var{.name = k},
                                             .src2 = k_const(total),
                                             .target = inner->exit_label});
  rebuild_header(*outer, {}, derived);

  for (const auto bid : body.items()) {
    const int b = static_cast<int>(bid);
    if (b == header || b == inner_header) {
      continue;
    }
    BasicBlock& blk = *cfg_.blocks.find(b);
    Instrs out;
    for (std::size_t i = 0; i < blk.instructions.size(); ++i) {
      auto& ins = blk.instructions[i];
      const std::optional<std::string_view> d = framework::dst_name(ins);
      const bool last = i + 1 == blk.instructions.size();
      if (d && (outer->step_chain.contains(*d) || inner->step_chain.contains(*d))) {
        continue;
      }
      if (d && roots.contains(*d)) {
        const std::string r(*d);
        const auto& [base, offset] = base_of.at(r);
        ir::Type_val index = ir::Var{.name = k};
        if (byte_counter) {
          const ir::Var z{.name = fresh(r + ".pl", c99::UInt{})};
          out.push_back(ir::ZeroExtend{.src = ir::Var{.name = k}, .dst = z});
          index = z;
        }
        if (offset == 0) {
          out.push_back(ir::Binary{.op = ir::Add{}, .src1 = base, .src2 = index, .dst = ir::Var{.name = r}});
        } else {
          const ir::Var t{.name = fresh(r + ".pl", symbols_.at(r).type)};
          out.push_back(ir::Binary{.op = ir::Add{}, .src1 = base, .src2 = index, .dst = t});
          out.push_back(ir::Binary{.op = ir::Add{}, .src1 = t,
                                   .src2 = ir::Constant{.const_ = ir::ConstUInt{offset}},
                                   .dst = ir::Var{.name = r}});
        }
        continue;
      }
      if (d && derived.contains(*d)) {
        continue;
      }
      if (b == inner->latch && last) {
        out.push_back(ir::Binary{.op = ir::Add{}, .src1 = ir::Var{.name = k}, .src2 = k_const(1), .dst = ir::Var{.name = kn}});
      }
      if (b == outer->latch && last) {
        out.push_back(ir::Jump{.target = outer->exit_label});
        continue;
      }
      out.push_back(std::move(ins));
    }
    if (b == inner->pre) {
      const bool jumps = !out.empty() && tac_cfg::is_terminator(out.back());
      out.insert(out.end() - (jumps ? 1 : 0), init.begin(), init.end());
    }
    blk.instructions = std::move(out);
  }
  // After the merged loop, the outer counter holds its trip count.
  const bool outer_unsigned = is_unsigned(ir::Var{.name = outer->iv}, &symbols_).value_or(true);
  const ir::Type_val rows_val{*narrow_constant(ir::Constant{.const_ = ir::ConstInt{rows}},
                                               outer->iv_width, outer_unsigned)};
  replace_after(outer->iv, rows_val);
  return true;
}

// Returns the accesses of the counted loop `loop`, in the order each
// pass makes them, when the loop is fusable, or none otherwise. A
// fusable loop's body runs straight through from the header to the
// latch, and does nothing but read and write bytes at the counter plus
// a base and compute values. Each value stored is a constant, an
// invariant, or a byte the same pass read, and nothing outside the body
// reads a value the body computes. Fills `derived` with the counter and
// the values computed from it. The forms are those of the loop that
// `enter_counted` last made the current one, which has to be `loop`.
std::optional<std::vector<PageLoops::Access>> PageLoops::fusable_accesses(
    const Counted& loop, const PyIntSet& body, std::set<std::string, std::less<>>& derived) {
  const std::set<std::pair<int, std::size_t>> skip = control_of(loop);
  std::vector<int> chain{loop.header};
  for (int b = *(std::find(cfg_.block_order.begin(), cfg_.block_order.end(), loop.header) + 1);;) {
    chain.push_back(b);
    if (b == loop.latch) {
      break;
    }
    const BasicBlock& blk = cfg_.blocks.at(b);
    if (blk.successors.size() != 1 || chain.size() > body.size()) {
      return std::nullopt;
    }
    b = blk.successors.front();
  }
  if (chain.size() != body.size()) {
    return std::nullopt;
  }
  std::vector<Access> accesses;
  std::map<std::string, std::size_t, std::less<>> loads;
  // The values the body computes, which no instruction outside the body
  // may read. The counter is read after the loop as its trip count
  // (`replace_after`), and a loaded byte only by the body's stores.
  std::set<std::string, std::less<>> defined;
  derived = {loop.iv};
  const auto reads_derived = [&](const ir::Type_instruction& ins) {
    for (const std::string_view u : uses_in(ins)) {
      if (derived.contains(u)) {
        return true;
      }
    }
    return false;
  };
  // The form of the counter plus a base, or none for any other address.
  const auto stepped = [&](std::optional<Form> f) -> std::optional<Form> {
    if (!f || f->ivs.size() != 1 || f->ivs.begin()->second != 1) {
      return std::nullopt;
    }
    return f;
  };
  const auto indexed = [&](const std::string& obj, const ir::Type_val& index, asdl::Int offset) {
    std::optional<Form> f = form_of(index);
    if (f) {
      f->add(Form{.constant = static_cast<std::int64_t>(offset), .terms = {{"&" + obj, 1}}}, 1);
    }
    return stepped(f);
  };
  // Records in `a` the value that its store writes, and returns false
  // when `src` is neither invariant nor a byte that an earlier load of
  // the pass read.
  const auto stored = [&](Access& a, const ir::Type_val& src) {
    if (const auto* v = std::get_if<ir::Var>(&src); v != nullptr && loads.contains(v->name)) {
      a.loaded = loads.at(v->name);
      return true;
    }
    if (!invariant(src)) {
      return false;
    }
    a.value = src;
    return true;
  };
  for (const int b : chain) {
    const auto& instrs = cfg_.blocks.at(b).instructions;
    for (std::size_t i = 0; i < instrs.size(); ++i) {
      if (skip.contains({b, i})) {
        continue;
      }
      const auto& ins = instrs[i];
      Access a{.at = {b, i}};
      if (asdl::isa<ir::Label, ir::Jump>(ins)) {
        continue;
      }
      if (pure(ins)) {
        const std::string d(*framework::dst_name(ins));
        defined.insert(d);
        if (reads_derived(ins)) {
          derived.insert(d);
        }
        continue;
      }
      if (const auto* l = std::get_if<ir::Load>(&ins)) {
        std::optional<Form> f = stepped(form_of(l->src_ptr));
        if (l->is_volatile || width(l->dst) != 1 || !f) {
          return std::nullopt;
        }
        a.address = *f;
        loads.insert_or_assign(std::get<ir::Var>(l->dst).name, accesses.size());
      } else if (const auto* il = std::get_if<ir::IndexedLoad>(&ins)) {
        std::optional<Form> f = indexed(il->name, il->index, il->offset);
        if (il->is_volatile || il->plane != 0 || width(il->dst) != 1 || !f) {
          return std::nullopt;
        }
        a.address = *f;
        loads.insert_or_assign(std::get<ir::Var>(il->dst).name, accesses.size());
      } else if (const auto* s = std::get_if<ir::Store>(&ins)) {
        std::optional<Form> f = stepped(form_of(s->dst_ptr));
        if (s->is_volatile || width(s->src) != 1 || !f || !stored(a, s->src)) {
          return std::nullopt;
        }
        a.store = true;
        a.address = *f;
      } else if (const auto* is = std::get_if<ir::IndexedSymbolStore>(&ins)) {
        std::optional<Form> f = indexed(is->name, is->index, is->offset);
        if (is->is_volatile || width(is->src) != 1 || !f || !stored(a, is->src)) {
          return std::nullopt;
        }
        a.store = true;
        a.address = *f;
      } else {
        return std::nullopt;
      }
      accesses.push_back(std::move(a));
    }
  }
  for (const auto& [name, _] : loads) {
    for (const auto& [ub, pos] : uses(name)) {
      const auto& ins = cfg_.blocks.at(ub).instructions[pos];
      if (!body.contains(ub) || !asdl::isa<ir::Store, ir::IndexedSymbolStore>(ins)) {
        return std::nullopt;
      }
    }
  }
  for (const auto& n : defined) {
    for (const auto& [ub, _] : uses(n)) {
      if (!body.contains(ub)) {
        return std::nullopt;
      }
    }
  }
  if (accesses.empty()) {
    return std::nullopt;
  }
  return accesses;
}

// Makes the counted loop `loop` the loop being rewritten, with its
// counter running from 0 to one less than its trip count.
void PageLoops::enter_counted(const Counted& loop, const PyIntSet& body) {
  start_loop(body);
  ranges_.emplace(loop.iv, std::pair<std::int64_t, std::int64_t>{0, *loop.trips - 1});
}

std::optional<std::int64_t> PageLoops::fixed_address(const std::string& obj) const {
  const Symbol* sym = symbols_.find(obj);
  const auto* attr = sym != nullptr ? std::get_if<StaticAttr>(&sym->attrs) : nullptr;
  return attr != nullptr && attr->address ? std::optional<std::int64_t>(*attr->address) : std::nullopt;
}

// Returns `f` with the address of each object at a fixed address
// (`[[c6502::address]]`) added into its constant.
Form PageLoops::resolved(Form f) const {
  for (auto it = f.terms.begin(); it != f.terms.end();) {
    const std::optional<std::int64_t> at =
        it->first.front() == '&' ? fixed_address(it->first.substr(1)) : std::nullopt;
    if (at) {
      f.constant += it->second * *at;
      it = f.terms.erase(it);
    } else {
      ++it;
    }
  }
  return f;
}

// Fuses the counted loop with `header` with the counted loop that
// follows it, when the second makes the accesses the first would make
// if it ran on. Where N1 and N2 are the two loops' trip counts, pass j
// of the second reads and writes, in the same order and with the same
// values, the bytes that pass N1 + j of the first would. The first loop
// then runs N1 + N2 passes, and the second loop is removed. Between the
// loops there may be only code whose one effect is the values it
// computes.
//
// The bases of the two loops are compared as numbers where an object
// has a fixed address, so `MAP_PACKED[i]` for 13 pages at 0xA900 and
// then `OBJ_HP[j]` for one page at 0xB600 fuse into one walk from
// 0xA900 to 0xB6FF. Where the two loops' bases name different objects,
// the fused loop's base is the number, so that no later pass treats an
// access past the first object's end as an access of that object.
bool PageLoops::fuse_next(int header, const PyIntSet& body) {
  const std::optional<Counted> first = counted(header, body);
  if (!first || !first->trips) {
    return false;
  }
  std::optional<Counted> second;
  const PyIntSet* second_body = nullptr;
  const std::vector<std::pair<int, PyIntSet>> loops = tac_cfg::natural_loops(cfg_);
  for (const auto& [h, b] : loops) {
    if (h == header || body.contains(h) || b.contains(header)) {
      continue;
    }
    std::optional<Counted> c = counted(h, b);
    if (c && c->trips && c->pre == first->exit) {
      second = std::move(c);
      second_body = &b;
      break;
    }
  }
  if (!second) {
    return false;
  }
  for (const auto& ins : cfg_.blocks.at(first->exit).instructions) {
    if (!pure(ins) && !asdl::isa<ir::Label, ir::Jump>(ins)) {
      return false;
    }
  }
  const std::int64_t n1 = *first->trips;
  const std::int64_t total = n1 + *second->trips;
  const bool iv_unsigned = is_unsigned(ir::Var{.name = first->iv}, &symbols_).value_or(false);
  const int bits = 8 * first->iv_width;
  if (total > (iv_unsigned ? (std::int64_t{1} << bits) - 1 : (std::int64_t{1} << (bits - 1)) - 1)) {
    return false;
  }
  std::set<std::string, std::less<>> later_derived;
  enter_counted(*second, *second_body);
  const std::optional<std::vector<Access>> later = fusable_accesses(*second, *second_body, later_derived);
  if (!later) {
    return false;
  }
  // The rewrite below reads the first loop's forms, so it stays the
  // current loop from here on.
  std::set<std::string, std::less<>> earlier_derived;
  enter_counted(*first, body);
  const std::optional<std::vector<Access>> earlier = fusable_accesses(*first, body, earlier_derived);
  if (!earlier || earlier->size() != later->size()) {
    return false;
  }
  std::vector<Form> bases;
  for (std::size_t k = 0; k < earlier->size(); ++k) {
    const Access& a = (*earlier)[k];
    const Access& b = (*later)[k];
    if (a.store != b.store || a.loaded != b.loaded || a.value != b.value) {
      return false;
    }
    Form base_a = a.address;
    base_a.ivs.clear();
    Form base_b = b.address;
    base_b.ivs.clear();
    Form diff = resolved(base_b);
    diff.add(resolved(base_a), -1);
    if (!diff.terms.empty() || ((diff.constant - n1) & 0xFFFF) != 0) {
      return false;
    }
    bases.push_back(base_a.terms != base_b.terms ? resolved(base_a) : base_a);
  }

  const c99::Type_data_type ptr = c99::Pointer{.referenced_type = c99::UChar{}};
  Instrs init;
  std::vector<ir::Type_val> base_vals;
  for (const Form& f : bases) {
    const std::optional<ir::Type_val> v = emit_sum(f, ptr, first->iv, init);
    if (!v) {
      return false;
    }
    base_vals.push_back(*v);
  }
  std::map<std::pair<int, std::size_t>, std::size_t> access_at;
  for (std::size_t k = 0; k < earlier->size(); ++k) {
    access_at.emplace((*earlier)[k].at, k);
  }
  for (const auto bid : body.items()) {
    BasicBlock& blk = *cfg_.blocks.find(static_cast<int>(bid));
    Instrs out;
    for (std::size_t i = 0; i < blk.instructions.size(); ++i) {
      const auto it = access_at.find({static_cast<int>(bid), i});
      if (it == access_at.end()) {
        out.push_back(std::move(blk.instructions[i]));
        continue;
      }
      ir::Type_val index = ir::Var{.name = first->iv};
      if (first->iv_width == 1) {
        const ir::Var z{.name = fresh(first->iv + ".fz", c99::UInt{})};
        out.push_back(ir::ZeroExtend{.src = index, .dst = z});
        index = z;
      }
      const ir::Var p{.name = fresh(first->iv + ".fp", ptr)};
      out.push_back(ir::Binary{.op = ir::Add{}, .src1 = base_vals[it->second], .src2 = index, .dst = p});
      const auto& ins = blk.instructions[i];
      if (const auto* l = std::get_if<ir::Load>(&ins)) {
        out.push_back(ir::Load{.src_ptr = p, .dst = l->dst});
      } else if (const auto* il = std::get_if<ir::IndexedLoad>(&ins)) {
        out.push_back(ir::Load{.src_ptr = p, .dst = il->dst});
      } else if (const auto* s = std::get_if<ir::Store>(&ins)) {
        out.push_back(ir::Store{.src = s->src, .dst_ptr = p});
      } else {
        out.push_back(ir::Store{.src = std::get<ir::IndexedSymbolStore>(ins).src, .dst_ptr = p});
      }
    }
    blk.instructions = std::move(out);
  }
  BasicBlock& pre = *cfg_.blocks.find(first->pre);
  const bool jumps = !pre.instructions.empty() && tac_cfg::is_terminator(pre.instructions.back());
  pre.instructions.insert(pre.instructions.end() - (jumps ? 1 : 0), init.begin(), init.end());
  const ir::Type_instruction phi = cfg_.blocks.at(header).instructions[1];
  rebuild_header(*first, {phi}, {});
  cfg_.blocks.find(header)->instructions.push_back(ir::JumpIfCmp{
      .op = ir::GreaterOrEqual{},
      .src1 = ir::Var{.name = first->iv},
      .src2 = *narrow_constant(ir::Constant{.const_ = ir::ConstInt{total}}, first->iv_width, iv_unsigned),
      .target = first->exit_label});
  const auto trip_value = [&](const Counted& loop) {
    const bool u = is_unsigned(ir::Var{.name = loop.iv}, &symbols_).value_or(true);
    return ir::Type_val{*narrow_constant(ir::Constant{.const_ = ir::ConstInt{*loop.trips}}, loop.iv_width, u)};
  };
  replace_after(first->iv, trip_value(*first));

  region_ = second_body;
  replace_after(second->iv, trip_value(*second));
  rebuild_header(*second, {}, later_derived);
  cfg_.blocks.find(second->header)->instructions.push_back(ir::Jump{.target = second->exit_label});
  auto& order = cfg_.block_order;
  for (const auto bid : second_body->items()) {
    if (static_cast<int>(bid) != second->header) {
      order.erase(std::find(order.begin(), order.end(), static_cast<int>(bid)));
    }
  }
  return true;
}

// Merges a nest of loops first, since a merged loop of more than 255
// passes is a loop for `page_loop` on the next round. Fuses two loops in
// a row next, so that `page_loop` takes the fused loop.
std::optional<ir::Function> PageLoops::run() {
  const std::vector<std::pair<int, PyIntSet>> loops = tac_cfg::natural_loops(cfg_);
  for (const auto& [header, body] : loops) {
    if (merge_nest(header, body)) {
      return tac_cfg::cfg_to_function(fn_, cfg_);
    }
  }
  for (const auto& [header, body] : loops) {
    if (fuse_next(header, body)) {
      return tac_cfg::cfg_to_function(fn_, cfg_);
    }
  }
  for (const auto& [header, body] : loops) {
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

// Returns `fn` without the Phis whose values nothing but such Phis
// reads. SSA construction gives a loop's header a Phi for each local
// declared in its body, such as `t` in `uint8_t t = a[y][x]; ...`, and
// dead-store elimination drops them only later in the round, after
// `counted` has returned none for a header with a Phi besides its
// counter's.
ir::Function without_dead_phis(const ir::Function& fn) {
  std::set<std::string, std::less<>> live;
  std::map<std::string, const ir::Type_instruction*, std::less<>> phis;
  std::vector<std::string> work;
  for (const auto& ins : fn.instructions) {
    if (const auto* phi = std::get_if<ir::Phi>(&ins)) {
      phis.emplace(std::get<ir::Var>(phi->dst).name, &ins);
      continue;
    }
    for (const std::string_view u : uses_in(ins)) {
      if (live.emplace(u).second) {
        work.emplace_back(u);
      }
    }
  }
  while (!work.empty()) {
    const std::string name = std::move(work.back());
    work.pop_back();
    const auto it = phis.find(name);
    if (it == phis.end()) {
      continue;
    }
    for (const std::string_view u : uses_in(*it->second)) {
      if (live.emplace(u).second) {
        work.emplace_back(u);
      }
    }
  }
  framework::Instrs out;
  for (const auto& ins : fn.instructions) {
    const auto* phi = std::get_if<ir::Phi>(&ins);
    if (phi == nullptr || live.contains(std::get<ir::Var>(phi->dst).name)) {
      out.push_back(ins);
    }
  }
  return framework::with_instructions(fn, std::move(out));
}

}  // namespace

tac_ast::Function make_page_loops(tac_ast::Function fn, const PassContext& ctx) {
  if (ctx.ssa_dsts == nullptr || ctx.ssa_dsts->empty() || ctx.symbols == nullptr) {
    return fn;
  }
  int label_counter = first_label_number(fn);
  // Each rewrite moves blocks and instructions, so the analysis starts
  // again from the new function after each one. A rewritten loop no
  // longer has a 16-bit counter, and a merged nest is one loop, so the
  // rounds end.
  ir::Function work = without_dead_phis(fn);
  bool changed = false;
  for (int round = 0; round < 64; ++round) {
    PageLoops pass(work, ctx, label_counter);
    std::optional<ir::Function> out = pass.run();
    if (!out) {
      break;
    }
    work = std::move(*out);
    changed = true;
  }
  return changed ? work : fn;
}

}  // namespace c6502::passes
