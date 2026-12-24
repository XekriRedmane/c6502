#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "fuzz/calls.h"
#include "fuzz/exprs.h"
#include "fuzz/loops.h"
#include "fuzz/mixed.h"
#include "fuzz/reduce.h"
#include "fuzz/runner.h"
#include "fuzz/split.h"
#include "fuzz/yarpgen.h"

namespace {

namespace fuzz = c6502::fuzz;
using c6502::suite::repo_path;

fuzz::Runner runner() { return fuzz::Runner(repo_path("include")); }

std::string bad_paths(const std::vector<fuzz::Mode>& bad) {
  std::string out;
  for (fuzz::Mode m : bad) out += std::string(out.empty() ? "" : " ") + fuzz::mode_name(m);
  return out;
}

void check_agree(const fuzz::GeneratedProgram& p) {
  const fuzz::Results res = runner().run_all(p.source);
  INFO(fuzz::format_result(res) << "\n" << p.source);
  CHECK(bad_paths(fuzz::disagreements(res, p.expected)) == "");
}

}  // namespace

TEST_CASE("fuzz: seeds 0 to 2 of exprs agree on every path") {
  for (int seed = 0; seed < 3; ++seed) {
    INFO("seed " << seed);
    check_agree(fuzz::exprs::make_program(seed));
  }
}

TEST_CASE("fuzz: seeds 1 and 44 of calls agree on every path") {
  for (int seed : {1, 44}) {
    INFO("seed " << seed);
    check_agree(fuzz::calls::make_program(seed));
  }
}

TEST_CASE("fuzz: seeds 0 to 2 of loops agree on every path") {
  for (int seed = 0; seed < 3; ++seed) {
    INFO("seed " << seed);
    check_agree(fuzz::loops::make_program(seed));
  }
}

TEST_CASE("fuzz: seeds 0, 1, and 4 of mixed agree on every path") {
  // Seeds 2 and 3 need more than the unoptimized build's 253 bytes of frame.
  for (int seed : {0, 1, 4}) {
    INFO("seed " << seed);
    check_agree(fuzz::mixed::make_program(seed));
  }
}

TEST_CASE("fuzz: seeds 0 to 2 of split agree on every path") {
  for (int seed = 0; seed < 3; ++seed) {
    INFO("seed " << seed);
    const fuzz::GeneratedProgram p = fuzz::split::make_program(seed);
    CHECK(fuzz::units_of(p.source).size() >= 2);
    check_agree(p);
  }
}

TEST_CASE("fuzz: a program of units links them on the asm paths") {
  // Each unit defines its own static `k`, so the whole text is no
  // program, and only the TAC path fails. The asm paths compile the
  // units apart, and main returns 3 + 4.
  const std::string src =
      "// c6502-unit\n"
      "static int k(void) { return 3; }\n"
      "int g(void);\n"
      "int main(void) { return k() + g(); }\n"
      "// c6502-unit\n"
      "static int k(void) { return 4; }\n"
      "int g(void) { return k(); }\n";
  CHECK(fuzz::units_of(src).size() == 2);
  CHECK(fuzz::units_of("int main(void) { return 0; }\n").size() == 1);
  const fuzz::Results res = runner().run_all(src);
  CHECK(fuzz::is_error(res[fuzz::Mode::kTac]));
  CHECK(res[fuzz::Mode::kUnopt] == fuzz::Result(std::int64_t{7}));
  CHECK(res[fuzz::Mode::kOpt] == fuzz::Result(std::int64_t{7}));
  // A link error is the path's result.
  const fuzz::Results missing = runner().run_all(
      "// c6502-unit\nint g(void);\nint main(void) { return g(); }\n// c6502-unit\n");
  CHECK(fuzz::format_result(missing).find("opt=ERR LinkError") != std::string::npos);
  // A unit whose frame without -O is over the limit fails that path
  // alone, and the program counts as over the limit, with the -O path
  // compared with the interpreter.
  const fuzz::Results big = runner().run_all(
      "// c6502-unit\nint g(int i);\nint main(void) { return g(1); }\n"
      "// c6502-unit\nint g(int i) { volatile long a[70]; a[i] = 7; return (int)a[i]; }\n");
  INFO(fuzz::format_result(big));
  CHECK(fuzz::is_backend_limit(big[fuzz::Mode::kUnopt]));
  CHECK(fuzz::over_limit(big, fuzz::disagreements(big, std::nullopt)));
}

TEST_CASE("fuzz: falls_off_end tells whether a run reaches the end of a function") {
  struct Case {
    std::string source;
    bool falls_off;
  };
  const Case cases[] = {
      {"int f(int x) { return x + 1; }\nint main(void) { return f(2); }\n", false},
      {"int f(int x) { x = x + 1; }\nint main(void) { return f(2); }\n", true},
      {"int f(int x) { if (x) return 1; }\nint main(void) { return f(2); }\n", false},
      {"int f(int x) { if (x) return 1; }\nint main(void) { return f(0); }\n", true},
      {"int g; void f(void) { g = 1; }\nint main(void) { f(); return g; }\n", false},
      // C99 5.1.2.2.3 defines `main` falling off as returning 0.
      {"int main(void) { }\n", false},
  };
  const fuzz::Runner r = runner();
  for (const Case& c : cases) {
    INFO(c.source);
    CHECK(fuzz::falls_off_end(r, c.source) == c.falls_off);
  }
}

TEST_CASE("fuzz: the reducer's predicate rejects a candidate that falls off the end") {
  const std::string src =
      "int f(int x) { return x; }\nint main(void) { return f(3); }\n// expect: 4\n";
  const fuzz::Runner r = runner();
  const fuzz::Predicate still_fails = fuzz::make_predicate(r, src, fuzz::Failure::kPaths);
  CHECK(still_fails(src));
  CHECK_FALSE(still_fails("int f(int x) { x = 3; }\nint main(void) { return f(3); }\n// expect: 4\n"));
}

TEST_CASE("fuzz: the reducer deletes lines and then replaces binary expressions by an operand") {
  const std::string src =
      "// expect: 1\n"
      "int a;\n"
      "int q = ((a) + ((b) * (c)));\n"
      "int z;\n";
  const fuzz::Predicate has_q = [](const std::string& cand) {
    return cand.find("int q") != std::string::npos;
  };
  CHECK(fuzz::reduce(src, has_q) == "// expect: 1\nint q = (a);\n");
}

TEST_CASE("fuzz: a program wrong on every path reduces to a main that returns nothing") {
  // main falling off its end returns 0 (C99 5.1.2.2.3), which is as wrong
  // on every path as the original's 3.
  const std::string src =
      "// expect: 4\n"
      "int g;\n"
      "int h(int x) { return ((x) + (1)); }\n"
      "int main(void) {\n"
      "    g = 7;\n"
      "    return ((h(2)) * (1));\n"
      "}\n";
  const fuzz::Runner r = runner();
  const fuzz::Predicate still_fails = fuzz::make_predicate(r, src, fuzz::Failure::kPaths);
  REQUIRE(still_fails(src));
  CHECK(fuzz::reduce(src, still_fails) == "// expect: 4\nint main(void) {\n}\n");
}

TEST_CASE("fuzz: the reducer keeps the line that ends a loop") {
  // Deleting `i = i + 1;` leaves a loop that never ends. The TAC
  // interpreter stops it at `kMaxTacSteps`, so the reducer rejects that
  // candidate and finishes.
  const std::string src =
      "// expect: 4\n"
      "int main(void) {\n"
      "    int i = 0;\n"
      "    while (i < 3) {\n"
      "        i = i + 1;\n"
      "    }\n"
      "    return i;\n"
      "}\n";
  const std::string endless =
      "// expect: 4\n"
      "int main(void) {\n"
      "    int i = 0;\n"
      "    while (i < 3) {\n"
      "    }\n"
      "    return i;\n"
      "}\n";
  const fuzz::Runner r = runner();
  CHECK(r.run_tac(endless) == fuzz::Result(std::string("TIMEOUT")));
  CHECK_FALSE(fuzz::falls_off_end(r, endless));
  CHECK_FALSE(fuzz::tac_results(r, endless).has_value());
  const fuzz::Predicate still_fails = fuzz::make_predicate(r, src, fuzz::Failure::kPaths);
  REQUIRE(still_fails(src));
  CHECK_FALSE(still_fails(endless));
  CHECK(fuzz::reduce(src, still_fails) ==
        "// expect: 4\n"
        "int main(void) {\n"
        "    int i = 0;\n"
        "    while (i < 3) {\n"
        "        i = i + 1;\n"
        "    }\n"
        "}\n");
}

TEST_CASE("fuzz: a path's error is its Python class and the message's first 120 characters") {
  const fuzz::Runner r = runner();
  const fuzz::Result tac = r.run_tac("int main(void) { return x; }\n");
  REQUIRE(fuzz::is_error(tac));
  CHECK(std::get<std::string>(tac).rfind("ERR IdentifierResolutionError: ", 0) == 0);
  const std::string long_name(200, 'v');
  const fuzz::Result asm_error = r.run_asm("int main(void) { return " + long_name + "; }\n", false);
  REQUIRE(fuzz::is_error(asm_error));
  const std::string text = std::get<std::string>(asm_error);
  CHECK(text.size() == std::string("ERR IdentifierResolutionError: ").size() + 120);
}

TEST_CASE("fuzz: an unoptimized frame over 253 bytes is a backend limit") {
  const fuzz::Result r =
      runner().run_asm("int main(void) { volatile long a[70]; a[0] = 1; return (int)a[0]; }\n", false);
  INFO(fuzz::format_result(fuzz::Results{{r, r, r}}));
  CHECK(fuzz::is_backend_limit(r));
  CHECK_FALSE(fuzz::is_backend_limit(fuzz::Result(std::string("ERR TypeCheckError: x"))));
  CHECK_FALSE(fuzz::is_backend_limit(fuzz::Result(std::int64_t{3})));
}

TEST_CASE("fuzz: the address of a parameter past frame offset 255 is a backend limit") {
  // The 225 bytes of `big` and the unoptimized build's temporaries put
  // `e` at frame offset 256, where the `ADC #offset` that takes its
  // address can't reach.
  const fuzz::Result r = runner().run_asm(
      "unsigned char f(unsigned char a, unsigned char b, unsigned char c, unsigned char d,\n"
      "                unsigned char e) {\n"
      "  volatile unsigned char big[225];\n"
      "  unsigned char *p = &e;\n"
      "  big[a] = *p;\n"
      "  return big[b];\n"
      "}\n"
      "int main(void) { return f(1, 1, 3, 4, 5); }\n",
      false);
  INFO(fuzz::format_result(fuzz::Results{{r, r, r}}));
  CHECK(fuzz::is_backend_limit(r));
}

TEST_CASE("fuzz: disagreements take the TAC result as the reference without an expected value") {
  using fuzz::Result;
  const fuzz::Results agree{{Result(std::int64_t{5}), Result(std::int64_t{5}), Result(std::int64_t{5})}};
  CHECK(fuzz::disagreements(agree, std::nullopt).empty());
  CHECK(bad_paths(fuzz::disagreements(agree, 4)) == "tac unopt opt");
  const fuzz::Results opt_wrong{{Result(std::int64_t{5}), Result(std::int64_t{5}), Result(std::int64_t{6})}};
  CHECK(bad_paths(fuzz::disagreements(opt_wrong, std::nullopt)) == "opt");
  const fuzz::Results tac_error{{Result(std::string("ERR TacSimError: x")), Result(std::int64_t{5}),
                                 Result(std::int64_t{5})}};
  CHECK(bad_paths(fuzz::disagreements(tac_error, std::nullopt)) == "tac unopt opt");
  CHECK(fuzz::format_result(tac_error) == "tac=ERR TacSimError: x unopt=5 opt=5");
}

TEST_CASE("fuzz: a program is over the limit when only timeouts disagree and -O is right") {
  using fuzz::Result;
  const Result five(std::int64_t{5});
  const Result timeout(std::string("TIMEOUT"));
  const auto over = [](const fuzz::Results& r, std::optional<std::int64_t> expected) {
    return fuzz::over_limit(r, fuzz::disagreements(r, expected));
  };
  CHECK(over(fuzz::Results{{five, timeout, five}}, std::nullopt));
  CHECK(over(fuzz::Results{{five, timeout, five}}, 5));
  CHECK(over(fuzz::Results{{timeout, timeout, timeout}}, std::nullopt));
  CHECK_FALSE(over(fuzz::Results{{five, five, five}}, std::nullopt));
  CHECK_FALSE(over(fuzz::Results{{five, five, timeout}}, std::nullopt));
  CHECK_FALSE(over(fuzz::Results{{five, timeout, Result(std::int64_t{6})}}, std::nullopt));
  CHECK_FALSE(over(fuzz::Results{{timeout, five, five}}, std::nullopt));
  CHECK_FALSE(over(fuzz::Results{{five, timeout, five}}, 6));
  // An unoptimized build past the frame limit shows no fault either, as
  // in `fuzz aggregates` seed 424756, where the TAC interpreter and -O
  // both ran past their limits.
  const Result frame(std::string("ERR AssemblerError: local_bytes 399 out of range 0..253"));
  CHECK(over(fuzz::Results{{timeout, frame, timeout}}, std::nullopt));
  CHECK_FALSE(over(fuzz::Results{{five, frame, timeout}}, std::nullopt));
  CHECK_FALSE(over(fuzz::Results{{timeout, frame, five}}, std::nullopt));
}

TEST_CASE("fuzz: a worker stopped in the unoptimized compile leaves a result that is wrong") {
  using fuzz::Result;
  // `progress` receives the results before the unoptimized compile and
  // again before the unoptimized run, so that a worker stopped in the
  // compile leaves `kCompileTimeout`, and one stopped in the run leaves
  // `TIMEOUT`.
  std::vector<fuzz::Results> seen;
  const fuzz::Results done = runner().run_all(
      "int main(void) { return 7; }\n", [&](const fuzz::Results& r) { seen.push_back(r); });
  const Result seven(std::int64_t{7});
  const Result compiling{std::string(fuzz::kCompileTimeout)};
  const Result timeout(std::string("TIMEOUT"));
  CHECK(done == fuzz::Results{{seven, seven, seven}});
  REQUIRE(seen.size() == 2);
  CHECK(seen[0] == fuzz::Results{{seven, compiling, seven}});
  CHECK(seen[1] == fuzz::Results{{seven, timeout, seven}});
  const auto bad = fuzz::disagreements(seen[0], std::nullopt);
  CHECK(bad_paths(bad) == "unopt");
  CHECK_FALSE(fuzz::over_limit(seen[0], bad));
  CHECK(fuzz::over_limit(seen[1], fuzz::disagreements(seen[1], std::nullopt)));
}

TEST_CASE("fuzz: the summary counts the programs over the limit by the limits they reached") {
  using fuzz::Result;
  const Result five(std::int64_t{5});
  const Result timeout(std::string("TIMEOUT"));
  const Result frame(std::string("ERR AssemblerError: local_bytes 399 out of range 0..253"));
  const auto limits = [](const fuzz::Results& r, bool stopped) {
    return fuzz::limits_reached(r, fuzz::disagreements(r, std::nullopt), stopped);
  };
  CHECK(limits(fuzz::Results{{five, timeout, five}}, false) == "unopt past the cycle limit");
  CHECK(limits(fuzz::Results{{five, timeout, five}}, true) == "unopt past the time limit");
  CHECK(limits(fuzz::Results{{timeout, timeout, timeout}}, false) ==
        "tac past the step limit and unopt past the cycle limit and opt past the cycle limit");
  CHECK(limits(fuzz::Results{{timeout, frame, timeout}}, false) ==
        "tac past the step limit and unopt past the frame limit and opt past the cycle limit");
  fuzz::Tally tally;
  CHECK(tally.text(10) == "0 wrong, 0 over the limit, 0 rejected, of 10 programs");
  tally.add_over_limit("unopt past the cycle limit");
  tally.add_over_limit("unopt past the cycle limit");
  tally.add_over_limit("tac past the step limit and opt past the cycle limit");
  tally.wrong = 1;
  CHECK(tally.text(10) ==
        "1 wrong, 3 over the limit (1 with tac past the step limit and opt past the cycle limit, 2 "
        "with unopt past the cycle limit), 0 rejected, of 10 programs");
}

TEST_CASE("fuzz: expected_of reads the first // expect: line as a signed 16-bit int") {
  CHECK(fuzz::expected_of("int main(void) { return 0; }\n") == std::nullopt);
  CHECK(fuzz::expected_of("//expect:7\n// expect: 8\n") == 7);
  CHECK(fuzz::expected_of("// expect: -3\n") == -3);
  CHECK(fuzz::expected_of("// expect: 40000\n") == 40000 - 65536);
}

TEST_CASE("fuzz: merge makes one program of YARPGen's three files") {
  const std::string init = "extern int a;\n";
  const std::string func = "#include \"init.h\"\nvoid test(void) { a = 1; }\n";
  const std::string driver =
      "#include <stdio.h>\n#include \"init.h\"\nint a;\n"
      "int main(void) { unsigned long long seed = a; printf(\"%llu\\n\", seed); }\n";
  CHECK(fuzz::yarpgen::merge(init, func, driver) ==
        "typedef unsigned int size_t;\nextern int a;\n\nvoid test(void) { a = 1; }\n\n\nint a;\n"
        "int main(void) { unsigned long long seed = a; return (int)((seed ^ (seed >> 16) ^ "
        "(seed >> 32) ^ (seed >> 48)) & 0x7FFF); }\n");
  CHECK_THROWS_WITH(fuzz::yarpgen::merge(init, func, "int main(void) { }\n"),
                    "driver.c doesn't print the checksum");
}

// `make_program` runs seed 298 as YARPGen's seed 299, which adjusts a
// loop bound of type unsigned short whose difference from its target
// overflows the promoted type, and the unpatched code capped it at
// unsigned short's maximum, which YARPGen can't compare with the
// promoted value.
TEST_CASE("fuzz: YARPGen makes the program for seed 298") {
  const std::filesystem::path exe = fuzz::yarpgen::binary(repo_path("."));
  if (!std::filesystem::exists(exe)) {
    MESSAGE("skipped: fuzz/build_yarpgen.sh hasn't built YARPGen");
    return;
  }
  CHECK_NOTHROW(fuzz::yarpgen::make_program(298, exe));
}
