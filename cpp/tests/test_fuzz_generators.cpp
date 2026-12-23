// The fuzzers' generators (src/fuzz/exprs.h, calls.h, stmts.h, loops.h,
// mixed.h, aggregates.h, and split.h) against the programs in
// golden/fuzz/.
#include <optional>
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "fuzz/aggregates.h"
#include "fuzz/calls.h"
#include "fuzz/exprs.h"
#include "fuzz/loops.h"
#include "fuzz/mixed.h"
#include "fuzz/split.h"
#include "fuzz/stmts.h"

namespace fuzz = c6502::fuzz;
using c6502::suite::read_repo_file;

TEST_CASE("fuzz: the generators write golden/fuzz/'s programs") {
  for (int seed = 0; seed < 100; ++seed) {
    INFO("seed " << seed);
    CHECK(fuzz::exprs::make_program(seed).source ==
          read_repo_file("golden/fuzz/exprs" + std::to_string(seed) + ".c"));
    CHECK(fuzz::calls::make_program(seed).source ==
          read_repo_file("golden/fuzz/calls" + std::to_string(seed) + ".c"));
    const fuzz::GeneratedProgram stmts = fuzz::stmts::make_program(seed);
    CHECK(stmts.source == read_repo_file("golden/fuzz/stmts" + std::to_string(seed) + ".c"));
    REQUIRE(stmts.expected);
    CHECK(stmts.source.rfind("// expect: " + std::to_string(*stmts.expected) + "\n", 0) == 0);
  }
}

TEST_CASE("fuzz: exprs and calls know main's result only for exprs") {
  CHECK(fuzz::exprs::make_program(5).expected == 0);
  CHECK(fuzz::calls::make_program(5).expected == std::nullopt);
}

TEST_CASE("fuzz: a seed gives the same program twice") {
  CHECK(fuzz::exprs::make_program(7) == fuzz::exprs::make_program(7));
  CHECK(fuzz::calls::make_program(7) == fuzz::calls::make_program(7));
}

TEST_CASE("fuzz: the loops generator writes golden/fuzz/'s programs") {
  for (int seed = 0; seed < 20; ++seed) {
    INFO("seed " << seed);
    const fuzz::GeneratedProgram p = fuzz::loops::make_program(seed);
    CHECK(p.source == read_repo_file("golden/fuzz/loops" + std::to_string(seed) + ".c"));
    CHECK(p.expected == std::nullopt);
  }
  CHECK(fuzz::loops::make_program(7) == fuzz::loops::make_program(7));
}

TEST_CASE("fuzz: the aggregates generator writes golden/fuzz/'s programs") {
  for (int seed = 0; seed < 20; ++seed) {
    INFO("seed " << seed);
    const fuzz::GeneratedProgram p = fuzz::aggregates::make_program(seed);
    CHECK(p.source == read_repo_file("golden/fuzz/aggregates" + std::to_string(seed) + ".c"));
    CHECK(p.expected == std::nullopt);
  }
  CHECK(fuzz::aggregates::make_program(7) == fuzz::aggregates::make_program(7));
}

TEST_CASE("fuzz: the mixed generator writes golden/fuzz/'s programs") {
  for (int seed = 0; seed < 20; ++seed) {
    INFO("seed " << seed);
    const fuzz::GeneratedProgram p = fuzz::mixed::make_program(seed);
    CHECK(p.source == read_repo_file("golden/fuzz/mixed" + std::to_string(seed) + ".c"));
    CHECK(p.expected == std::nullopt);
  }
}

TEST_CASE("fuzz: the split generator writes golden/fuzz/'s programs") {
  for (int seed = 0; seed < 20; ++seed) {
    INFO("seed " << seed);
    const fuzz::GeneratedProgram p = fuzz::split::make_program(seed);
    CHECK(p.source == read_repo_file("golden/fuzz/split" + std::to_string(seed) + ".c"));
    CHECK(p.expected == std::nullopt);
  }
}
