// The check of a recorded call of `evaluate_integer_constant_expression`,
// a `const_expr` record. The records are frozen in the repository, and
// nothing in it writes them again.
#pragma once

#include <string>
#include <string_view>

#include "asdl/runtime.h"
#include "c99_ast.h"
#include "doctest.h"
#include "json.h"
#include "passes/constant_expression.h"

namespace c6502::testing {

// Runs the C++ function `name` on the expression whose dump is `input`
// and checks that it gives `expected`: the value and the `repr` of its
// type, as `<value> <repr>`, or, when
// `is_error` is set, the ConstantExpressionError whose
// `{"type": ..., "message": ...}` JSON `expected` holds.
inline void check_constant_expression(std::string_view name, const std::string& input,
                                      const std::string& expected, bool is_error) {
  namespace ce = passes::constant_expression;
  INFO(name, " of ", input);
  const auto exp = asdl::load<c99_ast::Type_exp>(input);
  std::string got;
  std::string type;
  bool raised = false;
  try {
    REQUIRE(name == "evaluate_integer_constant_expression");
    const auto [value, data_type] = ce::evaluate_integer_constant_expression(exp);
    got = asdl::int_to_string(value) + " " + asdl::py_repr(data_type);
  } catch (const ce::ConstantExpressionError& e) {
    raised = true;
    type = "ConstantExpressionError";
    got = e.what();
  }
  CHECK(raised == is_error);
  if (!is_error) {
    CHECK(got == expected);
    return;
  }
  const json::Value want = json::parse(expected);
  CHECK(type == want.get("type")->string);
  CHECK(got == want.get("message")->string);
}

}  // namespace c6502::testing
