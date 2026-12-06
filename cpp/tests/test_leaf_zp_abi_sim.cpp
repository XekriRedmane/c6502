#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

std::string codegen_main(const std::string& source) {
  const auto o = compile_main({"c6502", "-", "-S", "-O"}, source);
  REQUIRE(o.status.value_or(-1) == 0);
  return o.out();
}

std::int64_t sim_return_int(const std::string& source) {
  const sim::SimResult r = build_sim(source, Pipeline::kOptimized).run(5'000'000);
  CHECK_FALSE(r.timed_out);
  return r.return_int_signed();
}

}  // namespace

TEST_CASE("leaf_zp_abi sim: a zp_abi leaf returns the right value") {
  CHECK(sim_return_int(R"c([[c6502::zp_abi]] int add(int a, int b) {     return a + b; } int main(void) { return add(3, 4); })c") == 7);
}

TEST_CASE("leaf_zp_abi sim: a caller with locals calls a zp_abi function") {
  // The caller has body locals of its own, x and y, and the regalloc
  // keeps them off the callee's parameter bytes, or the writes of the
  // arguments would clobber them. `n` is 0 in the simulator, so x is
  // 10, y is 20, and the sum is 30.
  CHECK(sim_return_int(R"c([[c6502::zp_abi]] int add(int a, int b) {     return a + b; } int main(int n) {     int x = n + 10;     int y = n + 20;     return add(x, y); })c") == 30);
}

TEST_CASE("leaf_zp_abi sim: a zp_abi function may make a direct non-recursive call") {
  CHECK(sim_return_int(R"c(int helper(int x) { return x + 1; } [[c6502::zp_abi]] int wrap(int x) { return helper(x); } int main(void) { return wrap(3); })c") == 4);
}

TEST_CASE("leaf_zp_abi sim: an eligible function that makes a call has no prologue") {
  // The private-pool allocator gives `x`, live across the call of
  // `touch`, a zero-page slot disjoint from every function that can be
  // live with it, so no callee-saved prologue is needed.
  const std::string src = R"c([[c6502::zp_abi]] void touch(unsigned char x) { (void)x; } [[c6502::zp_abi]] unsigned char wrap(unsigned char a, unsigned char b) {   unsigned char x = a;   touch(b);   return x; } int main(void) { return wrap(7, 3); })c";
  const std::string text = codegen_main(src);
  const std::size_t wrap_at = text.find("\nwrap:");
  const std::size_t main_at = text.find("\nmain:");
  REQUIRE(wrap_at != std::string::npos);
  REQUIRE(main_at != std::string::npos);
  REQUIRE(wrap_at < main_at);
  const std::string wrap_body = text.substr(wrap_at, main_at - wrap_at);
  CHECK_FALSE(contains(wrap_body, "STA   SSP"));
  CHECK_FALSE(contains(wrap_body, "STA   FP"));
  CHECK_FALSE(contains(wrap_body, ";"));
  CHECK(sim_return_int(src) == 7);
}

TEST_CASE("leaf_zp_abi sim: a zp_abi caller and its callee get disjoint slots") {
  // src/passes/zp_slot_allocation.h keeps them apart, or the callee's
  // writes of its arguments would clobber the caller's live parameters.
  // Each function's leading `v` or `w` arrives in A and X, so the
  // parameters after it arrive in their slots, one per byte.
  const std::string src = R"c([[c6502::zp_abi]] void noop(int w, int x, int y) { (void)w; (void)x; (void)y; } [[c6502::zp_abi]] int caller(int v, int a, int b) {   noop(v, a + 100, 0);   return b; } int main(void) { return caller(1, 2, 5); })c";
  CHECK(sim_return_int(src) == 5);
  const std::string text = codegen_main(src);
  for (const char* line : {"__zpabi_caller__a_0\tEQU\t$80", "__zpabi_caller__a_1\tEQU\t$81",
                           "__zpabi_caller__b_0\tEQU\t$82", "__zpabi_caller__b_1\tEQU\t$83",
                           "__zpabi_noop__x_0\tEQU\t$84", "__zpabi_noop__x_1\tEQU\t$85",
                           "__zpabi_noop__y_0\tEQU\t$86", "__zpabi_noop__y_1\tEQU\t$87"}) {
    INFO(line);
    CHECK(contains(text, line));
  }
}

TEST_CASE("leaf_zp_abi sim: a function nothing calls gets slots like a called one") {
  // `allocate_zp_slots` places the slots of every zp_abi function in the
  // call graph's topological order, which holds `unused` too, though
  // nothing calls it. Its sret pointer comes first in its slot symbols
  // and last in `make_layout`'s addresses, so a function left out of
  // that order would pair the two lists wrongly.
  const std::string src = R"c(
struct P { int a; int b; };
struct P unused(int pad, int x, int y) { struct P p = {x + pad, y}; return p; }
struct P make(int pad, int x, int y) { struct P p = {x * 2 + pad, y - 1}; return p; }
int main(void) { struct P p = make(1, 20, 7); return p.a + p.b; }
)c";
  CHECK(sim_return_int(src) == 47);
}

// A name that holds `__`, or one that ends with `_` or `_<digits>`, is a
// C identifier, and the slot symbols built from it must still name one
// byte each. Each function's leading `pad` arrives in A and X, so the
// parameters after it arrive in their slots.
TEST_CASE("leaf_zp_abi sim: parameters of f and f__g keep apart") {
  // Spelled plainly, `f`'s parameter `g__x` and `f__g`'s parameter `x`
  // would both be `__zpabi_f__g__x_<k>`. `f` holds its parameters across
  // the call of `f__g`, so the two must be different bytes.
  const std::string src = R"c(
int f__g(int pad, int x, int y) { return pad + x * 2 + y; }
int f(int pad, int g__x, int y) { int r = f__g(pad, y, g__x); return r + g__x - y; }
int main(void) { return f(1, 100, 7) + f(2, 30, 4); }
)c";
  CHECK(sim_return_int(src) == 274);
}

TEST_CASE("leaf_zp_abi sim: locals of f and f__g keep apart") {
  // Spelled plainly, `f`'s local `g__x` and `f__g`'s local `x` would both
  // be `__local_f__g__x_<k>`. `g__x` is live across the call of `f__g`.
  const std::string src = R"c(
int f__g(int n) { int x = n + 5; int k; for (k = 0; k < 3; k++) x = x * 2 + k; return x; }
int f(int n) { int g__x; int s = 0; for (g__x = 0; g__x < n; g__x++) s += f__g(g__x); return s + g__x; }
int main(void) { return f(5); }
)c";
  CHECK(sim_return_int(src) == 305);
}

TEST_CASE("leaf_zp_abi sim: a parameter a_0 keeps apart from byte 0 of a") {
  const std::string src = R"c(
int f(int pad, int a, char a_0) { return pad + a + a_0 * 3; }
int main(void) { return f(1, 1000, 7) + f(2, 2, 5); }
)c";
  CHECK(sim_return_int(src) == 1041);
}

}  // namespace c6502::suite
