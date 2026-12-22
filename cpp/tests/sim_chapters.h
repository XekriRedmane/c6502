#pragma once

#include <cstdint>
#include <map>
#include <set>
#include <string_view>
#include <utility>
#include <vector>

namespace c6502::suite {

// What `main` of each chapter file returns, by the file's path under
// tests/, in the table's order. The values of chapters 1 to 18 were
// traced by hand, and those of chapter 19 come from the TAC interpreter.
const std::vector<std::pair<std::string_view, std::int64_t>>& expected_returns();

// The files of `expected_returns` whose `main` returns `long long`,
// which the simulator reads at HARGS+16 in place of A and X.
const std::set<std::string_view>& longlong_mains();

// The chapter files the runs don't attempt, with the reason.
const std::map<std::string_view, std::string_view>& skipped();

// The files of `expected_returns` that the simulator can't run, with
// the category of the reason.
const std::map<std::string_view, std::string_view>& sim_skips();

// The files whose optimized and unoptimized runs are known to differ.
const std::map<std::string_view, std::string_view>& opt_diverges();

}  // namespace c6502::suite
