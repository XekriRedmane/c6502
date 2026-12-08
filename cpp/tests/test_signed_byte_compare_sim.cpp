#include <cstddef>
#include <string>
#include <vector>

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

// A multi-byte compare with a constant flips the top byte's sign bit on
// both sides and takes the order from C. The values sit at the edges of
// each byte, where a borrow from the bytes below decides the top byte.
struct WideForm {
  const char* text;
  bool (*test)(long long a, long long k);
};

// Returns `k` as a C constant of `type`. A literal of the most negative
// value is the negation of one that doesn't fit, so it's written as a
// difference.
std::string constant(const char* type, long long k) {
  const std::string value =
      k == -2147483647LL - 1 ? "-2147483647L - 1" : std::to_string(k) + "L";
  return std::string("((") + type + ")(" + value + "))";
}

void check_wide(const char* type, const std::vector<long long>& values,
                const std::vector<long long>& constants) {
  std::string list;
  for (long long v : values) {
    list += constant(type, v) + ", ";
  }
  const WideForm forms[] = {
      {"a < K", [](long long a, long long k) { return a < k; }},
      {"a <= K", [](long long a, long long k) { return a <= k; }},
      {"a > K", [](long long a, long long k) { return a > k; }},
      {"a >= K", [](long long a, long long k) { return a >= k; }},
  };
  for (const long long k : constants) {
    for (const WideForm& form : forms) {
      std::string cond = form.text;
      cond.replace(cond.find('K'), 1, constant(type, k));
      const std::string src = std::string("volatile ") + type + " v[] = {" + list + "};\n" +
                              "unsigned run(void) {\n"
                              "    unsigned n = 0;\n"
                              "    for (unsigned char i = 0; i < sizeof v / sizeof v[0]; i++) {\n"
                              "        " + type + " a = v[i];\n"
                              "        if (" + cond + ") n |= 1u << i;\n"
                              "    }\n"
                              "    return n;\n"
                              "}\n"
                              "int main(void) { return (int)run(); }\n";
      unsigned want = 0;
      for (std::size_t i = 0; i < values.size(); ++i) {
        if (form.test(values[i], k)) {
          want |= 1u << i;
        }
      }
      for (bool optimize : {false, true}) {
        INFO(type << ": " << cond << " optimize=" << optimize);
        auto r = build_sim(src, optimize).run(5'000'000);
        CHECK_FALSE(r.timed_out);
        CHECK((static_cast<unsigned>(r.return_int()) & 0xFFFF) == want);
      }
    }
  }
}

TEST_CASE("signed int compares with a constant") {
  check_wide("int",
             {-32768, -32767, -257, -256, -255, -129, -128, -1, 0, 1, 127, 128, 255, 256,
              32766, 32767},
             {-32768, -256, -129, -1, 0, 1, 255, 256, 32767});
}

TEST_CASE("signed long compares with a constant") {
  check_wide("long",
             {-2147483647LL - 1, -2147483647LL, -65536, -65535, -32769, -256, -1, 0, 1, 255,
              65535, 65536, 16777216, 2147483646, 2147483647},
             {-2147483647LL - 1, -65536, -1, 0, 65535, 65536, 2147483647});
}

}  // namespace
}  // namespace c6502::suite
