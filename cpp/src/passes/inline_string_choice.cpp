#include "passes/inline_string_choice.h"

#include <functional>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "errors.h"
#include "parser_descent.h"
#include "passes/constant_expression.h"
#include "passes/inline_string.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::c99_ast;
using ::c6502::asdl::as;

// The bytes of the two runtime helpers, `inline_str_arg` and
// `inline_str_ret` (rtlib/helpers.cpp), which a program links in for
// the chosen functions when no other function of the unit calls them.
constexpr long kHelperBytes = 16 + 39;
// The bytes a call saves: the two immediate loads of the literal's
// address into A and X, or more when the parameter would be in a slot.
constexpr long kCallSaving = 4;
// The bytes the function spends: the JSR to `inline_str_arg` as it
// starts, and one to `inline_str_ret` before each return.
constexpr long kJsrBytes = 3;

struct Candidate {
  std::size_t param = 0;
  long calls = 0;
  bool ok = true;
};

// Returns how many returns the body `block` has, counting the fall off
// its end when its last statement isn't a `return`.
long returns_of(const ir::Type_block& block) {
  long n = 0;
  std::function<void(const ir::Type_statement&)> stmt;
  std::function<void(const ir::Type_block&)> blk = [&](const ir::Type_block& b) {
    for (const auto& item : std::get<ir::Block>(b).block_item) {
      if (const auto* s = as<ir::S>(item)) {
        stmt(*s->statement);
      }
    }
  };
  stmt = [&](const ir::Type_statement& s) {
    if (as<ir::Return>(s) != nullptr) {
      ++n;
    } else if (const auto* i = as<ir::IfStmt>(s)) {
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
  const auto& items = std::get<ir::Block>(block).block_item;
  const ir::S* last = items.empty() ? nullptr : as<ir::S>(items.back());
  if (last == nullptr || as<ir::Return>(*last->statement) == nullptr) {
    ++n;
  }
  return n;
}

// Returns whether the body of `fd`, a function the unit defines with an
// inline-string parameter at `index`, calls one of the helpers:
// `inline_str_arg` when it reads the string other than to pass it on,
// and `inline_str_ret` when control can reach a return that doesn't
// pass the string on, or the end of the body. `inline_params` gives the
// inline-string parameter of each function declared in the unit.
bool uses_helpers(const ir::Type_function_decl& fd, std::size_t index,
                  const OrderedMap<std::string, std::size_t>& inline_params) {
  if (index >= fd.params.size() || fd.params[index].empty()) {
    return true;
  }
  const std::string& param = fd.params[index];
  const auto names_param = [&](const ir::Type_exp& e) {
    const ir::Type_exp* cur = &e;
    while (const auto* c = as<ir::Cast>(*cur)) {
      cur = &*c->exp;
    }
    const auto* v = as<ir::Var>(*cur);
    return v != nullptr && v->name == param;
  };
  const auto passes_on = [&](const ir::Type_exp& e) {
    const ir::Type_exp* cur = &e;
    while (const auto* c = as<ir::Cast>(*cur)) {
      cur = &*c->exp;
    }
    const auto* call = as<ir::FunctionCall>(*cur);
    if (call == nullptr) {
      return false;
    }
    const std::size_t* i = inline_params.find(call->name);
    return i != nullptr && *i < call->args.size() && names_param(call->args[*i]);
  };
  std::size_t reads = 0;
  std::size_t passed = 0;
  auto count = [&](const ir::Type_exp& e) {
    if (const auto* v = as<ir::Var>(e); v != nullptr && v->name == param) {
      ++reads;
    }
    if (const auto* call = as<ir::FunctionCall>(e)) {
      const std::size_t* i = inline_params.find(call->name);
      if (i != nullptr && *i < call->args.size() && names_param(call->args[*i])) {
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
  // a statement, and sets `helper_return` at each reachable return that
  // doesn't pass the string on. `breaks` records a `break` that leaves
  // the innermost loop or switch.
  bool helper_return = false;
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
  completes = [&](const ir::Type_statement& s) -> bool {
    if (const auto* r = as<ir::Return>(s)) {
      helper_return = helper_return || !(r->exp && passes_on(*r->exp));
      return false;
    }
    if (const auto* e = as<ir::Expression>(s)) {
      return !passes_on(e->exp);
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
  return helper_return || falls_off;
}

}  // namespace

void choose_inline_strings(ir::Program& prog) {
  std::map<std::string, std::string, std::less<>> literal_text;
  std::map<std::string, ir::Type_function_decl*, std::less<>> defined;
  for (auto& d : prog.declaration) {
    if (const auto* v = as<ir::VarDecl>(d)) {
      const ir::Type_var_decl& vd = v->var_decl;
      if (inline_string::is_lifted_literal(vd.name) && vd.init) {
        if (const auto* s = as<ir::String>(*vd.init)) {
          literal_text.emplace(vd.name, s->str);
        }
      }
    } else if (auto* f = std::get_if<ir::FunctionDecl>(&d)) {
      ir::Type_function_decl& fd = *f->function_decl;
      const bool is_static = fd.storage_class && as<ir::Static>(*fd.storage_class) != nullptr;
      if (fd.body && is_static && fd.name != "main") {
        defined.emplace(fd.name, &fd);
      }
    }
  }
  // The helpers are in the program already when a function the unit
  // defines with the attribute calls one. A call of a function with the
  // attribute, whether the unit defines it or only declares it, or of a
  // routine at a fixed address with the attribute, calls neither helper.
  const OrderedMap<std::string, std::size_t> inline_params = inline_string::param_indexes(prog);
  bool helpers_linked = false;
  for (const auto& d : prog.declaration) {
    const auto* f = std::get_if<ir::FunctionDecl>(&d);
    if (f == nullptr || !f->function_decl->body) {
      continue;
    }
    if (const auto i = inline_string::param_index(*f->function_decl)) {
      helpers_linked = helpers_linked || uses_helpers(*f->function_decl, *i, inline_params);
    }
  }
  // The first parameter of each defined `static` function that has the
  // type, with no marker of its own.
  std::map<std::string, Candidate, std::less<>> cands;
  for (const auto& [name, fd] : defined) {
    if (inline_string::param_index(*fd)) {
      continue;
    }
    const auto* ft = as<ir::FunType>(fd->data_type);
    if (ft == nullptr) {
      continue;
    }
    for (std::size_t i = 0; i < ft->params.size(); ++i) {
      const bool unmarked = i >= fd->param_registers.size() || fd->param_registers[i].empty();
      if (unmarked && inline_string::is_parameter_type(ft->params[i])) {
        cands.emplace(name, Candidate{.param = i});
        break;
      }
    }
  }
  if (cands.empty()) {
    return;
  }
  // Every call has to pass a literal, and no other use of the name may
  // take the function's address.
  auto visit = [&](const ir::Type_exp& e) {
    if (const auto* call = as<ir::FunctionCall>(e)) {
      const auto it = cands.find(call->name);
      if (it == cands.end()) {
        return;
      }
      Candidate& c = it->second;
      ++c.calls;
      const auto lit =
          c.param < call->args.size() ? inline_string::literal_argument(call->args[c.param])
                                      : std::nullopt;
      const auto text = lit ? literal_text.find(*lit) : literal_text.end();
      if (text == literal_text.end() || text->second.find('\0') != std::string::npos) {
        c.ok = false;
      }
    } else if (const auto* v = as<ir::Var>(e)) {
      if (const auto it = cands.find(v->name); it != cands.end()) {
        it->second.ok = false;
      }
    }
  };
  for (auto& d : prog.declaration) {
    parser::walk_detail::walk_declaration_exps(d, visit);
  }
  // The functions whose calls save more than the function spends, and,
  // when no other function of the unit links the helpers in, only if
  // together they save more than the helpers' bytes too.
  std::set<std::string, std::less<>> chosen;
  long total = 0;
  for (const auto& [name, c] : cands) {
    if (!c.ok || c.calls == 0) {
      continue;
    }
    const long gain = kCallSaving * c.calls - kJsrBytes - kJsrBytes * returns_of(**defined.at(name)->body);
    if (gain > 0) {
      chosen.insert(name);
      total += gain;
    }
  }
  if (chosen.empty() || (!helpers_linked && total <= kHelperBytes)) {
    return;
  }
  for (auto& d : prog.declaration) {
    auto* f = std::get_if<ir::FunctionDecl>(&d);
    if (f == nullptr || !chosen.contains(f->function_decl->name)) {
      continue;
    }
    ir::Type_function_decl& fd = *f->function_decl;
    const std::size_t i = cands.at(fd.name).param;
    const auto* ft = as<ir::FunType>(fd.data_type);
    const std::size_t n = ft != nullptr ? ft->params.size() : i + 1;
    if (fd.param_registers.size() < n) {
      fd.param_registers.resize(n);
    }
    fd.param_registers[i] = std::string(inline_string::kInferredMarker);
  }
}

}  // namespace c6502::passes
