// The dead-store elimination that runs after `static_indexed_access`,
// which leaves the address arithmetic of each access it makes indexed
// unread (the post-fixed-point list in cpp/src/passes/optimization/optimizer.cpp).
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace suite = c6502::suite;

namespace {

// A loop over a static struct's array member, then another use of X.
// Before the second pass of the elimination, the counter's unread add
// into the address kept it out of X, and the loop stepped a zero-page
// byte with `INC i; LDA i; CMP #$0B`.
constexpr const char* kSource = R"(#include <stdint.h>
struct pl { uint8_t a[49]; uint8_t owned[11]; uint8_t ready; };
struct pl player;
void census(void) {
    for (uint8_t i = 1; i < 11; i++)
        player.owned[i] = 0;
    player.owned[player.ready]++;
}
int main(void) {
    player.ready = 3;
    census();
    return player.owned[3] + player.owned[1];
}
)";

}  // namespace

TEST_CASE("dead_store_elimination: the address of an indexed store is dropped after it") {
  const std::string tac = suite::run_source(suite::Stage::kTac, kSource, {.optimize = true});
  const std::size_t start = tac.find("name='census'");
  const std::size_t end = tac.find("name='main'");
  REQUIRE(start != std::string::npos);
  REQUIRE(end != std::string::npos);
  const std::string census = tac.substr(start, end - start);
  CHECK(suite::contains(census, "IndexedSymbolStore"));
  CHECK_FALSE(suite::contains(census, ".base"));
  CHECK_FALSE(suite::contains(census, "GetAddress"));
}

TEST_CASE("dead_store_elimination: a loop counter beside another use of X goes in X") {
  const std::string text = suite::codegen(kSource, true);
  std::string body;
  for (const std::string& line : suite::function_body(text, "census")) {
    body += line + "\n";
  }
  CHECK(suite::contains(body, "INX"));
  CHECK(suite::search(R"(CPX\s+#\$0B)", body));
  CHECK_FALSE(suite::contains(body, "__local_census"));
  auto r = suite::build_sim(kSource, true).run();
  CHECK_FALSE(r.timed_out);
  CHECK(r.return_int() == 1);
}
