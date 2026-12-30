#include "passes/inline_string_form.h"

#include <algorithm>
#include <functional>
#include <iterator>
#include <map>
#include <set>
#include <utility>
#include <vector>

#include "errors.h"
#include "parser_descent.h"
#include "passes/constant_expression.h"
#include "passes/inline_string.h"
#include "passes/type_checker.h"
#include "passes/type_checking_types.h"

namespace c6502::passes::inline_string {

namespace {

namespace ir = ::c6502::c99_ast;
namespace tac = ::c6502::tac_ast;
using ::c6502::asdl::as;
using Names = std::set<std::string, std::less<>>;

const ir::Type_exp& strip_casts(const ir::Type_exp& exp) {
  const ir::Type_exp* e = &exp;
  while (const auto* c = as<ir::Cast>(*e)) {
    e = &*c->exp;
  }
  return *e;
}

bool names_var(const ir::Type_exp& exp, const std::string& name) {
  const auto* v = as<ir::Var>(strip_casts(exp));
  return v != nullptr && v->name == name;
}

// Calls `on_stmt` on each statement of `block` and `on_decl` on each
// object it declares, those in nested statements included.
void walk_body(const ir::Type_block& block,
               const std::function<void(const ir::Type_statement&)>& on_stmt,
               const std::function<void(const ir::Type_var_decl&)>& on_decl) {
  std::function<void(const ir::Type_statement&)> stmt;
  const auto blk = [&](const ir::Type_block& b) {
    for (const auto& item : std::get<ir::Block>(b).block_item) {
      if (const auto* s = as<ir::S>(item)) {
        stmt(*s->statement);
      } else if (const auto* v = as<ir::VarDecl>(*std::get<ir::D>(item).declaration)) {
        on_decl(v->var_decl);
      }
    }
  };
  stmt = [&](const ir::Type_statement& s) {
    on_stmt(s);
    if (const auto* i = as<ir::IfStmt>(s)) {
      stmt(*i->then_clause);
      if (i->else_clause) {
        stmt(**i->else_clause);
      }
    } else if (const auto* c = as<ir::Compound>(s)) {
      blk(*c->block);
    } else if (const auto* w = as<ir::WhileStmt>(s)) {
      stmt(*w->body);
    } else if (const auto* d = as<ir::DoWhileStmt>(s)) {
      stmt(*d->body);
    } else if (const auto* f = as<ir::ForStmt>(s)) {
      if (const auto* decls = as<ir::InitDecl>(f->init)) {
        for (const auto& vd : decls->var_decls) {
          on_decl(vd);
        }
      }
      stmt(*f->body);
    } else if (const auto* sw = as<ir::SwitchStmt>(s)) {
      stmt(*sw->body);
    } else if (const auto* cs = as<ir::CaseStmt>(s)) {
      stmt(*cs->body);
    } else if (const auto* ds = as<ir::DefaultStmt>(s)) {
      stmt(*ds->body);
    } else if (const auto* l = as<ir::LabeledStmt>(s)) {
      stmt(*l->statement);
    }
  };
  blk(block);
}

bool is_zero(const ir::Type_exp& exp) {
  try {
    return constant_expression::evaluate_integer_constant_expression(exp).first == 0;
  } catch (const CompileError&) {
    return false;
  }
}

// Returns whether `exp`, without its casts, is a call that passes
// `param` to the inline-string parameter of the function it calls.
bool passes_on(const ir::Type_exp& exp, const std::string& param,
               const OrderedMap<std::string, std::size_t>& inline_params) {
  const auto* call = as<ir::FunctionCall>(strip_casts(exp));
  if (call == nullptr) {
    return false;
  }
  const std::size_t* i = inline_params.find(call->name);
  return i != nullptr && *i < call->args.size() && names_var(call->args[*i], param);
}

// The facts the proof has established at a point of the body. `at_nul`
// is that the last thing to happen to the parameter was a test that
// found the byte it points at zero. `chars` holds the locals proven to
// hold that byte, as `c` does after `c = *text`, so that a later test of
// them counts.
struct State {
  bool reached = false;
  bool at_nul = false;
  Names chars;

  bool operator==(const State&) const = default;
};

State meet(const State& a, const State& b) {
  if (!a.reached) {
    return b;
  }
  if (!b.reached) {
    return a;
  }
  State out{.reached = true, .at_nul = a.at_nul && b.at_nul};
  std::set_intersection(a.chars.begin(), a.chars.end(), b.chars.begin(), b.chars.end(),
                        std::inserter(out.chars, out.chars.end()));
  return out;
}

// The targets of `break` and `continue`: a loop, or a switch, which
// also gives the state its `case` and `default` labels are entered in,
// and, for a switch on the byte the parameter points at, the state of
// its `case 0`.
struct Target {
  bool is_switch = false;
  State entry;
  std::optional<State> zero_entry;
  State breaks;
  State continues;
};

// A forward dataflow over the structured body, which iterates each loop
// and the whole body (for the `goto`s) until the states stop changing.
// The states only lose facts as the iterations go on, and there are
// finitely many, so the iterations end.
class Prover {
 public:
  Prover(std::string param, Names trackable, const NameSet& noreturn)
      : param_(std::move(param)), trackable_(std::move(trackable)), noreturn_(noreturn) {}

  // Returns none when every return is proven, and otherwise the return
  // the proof fails at, as its number among the body's `return`
  // statements from 1, or 0 for the end of the body.
  std::optional<long> run(const ir::Type_block& body) {
    number_returns(body);
    for (int pass = 0; pass < 64; ++pass) {
      proven_.clear();
      goto_out_.clear();
      State start{.reached = true};
      const State end = block(body, start);
      if (goto_out_ == goto_in_) {
        for (const auto& [ret, n] : numbers_) {
          const auto it = proven_.find(ret);
          if (it != proven_.end() && !it->second) {
            return n;
          }
        }
        if (end.reached && !end.at_nul) {
          return 0;
        }
        return std::nullopt;
      }
      goto_in_ = goto_out_;
    }
    return 0;
  }

 private:
  void number_returns(const ir::Type_block& body) {
    long n = 0;
    walk_body(
        body,
        [&](const ir::Type_statement& s) {
          if (const auto* r = as<ir::Return>(s)) {
            numbers_.emplace(r, ++n);
          }
        },
        [](const ir::Type_var_decl&) {});
  }

  // Returns the state after `exp` when its value is the byte the
  // parameter points at, and none otherwise.
  std::optional<State> char_of(const ir::Type_exp& exp, const State& s) {
    const ir::Type_exp& e = strip_casts(exp);
    if (const auto* d = as<ir::Dereference>(e)) {
      if (names_var(*d->exp, param_)) {
        return s;
      }
      return std::nullopt;
    }
    if (const auto* sub = as<ir::Subscript>(e)) {
      if ((names_var(*sub->array, param_) && is_zero(*sub->index)) ||
          (names_var(*sub->index, param_) && is_zero(*sub->array))) {
        return s;
      }
      return std::nullopt;
    }
    if (const auto* v = as<ir::Var>(e)) {
      if (s.chars.contains(v->name)) {
        return s;
      }
      return std::nullopt;
    }
    if (const auto* a = as<ir::Assignment>(e)) {
      const auto* v = as<ir::Var>(*a->lval);
      if (v == nullptr || v->name == param_) {
        return std::nullopt;
      }
      auto after = char_of(*a->rval, s);
      if (after) {
        after->chars.erase(v->name);
        if (trackable_.contains(v->name)) {
          after->chars.insert(v->name);
        }
      }
      return after;
    }
    if (const auto* c = as<ir::Comma>(e)) {
      return char_of(*c->right, eval(*c->left, s));
    }
    return std::nullopt;
  }

  State changed(State s) {
    s.at_nul = false;
    s.chars.clear();
    return s;
  }

  // The state after an assignment of some value to `lval`.
  State assigned(const ir::Type_exp& lval, State s) {
    if (const auto* v = as<ir::Var>(lval)) {
      if (v->name == param_) {
        return changed(std::move(s));
      }
      s.chars.erase(v->name);
      return s;
    }
    return eval(lval, std::move(s));
  }

  // Returns the state after evaluating `exp` for its side effects.
  State eval(const ir::Type_exp& exp, State s) {
    if (!s.reached) {
      return s;
    }
    switch (ir::kind(exp)) {
      case ir::Kind_exp::Constant:
      case ir::Kind_exp::String:
      case ir::Kind_exp::Var:
      case ir::Kind_exp::SizeOfExp:
      case ir::Kind_exp::SizeOfType:
        return s;
      case ir::Kind_exp::Cast:
        return eval(*std::get<ir::Cast>(exp).exp, std::move(s));
      case ir::Kind_exp::Unary:
        return eval(*std::get<ir::Unary>(exp).exp, std::move(s));
      case ir::Kind_exp::Binary: {
        const auto& b = std::get<ir::Binary>(exp);
        if (as<ir::LogicalAnd>(b.op) != nullptr || as<ir::LogicalOr>(b.op) != nullptr) {
          auto [t, f] = cond(exp, std::move(s));
          return meet(t, f);
        }
        return eval(*b.right, eval(*b.left, std::move(s)));
      }
      case ir::Kind_exp::Assignment: {
        const auto& a = std::get<ir::Assignment>(exp);
        if (auto after = char_of(exp, s)) {
          return *after;
        }
        return assigned(strip_casts(*a.lval), eval(*a.rval, std::move(s)));
      }
      case ir::Kind_exp::CompoundAssignment: {
        const auto& a = std::get<ir::CompoundAssignment>(exp);
        return assigned(strip_casts(*a.lval), eval(*a.rval, std::move(s)));
      }
      case ir::Kind_exp::Postfix:
        return assigned(strip_casts(*std::get<ir::Postfix>(exp).operand), std::move(s));
      case ir::Kind_exp::Prefix:
        return assigned(strip_casts(*std::get<ir::Prefix>(exp).operand), std::move(s));
      case ir::Kind_exp::Conditional: {
        const auto& c = std::get<ir::Conditional>(exp);
        auto [t, f] = cond(*c.condition, std::move(s));
        return meet(eval(*c.true_clause, std::move(t)), eval(*c.false_clause, std::move(f)));
      }
      case ir::Kind_exp::FunctionCall: {
        const auto& call = std::get<ir::FunctionCall>(exp);
        for (const auto& a : call.args) {
          s = eval(a, std::move(s));
        }
        if (noreturn_.contains(call.name)) {
          return State{};
        }
        return s;
      }
      case ir::Kind_exp::IndirectCall: {
        const auto& call = std::get<ir::IndirectCall>(exp);
        s = eval(*call.callee, std::move(s));
        for (const auto& a : call.args) {
          s = eval(a, std::move(s));
        }
        return s;
      }
      case ir::Kind_exp::Dereference:
        return eval(*std::get<ir::Dereference>(exp).exp, std::move(s));
      case ir::Kind_exp::AddressOf:
        return eval(*std::get<ir::AddressOf>(exp).exp, std::move(s));
      case ir::Kind_exp::Subscript: {
        const auto& sub = std::get<ir::Subscript>(exp);
        return eval(*sub.index, eval(*sub.array, std::move(s)));
      }
      case ir::Kind_exp::InitList:
        for (const auto& item : std::get<ir::InitList>(exp).items) {
          s = eval(item, std::move(s));
        }
        return s;
      case ir::Kind_exp::Designation:
        return eval(*std::get<ir::Designation>(exp).init, std::move(s));
      case ir::Kind_exp::StructUpdate: {
        const auto& u = std::get<ir::StructUpdate>(exp);
        s = eval(*u.base, std::move(s));
        for (const auto& update : u.updates) {
          s = eval(update, std::move(s));
        }
        return s;
      }
      case ir::Kind_exp::Dot:
        return eval(*std::get<ir::Dot>(exp).operand, std::move(s));
      case ir::Kind_exp::Arrow:
        return eval(*std::get<ir::Arrow>(exp).operand, std::move(s));
      case ir::Kind_exp::Comma: {
        const auto& c = std::get<ir::Comma>(exp);
        return eval(*c.right, eval(*c.left, std::move(s)));
      }
      case ir::Kind_exp::CompoundLiteral:
        return eval(*std::get<ir::CompoundLiteral>(exp).init, std::move(s));
    }
    return s;
  }

  // Returns the states where `exp`, as a condition, is true and false.
  std::pair<State, State> cond(const ir::Type_exp& exp, State s) {
    if (!s.reached) {
      return {s, s};
    }
    const ir::Type_exp& e = strip_casts(exp);
    if (auto after = char_of(e, s)) {
      State f = *after;
      f.at_nul = true;
      return {std::move(*after), std::move(f)};
    }
    if (const auto* u = as<ir::Unary>(e); u != nullptr && as<ir::LogicalNot>(u->op) != nullptr) {
      auto [t, f] = cond(*u->exp, std::move(s));
      return {std::move(f), std::move(t)};
    }
    if (const auto* b = as<ir::Binary>(e)) {
      const bool equal = as<ir::Equal>(b->op) != nullptr;
      const bool not_equal = as<ir::NotEqual>(b->op) != nullptr;
      if (equal || not_equal) {
        std::optional<State> after;
        if (is_zero(*b->right)) {
          after = char_of(*b->left, s);
        } else if (is_zero(*b->left)) {
          after = char_of(*b->right, s);
        }
        if (after) {
          State zero = *after;
          zero.at_nul = true;
          if (equal) {
            return {std::move(zero), std::move(*after)};
          }
          return {std::move(*after), std::move(zero)};
        }
      }
      if (as<ir::LogicalAnd>(b->op) != nullptr) {
        auto [lt, lf] = cond(*b->left, std::move(s));
        auto [rt, rf] = cond(*b->right, std::move(lt));
        return {std::move(rt), meet(lf, rf)};
      }
      if (as<ir::LogicalOr>(b->op) != nullptr) {
        auto [lt, lf] = cond(*b->left, std::move(s));
        auto [rt, rf] = cond(*b->right, std::move(lf));
        return {meet(lt, rt), std::move(rf)};
      }
    }
    if (const auto* c = as<ir::Comma>(e)) {
      return cond(*c->right, eval(*c->left, std::move(s)));
    }
    if (const auto* c = as<ir::Conditional>(e)) {
      auto [ct, cf] = cond(*c->condition, std::move(s));
      auto [xt, xf] = cond(*c->true_clause, std::move(ct));
      auto [yt, yf] = cond(*c->false_clause, std::move(cf));
      return {meet(xt, yt), meet(xf, yf)};
    }
    State after = eval(exp, std::move(s));
    return {after, after};
  }

  State declare(const ir::Type_var_decl& vd, State s) {
    if (!vd.init) {
      s.chars.erase(vd.name);
      return s;
    }
    if (auto after = char_of(*vd.init, s)) {
      after->chars.erase(vd.name);
      if (trackable_.contains(vd.name)) {
        after->chars.insert(vd.name);
      }
      return *after;
    }
    s = eval(*vd.init, std::move(s));
    s.chars.erase(vd.name);
    return s;
  }

  State block(const ir::Type_block& b, State s) {
    for (const auto& item : std::get<ir::Block>(b).block_item) {
      if (const auto* st = as<ir::S>(item)) {
        s = statement(*st->statement, std::move(s));
      } else if (const auto* d = as<ir::D>(item)) {
        if (const auto* v = as<ir::VarDecl>(*d->declaration)) {
          if (s.reached) {
            s = declare(v->var_decl, std::move(s));
          }
        }
      }
    }
    return s;
  }

  Target* innermost(bool want_switch) {
    for (auto it = targets_.rbegin(); it != targets_.rend(); ++it) {
      if (!want_switch && (*it)->is_switch) {
        continue;
      }
      if (want_switch && !(*it)->is_switch) {
        continue;
      }
      return *it;
    }
    return nullptr;
  }

  // Runs one loop to its fixed point. `step` runs the loop from the
  // state at its head and returns the state that goes back to the head,
  // and sets `exit` to the state that leaves by the test.
  State loop(const State& entry, const std::function<State(const State&, Target&, State&)>& step) {
    State head = entry;
    for (int i = 0; i < 64; ++i) {
      Target t;
      State exit;
      targets_.push_back(&t);
      const State back = step(head, t, exit);
      targets_.pop_back();
      const State next = meet(entry, back);
      if (next == head) {
        return meet(exit, t.breaks);
      }
      head = next;
    }
    throw InternalError("the proof of the self-contained form found no fixed point for a loop");
  }

  State statement(const ir::Type_statement& st, State s) {
    switch (ir::kind(st)) {
      case ir::Kind_statement::Return: {
        const auto& r = std::get<ir::Return>(st);
        if (r.exp) {
          s = eval(*r.exp, std::move(s));
        }
        if (s.reached) {
          const auto [it, fresh] = proven_.emplace(&r, s.at_nul);
          if (!fresh) {
            it->second = it->second && s.at_nul;
          }
        }
        return State{};
      }
      case ir::Kind_statement::Expression:
        return eval(std::get<ir::Expression>(st).exp, std::move(s));
      case ir::Kind_statement::IfStmt: {
        const auto& i = std::get<ir::IfStmt>(st);
        auto [t, f] = cond(i.condition, std::move(s));
        State then_out = statement(*i.then_clause, std::move(t));
        State else_out = i.else_clause ? statement(**i.else_clause, std::move(f)) : std::move(f);
        return meet(then_out, else_out);
      }
      case ir::Kind_statement::Compound:
        return block(*std::get<ir::Compound>(st).block, std::move(s));
      case ir::Kind_statement::BreakStmt:
        if (Target* t = targets_.empty() ? nullptr : targets_.back()) {
          t->breaks = meet(t->breaks, s);
        }
        return State{};
      case ir::Kind_statement::ContinueStmt:
        if (Target* t = innermost(false)) {
          t->continues = meet(t->continues, s);
        }
        return State{};
      case ir::Kind_statement::WhileStmt: {
        const auto& w = std::get<ir::WhileStmt>(st);
        return loop(s, [&](const State& head, Target& t, State& exit) {
          auto [yes, no] = cond(w.condition, head);
          exit = std::move(no);
          return meet(statement(*w.body, std::move(yes)), t.continues);
        });
      }
      case ir::Kind_statement::DoWhileStmt: {
        const auto& d = std::get<ir::DoWhileStmt>(st);
        return loop(s, [&](const State& head, Target& t, State& exit) {
          const State end = meet(statement(*d.body, head), t.continues);
          auto [yes, no] = cond(d.condition, end);
          exit = std::move(no);
          return yes;
        });
      }
      case ir::Kind_statement::ForStmt: {
        const auto& f = std::get<ir::ForStmt>(st);
        if (const auto* decls = as<ir::InitDecl>(f.init)) {
          for (const auto& vd : decls->var_decls) {
            s = declare(vd, std::move(s));
          }
        } else if (const auto* init = as<ir::InitExp>(f.init); init != nullptr && init->exp) {
          s = eval(*init->exp, std::move(s));
        }
        return loop(s, [&](const State& head, Target& t, State& exit) {
          State yes = head;
          if (f.condition) {
            auto [y, n] = cond(*f.condition, head);
            yes = std::move(y);
            exit = std::move(n);
          }
          State back = meet(statement(*f.body, std::move(yes)), t.continues);
          if (f.post_clause) {
            back = eval(*f.post_clause, std::move(back));
          }
          return back;
        });
      }
      case ir::Kind_statement::SwitchStmt: {
        const auto& sw = std::get<ir::SwitchStmt>(st);
        Target t{.is_switch = true};
        if (auto after = char_of(sw.control, s)) {
          t.entry = *after;
          t.zero_entry = std::move(*after);
          t.zero_entry->at_nul = true;
        } else {
          t.entry = eval(sw.control, std::move(s));
        }
        targets_.push_back(&t);
        const State end = statement(*sw.body, State{});
        targets_.pop_back();
        State out = meet(end, t.breaks);
        if (!sw.default_label) {
          out = meet(out, t.entry);
        }
        return out;
      }
      case ir::Kind_statement::CaseStmt: {
        const auto& c = std::get<ir::CaseStmt>(st);
        if (Target* t = innermost(true)) {
          s = meet(s, t->zero_entry && is_zero(c.value) ? *t->zero_entry : t->entry);
        }
        return statement(*c.body, std::move(s));
      }
      case ir::Kind_statement::DefaultStmt: {
        if (Target* t = innermost(true)) {
          s = meet(s, t->entry);
        }
        return statement(*std::get<ir::DefaultStmt>(st).body, std::move(s));
      }
      case ir::Kind_statement::Goto: {
        const auto& g = std::get<ir::Goto>(st);
        State& out = goto_out_[g.label];
        out = meet(out, s);
        return State{};
      }
      case ir::Kind_statement::LabeledStmt: {
        const auto& l = std::get<ir::LabeledStmt>(st);
        if (const auto it = goto_in_.find(l.label); it != goto_in_.end()) {
          s = meet(s, it->second);
        }
        return statement(*l.statement, std::move(s));
      }
      case ir::Kind_statement::Null:
        return s;
    }
    return s;
  }

  std::string param_;
  Names trackable_;
  const NameSet& noreturn_;
  std::vector<Target*> targets_;
  std::map<const ir::Return*, long> numbers_;
  std::map<const ir::Return*, bool> proven_;
  std::map<std::string, State, std::less<>> goto_in_;
  std::map<std::string, State, std::less<>> goto_out_;
};

std::string quoted(const std::string& name) {
  return "`" + type_checking::display_name(name) + "`";
}

std::string ordinal(long n) {
  static const char* const kWords[] = {"first",   "second", "third", "fourth", "fifth",
                                       "sixth",   "seventh", "eighth", "ninth", "tenth"};
  if (n >= 1 && n <= 10) {
    return kWords[n - 1];
  }
  return std::to_string(n) + "th";
}

}  // namespace

long returns_of(const ir::Type_block& block) {
  long n = 0;
  walk_body(
      block,
      [&](const ir::Type_statement& s) {
        if (as<ir::Return>(s) != nullptr) {
          ++n;
        }
      },
      [](const ir::Type_var_decl&) {});
  const auto& items = std::get<ir::Block>(block).block_item;
  const ir::S* last = items.empty() ? nullptr : as<ir::S>(items.back());
  if (last == nullptr || as<ir::Return>(*last->statement) == nullptr) {
    ++n;
  }
  return n;
}

bool has_form(const ir::Type_function_decl& fd, std::size_t index,
              const OrderedMap<std::string, std::size_t>& inline_params) {
  if (index >= fd.params.size() || fd.params[index].empty()) {
    return true;
  }
  const std::string& param = fd.params[index];
  std::size_t reads = 0;
  std::size_t passed = 0;
  auto count = [&](const ir::Type_exp& e) {
    if (const auto* v = as<ir::Var>(e); v != nullptr && v->name == param) {
      ++reads;
    }
    if (const auto* call = as<ir::FunctionCall>(e)) {
      const std::size_t* i = inline_params.find(call->name);
      if (i != nullptr && *i < call->args.size() && names_var(call->args[*i], param)) {
        ++passed;
      }
    }
  };
  parser::walk_detail::walk_block_exps(**fd.body, count);
  if (reads != passed) {
    return true;
  }
  // A call that passes the string on never comes back, so the statements
  // after it are reachable only through a label, a `case`, or a
  // `default`. `completes` returns whether control can reach the end of
  // a statement, and sets `own_return` at each reachable return that
  // doesn't pass the string on. `breaks` records a `break` that leaves
  // the innermost loop or switch.
  bool own_return = false;
  bool breaks = false;
  std::function<bool(const ir::Type_statement&)> completes;
  const auto block = [&](const ir::Type_block& b) {
    bool reachable = true;
    for (const auto& item : std::get<ir::Block>(b).block_item) {
      const auto* s = as<ir::S>(item);
      if (s == nullptr) {
        continue;
      }
      if (as<ir::LabeledStmt>(*s->statement) != nullptr ||
          as<ir::CaseStmt>(*s->statement) != nullptr ||
          as<ir::DefaultStmt>(*s->statement) != nullptr) {
        reachable = true;
      }
      if (reachable) {
        reachable = completes(*s->statement);
      }
    }
    return reachable;
  };
  // Returns whether the loop condition `cond` is always true. A `for`
  // with no condition passes null.
  const auto always = [](const ir::Type_exp* cond) {
    if (cond == nullptr) {
      return true;
    }
    try {
      return constant_expression::evaluate_integer_constant_expression(*cond).first != 0;
    } catch (const CompileError&) {
      return false;
    }
  };
  // Returns whether `body`, the body of a loop or a switch, can complete,
  // and sets `broke` when a `break` leaves it. The enclosing statement's
  // `breaks` is restored after.
  const auto inner = [&](const ir::Type_statement& body, bool& broke) {
    const bool outer = breaks;
    breaks = false;
    const bool done = completes(body);
    broke = breaks;
    breaks = outer;
    return done;
  };
  const auto forwards = [&](const ir::Type_exp& e) { return passes_on(e, param, inline_params); };
  completes = [&](const ir::Type_statement& s) -> bool {
    if (const auto* r = as<ir::Return>(s)) {
      own_return = own_return || !(r->exp && forwards(*r->exp));
      return false;
    }
    if (const auto* e = as<ir::Expression>(s)) {
      return !forwards(e->exp);
    }
    if (const auto* i = as<ir::IfStmt>(s)) {
      const bool then_done = completes(*i->then_clause);
      const bool else_done = !i->else_clause || completes(**i->else_clause);
      return then_done || else_done;
    }
    if (const auto* c = as<ir::Compound>(s)) {
      return block(*c->block);
    }
    if (const auto* cs = as<ir::CaseStmt>(s)) {
      return completes(*cs->body);
    }
    if (const auto* ds = as<ir::DefaultStmt>(s)) {
      return completes(*ds->body);
    }
    if (const auto* l = as<ir::LabeledStmt>(s)) {
      return completes(*l->statement);
    }
    if (as<ir::BreakStmt>(s) != nullptr) {
      breaks = true;
      return false;
    }
    if (as<ir::ContinueStmt>(s) != nullptr || as<ir::Goto>(s) != nullptr) {
      return false;
    }
    bool broke = false;
    if (const auto* w = as<ir::WhileStmt>(s)) {
      inner(*w->body, broke);
      return broke || !always(&w->condition);
    }
    if (const auto* d = as<ir::DoWhileStmt>(s)) {
      inner(*d->body, broke);
      return broke || !always(&d->condition);
    }
    if (const auto* f = as<ir::ForStmt>(s)) {
      inner(*f->body, broke);
      return broke || !always(f->condition ? &*f->condition : nullptr);
    }
    if (const auto* sw = as<ir::SwitchStmt>(s)) {
      const bool body_done = inner(*sw->body, broke);
      return broke || body_done || !sw->default_label.has_value();
    }
    return true;
  };
  const bool falls_off = block(**fd.body);
  return own_return || falls_off;
}

std::optional<std::string> self_contained_failure(
    const ir::Type_function_decl& fd, std::size_t index,
    const OrderedMap<std::string, std::size_t>& inline_params, const NameSet& noreturn) {
  if (index >= fd.params.size() || fd.params[index].empty()) {
    return std::string("its inline-string parameter has no name, so the body can't walk the "
                       "string to its NUL");
  }
  const std::string& param = fd.params[index];
  const std::string p = quoted(param);
  // The first part of the rule that an expression breaks, in the order
  // of the walk.
  std::optional<std::string> broken;
  Names declared;
  Names address_taken;
  const auto note = [&](std::string why) {
    if (!broken) {
      broken = std::move(why);
    }
  };
  auto visit = [&](const ir::Type_exp& e) {
    if (const auto* a = as<ir::AddressOf>(e)) {
      if (const auto* v = as<ir::Var>(strip_casts(*a->exp))) {
        address_taken.insert(v->name);
        if (v->name == param) {
          note("it takes the address of " + p);
        }
      }
    } else if (const auto* assign = as<ir::Assignment>(e)) {
      if (names_var(*assign->lval, param)) {
        note("it assigns to " + p);
      }
    } else if (const auto* compound = as<ir::CompoundAssignment>(e)) {
      if (names_var(*compound->lval, param)) {
        note("it changes " + p + " with a compound assignment");
      }
    } else if (const auto* pre = as<ir::Prefix>(e)) {
      if (as<ir::Decrement>(pre->op) != nullptr && names_var(*pre->operand, param)) {
        note("it decrements " + p);
      }
    } else if (const auto* post = as<ir::Postfix>(e)) {
      if (as<ir::Decrement>(post->op) != nullptr && names_var(*post->operand, param)) {
        note("it decrements " + p);
      }
    } else if (const auto* call = as<ir::FunctionCall>(e)) {
      if (passes_on(e, param, inline_params)) {
        note("it passes " + p + " on to " + quoted(call->name) +
             ", which needs the return address on the hardware stack");
      }
    }
  };
  parser::walk_detail::walk_block_exps(**fd.body, visit);
  if (broken) {
    return broken;
  }
  walk_body(
      **fd.body, [](const ir::Type_statement&) {},
      [&](const ir::Type_var_decl& vd) {
        const bool is_static = vd.storage_class && (as<ir::Static>(*vd.storage_class) != nullptr ||
                                                    as<ir::Extern>(*vd.storage_class) != nullptr);
        if (!is_static) {
          declared.insert(vd.name);
        }
      });
  for (const auto& name : fd.params) {
    if (name != param) {
      declared.insert(name);
    }
  }
  Names trackable;
  for (const auto& name : declared) {
    if (!address_taken.contains(name)) {
      trackable.insert(name);
    }
  }
  Prover prover(param, std::move(trackable), noreturn);
  const std::optional<long> at = prover.run(**fd.body);
  if (!at) {
    return std::nullopt;
  }
  const std::string where =
      *at == 0 ? std::string("control can reach the end of the body")
               : "its " + ordinal(*at) + " `return` statement, counting from the top of the body,";
  return where + (*at == 0 ? "" : " is reached") +
         " on a path where the last thing that happened to " + p +
         " wasn't a test that found " + "`*" + type_checking::display_name(param) +
         "` zero, so " + p + " isn't known to point at the string's NUL there";
}

void check_self_contained(const ir::Program& prog) {
  const NameSet required = required_functions(prog);
  if (required.empty()) {
    return;
  }
  const OrderedMap<std::string, std::size_t> inline_params = param_indexes(prog);
  const NameSet noreturn = noreturn_functions(prog);
  for (const auto& d : prog.declaration) {
    const auto* f = std::get_if<ir::FunctionDecl>(&d);
    if (f == nullptr || !f->function_decl->body || !required.contains(f->function_decl->name)) {
      continue;
    }
    const ir::Type_function_decl& fd = *f->function_decl;
    const auto index = param_index(fd);
    if (!index || !has_form(fd, *index, inline_params)) {
      continue;
    }
    if (const auto why = self_contained_failure(fd, *index, inline_params, noreturn)) {
      throw type_checking::TypeCheckError(
          "function " + quoted(fd.name) +
          " has `[[c6502::inline_arg(text, self_contained)]]`, which requires the form that pulls "
          "the return address off the hardware stack and pushes the parameter back at each "
          "return, but " + *why +
          ". The parameter may change only with `++`, and each return has to follow a test of "
          "the byte it points at that found zero, with no `++` after the test");
    }
  }
}

FormBytes form_bytes(const ir::Type_function_decl& fd, std::size_t index,
                     const OrderedMap<std::string, std::size_t>& inline_params,
                     const NameSet& noreturn) {
  const long r = returns_of(**fd.body);
  return FormBytes{
      .helper = kHelperEntryBytes + kHelperExitBytes * r,
      .self = kSelfEntryBytes + kSelfExitBytes * r,
      .meets_rule = !self_contained_failure(fd, index, inline_params, noreturn)};
}

long unit_form_bytes(const std::vector<FormBytes>& fns, bool* self) {
  long helper = kHelperBytes;
  long own = 0;
  bool all_meet = true;
  for (const FormBytes& f : fns) {
    helper += f.helper;
    own += f.self;
    all_meet = all_meet && f.meets_rule;
  }
  const bool take_self = fns.empty() || (all_meet && own < helper);
  if (self != nullptr) {
    *self = take_self;
  }
  return fns.empty() ? 0 : take_self ? own : helper;
}

NameSet noreturn_functions(const ir::Program& prog) {
  NameSet out;
  for (const auto& d : prog.declaration) {
    if (const auto* f = std::get_if<ir::FunctionDecl>(&d); f != nullptr && f->function_decl->noreturn) {
      out.insert(f->function_decl->name);
    }
  }
  return out;
}

NameSet required_functions(const ir::Program& prog) {
  NameSet out;
  for (const auto& d : prog.declaration) {
    if (const auto* f = std::get_if<ir::FunctionDecl>(&d)) {
      for (const auto& m : f->function_decl->param_registers) {
        if (m == kSelfContainedMarker) {
          out.insert(f->function_decl->name);
        }
      }
    }
  }
  return out;
}

NameSet self_contained_functions(const ir::Program& prog) {
  const OrderedMap<std::string, std::size_t> inline_params = param_indexes(prog);
  const NameSet required = required_functions(prog);
  const NameSet noreturn = noreturn_functions(prog);
  NameSet out;
  NameSet optional;
  std::vector<FormBytes> bytes;
  for (const auto& d : prog.declaration) {
    const auto* f = std::get_if<ir::FunctionDecl>(&d);
    if (f == nullptr || !f->function_decl->body) {
      continue;
    }
    const ir::Type_function_decl& fd = *f->function_decl;
    const auto index = param_index(fd);
    if (!index || !has_form(fd, *index, inline_params)) {
      continue;
    }
    if (required.contains(fd.name)) {
      out.insert(fd.name);
      continue;
    }
    bytes.push_back(form_bytes(fd, *index, inline_params, noreturn));
    optional.insert(fd.name);
  }
  bool self = false;
  unit_form_bytes(bytes, &self);
  if (self) {
    out.insert(optional.begin(), optional.end());
  }
  return out;
}

void apply_self_contained(tac::Program& program, const ir::Program& prog, const NameSet& chosen) {
  if (chosen.empty()) {
    return;
  }
  OrderedMap<std::string, std::string> params;
  for (const auto& d : prog.declaration) {
    const auto* f = std::get_if<ir::FunctionDecl>(&d);
    if (f == nullptr || !f->function_decl->body || !chosen.contains(f->function_decl->name)) {
      continue;
    }
    const auto index = param_index(*f->function_decl);
    if (index && *index < f->function_decl->params.size()) {
      params.insert_or_assign(f->function_decl->name, f->function_decl->params[*index]);
    }
  }
  for (auto& tl : program.top_level) {
    auto* fn = std::get_if<tac::Function>(&tl);
    if (fn == nullptr) {
      continue;
    }
    const std::string* param = params.find(fn->name);
    if (param == nullptr) {
      continue;
    }
    const tac::Var var{.name = *param};
    std::vector<tac::Type_instruction> out;
    out.reserve(fn->instructions.size() + 4);
    out.push_back(tac::PullReturnAddress{.src = var, .dst = var});
    for (auto& ins : fn->instructions) {
      if (std::holds_alternative<tac::Ret>(ins)) {
        out.push_back(tac::PushReturnAddress{.src = var});
      }
      out.push_back(std::move(ins));
    }
    fn->instructions = std::move(out);
  }
}

}  // namespace c6502::passes::inline_string
