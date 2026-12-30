// The fuzzers' generators (src/fuzz/exprs.h, calls.h, stmts.h, loops.h,
// mixed.h, aggregates.h, and split.h) against the programs in
// golden/fuzz/.
#include <optional>
#include <regex>
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "fuzz/aggregates.h"
#include "fuzz/anonymous_members.h"
#include "fuzz/calls.h"
#include "fuzz/exprs.h"
#include "fuzz/compatible_structs.h"
#include "fuzz/initializer_braces.h"
#include "fuzz/loops.h"
#include "fuzz/mixed.h"
#include "fuzz/split.h"
#include "fuzz/stmts.h"
#include "fuzz/struct_tags.h"
#include "sim_case.h"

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

TEST_CASE("fuzz: loops counts down through 0 only from kCountdownSeeds on") {
  // The text of each countdown form, and of an `int8_t` counter. The
  // family of loops over words, which a quarter of the seeds write, has
  // a `for` over a byte that tests for 0xFF too, but the layout puts its
  // header on three lines.
  const std::vector<std::string> forms = {R"(while \(i\d+--\))",
                                          R"(for \(i\d+ = [^;\n]*; i\d+ != 0xFF; i\d+--\))",
                                          R"(i\d+-- > 0;\))",
                                          R"(while \(i\d+-- != 0\))",
                                          R"(while \(--i\d+ >= 0\))",
                                          R"(i\d+ >= 0; i\d+--\))",
                                          R"(\bint8_t i\d+ = 0)"};
  std::vector<int> found(forms.size());
  std::vector<int> below(forms.size());
  for (int i = 0; i < 200; ++i) {
    const std::string high = fuzz::loops::make_program(fuzz::loops::kCountdownSeeds + i).source;
    const std::string low = fuzz::loops::make_program(fuzz::loops::kCountdownSeeds - 1 - i).source;
    for (std::size_t f = 0; f < forms.size(); ++f) {
      const std::regex form(forms[f]);
      found[f] += std::regex_search(high, form) ? 1 : 0;
      below[f] += std::regex_search(low, form) ? 1 : 0;
    }
  }
  for (std::size_t f = 0; f < forms.size(); ++f) {
    INFO(forms[f]);
    CHECK(found[f] > 0);
    CHECK(below[f] == 0);
  }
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

TEST_CASE("fuzz: aggregates aligns automatic objects only from kAutoAlignSeeds on") {
  // A local array, a parameter, a result, a compound literal, and a
  // temporary whose address the program sees.
  const std::vector<std::string> forms = {R"(alignas\(\d+\) uint8_t a\d+\[)",
                                          R"(struct Q a\d+_[,)])", R"(struct Q au\d+\()",
                                          R"(\(alignas\(\d+\) uint8_t\[8\]\)\{)",
                                          R"( : qg\[\d\]\)\.b)"};
  std::vector<int> found(forms.size());
  std::vector<int> below(forms.size());
  for (int i = 0; i < 100; ++i) {
    const std::string high =
        fuzz::aggregates::make_program(fuzz::aggregates::kAutoAlignSeeds + i).source;
    const std::string low =
        fuzz::aggregates::make_program(fuzz::aggregates::kAutoAlignSeeds - 1 - i).source;
    for (std::size_t f = 0; f < forms.size(); ++f) {
      const std::regex form(forms[f]);
      found[f] += std::regex_search(high, form) ? 1 : 0;
      below[f] += std::regex_search(low, form) ? 1 : 0;
    }
  }
  for (std::size_t f = 0; f < forms.size(); ++f) {
    INFO(forms[f]);
    CHECK(found[f] > 0);
    CHECK(below[f] == 0);
  }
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

TEST_CASE("fuzz: types with anonymous members match their twins") {
  for (int seed = 0; seed < 40; ++seed) {
    const std::string source = fuzz::anonymous_members::program(seed);
    INFO("seed " << seed << "\n" << source);
    CHECK(c6502::suite::build_sim(source, true).run().return_int_signed() == 0);
  }
}

TEST_CASE("fuzz: a struct defined in many scopes matches its twin") {
  for (int seed = 0; seed < 40; ++seed) {
    const std::string source = fuzz::compatible_structs::program(seed);
    INFO("seed " << seed << "\n" << source);
    CHECK(c6502::suite::build_sim(source, true).run().return_int_signed() == 0);
  }
}

TEST_CASE("fuzz: lists that leave out braces initialize what the generator works out") {
  using fuzz::initializer_braces::Overrides;
  for (int seed = 0; seed < 80; ++seed) {
    const std::string source = fuzz::initializer_braces::program(
        seed / 2, seed % 2 == 0 ? Overrides::kBraced : Overrides::kAny);
    INFO("seed " << seed << "\n" << source);
    CHECK(c6502::suite::build_sim(source, true).run().return_int_signed() == 0);
  }
}

TEST_CASE("fuzz: c6502 agrees with the sizes the struct tag generator works out") {
  using fuzz::struct_tags::Places;
  constexpr Places places[] = {Places::kNoMore, Places::kMembers, Places::kAllForms};
  for (int seed = 0; seed < 60; ++seed) {
    const std::string source = fuzz::struct_tags::program(seed, places[seed % 3]);
    const c6502::suite::Compiled c =
        c6502::suite::compile(c6502::suite::Stage::kTac, source);
    CHECK_MESSAGE(!c.error.has_value(), "seed " << seed << ": "
                                                << (c.error ? c.error->message : "") << "\n"
                                                << source);
  }
}
