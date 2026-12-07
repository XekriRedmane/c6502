// A signed byte compared with a constant, on either side and in each
// order, branches as C says for every value of the byte, in both
// pipelines. The 1-byte lowering splits on the byte's sign and compares
// unsigned within it.
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

// Returns the sum, over every byte value `a` for which `test` is true,
// of `a + 129`, modulo 2^16, as the program below computes it.
unsigned expected(bool (*test)(int a, int k), int k) {
  unsigned n = 0;
  for (int a = -128; a < 128; ++a) {
    if (test(a, k)) {
      n += static_cast<unsigned>(a + 129);
    }
  }
  return n & 0xFFFF;
}

std::string program(const std::string& cond) {
  return R"c(
        volatile signed char v;
        unsigned run(void) {
            unsigned n = 0;
            for (int i = -128; i < 128; i++) {
                v = (signed char)i;
                signed char a = v;
                if ()c" +
         cond + R"c() n += (unsigned)(i + 129);
            }
            return n;
        }
        int main(void) { return (int)run(); }
        )c";
}

struct Form {
  const char* text;
  bool (*test)(int a, int k);
};

TEST_CASE("signed byte compares with a constant") {
  const Form forms[] = {
      {"a < K", [](int a, int k) { return a < k; }},
      {"a <= K", [](int a, int k) { return a <= k; }},
      {"a > K", [](int a, int k) { return a > k; }},
      {"a >= K", [](int a, int k) { return a >= k; }},
      {"K < a", [](int a, int k) { return k < a; }},
      {"K >= a", [](int a, int k) { return k >= a; }},
  };
  for (const int k : {-128, -9, -8, -1, 1, 8, 9, 126, 127}) {
    for (const Form& form : forms) {
      std::string cond = form.text;
      cond.replace(cond.find('K'), 1, "(" + std::to_string(k) + ")");
      for (bool optimize : {false, true}) {
        INFO(cond << " optimize=" << optimize);
        auto r = build_sim(program(cond), optimize).run(5'000'000);
        CHECK_FALSE(r.timed_out);
        CHECK(static_cast<unsigned>(r.return_int()) == expected(form.test, k));
      }
    }
  }
}

}  // namespace
}  // namespace c6502::suite
