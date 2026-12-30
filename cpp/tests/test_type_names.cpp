// Tests of `c_type` (passes/type_checking_types.h), which writes the C
// type names in error messages.
#include <string>
#include <utility>

#include "compile_case.h"
#include "doctest.h"

namespace c6502::suite {

TEST_CASE("type names: a message writes a type the way C does") {
  const std::pair<const char*, const char*> cases[] = {
      {"int v", "int"},
      {"unsigned _BitInt(5) *v", "unsigned _BitInt(5) *"},
      {"const char *v", "const char *"},
      {"char *const *v", "char *const *"},
      {"const volatile char *const volatile *const *v", "const volatile char *const volatile *const *"},
      {"int **v", "int **"},
      {"int (*v)[3]", "int (*)[3]"},
      {"int (*v)[]", "int (*)[]"},
      {"int v[2][3][4]", "int (*)[3][4]"},
      {"const int (*v)[3]", "const int (*)[3]"},
      {"char *const (*v)[3]", "char *const (*)[3]"},
      {"char *const (**v)[3]", "char *const (**)[3]"},
      {"struct s {int a;} *(*v)[2]", "struct s *(*)[2]"},
      {"int (*v)(void)", "int (*)(void)"},
      {"int *(*const *v)(char, int *)", "int *(*const *)(char, int *)"},
      {"void (*(*v)(int (*)[2]))(long)", "void (*(*)(int (*)[2]))(long)"},
      {"int (*(*v)[2])(void)", "int (*(*)[2])(void)"},
      {"int (*(*v)(void))[3]", "int (*(*)(void))[3]"},
  };
  for (const auto& [declaration, name] : cases) {
    const Compiled c = compile(Stage::kCodegen, std::string(declaration) +
                                                    "; void f(void) { typeof(nullptr) n = v; }\n");
    REQUIRE_MESSAGE(c.error.has_value(), declaration);
    CHECK(c.error->message.starts_with("cannot convert " + std::string(name) + " to nullptr_t:"));
  }
}

}  // namespace c6502::suite
