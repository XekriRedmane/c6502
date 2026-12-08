// The linker's check that every compiled unit of a program was compiled
// the same way, with -O or without it (`check_one_convention` in
// src/passes/linker.cpp).
#include <string>
#include <utility>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "passes/zp_link_metadata.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

// Under -O, `add` takes `a` in A and X and `b` in zero page, and
// without -O both arguments go on the soft stack.
const std::string kAdd = "int add(int a, int b) { return a + b; }\n";
const std::string kMain = "int add(int a, int b);\nint main(void) { return add(3, 4); }\n";

}  // namespace

TEST_CASE("link: units compiled with and without -O don't link") {
  const TempDir tmp;
  const std::string add_o = tmp.file("add_O.o");
  const std::string add = tmp.file("add.o");
  const std::string main_o = tmp.file("main_O.o");
  const std::string main = tmp.file("main.o");
  REQUIRE(compile_object(kAdd, add_o) == 0);
  REQUIRE(compile_object(kAdd, add, /*optimize=*/false) == 0);
  REQUIRE(compile_object(kMain, main_o) == 0);
  REQUIRE(compile_object(kMain, main, /*optimize=*/false) == 0);
  for (const auto& [objs, name] :
       {std::pair{std::vector{add_o, main_o}, "O"}, std::pair{std::vector{add, main}, "plain"}}) {
    INFO(name);
    const std::string out = tmp.file(std::string("out_") + name);
    const auto o = link(objs, out);
    REQUIRE_MESSAGE(o.status == 0, o.err());
    CHECK(build_linked_sim(out).run().return_int() == 7);
  }
  const auto mixed = link({add_o, main}, tmp.file("mixed"));
  CHECK(mixed.status == 1);
  CHECK_MESSAGE(contains(mixed.err(), main + " was compiled without -O and " + add_o +
                                          " with -O, and a program's units have to be compiled "
                                          "the same way"),
                mixed.err());
  const auto reversed = link({add, main_o}, tmp.file("reversed"));
  CHECK(reversed.status == 1);
  CHECK_MESSAGE(contains(reversed.err(), add + " was compiled without -O and " + main_o + " with -O"),
                reversed.err());
}

TEST_CASE("link metadata: a unit compiled without -O says so") {
  passes::LinkMetadata meta;
  meta.unoptimized = true;
  std::string text;
  for (const std::string& line : passes::format_metadata(meta)) text += line + "\n";
  CHECK(contains(text, "; unoptimized\n"));
  CHECK(passes::parse_metadata(text).unoptimized);
  CHECK_FALSE(passes::parse_metadata("; @zp-link-meta-begin\n; @zp-link-meta-end\n").unoptimized);
}

}  // namespace c6502::suite
