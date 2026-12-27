// Tests of the link of aligned objects: the padding the linker puts in
// front of them with and without a script, the places a script fixes,
// the check of an `extern` declaration's alignment against the
// definition in another unit, and the `.s` text, whose link metadata
// carries the alignment through assembling it. The linked programs run
// on the simulator and read the low bits of their objects' addresses.
// One passes structs of an aligned type between two units.
#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim/harness.h"

namespace {

namespace suite = c6502::suite;

// A unit that declares the table with its alignment and returns 0 when
// the table it links with starts a page and holds 4 at index 3.
const std::string kUser = R"c(#include <stdint.h>
extern alignas(256) const uint8_t table[256];
uint8_t peek(uint8_t i) { return table[i]; }
int main(void) {
    return (int)((uintptr_t)table & 0xFF) + peek(3) - 4;
}
)c";

// A unit that defines the table. Without a script, `.rodata` follows the
// code, so only the padding puts the table at the start of a page.
const std::string kTable = R"c(#include <stdint.h>
uint8_t before = 1;
alignas(256) const uint8_t table[256] = {1, 2, 3, 4};
alignas(16) uint8_t sixteen;
)c";

// Returns what `main` returns in the linked program `exe`.
std::int64_t run(const std::string& exe) {
  c6502::sim::Simulation s = c6502::sim::build_linked_sim(suite::read_file(exe));
  return s.run(2'000'000).return_int_signed();
}

// Links `objects` into `exe`, checks that the link succeeds and that
// `table` starts a page, and returns what `main` returns.
std::int64_t linked(const std::vector<std::string>& objects, const std::string& exe,
                    const std::optional<std::string>& script = std::nullopt) {
  const auto o = suite::link(objects, exe, script);
  INFO(o.err());
  REQUIRE(o.status.value_or(-1) == 0);
  const std::map<std::string, std::int64_t> symbols = suite::symbols(exe);
  CHECK(symbols.at("table") % 256 == 0);
  CHECK(symbols.at("sixteen") % 16 == 0);
  return run(exe);
}

}  // namespace

TEST_CASE("alignas link: the linker pads in front of an aligned object") {
  for (const bool optimize : {false, true}) {
    CAPTURE(optimize);
    const suite::TempDir tmp;
    REQUIRE(suite::compile_object(kUser, tmp.file("user.o"), optimize) == 0);
    REQUIRE(suite::compile_object(kTable, tmp.file("table.o"), optimize) == 0);
    CHECK(linked({tmp.file("user.o"), tmp.file("table.o")}, tmp.file("prog")) == 0);
    CHECK(linked({tmp.file("table.o"), tmp.file("user.o")}, tmp.file("prog2")) == 0);
  }
}

TEST_CASE("alignas link: the -S text keeps the alignment through assembling") {
  for (const bool optimize : {false, true}) {
    CAPTURE(optimize);
    const suite::TempDir tmp;
    for (const auto& [source, name] : {std::pair{kUser, "user.s"}, std::pair{kTable, "table.s"}}) {
      std::vector<std::string> argv{"c6502", "-", "-S", "-o", tmp.file(name)};
      if (optimize) argv.push_back("-O");
      const auto o = suite::compile_main(argv, source);
      REQUIRE(o.status.value_or(-1) == 0);
    }
    CHECK(suite::contains(suite::read_file(tmp.file("table.s")),
                          "; item table section=.rodata local=false zero=false align=256"));
    CHECK(suite::contains(suite::read_file(tmp.file("user.s")),
                          "; extern_align table align=256"));
    CHECK(linked({tmp.file("user.s"), tmp.file("table.s")}, tmp.file("prog")) == 0);
  }
}

TEST_CASE("alignas link: a definition weaker than its extern declaration fails the link") {
  for (const bool optimize : {false, true}) {
    CAPTURE(optimize);
    const suite::TempDir tmp;
    REQUIRE(suite::compile_object(kUser, tmp.file("user.o"), optimize) == 0);
    REQUIRE(suite::compile_object("#include <stdint.h>\nconst uint8_t table[256] = {1, 2, 3, 4};\n",
                                  tmp.file("weak.o"), optimize) == 0);
    const auto o = suite::link({tmp.file("user.o"), tmp.file("weak.o")}, tmp.file("prog"));
    CHECK(o.status.value_or(0) != 0);
    CHECK(o.err() ==
          "c6502: link error: `table` is declared in " + tmp.file("user.o") +
              " with the alignment 256, and its definition in " + tmp.file("weak.o") +
              " has the alignment 1. Give the definition the declaration's alignment (C23 "
              "§6.7.6p8)\n");
  }
}

TEST_CASE("alignas link: an extern's type completed after it gives the extern its alignment") {
  for (const bool optimize : {false, true}) {
    CAPTURE(optimize);
    const suite::TempDir tmp;
    REQUIRE(suite::compile_object(
                "#include <stdint.h>\nextern struct z zz;\nstruct z { alignas(64) char c; };\n"
                "int main(void) { return (int)((uintptr_t)&zz & 63); }\n",
                tmp.file("user.o"), optimize) == 0);
    REQUIRE(suite::compile_object("struct z { char c; };\nchar p = 1;\nstruct z zz = {1};\n",
                                  tmp.file("weak.o"), optimize) == 0);
    const auto o = suite::link({tmp.file("user.o"), tmp.file("weak.o")}, tmp.file("prog"));
    CHECK(o.status.value_or(0) != 0);
    CHECK(o.err() ==
          "c6502: link error: `zz` is declared in " + tmp.file("user.o") +
              " with the alignment 64, and its definition in " + tmp.file("weak.o") +
              " has the alignment 1. Give the definition the declaration's alignment (C23 "
              "§6.7.6p8)\n");
  }
}

TEST_CASE("alignas link: a script's sections pad in front of aligned objects") {
  // .rodata starts one byte into a page, at the origin of its region,
  // and its load address is in another region. The run address is the one
  // that's aligned. The .bss holds `sixteen` and is NOLOAD.
  const std::string script = R"(MEMORY
{
    ram (rwx) : ORIGIN = 0x0801, LENGTH = 0x5000
    rom (rx)  : ORIGIN = 0x8003, LENGTH = 0x4000
}
SECTIONS
{
    .rodata : { *(.rodata) } > ram AT> rom
    .text (NOREORDER) : { *(.text) } > ram
    .data : { *(.data) } > ram
    .bss (NOLOAD) : { *(.bss) } > ram
}
)";
  for (const bool optimize : {false, true}) {
    CAPTURE(optimize);
    const suite::TempDir tmp;
    suite::write_file(tmp.file("prog.ld"), script);
    REQUIRE(suite::compile_object(kUser, tmp.file("user.o"), optimize) == 0);
    REQUIRE(suite::compile_object(kTable, tmp.file("table.o"), optimize) == 0);
    const std::string exe = tmp.file("prog");
    const auto o = suite::link({tmp.file("user.o"), tmp.file("table.o")}, exe, tmp.file("prog.ld"));
    INFO(o.err());
    REQUIRE(o.status.value_or(-1) == 0);
    const std::map<std::string, std::int64_t> symbols = suite::symbols(exe);
    CHECK(symbols.at("table") == 0x0900);
    CHECK(symbols.at("sixteen") % 16 == 0);
  }
}

TEST_CASE("alignas link: an aligned object where the script fixes the address fails the link") {
  const auto fails = [](const std::string& script, const std::string& source,
                        const std::string& expected) {
    const suite::TempDir tmp;
    suite::write_file(tmp.file("prog.ld"), script);
    REQUIRE(suite::compile_object(source, tmp.file("u.o")) == 0);
    const auto o = suite::link({tmp.file("u.o")}, tmp.file("prog"), tmp.file("prog.ld"));
    CHECK(o.status.value_or(0) != 0);
    CHECK(o.err() == expected);
  };
  // An output section with an address of its own.
  fails(R"(SECTIONS
{
    .text 0x0800 : { *(.text) }
    .data 0x3001 : { *(.data) }
    .bss : { *(.bss) }
}
)",
        "alignas(256) unsigned char tbl[256] = {1};\nint main(void) { return tbl[0]; }\n",
        "c6502: link error: `tbl` has the alignment 256, and the linker can't move it from $3001, "
        "where it starts output section .data or follows an assignment, to a multiple of 256. "
        "Give the section an aligned address, or put something else in front of it in the "
        "script\n");
  // The first item after an assignment.
  fails(R"(SECTIONS
{
    .text 0x0800 : { *(.text) }
    .data : { *(.data) . = 0x2001; *(.data.t) }
    .bss : { *(.bss) }
}
)",
        "unsigned char a = 1;\n"
        "[[c6502::section(\".data.t\")]] alignas(16) unsigned char t[2] = {1};\n"
        "int main(void) { return a + t[0]; }\n",
        "c6502: link error: `t` has the alignment 16, and the linker can't move it from $2001, "
        "where it starts output section .data or follows an assignment, to a multiple of 16. "
        "Give the section an aligned address, or put something else in front of it in the "
        "script\n");
}

TEST_CASE("alignas link: units pass and return structs of an aligned type") {
  // Each unit aligns its own copies, and the argument and the result
  // travel between them as those of an unaligned struct do.
  const std::string decls = R"c(#include <stdint.h>
struct s { uint8_t c; alignas(32) uint8_t a[5]; };
struct small { alignas(2) uint8_t v; };
struct s turned(uint8_t skew, struct s p);
struct small next(struct small v);
uint8_t sum(const struct s *p);
)c";
  const std::string lib = decls + R"c(
struct s turned(uint8_t skew, struct s p) {
    struct s r = {.c = p.c + skew};
    uint8_t *from = p.a;
    for (uint8_t i = 0; i < 5; i++) r.a[i] = from[4 - i];
    if ((uintptr_t)from % 32 || (uintptr_t)&r % 32) r.c = 0;
    return r;
}
struct small next(struct small v) {
    struct small *p = &v;
    p->v += 1 + (uintptr_t)p % 2;
    return v;
}
uint8_t sum(const struct s *p) {
    uint8_t t = (uintptr_t)p % 32;
    for (uint8_t i = 0; i < 5; i++) t += p->a[i];
    return t;
}
)c";
  const std::string user = decls + R"c(
int main(void) {
    uint8_t before = 9;
    struct s x = {1, {2, 3, 4, 5, 6}};
    x = turned(before, x);
    if (x.c != 10 || x.a[0] != 6 || x.a[4] != 2 || sum(&x) != 20) return 1;
    struct small v = next(next((struct small){5}));
    return v.v - 7 + (before != 9);
}
)c";
  for (const bool optimize : {false, true}) {
    CAPTURE(optimize);
    const suite::TempDir tmp;
    REQUIRE(suite::compile_object(lib, tmp.file("lib.o"), optimize) == 0);
    REQUIRE(suite::compile_object(user, tmp.file("user.o"), optimize) == 0);
    const auto o = suite::link({tmp.file("lib.o"), tmp.file("user.o")}, tmp.file("prog"));
    INFO(o.err());
    REQUIRE(o.status.value_or(-1) == 0);
    CHECK(run(tmp.file("prog")) == 0);
  }
}

TEST_CASE("alignas link: objdump gives an aligned object's section its alignment") {
  const suite::TempDir tmp;
  REQUIRE(suite::compile_object(kTable, tmp.file("table.o")) == 0);
  const suite::ToolOutcome o = suite::objdump_main({"objdump", "-h", tmp.file("table.o")});
  REQUIRE(o.status == 0);
  CHECK(suite::search(R"(\.rodata +0100 +0000 +0000 +2\*\*8)", o.out));
  CHECK(suite::search(R"(\.bss +0001 +0000 +0000 +2\*\*4)", o.out));
}
