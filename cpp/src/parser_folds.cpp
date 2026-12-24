// The parser's folds of constant expressions and its typing of the
// operands of `typeof` and `auto`, through a type checker of the
// parser's own for each, and the walks over the AST that they and
// `[[c6502::save_hardware_stack]]` make (parser_descent.h).
#include <algorithm>
#include <string>
#include <utility>
#include <variant>

#include "builtin_functions.h"
#include "parser_descent.h"
#include "passes/constant_expression.h"
#include "passes/type_checker.h"
#include "pyrepr.h"

namespace c6502::parser {

namespace ir = c99_ast;
namespace tc = passes::type_checking;
namespace ce = passes::constant_expression;

namespace {

// Returns whether `e` is one of the errors the folds report: the type
// checker's, the constant evaluator's, and, where `not_implemented` is
// set, a NotImplementedError.
bool fold_error(const CompileError& e, bool not_implemented) {
  const std::string& type = e.python_type();
  return type == "TypeCheckError" || type == "ConstantExpressionError" ||
         (not_implemented && type == "NotImplementedError");
}

void add_object_type(tc::TypeChecker& checker, const std::string& name, const Type& object_type) {
  passes::IdAttr attrs = passes::LocalAttr{};
  if (std::holds_alternative<ir::FunType>(object_type)) {
    attrs = passes::FunAttr{.defined = false, .is_global = true};
  }
  checker.symbols.insert_or_assign(name,
                                   passes::Symbol{.type = object_type, .attrs = std::move(attrs)});
}

}  // namespace

const Type& unqualified(const Type& t) {
  const Type* p = &t;
  while (true) {
    if (const auto* c = std::get_if<ir::Const>(p)) {
      p = &*c->referenced_type;
    } else if (const auto* v = std::get_if<ir::Volatile>(p)) {
      p = &*v->referenced_type;
    } else {
      return *p;
    }
  }
}

std::vector<std::string> names_in(const Exp& exp) {
  std::vector<std::string> out;
  const auto add = [&out](const std::string& name) {
    if (std::find(out.begin(), out.end(), name) == out.end()) {
      out.push_back(name);
    }
  };
  walk_exp(exp, [&](const Exp& e) {
    if (const auto* v = std::get_if<ir::Var>(&e)) {
      add(v->name);
    } else if (const auto* c = std::get_if<ir::FunctionCall>(&e)) {
      add(c->name);
    }
  });
  return out;
}

void name_literals(Exp& exp) {
  int counter = 0;
  walk_exp(exp, [&](Exp& e) {
    if (auto* c = std::get_if<ir::CompoundLiteral>(&e); c != nullptr && c->name.empty()) {
      ++counter;
      c->name = "@fold" + std::to_string(counter) + ".compound_literal";
    }
  });
}

namespace {

// Marks the calls `walk` visits, and throws ParserError when there is
// none.
template <class Walk>
void mark_calls(Walk&& walk) {
  int count = 0;
  walk([&](Exp& e) {
    if (auto* c = std::get_if<ir::IndirectCall>(&e)) {
      c->hw_stack_save = true;
      ++count;
    } else if (auto* f = std::get_if<ir::FunctionCall>(&e);
               f != nullptr && !builtin_functions::is_builtin(f->name)) {
      f->hw_stack_save = true;
      ++count;
    }
  });
  if (count == 0) {
    throw ParserError(
        "`[[c6502::save_hardware_stack]]` must come before a statement or declaration that "
        "calls a function");
  }
}

}  // namespace

void mark_hw_stack_save(ir::Type_statement& stmt) {
  mark_calls([&](auto&& f) { walk_statement_exps(stmt, f); });
}

void mark_hw_stack_save(std::vector<ir::Type_declaration>& decls) {
  mark_calls([&](auto&& f) {
    for (auto& d : decls) {
      walk_detail::walk_declaration_exps(d, f);
    }
  });
}

tc::TypeChecker Descent::checker_with_named_constants(const Exp& exp) {
  tc::TypeChecker checker;
  // Each tag's latest body from the scope that declares the tag visible
  // at this point of the parse, in the order those bodies were parsed. A
  // body whose scope has ended, or
  // whose tag an inner declaration hides, would give the wrong layout.
  OrderedMap<std::string, const ir::Type_struct_decl*> visible;
  for (const auto& [scope, sd] : ctx_.struct_bodies) {
    if (scope != ctx_.tag_scope(sd.tag)) {
      continue;
    }
    visible.erase(sd.tag);
    visible.insert_or_assign(sd.tag, &sd);
  }
  for (const auto& [tag, sd] : visible) {
    ir::Type_struct_decl copy = *sd;
    try {
      checker.check_struct_decl(copy);
    } catch (const tc::TooLargeError&) {
      throw;
    } catch (const CompileError& e) {
      if (e.python_type() != "TypeCheckError" && e.python_type() != "NotImplementedError") {
        throw;
      }
    }
  }
  for (const std::string& name : names_in(exp)) {
    const Binding* binding = ctx_.lookup(name);
    if (binding != nullptr && binding->constant) {
      const auto& [type, value] = *binding->constant;
      checker.symbols.insert_or_assign(name,
                                       passes::Symbol{.type = type, .attrs = passes::LocalAttr{}});
      checker.constexpr_values.insert_or_assign(name,
                                                ce::NamedConstant{.type = type, .value = value});
    }
  }
  // An object that isn't a named constant can be in an integer constant
  // expression only in the operand of `sizeof` (C23 §6.6p8), so the
  // checker gets the types of those objects alone and reports any other
  // object as an undeclared name.
  std::vector<std::string> sized;
  walk_exp(exp, [&](const Exp& e) {
    if (const auto* s = std::get_if<ir::SizeOfExp>(&e)) {
      for (const std::string& name : names_in(*s->exp)) {
        if (std::find(sized.begin(), sized.end(), name) == sized.end()) {
          sized.push_back(name);
        }
      }
    }
  });
  for (const std::string& name : sized) {
    const Binding* binding = ctx_.lookup(name);
    if (binding == nullptr || !binding->object_type || checker.constexpr_values.contains(name)) {
      continue;
    }
    check_typeof_tags(*binding, "sizeof", name);
    add_object_type(checker, name, *binding->object_type);
  }
  return checker;
}

asdl::Int Descent::fold_integer_constant(const Exp& exp) {
  Exp copy = exp;
  name_literals(copy);
  tc::TypeChecker checker = checker_with_named_constants(copy);
  try {
    const ce::NamedConstants resolver(
        [&checker](const Exp& e) { return checker.named_constant(e); }, &checker.types);
    checker.check_exp(copy);
    return ce::evaluate_integer_constant_expression(copy).first;
  } catch (const CompileError& e) {
    if (!fold_error(e, false)) {
      throw;
    }
    // The checker holds an object that isn't a named constant only when
    // `sizeof` names it, so it reports any other object as undeclared,
    // and the message says instead that the name is an object's.
    for (const std::string& name : names_in(copy)) {
      const Binding* binding = ctx_.lookup(name);
      if (e.what() == "undeclared identifier " + pyrepr::string(name) && binding != nullptr &&
          binding->object_type && !std::holds_alternative<ir::FunType>(*binding->object_type)) {
        throw ParserError(pyrepr::string(name) +
                          " is an object, and c6502 takes an object in an integer constant "
                          "expression only in the operand of `sizeof`, or as a `constexpr` object "
                          "of arithmetic type");
      }
    }
    throw ParserError(e.what());
  }
}

asdl::Int Descent::alignof_type(const Type& target, std::string_view keyword) {
  const std::string k(keyword);
  const Type& bare = unqualified(target);
  if (std::holds_alternative<ir::FunType>(bare)) {
    throw ParserError("`" + k + "` can't be applied to a function type (C23 §6.5.4.4p1)");
  }
  const auto* array = std::get_if<ir::Array>(&bare);
  // The parser gives an array of unknown size the size 0, which
  // `c_type` writes as `[0]`.
  std::string name = tc::c_type(target);
  if (array != nullptr && array->size == 0) {
    if (const std::size_t at = name.find("[0]"); at != std::string::npos) {
      name.replace(at, 3, "[]");
    }
  }
  const auto incomplete = [&]() {
    return ParserError("`" + k + "` can't be applied to an incomplete type, and `" + name +
                       "` is one (C23 §6.5.4.4p1)");
  };
  if (std::holds_alternative<ir::Void>(bare) || (array != nullptr && array->size == 0)) {
    throw incomplete();
  }
  tc::TypeChecker checker = checker_with_named_constants(ir::Constant{.const_ = ir::ConstInt{}});
  try {
    return tc::alignof_type(target, &checker.types);
  } catch (const CompileError& e) {
    if (!fold_error(e, false)) {
      throw;
    }
    throw incomplete();
  }
}

void Descent::check_typeof_tags(const Binding& binding, std::string_view keyword,
                                std::string_view name) const {
  for (const auto& [tag, scope] : binding.tag_scopes) {
    if (ctx_.tag_scope(tag) != scope) {
      throw ParserError("`" + std::string(keyword) + "` of " + pyrepr::string(name) +
                        " would name the struct or union " + pyrepr::string(tag) +
                        " declared in an outer scope, which a declaration of " +
                        pyrepr::string(tag) +
                        " in an inner scope hides here; c6502 can't express that type here, so "
                        "give the inner struct or union another tag");
    }
  }
}

Type Descent::expression_type(const Exp& exp, std::string_view keyword,
                              const std::optional<std::string>& what) {
  if (const auto* v = std::get_if<ir::Var>(&exp)) {
    const Binding* binding = ctx_.lookup(v->name);
    if (binding != nullptr && binding->object_type &&
        std::holds_alternative<ir::FunType>(*binding->object_type)) {
      // A function designator has its function type here, since it
      // doesn't decay as an operand of typeof.
      check_typeof_tags(*binding, keyword, v->name);
      return *binding->object_type;
    }
  }
  Exp copy = exp;
  name_literals(copy);
  tc::TypeChecker checker = checker_with_named_constants(copy);
  // The operand of `typeof` isn't evaluated (C23 §6.7.3.6p4), and the
  // initializer of an `auto` object is checked again with its
  // declaration, so neither makes an object here.
  checker.unevaluated = 1;
  for (const std::string& name : names_in(copy)) {
    const Binding* binding = ctx_.lookup(name);
    if (binding == nullptr || !binding->object_type) {
      continue;
    }
    check_typeof_tags(*binding, keyword, name);
    if (!checker.constexpr_values.contains(name)) {
      add_object_type(checker, name, *binding->object_type);
    }
  }
  try {
    const ce::NamedConstants resolver(
        [&checker](const Exp& e) { return checker.named_constant(e); }, &checker.types);
    return checker.check_exp(copy);
  } catch (const CompileError& e) {
    if (!fold_error(e, false)) {
      throw;
    }
    const std::string named =
        what ? *what : "the operand of `" + std::string(keyword) + "`";
    throw ParserError(named + ": " + e.what());
  }
}

std::optional<std::pair<Type, passes::ValueTree>> Descent::fold_named_constant(
    const Type& data_type, const Exp& init) {
  if (std::holds_alternative<ir::Array>(data_type)) {
    return std::nullopt;
  }
  Exp copy = init;
  name_literals(copy);
  tc::TypeChecker checker = checker_with_named_constants(copy);
  ir::Type_var_decl vd{
      .name = "@constexpr", .init = std::move(copy), .data_type = data_type,
      .storage_class = ir::Static{}};
  try {
    const ce::NamedConstants resolver(
        [&checker](const Exp& e) { return checker.named_constant(e); }, &checker.types);
    checker.check_block_var(vd);
  } catch (const CompileError& e) {
    if (!fold_error(e, true)) {
      throw;
    }
    return std::nullopt;
  }
  const passes::Symbol* symbol = checker.symbols.find("@constexpr");
  if (symbol == nullptr) {
    return std::nullopt;
  }
  const auto* attrs = std::get_if<passes::StaticAttr>(&symbol->attrs);
  if (attrs == nullptr) {
    throw InternalError("fold_named_constant: the constant isn't static");
  }
  const auto* initial = std::get_if<passes::Initial>(&attrs->initial_value);
  if (initial == nullptr) {
    return std::nullopt;
  }
  return std::pair<Type, passes::ValueTree>(data_type, initial->value);
}

}  // namespace c6502::parser
