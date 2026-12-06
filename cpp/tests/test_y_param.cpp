// Under -O, the first one-byte parameter that a declaration without
// `register`, `in_*`, or `zeropage` leaves out of A and X arrives in Y
// (`default_param_registers` in cpp/src/passes/abi_selection.cpp). A
// `static` function takes it in Y only when its calls save more than
// its body spends. The functions below are marked `zp_abi`, which keeps
// -O from inlining them.
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

std::string compile_s(const std::string& src) {
  const auto o = compile_main({"c6502", "-", "-S", "-O"}, src);
  REQUIRE(o.status.has_value());
  CHECK_MESSAGE(*o.status == 0, o.err());
  return o.out();
}

// Returns the text of `fn` in `out`, from its label to the next blank
// line after its first instruction.
std::string body_of(const std::string& out, const std::string& fn) {
  const std::size_t at = out.find("\n" + fn + ":");
  REQUIRE(at != std::string::npos);
  const std::size_t end = out.find("\n\n", out.find("SUBROUTINE", at) + 12);
  return out.substr(at, end - at);
}

std::int64_t sim_return_int(const std::string& source) {
  const sim::SimResult r = build_sim(source, Pipeline::kOptimized).run(5'000'000);
  CHECK_FALSE(r.timed_out);
  return r.return_int_signed();
}

}  // namespace

TEST_CASE("y_param: a byte after a pointer arrives in Y at an extern function") {
  const std::string out = compile_s(
      "void str_nth(const unsigned char *table, unsigned char n);\n"
      "extern const unsigned char NAMES[40];\n"
      "extern unsigned char which;\n"
      "void say(void) { str_nth(NAMES, which); str_nth(NAMES, 3); }\n");
  const std::string say = body_of(out, "say");
  CHECK(contains(say, "LDY   which"));
  CHECK(contains(say, "LDY   #$03"));
  CHECK_FALSE(contains(say, "__zpabi_str_nth__n"));
  CHECK(contains(out, "; ext str_nth params=__zpabi_str_nth__table_0,__zpabi_str_nth__table_1,"
                      "__zpabi_str_nth__n param_regs=A,X,Y\n"));
}

TEST_CASE("y_param: the third byte parameter arrives in Y") {
  const std::string src =
      "unsigned char out[3];\n"
      "[[c6502::zp_abi]] void put3(unsigned char a, unsigned char b, unsigned char c) {\n"
      "    out[0] = a; out[1] = b; out[2] = c;\n"
      "}\n"
      "int main(void) { put3(1, 2, 3); return out[0] * 100 + out[1] * 10 + out[2]; }\n";
  const std::string out = compile_s(src);
  CHECK(contains(body_of(out, "put3"), "STY   out+2"));
  CHECK(contains(out, "param_regs=A,X,Y\n"));
  CHECK(sim_return_int(src) == 123);
}

TEST_CASE("y_param: a static function whose call saves less than its body spends keeps the slot") {
  // The one call passes a temporary computed in A, which saves a byte
  // (`TAY` in place of `STA`), and `f` reads `n` after a call, which
  // would cost it a 2-byte `STY`.
  const std::string out = compile_s(
      "void g(void);\n"
      "unsigned char out, v;\n"
      "[[c6502::zp_abi]] static void f(unsigned char *p, unsigned char n) { g(); *p = n; }\n"
      "void use(void) { f(&out, v + 1); }\n");
  CHECK(contains(out, "; def f params=__zpabi_f__p_0,__zpabi_f__p_1,__zpabi_f__n "));
  CHECK_FALSE(contains(out, "param_regs=A,X,Y"));
  CHECK(contains(body_of(out, "use"), "STA   __zpabi_f__n"));
}

TEST_CASE("y_param: a static function whose calls save more than its body spends takes Y") {
  const std::string out = compile_s(
      "void g(void);\n"
      "unsigned char out;\n"
      "[[c6502::zp_abi]] static void f(unsigned char *p, unsigned char n) { g(); *p = n; }\n"
      "void use(void) { f(&out, 1); f(&out, 2); }\n");
  CHECK(contains(out, "param_regs=A,X,Y\n"));
  const std::string use = body_of(out, "use");
  CHECK(contains(use, "LDY   #$01"));
  CHECK(contains(use, "LDY   #$02"));
}

TEST_CASE("y_param: a routine at a fixed address takes no parameter in Y unless it names it") {
  const auto o = compile_main({"c6502", "-", "-S", "-O"},
                              "[[c6502::zp_abi, c6502::address(0x9000)]] void rom(unsigned char a, "
                              "unsigned char b, unsigned char c);\n"
                              "void use(void) { rom(1, 2, 3); }\n");
  REQUIRE(o.status.has_value());
  CHECK(*o.status != 0);
  CHECK(contains(o.err(), "every parameter has to be passed in a register"));
}

TEST_CASE("y_param: a struct-returning function takes its first byte parameter in Y") {
  const std::string src =
      "struct big { unsigned char a; unsigned int b; unsigned char c; };\n"
      "unsigned char tab[16] = {1, 2, 3, 4};\n"
      "[[c6502::zp_abi]] struct big make(unsigned char i) {\n"
      "    struct big r; r.a = tab[i]; r.b = tab[i + 1] * 3u; r.c = i; return r;\n"
      "}\n"
      "int main(void) { struct big x = make(1); return x.a + x.b + x.c; }\n";
  const std::string out = compile_s(src);
  CHECK(contains(out, "; def make params=__zpabi_make__0_0,__zpabi_make__0_1,__zpabi_make__i "));
  CHECK(contains(out, "param_regs=A,X,Y\n"));
  CHECK(sim_return_int(src) == 2 + 9 + 1);
}

}  // namespace c6502::suite
