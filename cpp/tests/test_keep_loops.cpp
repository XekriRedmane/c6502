// Tests of the page rule for `[[c6502::keep]]` loops: finding a loop in
// the final code (src/passes/keep_loops.*), the padding the layout puts
// in front of its function (src/passes/link_layout.*), each error, and
// a delay loop's cycles in the simulator at every placement in a page.
#include <algorithm>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <tuple>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "errors.h"
#include "passes/keep_loops.h"
#include "passes/link_layout.h"
#include "passes/link_script.h"
#include "sim_case.h"

namespace {

using c6502::CompileError;
namespace elf = c6502::binutils::elf;
namespace kl = c6502::passes::keep_loops;
namespace ll = c6502::passes::link_layout;
namespace ls = c6502::passes::link_script;
namespace suite = c6502::suite;

kl::Node label(const std::string& name) { return kl::Node{.label = name}; }
kl::Node op() { return kl::Node{}; }
kl::Node branch(const std::string& target) { return kl::Node{.targets = {target}}; }
kl::Node jump(const std::string& target) { return kl::Node{.targets = {target}, .falls = false}; }
kl::Node ret() { return kl::Node{.falls = false}; }

// Returns a code section of `size` zero bytes.
elf::SectionPtr code(std::int64_t size) {
  auto s = std::make_shared<elf::Section>();
  s->name = ".text";
  s->flags = elf::SHF_ALLOC | elf::SHF_EXECINSTR;
  s->data = std::string(static_cast<std::size_t>(size), '\0');
  return s;
}

// A unit with the functions `sizes` gives, in order, in `.text`, and a
// `keep` loop in function `f` from offset `lo` to `hi`.
ll::Unit unit(const std::vector<std::pair<std::string, std::int64_t>>& sizes,
              const std::vector<std::tuple<std::string, std::int64_t, std::int64_t>>& keeps) {
  ll::Unit u;
  u.path = "u.o";
  for (const auto& [name, size] : sizes) {
    u.items.push_back({.name = name, .section = ".text"});
    u.sections.insert_or_assign(name, code(size));
  }
  for (const auto& [name, lo, hi] : keeps) {
    u.keeps.push_back(ll::KeepSpan{.section = u.sections.at(name).get(),
                                   .lo = lo,
                                   .hi = hi,
                                   .what = "the 1st `keep` loop of `" + name + "`"});
  }
  return u;
}

std::string layout_error(const std::string& script, const ll::Unit& u) {
  try {
    ll::lay_out(ls::parse_script(script), {u});
  } catch (const CompileError& e) {
    if (e.python_type() != "LayoutError") return "a " + e.python_type();
    return e.what();
  }
  return "no error";
}

}  // namespace

TEST_CASE("keep_loops: anchor_loop takes a keep loop's start and continue labels") {
  CHECK(kl::anchor_loop(".loop@3_keep2_start") == ".loop@3_keep2");
  CHECK(kl::anchor_loop(".loop@3_keep2_continue") == ".loop@3_keep2");
  CHECK(kl::anchor_loop(".loop@3_keep2_start@rot@0") == ".loop@3_keep2");
  CHECK(kl::anchor_loop(".i3_loop@18_keep1_start") == ".i3_loop@18_keep1");
  // The break label lies after the loop.
  CHECK(kl::anchor_loop(".loop@3_keep2_break") == std::nullopt);
  CHECK(kl::anchor_loop(".loop@3_start") == std::nullopt);
  // A user's label has the function's name and an `@` in front of it,
  // and a C identifier can't hold `loop@`.
  CHECK(kl::anchor_loop(".f@x_keep1_start") == std::nullopt);
  CHECK(kl::anchor_loop(".keep_digging@rot@3") == std::nullopt);
}

TEST_CASE("keep_loops: find takes the innermost loop around an anchor, from its first to its last") {
  // The shape `-O` gives wipe.c's nested loops: the entry branches to
  // the outer loop's test, which lies after the inner loop.
  const std::vector<kl::Node> nodes = {
      op(),                              // 0 LDX #$FF
      branch(".loop@6_keep1_start"),     // 1 BNE outer test
      label(".loop@7_keep2_start"),      // 2
      op(),                              // 3 DEX
      branch(".loop@7_keep2_start"),     // 4 BNE inner
      op(),                              // 5 DEY
      label(".loop@6_keep1_start"),      // 6
      op(),                              // 7 TYA
      branch(".loop@7_keep2_start"),     // 8 BNE inner
      op(),                              // 9 INC
      ret(),                             // 10
  };
  const std::vector<kl::Loop> loops = kl::find(nodes);
  // The entry at 1 falls into the inner loop's start as well as
  // branching to the outer loop's test, so the outer loop has two
  // entries. Loops that start together come in the order of their first
  // anchors.
  REQUIRE(loops.size() == 2);
  CHECK(loops[0].id == ".loop@7_keep2");
  CHECK(loops[0].first == 2);
  CHECK(loops[0].last == 4);
  CHECK(loops[1].id == ".loop@6_keep1");
  CHECK(loops[1].first == 2);
  CHECK(loops[1].last == 8);
}

TEST_CASE("keep_loops: find covers code the loop jumps to elsewhere in the function") {
  // The loop's body jumps to a copy of its end that lies before it.
  const std::vector<kl::Node> nodes = {
      op(),                              // 0
      jump(".loop@1_keep1_start"),       // 1
      label(".shared"),                  // 2
      op(),                              // 3
      jump(".loop@1_keep1_start"),       // 4
      label(".loop@1_keep1_start"),      // 5
      op(),                              // 6
      branch(".shared"),                 // 7
      ret(),                             // 8
  };
  const std::vector<kl::Loop> loops = kl::find(nodes);
  REQUIRE(loops.size() == 1);
  CHECK(loops[0].first == 2);
  CHECK(loops[0].last == 7);
}

TEST_CASE("keep_loops: an anchor on no cycle has no loop") {
  CHECK(kl::find({label(".loop@1_keep1_start"), op(), ret()}).empty());
}

TEST_CASE("keep_loops: every keep loop is marked in both pipelines") {
  // Rotation moves the test of most of these to the bottom and drops the
  // start label, whose name the new head takes.
  const std::string source = R"c(
#include <stdint.h>
uint8_t g;
void down(void) {
    [[c6502::keep]] for (uint8_t i = 10; i != 0; i--) {
    }
}
void up(uint8_t n) {
    [[c6502::keep]] for (uint8_t i = 0; i < n; i++) {
    }
}
void with_body(uint8_t n) {
    uint8_t t = 0;
    [[c6502::keep]] for (uint8_t i = 0; i < 20; i++) {
        t += i;
    }
    g = n;
}
void nested(uint8_t n) {
    [[c6502::keep]] for (uint8_t i = n; i != 0; i--) {
        [[c6502::keep]] for (uint8_t j = 0; j < 50; j++) {
        }
    }
}
void with_break(uint8_t n) {
    [[c6502::keep]] for (uint8_t i = 0; i < 200; i++) {
        if (i == n)
            break;
    }
}
void with_continue(void) {
    uint8_t t = 0;
    [[c6502::keep]] for (uint8_t i = 0; i < 200; i++) {
        if (i & 1)
            continue;
        t++;
    }
}
int main(void) { return 0; }
)c";
  for (const bool optimize : {false, true}) {
    CAPTURE(optimize);
    const std::string text = suite::codegen(source, optimize);
    CHECK(suite::count(text, "_lo:") == 7);
    CHECK(suite::count(text, "_hi:") == 7);
  }
  const std::vector<std::string> down = suite::function_body(suite::codegen(source, true), "down");
  const std::vector<std::string> want = {"LDX #$0A", ".keep@0_lo:", ".loop@0_keep1_start@rot@1:",
                                         "DEX", "BNE .loop@0_keep1_start@rot@1", ".keep@0_hi:",
                                         "RTS"};
  CHECK(down == want);
}

TEST_CASE("keep_loops: the outer loop of a nested pair is marked when its entry falls into the inner one") {
  // `short_jumps` turns the jump to the outer loop's test into a `BNE`
  // after `LDX #$FF`, whose fall-through enters the outer loop at the
  // inner loop's start.
  const std::string source = R"c(
#include <stdint.h>
uint8_t anim_count;
void wiped(void) {
    uint8_t y = 0xFF;
    [[c6502::keep]] for (uint8_t x = anim_count; x != 0; x--) {
        [[c6502::keep]] for (; --y;) {
        }
    }
    anim_count++;
}
int main(void) { return 0; }
)c";
  const std::vector<std::string> body = suite::function_body(suite::codegen(source, true), "wiped");
  REQUIRE(body.size() > 3);
  CHECK(body[2] == "BNE .loop@0_keep1_start");
  CHECK(std::count_if(body.begin(), body.end(), [](const std::string& s) { return s.ends_with("_lo:"); }) == 2);
  const auto test = std::find(body.begin(), body.end(), "TYA");
  REQUIRE(std::distance(test, body.end()) > 2);
  CHECK(test[1] == "BNE .loop@1_keep2_start");
  CHECK(test[2].ends_with("_hi:"));
}

TEST_CASE("keep_loops: lay_out pads in front of a function whose keep loop would cross a page") {
  // `g` puts `f` at $08F8, and the loop at $08FC-$0902.
  const ll::Unit u = unit({{"g", 0xF8}, {"f", 12}}, {{"f", 4, 10}});
  const ll::Layout layout = ll::lay_out(ls::parse_script("SECTIONS { .text 0x800 : { *(.text) } }"), {u});
  REQUIRE(layout.outputs.size() == 1);
  const auto& parts = layout.outputs[0].parts;
  REQUIRE(parts.size() == 2);
  CHECK(parts[0].addr == 0x800);
  // The loop moves to $0900, 4 bytes on, and the function to $08FC.
  CHECK(parts[1].addr == 0x8FC);
  CHECK(layout.padding == 4);
  CHECK(layout.outputs[0].size == 0xF8 + 4 + 12);
  // The address after the loop's last instruction counts too: a loop
  // that would end at $0900 moves to the next page.
  const ll::Unit edge = unit({{"g", 0xF8}, {"f", 12}}, {{"f", 2, 8}});
  const ll::Layout moved = ll::lay_out(ls::parse_script("SECTIONS { .text 0x800 : { *(.text) } }"), {edge});
  CHECK(moved.outputs[0].parts[1].addr == 0x8FE);
  CHECK(moved.padding == 6);
  // A loop that fits where it falls costs nothing.
  const ll::Unit fits = unit({{"g", 0x10}, {"f", 12}}, {{"f", 4, 10}});
  CHECK(ll::lay_out(ls::parse_script("SECTIONS { .text 0x800 : { *(.text) } }"), {fits}).padding == 0);
}

TEST_CASE("keep_loops: lay_out moves a chain of functions that run into one another as one") {
  // `h` ends in a `JMP f`, which goes, so it runs into `f`, and the
  // padding goes in front of `h`. Without it, `h` takes $08F0-$08F4 and
  // `f`'s loop $08FD-$0903.
  ll::Unit u = unit({{"g", 0xF0}, {"h", 8}, {"f", 16}}, {{"f", 8, 14}});
  u.tails.insert_or_assign("h", "f");
  const ll::Layout layout = ll::lay_out(ls::parse_script("SECTIONS { .text 0x800 : { *(.text) } }"), {u});
  const auto& parts = layout.outputs[0].parts;
  REQUIRE(parts.size() == 3);
  CHECK(parts[1].addr == 0x8F3);
  CHECK(parts[1].size == 5);
  CHECK(parts[2].addr == 0x8F8);
  CHECK(layout.padding == 3);
}

TEST_CASE("keep_loops: lay_out reports each keep loop it can't keep in one page") {
  const std::string script = "SECTIONS { .text 0x800 : { *(.text) } }";
  // 256 bytes from the loop's first byte to the end of its last.
  CHECK(layout_error(script, unit({{"f", 0x110}}, {{"f", 0, 0x100}})) ==
        "the 1st `keep` loop of `f` (u.o) takes 256 bytes from its first instruction to the end "
        "of its last. A `keep` loop has to lie in one page, with the address after its last "
        "instruction, so that none of its branches takes the extra cycle of crossing a page, which "
        "leaves room for 255 bytes");
  CHECK(layout_error(script, unit({{"f", 0x110}}, {{"f", 0, 0xFF}})) == "no error");
  // The first item of an output section stays where the script puts it.
  CHECK(layout_error("SECTIONS { .text 0x8F8 : { *(.text) } }", unit({{"f", 12}}, {{"f", 4, 10}})) ==
        "the 1st `keep` loop of `f` (u.o) runs from $08FC to $0902, across a page, and the "
        "linker can't move `f` from $08F8, where it starts output section .text or follows an "
        "assignment. A `keep` loop has to lie in one page, with the address after its last "
        "instruction, so that none of its branches takes the extra cycle of crossing a page. Put "
        "something else in front of it in the script");
  // So does the first after an assignment.
  CHECK(layout_error("SECTIONS { .text 0x800 : { *(.text) . = 0x8F8; *(.text2) } }",
                     [] {
                       ll::Unit u = unit({{"g", 4}, {"f", 12}}, {{"f", 4, 10}});
                       u.items[1].section = ".text2";
                       return u;
                     }()) ==
        "the 1st `keep` loop of `f` (u.o) runs from $08FC to $0902, across a page, and the "
        "linker can't move `f` from $08F8, where it starts output section .text or follows an "
        "assignment. A `keep` loop has to lie in one page, with the address after its last "
        "instruction, so that none of its branches takes the extra cycle of crossing a page. Put "
        "something else in front of it in the script");
  // The first loop of `f` fits in a page only when `f` starts in a
  // page's first 8 bytes, and the second only when `f` starts 16 to 31
  // bytes into one.
  {
    ll::Unit u = unit({{"g", 1}, {"f", 0x1F0}}, {{"f", 0, 0xF8}});
    u.keeps.push_back(ll::KeepSpan{.section = u.sections.at("f").get(),
                                   .lo = 0xF0,
                                   .hi = 0x1E0,
                                   .what = "the 2nd `keep` loop of `f`"});
    CHECK(layout_error(script, u) ==
          "the 1st `keep` loop of `f` (u.o) and the 2nd `keep` loop of `f` (u.o) can't each lie in "
          "one page, wherever `f` goes. A `keep` loop has to lie in one page, with the address "
          "after its last instruction, so that none of its branches takes the extra cycle of "
          "crossing a page");
  }
  // The padding can run a section past its region, and past an address
  // the script gives later in the section.
  CHECK(layout_error("MEMORY { r : ORIGIN = 0x800, LENGTH = 0x104 } SECTIONS { .text : { *(.text) } > r }",
                     unit({{"g", 0xF8}, {"f", 12}}, {{"f", 4, 10}})) ==
        "section .text runs past the end of region r by 4 bytes, with 4 bytes of padding that "
        "keep `keep` loops in one page");
  CHECK(layout_error("SECTIONS { .text 0x800 : { *(.text) . = 0x905; *(.text2) } }",
                     [] {
                       ll::Unit u = unit({{"g", 0xF8}, {"f", 12}, {"d", 1}}, {{"f", 4, 10}});
                       u.items[2].section = ".text2";
                       return u;
                     }()) ==
        "`. = ...` in .text moves the location back from $0908 to $0905, with 4 bytes of padding "
        "that keep `keep` loops in one page");
}

TEST_CASE("keep_loops: the linker reports a keep loop too long for a page") {
  // 64 stores of a constant, of 4 or 5 bytes each.
  std::string body;
  for (int i = 0; i < 64; ++i) body += "        v = " + std::to_string(i) + ";\n";
  const std::string source = "#include <stdint.h>\nvolatile uint8_t v;\nvoid f(void) {\n"
                             "    [[c6502::keep]] for (uint8_t i = 10; --i;) {\n" +
                             body + "    }\n}\n";
  const suite::TempDir tmp;
  const std::string obj = tmp.file("u.o");
  REQUIRE(suite::compile_object(source, obj) == 0);
  const auto o = suite::link({obj}, tmp.file("out"));
  CHECK(o.status.value_or(0) != 0);
  CHECK(suite::contains(o.err(), "the 1st `keep` loop of `f` ("));
  CHECK(suite::contains(o.err(), "which leaves room for 255 bytes"));
}

TEST_CASE("keep_loops sim: a delay loop takes the same cycles where it would cross a page") {
  // `main` comes first, at the origin, and `delay` after it, where the
  // linker can pad. `delay` is in a unit of its own, so that `-O`
  // doesn't inline it into `main`.
  const std::string main_unit = R"c(
void delay(void);
int main(void) {
    delay();
    return 0;
}
)c";
  const std::string delay_unit = R"c(
#include <stdint.h>
void delay(void) {
    [[c6502::keep]] for (uint8_t i = 200; --i;) {
    }
}
)c";
  for (const bool optimize : {false, true}) {
    CAPTURE(optimize);
    const suite::TempDir tmp;
    const std::string main_obj = tmp.file("main.o");
    const std::string delay_obj = tmp.file("delay.o");
    REQUIRE(suite::compile_object(main_unit, main_obj, optimize) == 0);
    REQUIRE(suite::compile_object(delay_unit, delay_obj, optimize) == 0);
    const auto run = [&](std::int64_t origin) {
      const std::string exe = tmp.file("out" + std::to_string(origin));
      const auto o = suite::link({main_obj, delay_obj}, exe, std::nullopt,
                                 {"--origin", std::to_string(origin)});
      INFO(o.err());
      REQUIRE(o.status.value_or(-1) == 0);
      const std::map<std::string, std::int64_t> symbols = suite::symbols(exe);
      c6502::sim::Simulation s = c6502::sim::build_linked_sim(suite::read_file(exe), origin);
      return std::make_tuple(symbols.at(".keep@0_lo"), symbols.at(".keep@0_hi"),
                             symbols.at("delay"), s.run().cycles);
    };
    // Every placement of the program within a page, which puts the loop
    // across a page at some of them without the padding.
    std::optional<std::uint64_t> cycles;
    std::int64_t least = INT64_MAX;
    std::int64_t most = 0;
    for (std::int64_t origin = 0x800; origin < 0x900; ++origin) {
      CAPTURE(origin);
      const auto [lo, hi, at, n] = run(origin);
      CHECK((lo >> 8) == (hi >> 8));
      if (!cycles) cycles = n;
      CHECK(n == *cycles);
      least = std::min(least, at - origin);
      most = std::max(most, at - origin);
    }
    // The padding moved `delay` at some placements and not at others.
    CHECK(most > least);
  }
}
