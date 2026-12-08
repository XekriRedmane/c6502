// The type checker's rules for an `[[c6502::inline_arg(text)]]` parameter
// (docs/attributes.md, "inline_arg"): its declaration, the argument
// of each call, the function's address, and the calls that pass a
// function's own inline string on.
#include <functional>
#include <set>
#include <string>
#include <vector>

#include "parser_descent.h"
#include "passes/inline_string.h"
#include "passes/type_checker.h"
#include "pyrepr.h"

namespace c6502::passes::type_checking {

namespace {

namespace ir = ::c6502::c99_ast;
using ::c6502::asdl::as;

[[noreturn]] void fail(const std::string& message) { throw TypeCheckError(message); }

std::string quoted(const std::string& name) { return "`" + display_name(name) + "`"; }

std::string param_label(const ir::Type_function_decl& fd, std::size_t i) {
  if (i < fd.params.size() && !fd.params[i].empty()) {
    return "parameter " + quoted(fd.params[i]);
  }
  return "parameter " + std::to_string(i + 1);
}

// Returns `exp` without the casts the type checker and the source put
// around it.
const ir::Type_exp& strip_casts(const ir::Type_exp& exp) {
  const ir::Type_exp* e = &exp;
  while (const auto* c = as<ir::Cast>(*e)) {
    e = &*c->exp;
  }
  return *e;
}

// Returns whether `exp`, without its casts, names `param`.
bool names(const ir::Type_exp& exp, const std::string& param) {
  const auto* v = as<ir::Var>(strip_casts(exp));
  return v != nullptr && v->name == param;
}

}  // namespace

void TypeChecker::check_inline_string_decl(const ir::Type_function_decl& fd,
                                           const ir::FunType& ftype) {
  std::optional<std::size_t> last_value;
  for (std::size_t i = 0; i < fd.param_registers.size(); ++i) {
    if (!inline_string::is_value_marker(fd.param_registers[i])) {
      continue;
    }
    if (fd.name == "main") {
      fail("`main` can't have an `[[c6502::inline_arg]]` parameter, since the startup code "
           "calls it with a JSR that no arguments follow");
    }
    const Type* t = i < ftype.params.size() ? &ftype.params[i] : nullptr;
    if (t == nullptr || !(is_integer_type(*t) || is_pointer_type(*t))) {
      fail(param_label(fd, i) + " of function " + quoted(fd.name) +
           " has `[[c6502::inline_arg]]` and type " + (t != nullptr ? c_type(*t) : "none") +
           ", but it has to be an integer or a pointer, whose bytes a constant argument "
           "places after the caller's JSR");
    }
    last_value = i;
  }
  for (std::size_t i = 0; last_value && i < fd.param_registers.size(); ++i) {
    if (fd.param_registers[i] == "C") {
      fail("function " + quoted(fd.name) + " has `[[c6502::inline_arg]]` on " +
           param_label(fd, *last_value) + " and `[[c6502::in_carry]]` on " +
           param_label(fd, i) +
           ", but the entry that copies the bytes after the JSR into the parameters "
           "changes the carry before the function reads it");
    }
  }
  std::optional<std::size_t> index;
  for (std::size_t i = 0; i < fd.param_registers.size(); ++i) {
    if (!inline_string::is_marker(fd.param_registers[i])) {
      continue;
    }
    if (index) {
      fail("function " + quoted(fd.name) + " has `[[c6502::inline_arg(text)]]` on " +
           param_label(fd, *index) + " and on " + param_label(fd, i) +
           ", and only one string can follow the JSR");
    }
    index = i;
  }
  if (index && last_value && *last_value > *index) {
    fail(param_label(fd, *last_value) + " of function " + quoted(fd.name) +
         " has `[[c6502::inline_arg]]` and comes after " + param_label(fd, *index) +
         ", which has `[[c6502::inline_arg(text)]]`; the string goes last after the JSR, "
         "since only its NUL marks where it ends");
  }
  if (index) {
    if (fd.name == "main") {
      fail("`main` can't have an `[[c6502::inline_arg(text)]]` parameter, since the startup code "
           "calls it with a JSR that no string follows");
    }
    if (*index >= ftype.params.size() || !inline_string::is_parameter_type(ftype.params[*index])) {
      const std::string spelled =
          *index < ftype.params.size() ? c_type(ftype.params[*index]) : std::string("none");
      fail(param_label(fd, *index) + " of function " + quoted(fd.name) +
           " has `[[c6502::inline_arg(text)]]` and type " + spelled +
           ", but it has to be a pointer to const char, const signed char, or const unsigned "
           "char, since its argument is a string literal whose bytes follow the caller's JSR");
    }
  }
  const auto it = inline_params.find(fd.name);
  if (it == inline_params.end()) {
    inline_params.emplace(fd.name, index);
    return;
  }
  if (it->second != index) {
    const auto where = [&](const std::optional<std::size_t>& i) {
      return i ? "on " + param_label(fd, *i) : std::string("on no parameter");
    };
    fail("the declarations of " + quoted(fd.name) + " disagree on `[[c6502::inline_arg(text)]]`, " +
         where(it->second) + " and " + where(index) +
         "; every declaration has to mark the same parameter, since a caller that sees one "
         "places the string after its JSR and a caller that sees the other passes a pointer");
  }
}

void TypeChecker::check_inline_string_address(const std::string& name) const {
  const auto it = inline_params.find(name);
  if (it != inline_params.end() && it->second) {
    fail("can't take the address of " + quoted(name) +
         ", which has an `[[c6502::inline_arg(text)]]` parameter; a call through a pointer passes "
         "a pointer, and the function reads its string from the bytes after the JSR");
  }
}

void TypeChecker::check_inline_string_call(const std::string& callee, std::vector<Exp>& args) {
  const auto it = inline_params.find(callee);
  if (it == inline_params.end() || !it->second || *it->second >= args.size()) {
    return;
  }
  const std::size_t i = *it->second;
  if (const auto lit = inline_string::literal_argument(args[i])) {
    const auto text = literal_text.find(*lit);
    if (text != literal_text.end() && text->second.find('\0') != std::string::npos) {
      fail("the string literal passed to " + quoted(callee) +
           "'s `[[c6502::inline_arg(text)]]` parameter holds a NUL before its end; the function "
           "returns to the byte after the first NUL, so the bytes after that one would run as "
           "code");
    }
    return;
  }
  if (inline_param_name && names(args[i], *inline_param_name)) {
    return;
  }
  fail("argument " + std::to_string(i + 1) + " of " + quoted(callee) +
       " has to be a string literal, since that parameter has `[[c6502::inline_arg(text)]]`: the "
       "caller places the literal's bytes after its JSR, so they have to be known when it's "
       "compiled. The one other argument allowed is the calling function's own "
       "`[[c6502::inline_arg(text)]]` parameter, passed on as its last action");
}

void TypeChecker::check_inline_string_forwards(ir::Type_function_decl& fd) {
  if (!inline_param_name || !fd.body) {
    return;
  }
  const std::string& param = *inline_param_name;
  // The calls that pass the parameter on, and whether the parameter is
  // written or its address taken anywhere.
  std::set<const ir::FunctionCall*> forwards;
  bool modified = false;
  auto visit = [&](const ir::Type_exp& e) {
    if (const auto* call = as<ir::FunctionCall>(e)) {
      const auto it = inline_params.find(call->name);
      if (it != inline_params.end() && it->second && *it->second < call->args.size() &&
          names(call->args[*it->second], param)) {
        forwards.insert(call);
      }
    } else if (const auto* a = as<ir::Assignment>(e)) {
      modified = modified || names(*a->lval, param);
    } else if (const auto* c = as<ir::CompoundAssignment>(e)) {
      modified = modified || names(*c->lval, param);
    } else if (const auto* pre = as<ir::Prefix>(e)) {
      modified = modified || names(*pre->operand, param);
    } else if (const auto* post = as<ir::Postfix>(e)) {
      modified = modified || names(*post->operand, param);
    } else if (const auto* addr = as<ir::AddressOf>(e)) {
      modified = modified || names(*addr->exp, param);
    }
  };
  parser::walk_detail::walk_block_exps(**fd.body, visit);
  if (forwards.empty()) {
    return;
  }
  if (modified) {
    fail("function " + quoted(fd.name) + " passes its `[[c6502::inline_arg(text)]]` parameter " +
         quoted(param) +
         " on, so it can't change the parameter or take its address: the function it passes "
         "the string to reads the string from the bytes after the original JSR, not from the "
         "parameter");
  }
  // `tails` holds the calls in tail position. Those are
  // `return g(..., s, ...);`, an expression statement `g(..., s, ...);`
  // followed by `return;`, and an expression statement that ends the
  // body, or ends a branch of an `if`, a block, a labeled statement, or
  // the body of a `switch` that does.
  std::set<const ir::FunctionCall*> tails;
  const auto call_of = [&](const ir::Type_exp& e) -> const ir::FunctionCall* {
    const auto* call = as<ir::FunctionCall>(strip_casts(e));
    return call != nullptr && forwards.contains(call) ? call : nullptr;
  };
  std::function<void(const ir::Type_statement&, bool)> stmt;
  std::function<void(const ir::Type_block&, bool)> block = [&](const ir::Type_block& b,
                                                                bool tail) {
    const auto& items = std::get<ir::Block>(b).block_item;
    for (std::size_t k = 0; k < items.size(); ++k) {
      const auto* s = as<ir::S>(items[k]);
      if (s == nullptr) {
        continue;
      }
      bool next_returns = false;
      if (k + 1 < items.size()) {
        if (const auto* n = as<ir::S>(items[k + 1])) {
          const auto* r = as<ir::Return>(*n->statement);
          next_returns = r != nullptr && !r->exp;
        }
      }
      stmt(*s->statement, next_returns || (tail && k + 1 == items.size()));
    }
  };
  stmt = [&](const ir::Type_statement& s, bool tail) {
    if (const auto* r = as<ir::Return>(s)) {
      if (r->exp) {
        if (const auto* call = call_of(*r->exp)) {
          tails.insert(call);
        }
      }
    } else if (const auto* e = as<ir::Expression>(s)) {
      if (tail) {
        if (const auto* call = call_of(e->exp)) {
          tails.insert(call);
        }
      }
    } else if (const auto* i = as<ir::IfStmt>(s)) {
      stmt(*i->then_clause, tail);
      if (i->else_clause) {
        stmt(**i->else_clause, tail);
      }
    } else if (const auto* c = as<ir::Compound>(s)) {
      block(*c->block, tail);
    } else if (const auto* w = as<ir::WhileStmt>(s)) {
      stmt(*w->body, false);
    } else if (const auto* d = as<ir::DoWhileStmt>(s)) {
      stmt(*d->body, false);
    } else if (const auto* f = as<ir::ForStmt>(s)) {
      stmt(*f->body, false);
    } else if (const auto* sw = as<ir::SwitchStmt>(s)) {
      // The statement that ends the body of a `switch` in tail position
      // is in tail position too, since leaving the `switch` ends the
      // function. A statement before it is followed by the next statement
      // or case, so only a `return;` after it puts it in tail position.
      stmt(*sw->body, tail);
    } else if (const auto* cs = as<ir::CaseStmt>(s)) {
      // `case k: g(..., s, ...); return;` puts the call directly under
      // the label, and the `return;` after the label's statement.
      stmt(*cs->body, tail);
    } else if (const auto* ds = as<ir::DefaultStmt>(s)) {
      stmt(*ds->body, tail);
    } else if (const auto* l = as<ir::LabeledStmt>(s)) {
      stmt(*l->statement, tail);
    }
  };
  block(**fd.body, true);
  for (const ir::FunctionCall* call : forwards) {
    if (!tails.contains(call)) {
      fail("function " + quoted(fd.name) + " passes its `[[c6502::inline_arg(text)]]` parameter " +
           quoted(param) + " on to " + quoted(call->name) +
           " other than as its last action. The string follows the original JSR, and " +
           quoted(call->name) +
           " returns past it to the original caller, so the call has to be `return " +
           display_name(call->name) + "(...);`, or a call statement followed by `return;` or "
           "by the end of the function");
    }
  }
}

}  // namespace c6502::passes::type_checking
