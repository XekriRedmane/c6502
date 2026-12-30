// Cases of the type checker's rules that the recorded calls of
// test_type_checking_calls.cpp don't reach, run on C source through the
// front end without the preprocessor.
#include <string>

#include "asdl/runtime.h"
#include "c99_ast.h"
#include "compile_case.h"
#include "doctest.h"
#include "errors.h"
#include "passes/front_end.h"
#include "passes/type_checker.h"
#include "passes/type_checking_types.h"

namespace {

namespace ir = c6502::c99_ast;
namespace tc = c6502::passes::type_checking;

// Returns "<error class>: <message>" of the error the front end gives
// for `src`, or "no error".
std::string error_of(const std::string& src) {
  c6502::passes::FrontEndOptions options;
  options.preprocess = false;
  std::string err;
  try {
    c6502::passes::front_end(src, options, err);
  } catch (const c6502::CompileError& e) {
    return e.python_type() + ": " + e.what();
  }
  return "no error";
}

// Returns the dump of the program the front end makes of `src`.
std::string checked(const std::string& src) {
  c6502::passes::FrontEndOptions options;
  options.preprocess = false;
  std::string err;
  return c6502::asdl::dump(c6502::passes::front_end(src, options, err).prog);
}

}  // namespace

TEST_CASE("type checker: a call through * and & of a function's name names it") {
  const std::string by_name = "IndirectCall(Var(\"f\" ";
  CHECK(checked("int f(void); int g(void) { return (*f)(); }").find(by_name) !=
        std::string::npos);
  CHECK(checked("int f(void); int g(void) { return (&f)(); }").find(by_name) !=
        std::string::npos);
  CHECK(checked("int f(void); int g(void) { return (*&*&f)(); }").find(by_name) !=
        std::string::npos);
  CHECK(checked("int f(void); int g(void) { return (**f)(); }").find(by_name) !=
        std::string::npos);
  const std::string fp_by_name = "IndirectCall(Var(\"fp\" ";
  CHECK(checked("int (*fp)(void); int g(void) { return (*fp)(); }").find(fp_by_name) !=
        std::string::npos);
  CHECK(checked("int (*fp)(void); int g(void) { return (&*fp)(); }").find(fp_by_name) !=
        std::string::npos);
  CHECK(error_of("int (*fp)(void); int g(void) { return (&fp)(); }").find(
            "called object is not a function or function pointer") != std::string::npos);
}

TEST_CASE("type checker: &* of an expression is the operand's decayed pointer") {
  SUBCASE("an element of a two-dimensional array") {
    CHECK(error_of("int h(void) { int a[2][3]; int *q = &*a[1]; return *q; }") == "no error");
  }
  SUBCASE("an array") {
    CHECK(error_of("int h(void) { int a[3]; int *q = &*a; return *q; }") == "no error");
  }
  SUBCASE("a compound literal of array type") {
    CHECK(error_of("int g(void) { int *p = &*(int[]){1, 2}; return *p; }") == "no error");
  }
  SUBCASE("a function") {
    CHECK(error_of("int f(void); int g(void) { int (*p)(void) = &*f; return p(); }") ==
          "no error");
  }
  SUBCASE("a pointer") {
    CHECK(error_of("int g(int *p) { int *q = &*p; return *q; }") == "no error");
  }
  SUBCASE("an integer") {
    CHECK(error_of("int g(void) { int x = 0; int *p = &*x; return *p; }") ==
          "TypeCheckError: unary '*' requires a pointer operand, got Int");
  }
}

TEST_CASE("type checker: a constant initializer can't convert an infinity or a NaN to an integer") {
  CHECK(error_of("static int x = 1e309;") ==
        "TypeCheckError: a constant initializer converts an infinity to the integer type int, "
        "which can't represent it (C99 §6.3.1.4p1, §6.6p4)");
  CHECK(error_of("static unsigned char x = -1e309;") ==
        "TypeCheckError: a constant initializer converts an infinity to the integer type "
        "unsigned char, which can't represent it (C99 §6.3.1.4p1, §6.6p4)");
  CHECK(error_of("static long x = (long)(0.0 / 0.0);") ==
        "TypeCheckError: a constant initializer converts a NaN to the integer type long, which "
        "can't represent it (C99 §6.3.1.4p1, §6.6p4)");
  CHECK(error_of("static int x = 1.5e4;") == "no error");
}

TEST_CASE("type checker: a ConstChar initializes as a signed char") {
  const ir::Type_const minus_one = ir::ConstChar{.value = -1};
  CHECK(static_cast<long long>(tc::coerce_init_const_value(minus_one, ir::Int{})) == -1);
  CHECK(static_cast<long long>(tc::coerce_init_const_value(minus_one, ir::Long{})) == -1);
  CHECK(static_cast<long long>(tc::coerce_init_const_value(minus_one, ir::UInt{})) == 0xFFFF);
  CHECK(static_cast<long long>(tc::coerce_init_const_value(minus_one, ir::Float{})) == 0xBF800000);
  CHECK(static_cast<long long>(tc::coerce_init_const_value(minus_one, ir::Bool{})) == 1);
  CHECK(tc::constant_type(minus_one) == ir::Type_data_type(ir::SChar{}));
}

TEST_CASE("type checker: the usual arithmetic conversions of two integer types") {
  using T = ir::Type_data_type;
  auto common = [](const T& a, const T& b) { return c6502::asdl::py_repr(tc::common_type(a, b)); };
  CHECK(common(ir::Int{}, ir::Int{}) == "Int()");
  CHECK(common(ir::Int{}, ir::UInt{}) == "UInt()");
  CHECK(common(ir::UInt{}, ir::Int{}) == "UInt()");
  CHECK(common(ir::UInt{}, ir::Long{}) == "Long()");
  CHECK(common(ir::Long{}, ir::ULong{}) == "ULong()");
  CHECK(common(ir::ULong{}, ir::LongLong{}) == "LongLong()");
  CHECK(common(ir::LongLong{}, ir::ULongLong{}) == "ULongLong()");
  CHECK(common(ir::Int{}, ir::ULongLong{}) == "ULongLong()");
  CHECK(common(ir::UInt{}, ir::LongLong{}) == "LongLong()");
  CHECK(common(ir::Const{.referenced_type = T(ir::Long{})}, ir::UInt{}) == "Long()");
  CHECK(common(ir::BitInt{.width = 24, .is_signed = true}, ir::UInt{}) ==
        "BitInt(width=24, is_signed=True)");
  CHECK(common(ir::BitInt{.width = 16, .is_signed = true}, ir::UInt{}) == "UInt()");
  CHECK(common(ir::BitInt{.width = 16, .is_signed = false}, ir::Int{}) == "UInt()");
  CHECK(common(ir::Int{}, ir::Double{}) == "Double()");
  CHECK(common(ir::Float{}, ir::ULongLong{}) == "Float()");
}

TEST_CASE("type checker: a subscript takes the pointer on either side") {
  CHECK(error_of("int a[3]; int g(int i) { return a[i]; }") == "no error");
  CHECK(error_of("int a[3]; int g(int i) { return i[a]; }") == "no error");
  CHECK(checked("int a[3]; int g(int i) { return i[a]; }") ==
        checked("int a[3]; int g(int i) { return a[i]; }"));
  CHECK(error_of("int a[3]; int *p; int g(void) { return a[p]; }") ==
        "TypeCheckError: subscript needs a pointer/array operand and an integer operand; got "
        "Pointer(referenced_type=Int()) and Pointer(referenced_type=Int())");
  CHECK(error_of("int g(int i, int j) { return i[j]; }") ==
        "TypeCheckError: subscript needs a pointer/array operand and an integer operand; got "
        "Int() and Int()");
}

// `sizeof(char[70000])` gave 70000 truncated to 16 bits, and `char
// a[70000];` compiled. An array type is at most SIZE_MAX bytes wherever
// it's written.
TEST_CASE("type checker: an array type larger than SIZE_MAX is rejected") {
  const std::string too_big =
      " bytes, more than SIZE_MAX (65535), the most `sizeof` can give and the most the 6502's "
      "address space holds";
  CHECK(error_of("char a[65535];") == "no error");
  CHECK(error_of("int f(void) { return sizeof(char[65535]); }") == "no error");
  CHECK(error_of("char a[65536];") ==
        "TypeCheckError: file-scope object 'a': the array type is 65536" + too_big);
  CHECK(error_of("int f(void) { return sizeof(int[40000]); }") ==
        "TypeCheckError: sizeof type: the array type is 80000" + too_big);
  CHECK(error_of("int f(void) { return sizeof(char[300][300]); }") ==
        "TypeCheckError: sizeof type: the array type is 90000" + too_big);
  CHECK(error_of("struct s { char b[300]; }; struct s t[256];") ==
        "TypeCheckError: file-scope object 't': the array type is 76800" + too_big);
  CHECK(error_of("void f(void) { char *p = (char (*)[70000])0; }") ==
        "TypeCheckError: cast target: the array type is 70000" + too_big);
}

// C99 §6.2.1p7 starts an object's scope at the end of its declarator, so
// its initializer may name it. Each program returns 1.
TEST_CASE("type checker: an initializer names the object it initializes") {
  const char* programs[] = {
      "void *q = &q; int main(void) { return q == &q; }",
      "static void *q = &q; int main(void) { return q == &q; }",
      "int main(void) { static void *p = &p; return p == &p; }",
      "int main(void) { void *p = &p; return p == &p; }",
      "int x = sizeof x; int main(void) { return x == sizeof(int); }",
      "int main(void) { int x = sizeof x; return x == sizeof(int); }",
      "void *a[2] = {a, &a[1]}; int main(void) { return a[0] == a && a[1] == &a[1]; }",
      "int main(void) { static void *a[2] = {a, &a[1]}; return a[0] == a && a[1] == &a[1]; }",
      "struct S { struct S *p; int v; }; struct S s = {&s, 1};\n"
      "int main(void) { return s.p->v; }",
      "struct S { struct S *p; int v; };\n"
      "int main(void) { static struct S s = {&s, 1}; struct S t = {&t, 1}; "
      "return s.p->v == t.p->v; }",
  };
  for (const char* src : programs) {
    INFO(src);
    CHECK(c6502::suite::run_program(src) == c6502::asdl::Int(1));
  }
}

TEST_CASE("type checker: a constexpr or auto object can't name itself in its initializer") {
  CHECK(error_of("constexpr int y = y;").find("the initializer of `constexpr` object 'y' names "
                                              "'y'") != std::string::npos);
  CHECK(error_of("int f(void) { constexpr int y = y + 1; return y; }")
            .find("the initializer of `constexpr` object 'y' names 'y'") != std::string::npos);
  CHECK(error_of("int f(void) { auto y = y; return y; }")
            .find("the initializer of `auto` object `y` uses the name `y`") != std::string::npos);
}

// A parameter's own qualifiers don't affect whether two function types
// are compatible (C23 §6.7.7.4p14), so a declaration and a definition
// may differ in them. A qualifier in the pointed-to type does matter.
TEST_CASE("type checker: declarations of a function may qualify a parameter differently") {
  CHECK(error_of("void f(const int x); void f(int x) { (void)x; }") == "no error");
  CHECK(error_of("int g(int y); int g(const int y) { return y; } int g(volatile int);") ==
        "no error");
  // Both rules apply to a function type inside another type too.
  CHECK(error_of("int f(int (*g)(int *const)); int f(int (*g)(int *)) { return g(0); }") ==
        "no error");
  CHECK(error_of("extern void (*p)(const char, int); void (*p)(char, volatile int);") ==
        "no error");
  CHECK(error_of("extern void (*p)(const char *); void (*p)(char *);")
            .find("incompatible redeclaration") != std::string::npos);
  CHECK(error_of("void h(const int *p); void h(int *p) { (void)p; }")
            .find("incompatible redeclaration of 'h'") != std::string::npos);
}

TEST_CASE("type checker: a function returns the unqualified version of the type it's declared with") {
  CHECK(error_of("const int f(void); int f(void) { return 1; }") == "no error");
  CHECK(error_of("extern volatile int (*p)(void); const int (*p)(void);") == "no error");
  CHECK(error_of("const int f(void); void g(void) { typeof(f()) x; x = 1; }") == "no error");
  CHECK(error_of("typedef const struct {int a;} T; T f(void); "
                 "void g(void) { typeof(f()) x = f(); x.a = 1; auto y = f(); y.a = 2; }") ==
        "no error");
  CHECK(error_of("typedef int F(void); const F f(void);")
            .find("function-typed return") != std::string::npos);
  CHECK(error_of("typedef int A[3]; const A f(void);")
            .find("array return type") != std::string::npos);
  // A qualifier of the type that a returned pointer points to is part of
  // the function's type.
  CHECK(error_of("const int *f(void); int *f(void) { return 0; }")
            .find("incompatible redeclaration of 'f'") != std::string::npos);
  CHECK(error_of("const int *f(void); void g(void) { *f() = 1; }")
            .find("const-qualified") != std::string::npos);
}
