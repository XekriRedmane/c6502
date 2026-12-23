// An array declared with no size is incomplete in its own initializer
// (C99 §6.7.8p22), so `sizeof` of the array there is an error. `sizeof`
// of one of its elements there, and of the array after the declaration,
// gives a size.
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

TEST_CASE("sizeof of an array in its own initializer is an error while its size is unknown") {
  for (const std::string source : {
           "int a[] = {sizeof a};\nint main(void) { return a[0]; }\n",
           "int main(void) { int a[] = {sizeof a}; return a[0]; }\n",
           "int main(void) { static int a[] = {sizeof a}; return a[0]; }\n",
       }) {
    CAPTURE(source);
    const Error e = compile_error(Stage::kTac, source);
    CHECK(e.type == "TypeCheckError");
    CHECK(e.message == "sizeof of an incomplete array type is illegal (C99 §6.5.3.4.1)");
  }
}

TEST_CASE("an array's elements have a size in its own initializer, and the array has one after it") {
  CHECK(both_paths("int a[] = {7, sizeof a[0]};\n"
                   "int main(void) { return a[1] * 10 + sizeof a; }\n") ==
        PipelineReturns{24, 24});
  CHECK(both_paths("int main(void) { int a[] = {7, sizeof a[0], 9}; return a[1] * 10 + sizeof a; "
                   "}\n") == PipelineReturns{26, 26});
}

}  // namespace
}  // namespace c6502::suite
