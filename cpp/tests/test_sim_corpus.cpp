// The simulator's runs of the chapter corpus. Each program of
// `expected_returns` runs in one pipeline or both, and its return, of an
// `int` or a `long long`, must equal the expected value, or the two
// pipelines' returns must equal each other with the optimized run no
// slower. The runs are split into shards, each a case that ctest runs by
// itself (cpp/CMakeLists.txt), so that `ctest -j` spreads them.
#include <algorithm>
#include <cstdio>
#include <exception>
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"
#include "sim_chapters.h"

namespace c6502::suite {
namespace {

constexpr std::uint64_t kMaxCycles = 5'000'000;
constexpr int kShards = 4;

bool returns_longlong(std::string_view path) { return longlong_mains().count(path) != 0; }

// The cases whose value the run can return. A `main` that returns `int`
// returns only 16 bits.
std::vector<std::pair<std::string_view, std::int64_t>> int_range_cases() {
  std::vector<std::pair<std::string_view, std::int64_t>> out;
  for (const auto& [path, value] : expected_returns()) {
    if (skipped().count(path) != 0) continue;
    if (!returns_longlong(path) && (value < -32768 || value > 32767)) continue;
    out.emplace_back(path, value);
  }
  return out;
}

// Returns the cases of `int_range_cases` in tests/chapter_<n>/ for n from
// `first` to `last`.
std::vector<std::pair<std::string_view, std::int64_t>> chapter_cases(int first, int last) {
  std::vector<std::pair<std::string_view, std::int64_t>> cases;
  for (const auto& c : int_range_cases()) {
    for (int n = first; n <= last; ++n) {
      if (c.first.substr(0, c.first.find('/') + 1) == "chapter_" + std::to_string(n) + "/") {
        cases.push_back(c);
        break;
      }
    }
  }
  return cases;
}

// Returns what `main` of the program at `path` returned, sign-extended
// from its width.
std::int64_t returned(const sim::SimResult& r, std::string_view path) {
  return returns_longlong(path) ? r.return_longlong_signed() : r.return_int_signed();
}

std::string state(const sim::SimResult& r, std::string_view path) {
  char buf[160];
  std::snprintf(buf, sizeof buf, "A:X=%02x%02x A=$%02X X=$%02X Y=$%02X cycles=%llu%s", r.a, r.x, r.a, r.x, r.y,
                static_cast<unsigned long long>(r.cycles), r.timed_out ? " TIMED_OUT" : "");
  std::string out = buf;
  if (returns_longlong(path)) {
    std::snprintf(buf, sizeof buf, " HARGS+16=$%016llX", static_cast<unsigned long long>(r.return_longlong()));
    out += buf;
  }
  return out;
}

void check_returns(const std::vector<std::pair<std::string_view, std::int64_t>>& cases, Pipeline pipeline, int shard,
                   int shards) {
  REQUIRE(!cases.empty());
  int skips = 0, ran = 0;
  for (std::size_t i = static_cast<std::size_t>(shard); i < cases.size(); i += static_cast<std::size_t>(shards)) {
    const auto& [path, expected] = cases[i];
    const auto skip = sim_skips().find(path);
    if (skip != sim_skips().end() &&
        !(pipeline == Pipeline::kOptimized && skip->second == "frame_too_large_unopt")) {
      ++skips;
      continue;
    }
    INFO(path);
    ++ran;
    try {
      const sim::SimResult r =
          build_sim(read_repo_file("tests/" + std::string(path)), pipeline).run(kMaxCycles);
      CHECK_MESSAGE(returned(r, path) == expected, state(r, path));
    } catch (const std::exception& e) {
      FAIL_CHECK(std::string(e.what()));
    }
  }
  MESSAGE(ran << " programs run, " << skips << " skipped by sim_skips");
}

void check_differential(int shard) {
  std::vector<std::string_view> cases;
  for (const auto& [path, value] : expected_returns()) cases.push_back(path);
  std::sort(cases.begin(), cases.end());
  REQUIRE(!cases.empty());
  int skips = 0, ran = 0;
  for (std::size_t i = static_cast<std::size_t>(shard); i < cases.size(); i += kShards) {
    const std::string_view path = cases[i];
    if (skipped().count(path) != 0 || sim_skips().count(path) != 0 || opt_diverges().count(path) != 0) {
      ++skips;
      continue;
    }
    INFO(path);
    ++ran;
    const std::string source = read_repo_file("tests/" + std::string(path));
    sim::SimResult unopt, opt;
    try {
      unopt = build_sim(source, Pipeline::kUnoptimized).run(kMaxCycles, sim::AtLimit::kReturn);
    } catch (const std::exception& e) {
      FAIL_CHECK("unopt compile/sim error: " << std::string(e.what()));
      continue;
    }
    try {
      opt = build_sim(source, Pipeline::kOptimized).run(kMaxCycles, sim::AtLimit::kReturn);
    } catch (const std::exception& e) {
      FAIL_CHECK("opt compile/sim error: " << std::string(e.what()));
      continue;
    }
    if (unopt.timed_out || opt.timed_out) {
      FAIL_CHECK("timed out: unopt " << state(unopt, path) << ", opt " << state(opt, path));
      continue;
    }
    CHECK_MESSAGE(returned(opt, path) == returned(unopt, path),
                  "opt vs unopt return-value divergence: unopt " << state(unopt, path) << ", opt "
                                                                 << state(opt, path));
    CHECK_MESSAGE(opt.cycles <= unopt.cycles,
                  "the optimizer regressed cycles (" << unopt.cycles << " -> " << opt.cycles << ")");
  }
  MESSAGE(ran << " programs run, " << skips << " skipped");
}

}  // namespace

TEST_CASE("shard: sim asm 0") { check_returns(int_range_cases(), Pipeline::kUnoptimized, 0, kShards); }
TEST_CASE("shard: sim asm 1") { check_returns(int_range_cases(), Pipeline::kUnoptimized, 1, kShards); }
TEST_CASE("shard: sim asm 2") { check_returns(int_range_cases(), Pipeline::kUnoptimized, 2, kShards); }
TEST_CASE("shard: sim asm 3") { check_returns(int_range_cases(), Pipeline::kUnoptimized, 3, kShards); }

TEST_CASE("shard: sim asm optimized: the programs of chapters 1 to 12 return their traced values under -O") {
  check_returns(chapter_cases(1, 12), Pipeline::kOptimized, 0, 1);
}

// Chapter 19's programs test the optimizer, so their values are checked
// under -O as well as by the differential runs.
TEST_CASE("shard: sim asm optimized chapter 19") {
  check_returns(chapter_cases(19, 19), Pipeline::kOptimized, 0, 1);
}

TEST_CASE("shard: sim differential 0") { check_differential(0); }
TEST_CASE("shard: sim differential 1") { check_differential(1); }
TEST_CASE("shard: sim differential 2") { check_differential(2); }
TEST_CASE("shard: sim differential 3") { check_differential(3); }

}  // namespace c6502::suite
