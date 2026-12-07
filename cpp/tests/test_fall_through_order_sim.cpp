// A chain of functions that each end by calling the next, which
// src/passes/fall_through_order.h places one after another so that
// each runs on into the next, run in both pipelines and compiled on its
// own and linked.
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

// Each callee comes before its caller in the source, so the pass moves
// c2, c3, and `put` to follow c1, in that order. `put` is too large to
// inline, so c2's call of it stays a `JSR`.
const char* const kSource = R"c(
#include <stdint.h>
uint8_t out[8];
uint8_t n;
void put(uint8_t c) { out[n] = c; n = (uint8_t)((n + 1) & 7); }
void c3(uint8_t x) { put((uint8_t)(x + 3)); }
void c2(uint8_t x) { put(x); c3((uint8_t)(x + 1)); }
void c1(uint8_t x) { put(x); c2((uint8_t)(x * 2)); }
int main(void) {
    c1(1); c1(5);
    return n * 100 + out[2] + out[5];
}
)c";
// c1(1) puts 1, 2, and 6, and c1(5) puts 5, 10, and 14.
constexpr std::int64_t kExpected = 6 * 100 + 6 + 14;

}  // namespace

TEST_CASE("fall_through_order sim: a chain runs on without its jumps") {
  const std::string text = codegen(kSource, Pipeline::kOptimized);
  INFO(text);
  CHECK_FALSE(contains(text, "JMP   c2"));
  CHECK_FALSE(contains(text, "JMP   c3"));
  CHECK_FALSE(contains(text, "JMP   put"));
  CHECK(contains(text, "into=c2"));
  CHECK(text.find("c1:") < text.find("c2:"));
  CHECK(text.find("c2:") < text.find("c3:"));
  CHECK(text.find("c3:") < text.find("put:"));
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(kSource, optimize).run().return_int() == kExpected);
  }
}

TEST_CASE("fall_through_order sim: the chain compiled on its own and linked runs") {
  TempDir tmp;
  const std::string obj = tmp.file("a.o");
  const std::string exe = tmp.file("a.out");
  REQUIRE(compile_object(kSource, obj) == 0);
  const compile_command::Outcome linked = link({obj}, exe);
  REQUIRE(linked.status.has_value());
  REQUIRE(*linked.status == 0);
  // The object's functions have no final `JMP` for the linker to drop,
  // and the link keeps each one in front of the next.
  const std::string listed = listing(exe);
  INFO(listed);
  for (const char* jump : {"JMP   c2", "JMP   c3", "JMP   put"}) {
    CHECK_FALSE(contains(listed, jump));
  }
  const ToolOutcome sizes = nm_main({"nm", "-S", obj});
  CHECK(contains(sizes.out, "0009 T c1"));
  const auto at = symbols(exe);
  CHECK(at.at("c1") < at.at("c2"));
  CHECK(at.at("c2") < at.at("c3"));
  CHECK(at.at("c3") < at.at("put"));
  CHECK(build_linked_sim(exe).run().return_int() == kExpected);
}

TEST_CASE("fall_through_order sim: a branch to the dropped jump lists as one to the next function") {
  // `inc_and_read` skips the `INC hi` to a label on its final `JMP
  // read_from`, so once the jump is gone the label has `read_from`'s
  // address, and the listing names the branch's target `read_from`.
  const char* const source = R"c(
#include <stdint.h>
uint8_t lo, hi, reads;
void read_from(void) { reads = (uint8_t)(reads + lo + hi); }
void inc_and_read(void) { if (++lo == 0) ++hi; read_from(); }
int main(void) { lo = 255; inc_and_read(); inc_and_read(); return reads; }
)c";
  TempDir tmp;
  const std::string obj = tmp.file("a.o");
  const std::string exe = tmp.file("a.out");
  REQUIRE(compile_object(source, obj) == 0);
  const compile_command::Outcome linked = link({obj}, exe);
  REQUIRE(linked.status.has_value());
  REQUIRE(*linked.status == 0);
  const std::string listed = listing(exe);
  INFO(listed);
  CHECK(contains(listed, "BNE   read_from"));
  CHECK_FALSE(contains(listed, "JMP   read_from"));
  // The first call makes lo 0 and hi 1, and the second makes lo 1.
  CHECK(build_linked_sim(exe).run().return_int() == 3);
}

}  // namespace c6502::suite
