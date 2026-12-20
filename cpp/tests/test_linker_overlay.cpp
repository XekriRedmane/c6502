// Tests of a linker script's `OVERLAY` (docs/linker_scripts.md,
// "Overlays"): its parse and its errors, the layout of its members,
// the checks of addresses and references, the zero page that members
// share, and objcopy's files of chosen sections.
#include <algorithm>
#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "binutils/elf.h"
#include "binutils/nm.h"
#include "binutils/objcopy.h"
#include "compile_case.h"
#include "doctest.h"
#include "errors.h"
#include "passes/link_script.h"

namespace {

using c6502::CompileError;
namespace elf = c6502::binutils::elf;
namespace ls = c6502::passes::link_script;
namespace objcopy = c6502::binutils::objcopy;
namespace suite = c6502::suite;

// Returns the message of the ScriptError `parse_script(text)` throws,
// or "no error".
std::string parse_error(const std::string& text) {
  try {
    ls::parse_script(text);
  } catch (const CompileError& e) {
    if (e.python_type() != "ScriptError") return "a " + e.python_type();
    return e.what();
  }
  return "no error";
}

// A program in three units. main.o holds `shared`, which the members
// call, and `main_work`, which no member calls. left.o and right.o each
// hold a function with zero-page locals and a zero-page counter, and
// the script makes them two members of one OVERLAY.
const std::string kMain = R"(#include <stdint.h>
volatile uint8_t port;
void shared(uint8_t v) { port = v; }
void main_work(void) { for (uint16_t i = 0; i < 1000; ++i) port = (uint8_t)(i >> 3); }
int main(void) { main_work(); return 0; }
)";

const std::string kLeft = R"(#include <stdint.h>
void shared(uint8_t v);
[[c6502::zeropage]] uint8_t lcount;
void left_work(void) { for (uint16_t i = 0; i < 1000; ++i) { shared((uint8_t)(i >> 2)); ++lcount; } }
)";

const std::string kRight = R"(#include <stdint.h>
void shared(uint8_t v);
[[c6502::zeropage]] uint8_t rcount;
void right_work(void) { for (uint16_t i = 0; i < 1000; ++i) { shared((uint8_t)(i >> 1)); ++rcount; } }
)";

const std::string kAll = "(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)";

const std::string kMemory = R"(
MEMORY
{
    ram (rwx) : ORIGIN = 0x0800, LENGTH = 0x1000
    ovl (rwx) : ORIGIN = 0x2000, LENGTH = 0x1000
}
)";

// The script with left.o and right.o in two members of an OVERLAY, and
// what's left after it in region `rest`.
std::string overlay_script(const std::string& rest = "ram") {
  return kMemory + "SECTIONS\n{\n    .main : { main.o" + kAll + " } > ram\n" +
         "    OVERLAY\n    {\n" +
         "        left { .left : { left.o" + kAll + " } > ovl }\n" +
         "        right { .right : { right.o" + kAll + " } > ovl }\n" +
         "    }\n" +
         "    .rest : { *" + kAll + " } > " + rest + "\n}\n";
}

// The same sections with no OVERLAY, right.o's after left.o's.
std::string flat_script() {
  return kMemory + "SECTIONS\n{\n    .main : { main.o" + kAll + " } > ram\n" +
         "    .left : { left.o" + kAll + " } > ovl\n" +
         "    .right : { right.o" + kAll + " } > ovl\n" +
         "    .rest : { *" + kAll + " } > ram\n}\n";
}

struct Linked {
  long long status = -1;
  std::string err;
  std::map<std::string, std::int64_t> symbols;
  std::string exe_path;
};

// Compiles main.o, left.o, and right.o from the sources with `-O` in
// `tmp` and links them with `script`.
Linked link_three(const suite::TempDir& tmp, const std::string& script,
                  const std::string& main = kMain, const std::string& left = kLeft,
                  const std::string& right = kRight) {
  std::vector<std::string> paths;
  for (const auto& [name, source] :
       std::vector<std::pair<std::string, std::string>>{
           {"main.o", main}, {"left.o", left}, {"right.o", right}}) {
    const std::string path = tmp.file(name);
    REQUIRE(suite::compile_object(source, path) == 0);
    paths.push_back(path);
  }
  const std::string ld = tmp.file("prog.ld");
  suite::write_file(ld, script);
  Linked out;
  out.exe_path = tmp.file("prog");
  const auto o = suite::link(paths, out.exe_path, ld);
  out.status = o.status.value_or(-1);
  out.err = o.err();
  if (out.status == 0) out.symbols = suite::symbols(out.exe_path);
  return out;
}

// Returns the zero-page bytes the symbols whose names start with
// `prefix` have.
std::vector<std::int64_t> bytes_of(const Linked& l, const std::string& prefix) {
  std::vector<std::int64_t> out;
  for (const auto& [name, addr] : l.symbols) {
    if (name.starts_with(prefix)) out.push_back(addr);
  }
  return out;
}

bool share_a_byte(const std::vector<std::int64_t>& a, const std::vector<std::int64_t>& b) {
  for (const std::int64_t x : a) {
    for (const std::int64_t y : b) {
      if (x == y) return true;
    }
  }
  return false;
}

}  // namespace

TEST_CASE("parse_script gives each section the members that hold it") {
  const ls::Script s = ls::parse_script(
      "MEMORY { r : ORIGIN = 0, LENGTH = 16 }\n"
      "SECTIONS { .a : { *(.a) } > r\n"
      "  OVERLAY { one { .b : { *(.b) } > r\n"
      "                  OVERLAY { x { .c : { *(.c) } > r } y { .d : { *(.d) } > r } } }\n"
      "            two { .e : { *(.e) } > r } }\n"
      "  .f : { *(.f) } > r }");
  const std::vector<const ls::OutputSection*> secs = s.output_sections();
  REQUIRE(secs.size() == 6);
  std::map<std::string, ls::Residence> by_name;
  for (const ls::OutputSection* sec : secs) by_name[sec->name] = sec->residence;
  CHECK(by_name[".a"].empty());
  CHECK(by_name[".f"].empty());
  REQUIRE(by_name[".b"].size() == 1);
  CHECK(by_name[".b"][0].name == "one");
  REQUIRE(by_name[".c"].size() == 2);
  CHECK(by_name[".c"][1].name == "x");
  CHECK(by_name[".d"][1].name == "y");
  CHECK(by_name[".e"][0].name == "two");
  CHECK(ls::exclusive(by_name[".c"], by_name[".d"]));
  CHECK(ls::exclusive(by_name[".c"], by_name[".e"]));
  CHECK_FALSE(ls::exclusive(by_name[".b"], by_name[".c"]));
  CHECK_FALSE(ls::exclusive(by_name[".a"], by_name[".e"]));
  CHECK(ls::resident_with(by_name[".c"], by_name[".b"]));
  CHECK(ls::resident_with(by_name[".c"], by_name[".a"]));
  CHECK_FALSE(ls::resident_with(by_name[".b"], by_name[".c"]));
  CHECK(ls::common(by_name[".c"], by_name[".d"]) == by_name[".b"]);
  CHECK(ls::common(by_name[".c"], by_name[".e"]).empty());
}

TEST_CASE("parse_script refuses GNU's OVERLAY and an OVERLAY without proper members") {
  CHECK(parse_error("SECTIONS { OVERLAY 0x1000 : { .a { *(.a) } } }") ==
        "an OVERLAY is `OVERLAY { member { ... } ... }`, with no address or colon after the "
        "keyword, and each member's braces hold output sections; found '0x1000'");
  CHECK(parse_error("SECTIONS { OVERLAY : { .a { *(.a) } } }") ==
        "an OVERLAY is `OVERLAY { member { ... } ... }`, with no address or colon after the "
        "keyword, and each member's braces hold output sections; found ':'");
  CHECK(parse_error("SECTIONS { OVERLAY { } }") == "an OVERLAY has no members");
  CHECK(parse_error("SECTIONS { OVERLAY { m { } m { } } }") ==
        "an OVERLAY has two members named 'm'");
  CHECK(parse_error("SECTIONS { OVERLAY { .a : { *(.a) } } }") ==
        "an OVERLAY's braces hold its members, each a name and braces around its output "
        "sections, and '.a' isn't followed by `{`");
}

TEST_CASE("an OVERLAY's members start at one address, and what follows starts past the longest") {
  const suite::TempDir tmp;
  const Linked l = link_three(tmp, overlay_script("ovl"));
  REQUIRE_MESSAGE(l.status == 0, l.err);
  CHECK(l.symbols.at("__left_start") == 0x2000);
  CHECK(l.symbols.at("__right_start") == 0x2000);
  CHECK(l.symbols.at("left_work") == 0x2000);
  CHECK(l.symbols.at("right_work") == 0x2000);
  const std::int64_t longest = std::max(l.symbols.at("__left_end"), l.symbols.at("__right_end"));
  CHECK(l.symbols.at("__left_end") != l.symbols.at("__right_end"));
  CHECK(l.symbols.at("__rest_start") == longest);
}

TEST_CASE("sections outside an OVERLAY that share addresses are a link error") {
  const suite::TempDir tmp;
  const std::string script = kMemory + "SECTIONS\n{\n    .main : { main.o" + kAll + " } > ram\n" +
                             "    .left 0x0810 : { left.o" + kAll + " }\n" +
                             "    .rest : { *" + kAll + " } > ovl\n}\n";
  const Linked l = link_three(tmp, script);
  CHECK(l.status == 1);
  CHECK(suite::contains(l.err, "link error: output sections .main ($0800-"));
  CHECK(suite::contains(l.err, "and .left ($0810-"));
  CHECK(suite::contains(l.err, ") overlap. Only the sections of two members of one OVERLAY, which "
                               "are never in memory together, may share addresses"));
}

TEST_CASE("a reference into a member from outside it or from another member is a link error") {
  const suite::TempDir tmp;
  const std::string calls_in = R"(#include <stdint.h>
void left_work(void);
void shared(uint8_t v) { (void)v; }
int main(void) { left_work(); return 0; }
)";
  const Linked from_outside = link_three(tmp, overlay_script(), calls_in);
  CHECK(from_outside.status == 1);
  CHECK(suite::contains(from_outside.err,
                        "main.o refers to `left_work` from output section .main "
                        "outside every OVERLAY, and output section .left, which holds "
                        "`left_work`, is in OVERLAY member `left`. Code outside every OVERLAY "
                        "can't assume that the member is loaded"));
  const std::string calls_across = R"(void left_work(void);
void right_work(void) { left_work(); }
)";
  const Linked across = link_three(tmp, overlay_script(), kMain, kLeft, calls_across);
  CHECK(across.status == 1);
  CHECK(suite::contains(across.err,
                        "right.o refers to `left_work` from output section .right "
                        "in OVERLAY member `right`, and output section .left, which holds "
                        "`left_work`, is in OVERLAY member `left`. The two members are never "
                        "in memory together"));
}

TEST_CASE("two members share zero page, and a member keeps off the bytes of code outside it") {
  const suite::TempDir tmp;
  const Linked over = link_three(tmp, overlay_script());
  REQUIRE_MESSAGE(over.status == 0, over.err);
  const Linked flat = link_three(tmp, flat_script());
  REQUIRE_MESSAGE(flat.status == 0, flat.err);
  // The members' locals and counters share bytes, which the units'
  // counters can't without the OVERLAY.
  CHECK(share_a_byte(bytes_of(over, "__local_left_work"), bytes_of(over, "__local_right_work")));
  CHECK(over.symbols.at("lcount") == over.symbols.at("rcount"));
  CHECK(flat.symbols.at("lcount") != flat.symbols.at("rcount"));
  // main_work is on no call path with left_work, so the two share bytes
  // without the OVERLAY. A member's code may run while main_work's
  // values are kept, by a call that the linker can't see, so with the
  // OVERLAY they don't.
  CHECK(share_a_byte(bytes_of(flat, "__local_main_work"), bytes_of(flat, "__local_left_work")));
  CHECK_FALSE(
      share_a_byte(bytes_of(over, "__local_main_work"), bytes_of(over, "__local_left_work")));
  CHECK_FALSE(
      share_a_byte(bytes_of(over, "__local_main_work"), bytes_of(over, "__local_right_work")));
}

TEST_CASE("a member's zero-page object with an initial value goes in its unit or is an error") {
  const suite::TempDir tmp;
  // -O promotes `level` to zero page, which nothing would set to 5 when
  // the member loads, so the linker puts it back in left.o's data, in
  // the member. Without the OVERLAY it stays in zero page.
  const std::string promoted = R"(#include <stdint.h>
void shared(uint8_t v);
uint8_t level = 5;
void left_work(void) { for (uint16_t i = 0; i < 1000; ++i) { shared(level); ++level; } }
)";
  const Linked over = link_three(tmp, overlay_script(), kMain, promoted);
  REQUIRE_MESSAGE(over.status == 0, over.err);
  CHECK(over.symbols.at("level") >= over.symbols.at("__left_start"));
  CHECK(over.symbols.at("level") < over.symbols.at("__left_end"));
  const Linked flat = link_three(tmp, flat_script(), kMain, promoted);
  REQUIRE_MESSAGE(flat.status == 0, flat.err);
  CHECK(flat.symbols.at("level") < 0x100);
  // An object the source puts in zero page has to stay there.
  const std::string declared = R"(#include <stdint.h>
void shared(uint8_t v);
[[c6502::zeropage]] uint8_t lcount = 3;
void left_work(void) { for (uint16_t i = 0; i < 1000; ++i) { shared((uint8_t)(i >> 2)); ++lcount; } }
)";
  const Linked error = link_three(tmp, overlay_script(), kMain, declared);
  CHECK(error.status == 1);
  CHECK(suite::contains(
      error.err,
      "link error: zero-page object `lcount` has an initial value, and every unit that names it "
      "is in OVERLAY member `left`. Loading the member doesn't write zero page, and __zp_init "
      "doesn't write a member's objects, so nothing would give it that value. Assign it when "
      "the member starts, or move it out of zero page"));
}

TEST_CASE("objcopy writes chosen sections from their load addresses") {
  const suite::TempDir tmp;
  const Linked l = link_three(tmp, overlay_script());
  REQUIRE_MESSAGE(l.status == 0, l.err);
  const elf::ElfFile exe = elf::read(suite::read_file(l.exe_path), l.exe_path);
  const objcopy::Binary left = objcopy::binary(exe, {".left"});
  CHECK(left.address == 0x2000);
  CHECK(static_cast<std::int64_t>(left.bytes.size()) == l.symbols.at("__left_size"));
  // .main and .rest follow one another, so their file is one run of
  // bytes.
  const objcopy::Binary low = objcopy::binary(exe, {".rest", ".main"});
  CHECK(low.address == 0x0800);
  CHECK(static_cast<std::int64_t>(low.bytes.size()) == l.symbols.at("__rest_end") - 0x0800);
  const auto error_of = [&](const std::vector<std::string>& names) -> std::string {
    try {
      objcopy::binary(exe, names);
    } catch (const CompileError& e) {
      return e.python_type() + ": " + e.what();
    }
    return "no error";
  };
  CHECK(error_of({".left", ".right"}) ==
        "ObjcopyError: output sections .left and .right both have bytes at $2000");
  CHECK(error_of({".nowhere"}) == "ObjcopyError: the executable has no output section .nowhere");

  const std::string out = tmp.file("LEFT");
  std::string err;
  CHECK(objcopy::main({"objcopy", "-O", "binary", "-j", ".left", l.exe_path, out},
                      c6502::binutils::nm::read_path, err) == 0);
  CHECK(err.empty());
  CHECK(suite::read_file(out) == left.bytes);
  err.clear();
  CHECK(objcopy::main({"objcopy", "-O", "srec", l.exe_path, out}, c6502::binutils::nm::read_path,
                      err) == 2);
  CHECK(suite::contains(err, "objcopy: error: give -O binary, the input, and the output"));
}
