// Tests of the weights of the branches in loops (src/passes/branch_weights.*),
// their link metadata, and the order the layout gives the functions it
// may reorder so that fewer weighted branches cross a page
// (src/passes/link_layout.*), with each rule that wins over the order.
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <tuple>
#include <vector>

#include "binutils/assembler.h"
#include "compile_case.h"
#include "doctest.h"
#include "errors.h"
#include "passes/branch_weights.h"
#include "passes/keep_loops.h"
#include "passes/linker_objects.h"
#include "passes/link_layout.h"
#include "passes/link_script.h"
#include "passes/zp_link_metadata.h"

namespace {

using c6502::CompileError;
namespace bw = c6502::passes::branch_weights;
namespace elf = c6502::binutils::elf;
namespace kl = c6502::passes::keep_loops;
namespace ll = c6502::passes::link_layout;
namespace ls = c6502::passes::link_script;
namespace suite = c6502::suite;
using c6502::passes::BranchMeta;
using c6502::passes::LinkMetadata;

kl::Node label(const std::string& name) { return kl::Node{.label = name}; }
kl::Node op() { return kl::Node{}; }
kl::Node branch(const std::string& target) { return kl::Node{.targets = {target}}; }
kl::Node ret() { return kl::Node{.falls = false}; }

elf::SectionPtr section(const std::string& name, std::int64_t size, bool code) {
  auto s = std::make_shared<elf::Section>();
  s->name = name;
  s->flags = elf::SHF_ALLOC | (code ? elf::SHF_EXECINSTR : elf::SHF_WRITE);
  s->data = std::string(static_cast<std::size_t>(size), '\0');
  return s;
}

struct Item {
  std::string name;
  std::int64_t size = 0;
  std::string section = ".text";
  bool code = true;
};

// A weighted branch of function `fn`: the offsets of the byte after it
// and of its target, and its weight.
struct Hot {
  std::string fn;
  std::int64_t next = 0;
  std::int64_t target = 0;
  std::int64_t weight = 2;
};

ll::Unit unit(const std::vector<Item>& items, const std::vector<Hot>& hot = {}) {
  ll::Unit u;
  u.path = "u.o";
  for (const Item& it : items) {
    u.items.push_back({.name = it.name, .section = it.section});
    u.sections.insert_or_assign(it.name, section(it.section, it.size, it.code));
  }
  for (const Hot& h : hot) {
    u.hot.push_back(ll::HotBranch{.section = u.sections.at(h.fn).get(),
                                  .next = h.next,
                                  .target = h.target,
                                  .weight = h.weight});
  }
  return u;
}

// Returns the name, address, and size of each placed item, in the order
// placed.
std::vector<std::tuple<std::string, std::int64_t, std::int64_t>> placed(
    const ll::Layout& layout, const ll::Unit& u) {
  std::vector<std::tuple<std::string, std::int64_t, std::int64_t>> out;
  for (const auto& sec : layout.outputs) {
    for (const auto& p : sec.parts) {
      for (const auto& [name, s] : u.sections) {
        if (s == p.section) out.emplace_back(name, p.addr, p.size);
      }
    }
  }
  return out;
}

std::vector<std::tuple<std::string, std::int64_t, std::int64_t>> placed(
    const std::string& script, const ll::Unit& u, const ll::JumpOperands& jumps = {}) {
  return placed(ll::lay_out(ls::parse_script(script), {u}, {}, jumps), u);
}

using Placement = std::vector<std::tuple<std::string, std::int64_t, std::int64_t>>;

const std::string kText = "SECTIONS { .text 0x800 : { *(.text) } }";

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
  // Seven nested loops, each from its label to a branch back to it, so
  // the branch at 7 is at depth 7 and the one at 13 at depth 1.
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

TEST_CASE("link_layout: reorder moves a function so that its loop's branch stays in a page") {
  // In the given order `f` starts at $08F0, and its backward branch
  // goes from $0900 to $08F4. With `h` in front, `f` starts at $0900.
  const ll::Unit u = unit({{"g", 0xF0}, {"f", 0x20}, {"h", 0x10}}, {{"f", 0x10, 0x04}});
  CHECK(placed(kText, u) ==
        Placement{{"g", 0x800, 0xF0}, {"h", 0x8F0, 0x10}, {"f", 0x900, 0x20}});
  // Without the weight, nothing moves.
  CHECK(placed(kText, unit({{"g", 0xF0}, {"f", 0x20}, {"h", 0x10}})) ==
        Placement{{"g", 0x800, 0xF0}, {"f", 0x8F0, 0x20}, {"h", 0x910, 0x10}});
  // Nothing moves in a `(NOREORDER)` section either.
  CHECK(placed("SECTIONS { .text 0x800 (NOREORDER) : { *(.text) } }", u) ==
        Placement{{"g", 0x800, 0xF0}, {"f", 0x8F0, 0x20}, {"h", 0x910, 0x10}});
}

TEST_CASE("link_layout: reorder keeps a function that crosses nothing where it is") {
  // `f` starts at $0810, and its branch goes from $0820 to $0814, so the
  // order stays though `h` could go in front.
  const ll::Unit u = unit({{"g", 0x10}, {"f", 0x20}, {"h", 0x10}}, {{"f", 0x10, 0x04}});
  CHECK(placed(kText, u) ==
        Placement{{"g", 0x800, 0x10}, {"f", 0x810, 0x20}, {"h", 0x830, 0x10}});
}

TEST_CASE("link_layout: reorder weighs one function's branches against another's") {
  // Each of `a` and `b` has a branch from its offset $0E to its offset
  // 2, which crosses a page when the function starts $F2 to $FD bytes
  // into one. In the given order `b` starts at $08F8, and swapping the
  // two makes `a`'s lighter branch cross in place of `b`'s.
  const auto layout = [](std::int64_t a, std::int64_t b) {
    return placed(kText, unit({{"g", 0xE8}, {"a", 0x10}, {"b", 0x10}},
                              {{"a", 0x0E, 0x02, a}, {"b", 0x0E, 0x02, b}}));
  };
  CHECK(layout(2, 16) == Placement{{"g", 0x800, 0xE8}, {"b", 0x8E8, 0x10}, {"a", 0x8F8, 0x10}});
  // A swap of two equal weights gains nothing, so nothing moves.
  CHECK(layout(2, 2) == Placement{{"g", 0x800, 0xE8}, {"a", 0x8E8, 0x10}, {"b", 0x8F8, 0x10}});
}

TEST_CASE("link_layout: reorder never moves the first item of a section") {
  // `f` starts the section at $08F0, where the script puts it.
  const ll::Unit u = unit({{"f", 0x20}, {"h", 0x10}}, {{"f", 0x10, 0x04}});
  CHECK(placed("SECTIONS { .text 0x8F0 : { *(.text) } }", u) ==
        Placement{{"f", 0x8F0, 0x20}, {"h", 0x910, 0x10}});
  // The first item after an assignment stays too.
  ll::Unit after = unit({{"g", 0xF0}, {"f", 0x20}, {"h", 0x10}}, {{"f", 0x10, 0x04}});
  after.items[1].section = after.items[2].section = ".text2";
  CHECK(placed("SECTIONS { .text 0x800 : { *(.text) x = .; *(.text2) } }", after) ==
        Placement{{"g", 0x800, 0xF0}, {"f", 0x8F0, 0x20}, {"h", 0x910, 0x10}});
}

TEST_CASE("link_layout: reorder moves a chain that runs into a function as one") {
  // The `JMP f` that ends `e` is dropped, so the chain of `e` (5 bytes)
  // and `f` starts at $08F0 and `f`'s branch goes from $0905 to $08F9. With
  // `h` in front, the chain starts at $0900, and `e` still runs into
  // `f`.
  ll::Unit u = unit({{"g", 0xF0}, {"e", 8}, {"f", 0x20}, {"h", 0x10}}, {{"f", 0x10, 0x04}});
  u.tails.insert_or_assign("e", "f");
  CHECK(placed(kText, u) == Placement{{"g", 0x800, 0xF0},
                                      {"h", 0x8F0, 0x10},
                                      {"e", 0x900, 5},
                                      {"f", 0x905, 0x20}});
}

TEST_CASE("link_layout: reorder moves nothing past a padded chain, an object, or another input") {
  const Placement given{{"g", 0x800, 0xF0}, {"f", 0x8F0, 0x20}, {"k", 0x910, 0x10},
                        {"h", 0x920, 0x10}};
  // `k` has a `keep` loop, which lies in its page where `k` falls.
  ll::Unit keep = unit({{"g", 0xF0}, {"f", 0x20}, {"k", 0x10}, {"h", 0x10}}, {{"f", 0x10, 0x04}});
  keep.keeps.push_back(ll::KeepSpan{.section = keep.sections.at("k").get(),
                                    .lo = 0,
                                    .hi = 4,
                                    .what = "the 1st `keep` loop of `k`"});
  CHECK(placed(kText, keep) == given);
  // `k` holds the pointer of a `JMP (addr)`, which isn't at $xxFF.
  const ll::Unit jump =
      unit({{"g", 0xF0}, {"f", 0x20}, {"k", 0x10}, {"h", 0x10}}, {{"f", 0x10, 0x04}});
  ll::JumpOperands operands;
  operands[jump.sections.at("k").get()] = {0};
  CHECK(placed(kText, jump, operands) == given);
  // `k` is an object.
  const ll::Unit data = unit({{"g", 0xF0}, {"f", 0x20}, {"k", 0x10, ".rodata", false}, {"h", 0x10}},
                             {{"f", 0x10, 0x04}});
  CHECK(placed("SECTIONS { .text 0x800 : { *(.text .rodata) } }", data) == given);
  // `h` comes from another input statement.
  ll::Unit input = unit({{"g", 0xF0}, {"f", 0x20}, {"h", 0x10}}, {{"f", 0x10, 0x04}});
  input.items[2].section = ".text2";
  CHECK(placed("SECTIONS { .text 0x800 : { *(.text) *(.text2) } }", input) ==
        Placement{{"g", 0x800, 0xF0}, {"f", 0x8F0, 0x20}, {"h", 0x910, 0x10}});
}

namespace {

// A backward branch of the function `hot` in an executable, by the
// address of the byte after it and of its target.
struct Linked {
  std::int64_t next = 0;
  std::int64_t target = 0;
};

// Returns the backward branches of `hot` in `objdump -d` of the
// executable at `exe`, whose lines end with the address and the bytes.
std::vector<Linked> hot_branches(const std::string& exe) {
  const suite::ToolOutcome o = suite::objdump_main({"c6502-objdump", "-d", exe});
  REQUIRE(o.status == 0);
  std::vector<Linked> out;
  bool in_hot = false;
  for (const std::string& line : suite::lines(o.out)) {
    if (!line.empty() && line[0] != ' ' && line[0] != '.' && line.back() == ':') {
      in_hot = line == "hot:";
      continue;
    }
    const std::size_t semi = line.find("; ");
    if (!in_hot || semi == std::string::npos) continue;
    std::vector<std::string> words;
    std::string word;
    for (const char c : line.substr(semi + 2) + " ") {
      if (c != ' ') {
        word += c;
      } else if (!word.empty()) {
        words.push_back(word);
        word.clear();
      }
    }
    if (words.size() != 3) continue;
    const int op = std::stoi(words[1], nullptr, 16);
    if ((op & 0x1F) != 0x10) continue;
    const std::int64_t next = std::stoll(words[0], nullptr, 16) + 2;
    const auto rel = static_cast<std::int8_t>(std::stoi(words[2], nullptr, 16));
    if (rel < 0) out.push_back({next, next + rel});
  }
  return out;
}

}  // namespace

TEST_CASE("branch_weights: the linker moves a loop off the end of a page") {
  // `cold1` starts the section, so it stays, and the reordering may put
  // `cold2` or `main` in front of `hot`.
  const std::string source = R"c(
#include <stdint.h>
volatile uint8_t v;
uint8_t buf[64];
void cold1(void) { v = 1; v = 2; v = 3; v = 4; v = 5; }
void hot(uint8_t n) {
    do {
        v = buf[n];
    } while (--n);
}
void cold2(void) { v = 6; v = 7; v = 8; v = 9; v = 10; v = 11; }
int main(void) { hot(3); return 0; }
)c";
  const suite::TempDir tmp;
  const std::string obj = tmp.file("u.o");
  REQUIRE(suite::compile_object(source, obj) == 0);
  const auto linked = [&](std::int64_t origin, bool reorder) {
    const std::string name = reorder ? "r" : "n";
    const std::string script = tmp.file(name + ".ld");
    suite::write_file(script, "SECTIONS { .text " + std::to_string(origin) +
                                  (reorder ? "" : " (NOREORDER)") +
                                  " : { *(.text .text.*) } .rodata : { *(.rodata .rodata.*) } "
                                  ".data : { *(.data .data.*) } .bss : { *(.bss .bss.*) } }");
    const std::string exe = tmp.file(name);
    const auto o = suite::link({obj}, exe, script);
    REQUIRE(o.status.value_or(1) == 0);
    return exe;
  };
  const std::vector<Linked> given = hot_branches(linked(0x800, false));
  REQUIRE(given.size() == 1);
  // Moves the program so that the loop's branch ends at $0900.
  const std::int64_t origin = 0x800 + ((0x900 - given[0].next) & 0xFF);
  const std::string kept = linked(origin, false);
  const std::vector<Linked> crossing = hot_branches(kept);
  REQUIRE(crossing.size() == 1);
  CHECK(crossing[0].next == 0x900);
  CHECK(crossing[0].target < 0x900);
  const std::string exe = linked(origin, true);
  const std::vector<Linked> moved = hot_branches(exe);
  REQUIRE(moved.size() == 1);
  CHECK((moved[0].next >> 8) == (moved[0].target >> 8));
  CHECK(suite::symbols(exe).at("__text_size") == suite::symbols(kept).at("__text_size"));
}

namespace {

// The objects of a C unit compiled with -O and of a hand-written file,
// which has no link metadata, linked in that order.
class HandLink {
 public:
  HandLink(const std::string& source, const std::string& hand) {
    REQUIRE(suite::compile_object(source, obj_) == 0);
    suite::write_file(tmp_.file("hand.asm"), hand);
    REQUIRE(suite::compile_main({"c6502", tmp_.file("hand.asm"), "-c", "-o", hand_obj_}).status ==
            0);
  }

  // Returns the path of the executable with `.text` at `origin`, in a
  // `(NOREORDER)` section unless `reorder` is true.
  std::string link(std::int64_t origin, bool reorder) const {
    const std::string script = tmp_.file("s.ld");
    suite::write_file(script, "SECTIONS { .text " + std::to_string(origin) +
                                  (reorder ? "" : " (NOREORDER)") +
                                  " : { *(.text .text.*) } .rodata : { *(.rodata .rodata.*) } "
                                  ".data : { *(.data .data.*) } .bss : { *(.bss .bss.*) } }");
    const std::string exe = tmp_.file("x");
    const auto o = suite::link({obj_, hand_obj_}, exe, script);
    REQUIRE(o.status.value_or(1) == 0);
    return exe;
  }

 private:
  suite::TempDir tmp_;
  std::string obj_ = tmp_.file("u.o");
  std::string hand_obj_ = tmp_.file("hand.o");
};

// `a1` runs on into `b1`, which nothing in the assembled object says.
const std::string kHandHeader =
    "a1:\n   SUBROUTINE\n   LDX   #2\n"
    "b1:\n   SUBROUTINE\n   INX\n   RTS\n";

}  // namespace

TEST_CASE("branch_weights: the linker moves no C function between two hand-written ones") {
  // At the origins $08F1 and $08F2, putting `hot` between `a1` and `b1`
  // would keep its loop's branch off the end of a page.
  const std::string source = R"c(
#include <stdint.h>
volatile uint8_t v;
uint8_t buf[64];
void a1(void);
void hot(uint8_t n);
int main(void) { hot(3); a1(); return 0; }
void hot(uint8_t n) {
    do {
        v = buf[n];
    } while (--n);
}
)c";
  const HandLink link(source, kHandHeader + "c1:\n   SUBROUTINE\n   LDA   #1\n   RTS\n");
  for (std::int64_t origin = 0x800; origin < 0x900; ++origin) {
    CAPTURE(origin);
    const std::map<std::string, std::int64_t> sym = suite::symbols(link.link(origin, true));
    CHECK(sym.at("b1") == sym.at("a1") + 2);
  }
}

TEST_CASE("branch_weights: a jump to a hand-written function moves only what may move") {
  // `c1` jumps to `b1`, which `a1` may run on into, so `c1` stays where it
  // is and keeps its jump. `t` jumps to `a1`, the first of the file's
  // functions, so `t` moves in front of it and loses its jump.
  const std::string source = R"c(
#include <stdint.h>
volatile uint8_t v;
uint8_t buf[64];
void a1(void);
void c1(void);
void cold1(void) { v = 1; v = 2; v = 3; v = 4; v = 5; }
void hot(uint8_t n) {
    do {
        v = buf[n];
    } while (--n);
}
void cold2(void) { v = 6; v = 7; v = 8; v = 9; v = 10; v = 11; }
void t(void) { v = 12; a1(); }
int main(void) { hot(3); t(); c1(); return 0; }
)c";
  const HandLink link(source, kHandHeader + "c1:\n   SUBROUTINE\n   LDA   #1\n   JMP   b1\n");
  int crossing_kept = 0;
  int crossing_moved = 0;
  for (std::int64_t origin = 0x800; origin < 0x900; ++origin) {
    CAPTURE(origin);
    for (const bool reorder : {false, true}) {
      const std::string exe = link.link(origin, reorder);
      const std::map<std::string, std::int64_t> sym = suite::symbols(exe);
      CHECK(sym.at("b1") == sym.at("a1") + 2);
      const std::string text = suite::listing(exe);
      CHECK(suite::contains(text, "JMP   b1"));
      CHECK(suite::contains(text, "JMP   a1") == !reorder);
      for (const Linked& b : hot_branches(exe)) {
        if ((b.next >> 8) != (b.target >> 8)) ++(reorder ? crossing_moved : crossing_kept);
      }
    }
  }
  // The C unit's functions still move off the ends of pages.
  CHECK(crossing_kept > 0);
  CHECK(crossing_moved < crossing_kept);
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
  const auto error = [&](const std::vector<BranchMeta>& records) -> std::string {
    try {
      const ll::Unit u = c6502::passes::linker::unit(0, "u.o", obj, meta.items, {}, records);
      return "no error, " + std::to_string(u.hot.size()) + " weighted";
    } catch (const CompileError& e) {
      return e.what();
    }
  };
  const BranchMeta good = meta.branches[0];
  REQUIRE(!good.weights.empty());
  const std::string count = std::to_string(static_cast<long long>(good.count));
  const std::string first = std::to_string(static_cast<long long>(good.weights[0].first));
  CHECK(error({good}) == "no error, " + std::to_string(good.weights.size()) + " weighted");
  BranchMeta more = good;
  more.count += 1;
  CHECK(error({more}) == "u.o: the link metadata weighs the branches of `fill`, and counts " +
                             std::to_string(static_cast<long long>(more.count)) +
                             " of them where its code has " + count);
  BranchMeta past = good;
  past.weights.emplace_back(good.count, 2);
  CHECK(error({past}) ==
        "u.o: the link metadata weighs the branches of `fill`, and weighs branch " + count +
            " of " + count);
  BranchMeta other = good;
  other.function = "buf";
  CHECK(error({other}) ==
        "u.o: the link metadata weighs the branches of `buf`, which isn't a function of the "
        "object");
  CHECK(error({good, good}) ==
        "u.o: the link metadata weighs the branches of `fill`, in two records");
  BranchMeta twice = good;
  twice.weights.push_back(good.weights[0]);
  CHECK(error({twice}) ==
        "u.o: the link metadata weighs the branches of `fill`, and weighs branch " + first +
            " twice");
  for (const long long weight : {0LL, -2LL, (2LL << 15) + 1}) {
    BranchMeta heavy = good;
    heavy.weights[0].second = weight;
    CHECK(error({heavy}) ==
          "u.o: the link metadata weighs the branches of `fill`, and gives branch " + first +
              " the weight " + std::to_string(weight));
  }
}

TEST_CASE("branch_weights: the linker rejects a weight on a branch to another section") {
  // The assembler leaves the offset of `BNE g` to a relocation, since `g`
  // is another item.
  const elf::ElfFile obj = c6502::binutils::assembler::assemble(
      "f:\n   SUBROUTINE\n   BNE   g\n   RTS\ng:\n   SUBROUTINE\n   RTS\n", "h.asm");
  const std::vector<c6502::passes::ItemMeta> items =
      c6502::passes::linker::object_items(LinkMetadata{}, obj, "h.o");
  const BranchMeta record{.function = "f", .count = 1, .weights = {{0, 2}}};
  CHECK_THROWS_WITH_AS(c6502::passes::linker::unit(0, "h.o", obj, items, {}, {record}),
                       "h.o: the link metadata weighs the branches of `f`, and weighs branch 0, "
                       "whose target a relocation gives",
                       CompileError);
}
