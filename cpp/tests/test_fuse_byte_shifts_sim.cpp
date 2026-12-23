// `(x >> a) << b` and `(x << a) >> b` of a byte, which strength
// reduction folds into one shift and an AND where that is shorter, give
// the values C does for every byte and every pair of counts from 1 to 7,
// in both pipelines.
#include <cstdint>
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

// The checksum of `f` over every byte, as the program computes it.
template <class F>
std::uint16_t checksum(F f) {
  std::uint16_t h = 0;
  for (int x = 0; x < 256; ++x) {
    h = static_cast<std::uint16_t>(h * 31u + f(static_cast<std::uint8_t>(x)));
  }
  return h;
}

// Returns a program whose function `f<k>` stores in `out[k]` the
// checksum over every byte of the shifts by `a` and then by the k-th
// pair's `b`, right then left for even k and left then right for odd k.
std::string program(int a) {
  std::string src = "#include <stdint.h>\nuint16_t out[14];\n";
  std::string calls;
  int n = 0;
  for (int b = 1; b < 8; ++b) {
    for (const bool right_first : {true, false}) {
      const std::string k = std::to_string(n++);
      src += "static void f" + k +
             "(void) {\n"
             "    uint16_t h = 0;\n"
             "    uint8_t x = 0;\n"
             "    do {\n"
             "        uint8_t t = x" + std::string(right_first ? " >> " : " << ") + std::to_string(a) +
             ";\n"
             "        h = (uint16_t)(h * 31u + (uint8_t)(t" + (right_first ? " << " : " >> ") +
             std::to_string(b) +
             "));\n"
             "    } while (++x != 0);\n"
             "    out[" + k + "] = h;\n}\n";
      calls += "    f" + k + "();\n";
    }
  }
  return src + "int main(void) {\n" + calls + "    return 0;\n}\n";
}

TEST_CASE("fuse_byte_shifts: every byte and pair of counts give C's values in both pipelines") {
  for (int a = 1; a < 8; ++a) {
    const std::string src = program(a);
    for (const Pipeline pipeline : kBothPipelines) {
      INFO("a=" << a << " pipeline=" << pipeline);
      const LoggedRun run = run_logged(src, pipeline, "out", 28, 50'000'000);
      int k = 0;
      for (int b = 1; b < 8; ++b) {
        for (const bool right_first : {true, false}) {
          const std::uint16_t want = checksum([&](std::uint8_t x) {
            const std::uint8_t t = right_first ? std::uint8_t(x >> a) : std::uint8_t(x << a);
            return right_first ? std::uint8_t(t << b) : std::uint8_t(t >> b);
          });
          const int got = run.log[2 * k] | run.log[2 * k + 1] << 8;
          CHECK_MESSAGE(got == want, "b=" << b << " right_first=" << right_first);
          ++k;
        }
      }
    }
  }
}

}  // namespace
}  // namespace c6502::suite
