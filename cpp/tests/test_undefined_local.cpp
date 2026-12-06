// A local that a path reads before writing it has an indeterminate
// value there, and under -O the function gets no soft-stack frame for
// it.
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

TEST_CASE("undefined_local: a local read before it's written on one path gets no frame") {
  // `x` has no value on the path that skips the call, and `key` none on
  // the path that never enters the loop, as the compiler sees it. Each
  // function used to keep that value in a soft-stack frame.
  const std::string asm_text = codegen(
      "unsigned char g(void);\n"
      "unsigned char f(unsigned char k) {\n"
      "    unsigned char x;\n"
      "    if (k) x = g();\n"
      "    return x;\n"
      "}\n"
      "unsigned char idle_poll(void) {\n"
      "    unsigned char key;\n"
      "    for (unsigned char n = 35; n != 0; n--) {\n"
      "        key = g();\n"
      "        if (key != 0) break;\n"
      "    }\n"
      "    return key;\n"
      "}\n",
      true);
  for (const char* fn : {"f", "idle_poll"}) {
    INFO(fn);
    for (const std::string& line : function_body(asm_text, fn)) {
      CHECK_FALSE(contains(line, "SSP"));
      CHECK_FALSE(contains(line, "FP"));
    }
  }
}

TEST_CASE("undefined_local: the defined paths keep their values") {
  const char* src = R"c(
        unsigned char calls;
        unsigned char g(void) { return ++calls == 3 ? 7 : 0; }
        unsigned char idle_poll(void) {
            unsigned char key;
            for (unsigned char n = 35; n != 0; n--) {
                key = g();
                if (key != 0) break;
            }
            return key;
        }
        int main(void) { return idle_poll() * 10 + calls; }
    )c";
  CHECK(both_paths(src) == PipelineReturns{73, 73});
}

}  // namespace
}  // namespace c6502::suite
