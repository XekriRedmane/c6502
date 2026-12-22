// Tests of the weights of the branches in loops (src/passes/branch_weights.*)
// and of their link metadata.
#include <cstdint>
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "errors.h"
#include "passes/branch_weights.h"
#include "passes/keep_loops.h"
#include "passes/linker_objects.h"
#include "passes/link_layout.h"
#include "passes/zp_link_metadata.h"

namespace {

using c6502::CompileError;
namespace bw = c6502::passes::branch_weights;
namespace elf = c6502::binutils::elf;
namespace kl = c6502::passes::keep_loops;
namespace ll = c6502::passes::link_layout;
namespace suite = c6502::suite;
using c6502::passes::BranchMeta;
using c6502::passes::LinkMetadata;

kl::Node label(const std::string& name) { return kl::Node{.label = name}; }
kl::Node op() { return kl::Node{}; }
kl::Node branch(const std::string& target) { return kl::Node{.targets = {target}}; }
kl::Node ret() { return kl::Node{.falls = false}; }

}  // namespace

TEST_CASE("branch_weights: a branch weighs by the loops that hold it and its target") {
  // The outer loop runs from .outer to the BNE .outer, and the inner
  // loop from .inner to the BNE .inner. The branch out of the inner loop
  // stays in the outer one.
  const std::vector<kl::Node> nodes = {
      label(".outer"),    // 0
      op(),               // 1
      label(".inner"),    // 2
      branch(".skip"),    // 3: out of the inner loop, forward, depth 1
      op(),               // 4
      branch(".inner"),   // 5: backward, depth 2
      op(),               // 6
      label(".skip"),     // 7
      branch(".outer"),   // 8: backward, depth 1
      branch(".end"),     // 9: in no loop
      label(".end"),      // 10
      ret(),              // 11
  };
  std::vector<bool> is_branch(nodes.size(), false);
  for (const std::size_t i : {3, 5, 8, 9}) is_branch[i] = true;
  const std::vector<std::int64_t> want = {0, 0, 0, 1, 0, 16, 0, 0, 2, 0, 0, 0};
  CHECK(bw::weights(nodes, is_branch) == want);
}

TEST_CASE("branch_weights: the depth stops counting at 6") {
  // Seven loops, each the one after it nested around a single `BNE`.
  std::vector<kl::Node> nodes;
  for (int d = 0; d < 7; ++d) nodes.push_back(label(".l" + std::to_string(d)));
  for (int d = 6; d >= 0; --d) nodes.push_back(branch(".l" + std::to_string(d)));
  nodes.push_back(ret());
  std::vector<bool> is_branch(nodes.size(), false);
  for (std::size_t i = 7; i < 14; ++i) is_branch[i] = true;
  const std::vector<std::int64_t> w = bw::weights(nodes, is_branch);
  CHECK(w[7] == 2 << 15);
  CHECK(w[8] == 2 << 15);
  CHECK(w[9] == 2 << 12);
  CHECK(w[13] == 2);
}

TEST_CASE("branch_weights: -O writes a record of each function's weighted branches") {
  const std::string source = R"c(
#include <stdint.h>
uint8_t buf[100];
void fill(uint8_t n) {
    for (uint8_t i = 0; i < n; i++) {
        buf[i] = i;
    }
}
uint8_t straight(uint8_t a) { return a ? 1 : 2; }
int main(void) { fill(3); return straight(1); }
)c";
  const std::string optimized = suite::codegen(source, true);
  CHECK(suite::contains(optimized, "; branches fill count="));
  CHECK(!suite::contains(optimized, "; branches straight"));
  CHECK(!suite::contains(suite::codegen(source, false), "; branches"));
}

TEST_CASE("branch_weights: a branches record round-trips through the link metadata") {
  LinkMetadata meta;
  meta.branches.push_back(BranchMeta{.function = "f", .count = 5, .weights = {{1, 2}, {4, 128}}});
  const std::vector<std::string> lines = c6502::passes::format_metadata(meta);
  std::string text;
  for (const std::string& line : lines) text += line + "\n";
  CHECK(suite::contains(text, "; branches f count=5 weights=1:2,4:128\n"));
  CHECK(c6502::passes::parse_metadata(text).branches == meta.branches);
  const auto error = [](const std::string& record) -> std::string {
    try {
      c6502::passes::parse_metadata("; @zp-link-meta-begin\n" + record +
                                    "\n; @zp-link-meta-end\n");
    } catch (const CompileError& e) {
      return e.what();
    }
    return "no error";
  };
  CHECK(error("; branches f count=5") == "malformed branches record: 'branches f count=5'");
  CHECK(error("; branches f count=5 weight=1:2") ==
        "missing weights in branches record: 'branches f count=5 weight=1:2'");
  CHECK(error("; branches f count=5 weights=1:x") ==
        "bad number 'x' in branches record: 'branches f count=5 weights=1:x'");
}

TEST_CASE("branch_weights: the linker rejects a branches record that doesn't match the code") {
  const std::string source = R"c(
#include <stdint.h>
uint8_t buf[100];
void fill(uint8_t n) {
    for (uint8_t i = 0; i < n; i++) {
        buf[i] = i;
    }
}
)c";
  const suite::TempDir tmp;
  const std::string path = tmp.file("u.o");
  REQUIRE(suite::compile_object(source, path) == 0);
  const elf::ElfFile obj = elf::read(suite::read_file(path), "u.o");
  REQUIRE(obj.link_text());
  const LinkMetadata meta = c6502::passes::parse_metadata(*obj.link_text());
  REQUIRE(meta.branches.size() == 1);
  const auto error = [&](const BranchMeta& record) -> std::string {
    try {
      const ll::Unit u = c6502::passes::linker::unit(0, "u.o", obj, meta.items, {}, {record});
      return "no error, " + std::to_string(u.hot.size()) + " weighted";
    } catch (const CompileError& e) {
      return e.what();
    }
  };
  const BranchMeta good = meta.branches[0];
  const std::string count = std::to_string(static_cast<long long>(good.count));
  CHECK(error(good) == "no error, " + std::to_string(good.weights.size()) + " weighted");
  BranchMeta more = good;
  more.count += 1;
  CHECK(error(more) == "u.o: the link metadata weighs the branches of `fill`, and counts " +
                           std::to_string(static_cast<long long>(more.count)) +
                           " of them where its code has " + count);
  BranchMeta past = good;
  past.weights.emplace_back(good.count, 2);
  CHECK(error(past) == "u.o: the link metadata weighs the branches of `fill`, and weighs branch " +
                           count + " of " + count);
  BranchMeta other = good;
  other.function = "buf";
  CHECK(error(other) ==
        "u.o: the link metadata weighs the branches of `buf`, which isn't a function of the "
        "object");
}
