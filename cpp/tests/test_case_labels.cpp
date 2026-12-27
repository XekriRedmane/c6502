// Tests of `case` labels that use what the body of their `switch`
// declares before them.
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

TEST_CASE("case labels: a label uses a struct declared in the switch's body") {
  CHECK(both_paths(R"(int f(int k) {
    switch (k) {
        struct s { char c[10]; };
        char object[5];
        constexpr int seven = 7;
        case sizeof(struct s): return 1;
        case sizeof object: return 2;
        case seven: return 3;
        case 20: {
            struct s { char c[21]; };
            switch (k + 1) {
                case sizeof(struct s): return 4;
                case 10: return 5;
            }
        }
        case 11: return 6;
    }
    return 0;
}
int main(void) { return f(10) * 1000 + f(5) * 100 + f(7) * 10 + f(20); }
)") == PipelineReturns{1234, 1234});
}

TEST_CASE("case labels: each switch has labels of its own") {
  const auto message = [](const std::string& body) {
    return compile_error(Stage::kTac, "int f(int k) { " + body + " return k; }\n").message;
  };
  CHECK(message("switch (k) { case 1: switch (k) { case 1: ; } case 2: case 1: ; }") ==
        "duplicate case value 1 in switch statement (C99 §6.8.4.2.3)");
  CHECK(message("switch (k) { case 1: switch (k) { case 2: case 2: ; } }") ==
        "duplicate case value 2 in switch statement (C99 §6.8.4.2.3)");
}

}  // namespace c6502::suite
