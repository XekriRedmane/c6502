// Tests of the scopes that statements have without braces. An `if`, a
// `switch`, and a loop are blocks, and so is each of their substatements
// (C23 §6.8.1p3), so what a type name in one declares ends with it. The
// braces of an initializer are no scope, so what a type name in them
// declares goes in the scope around the initializer.
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

void returns(const std::string& body, int value) {
  const std::string source = "typedef int T;\nint f(int k) {\n" + body +
                             "\n}\nint main(void) { return f(1); }\n";
  INFO(source);
  CHECK(both_paths(source) == PipelineReturns{value, value});
}

}  // namespace

TEST_CASE("statement scope: an enumeration constant ends with its statement") {
  for (const std::string statement : {
           "if (sizeof(enum { A = 3 }) == 2) k = A;",
           "if (k) k = sizeof(enum { A = 3 });",
           "if (!k) ; else k = sizeof(enum { A = 3 });",
           "while (k < (int)sizeof(enum { A = 3 })) ++k;",
           "while (k) k -= (enum { A = 1 })1;",
           "do ++k; while (k < (int)sizeof(enum { A = 3 }));",
           "do k = 2 - sizeof(enum { A = 3 }); while (k);",
           "for (k = sizeof(enum { A = 3 }); k > 5; ) ;",
           "for (; k < 5; ) k += sizeof(enum { A = 3 });",
           "switch (sizeof(enum { A = 3 })) { case 2: k = A; }",
           "switch (k) case 1: k = sizeof(enum { A = 3 });",
       }) {
    INFO(statement);
    const std::string head = "int f(int k) { " + statement;
    CHECK(compile_error(Stage::kResolve, head + " return A; }").message ==
          "undeclared identifier 'A'");
    // The same name can be declared after the statement.
    const Compiled c = compile(Stage::kCodegen, head + " enum { A = 4 }; return A + k; }");
    CHECK_MESSAGE(!c.error.has_value(), (c.error ? c.error->message : ""));
  }
}

TEST_CASE("statement scope: one branch of an if doesn't see the other's names") {
  CHECK(compile_error(Stage::kResolve,
                      "int f(int k) { if (k) k = sizeof(enum { A }); else k = A; return k; }")
            .message == "undeclared identifier 'A'");
  CHECK(compile_error(Stage::kResolve,
                      "int f(int k) { do k = sizeof(enum { A }); while (A); return k; }")
            .message == "undeclared identifier 'A'");
  returns("if (sizeof(enum { A = 3, B }) == 1) k = A; else k = B; return k;", 4);
}

TEST_CASE("statement scope: a typedef name hidden in a statement is back after it") {
  returns("if (sizeof(enum { T = 3 }) == 2) k = T;\nT x = k + 1; return x;", 4);
  returns("if (k) k = sizeof(enum { T = 3 }) + T;\nT x = k; return x;", 5);
  returns("if (!k) ; else k = sizeof(enum { T = 3 }) + T;\nT x = k; return x;", 5);
  returns("while (k < (int)sizeof(enum { T = 3 }) + T) ++k;\nT x = k; return x;", 5);
  returns("do ++k; while (k < (int)sizeof(enum { T = 3 }) + T);\nT x = k; return x;", 5);
  returns("for (; k < 5; ) k = sizeof(enum { T = 3 }) + T;\nT x = k; return x;", 5);
  returns("if (k) if (k) while (k < 5) k = sizeof(enum { T = 3 }) + T;\nT x = k; return x;", 5);
  returns("switch (sizeof(enum { T = 3 })) case 2: k = T;\nT x = k; return x;", 3);
  // The name is a label's here, which has a name space of its own.
  returns("if (k) k = sizeof(enum { T = 3 }) + T;\nT: return k;", 5);
  // A type can start a statement's parentheses after the name is back.
  returns("if (k) k = sizeof(enum { T = 3 }) + T;\nk = (T)k + sizeof(T); return k;", 7);
}

TEST_CASE("statement scope: an initializer's braces are no scope") {
  returns("int x[2] = {sizeof(enum { A = 7 }), A}; return x[0] + x[1] + A;", 16);
  returns("int x[2][1] = {{sizeof(enum { A = 7 })}, {A}}; return x[1][0] + A;", 14);
  returns("int *p = (int[]){sizeof(enum { A = 7 }), A}; return p[1] + A;", 14);
  returns("int x[] = {sizeof(enum { T = 7 })}; return x[0] + T;", 9);
  const Compiled c = compile(Stage::kCodegen, "int x[] = {sizeof(enum { A = 7 })};\nint y[A] = {A};\n");
  CHECK(!c.error.has_value());
}

}  // namespace c6502::suite
