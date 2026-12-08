// `[[c6502::inline_arg]]` value parameters (docs/attributes.md,
// "inline_arg"): the errors of the rules on the parameter and the
// function, the calls whose constant arguments follow the JSR to the
// entry `f@in`, the entry in each form, and programs run in the
// simulator in both pipelines, alone and linked from two units.
#include <cstdint>
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {

namespace {

void check_error(const std::string& src, const std::string& type, const std::string& words) {
  Options o;
  o.optimize = true;
  const Error e = compile_error(Stage::kCodegen, src, o);
  CHECK(e.type == type);
  CHECK_MESSAGE(contains(e.message, words), e.message);
}

// Returns the `-S` text under -O with each run of spaces and tabs made
// one space, so that a line reads as `JSR f`.
std::string compiled(const std::string& src) {
  std::string out;
  for (const char c : codegen(src, true)) {
    const bool blank = c == ' ' || c == '\t';
    if (!(blank && !out.empty() && out.back() == ' ')) out += blank ? ' ' : c;
  }
  return out;
}

bool has_line(const std::vector<std::string>& body, const std::string& line) {
  for (const auto& l : body) {
    if (l == line) return true;
  }
  return false;
}

std::int64_t run(const std::string& src, bool optimize) {
  return build_sim(src, optimize).run().return_int_signed();
}

// Calls with value arguments of one, two, and four bytes, pointers to an
// array, into it, and into a struct, a register parameter beside them,
// a string after them, and arguments that aren't constants.
const std::string kProgram = R"c(#include <stdint.h>
uint8_t out[40];
uint8_t n;
uint8_t table[4] = {10, 20, 30, 40};
struct rec { uint8_t a; uint8_t b[3]; } r = {1, {2, 3, 4}};
void put(uint8_t c) { out[n++] = c; }
void one(uint8_t v ATTR) { put(v); }
void two(uint16_t w ATTR, uint8_t k) { put((uint8_t)w); put((uint8_t)(w >> 8)); put(k); }
void at(const uint8_t *p ATTR, uint8_t i ATTR) { put(p[i]); }
uint32_t wide(uint32_t x ATTR) { return x + 1; }
void both(uint8_t c ATTR, const char *s [[c6502::inline_arg(text)]]) {
    put(c);
    while (*s) put((uint8_t)*s++);
}
int main(void) {
    one(7);
    uint8_t v = (uint8_t)(n + 40);
    one(v);
    two(0x1234, 5);
    two(0xABCD, n);
    at(table, 2);
    at(r.b, 1);
    at(&table[1], 0);
    at(table, n & 3);
    uint32_t x = wide(0x01020304);
    put((uint8_t)x);
    put((uint8_t)(x >> 24));
    both(9, "HI");
    both(n, "");
    int sum = 0;
    for (uint8_t i = 0; i < n; i++) sum = (sum * 3 + out[i]) & 0x3FFF;
    return sum;
}
)c";

std::string with_attr(const std::string& attr) {
  std::string src = kProgram;
  for (std::size_t at = src.find("ATTR"); at != std::string::npos; at = src.find("ATTR", at)) {
    src.replace(at, 4, attr);
  }
  return src;
}

int expected_sum() {
  std::vector<int> out;
  out.push_back(7);
  out.push_back(41);
  for (const int b : {0x34, 0x12, 5}) out.push_back(b);
  const int n_now = static_cast<int>(out.size());
  for (const int b : {0xCD, 0xAB, n_now}) out.push_back(b);
  out.push_back(30);
  out.push_back(3);
  out.push_back(20);
  out.push_back(std::vector<int>{10, 20, 30, 40}[out.size() & 3]);
  out.push_back(0x05);
  out.push_back(0x01);
  for (const int b : {9, int{'H'}, int{'I'}}) out.push_back(b);
  out.push_back(static_cast<int>(out.size()));
  int sum = 0;
  for (const int b : out) sum = (sum * 3 + b) & 0x3FFF;
  return sum;
}

}  // namespace

TEST_CASE("inline_args: the rules on a value parameter and its function") {
  check_error("void f(float x [[c6502::inline_arg]]) { (void)x; }\n"
              "int main(void) { f(1.0f); return 0; }\n",
              "TypeCheckError", "has to be an integer or a pointer");
  check_error("struct s { int a; };\n"
              "void f(struct s x [[c6502::inline_arg]]) { (void)x; }\n",
              "TypeCheckError", "has to be an integer or a pointer");
  check_error("void f(const char *s [[c6502::inline_arg(text)]], int k [[c6502::inline_arg]]) {"
              " (void)s; (void)k; }\n",
              "TypeCheckError", "the string goes last after the JSR");
  check_error("int main(int argc [[c6502::inline_arg]], char **argv) { return argc; }\n",
              "TypeCheckError", "`main` can't have an `[[c6502::inline_arg]]` parameter");
  check_error("[[c6502::zp_abi, c6502::address(0xD000)]] void rom(unsigned char k "
              "[[c6502::inline_arg]]);\n"
              "int main(void) { rom(3); return 0; }\n",
              "AbiSelectionError", "`rom@in`, which the compiler makes beside a function's definition");
  check_error("void f(unsigned char k [[c6502::inline_arg]]) { (void)k; }\n"
              "void (*p)(unsigned char) = f;\n"
              "int main(void) { p(1); return 0; }\n",
              "AbiSelectionError", "declares an `inline_arg` parameter but isn't eligible");
  check_error("void f(int k [[c6502::inline_arg]]);\n"
              "void f(int k) { (void)k; }\n"
              "int main(void) { f(1); return 0; }\n",
              "AbiSelectionError", "`k inline_arg`");
  check_error("void f(bool c [[c6502::in_carry]], unsigned char k [[c6502::inline_arg]]) {"
              " (void)c; (void)k; }\n",
              "TypeCheckError", "changes the carry before the function reads it");
  // `self_contained` changes only the entry, so the declarations may
  // differ in it.
  CHECK(contains(compiled("void f(int k [[c6502::inline_arg]]);\n"
                          "void f(int k [[c6502::inline_arg(self_contained)]]) { (void)k; }\n"
                          "int main(void) { f(1); return 0; }\n"),
                 "f@in"));
}

TEST_CASE("inline_args: a call with constant arguments places them after a JSR to the entry") {
  const std::string text = compiled(
      "unsigned char out[4];\n"
      "unsigned char *table = out;\n"
      "void f(unsigned char *p [[c6502::inline_arg]], unsigned char k [[c6502::inline_arg]]) {\n"
      "    p[k] = k;\n"
      "}\n"
      "unsigned char m;\n"
      "int main(void) { f(out, 3); f(table, m); return out[3]; }\n");
  const auto main_body = function_body(text, "main");
  CHECK(has_line(main_body, "JSR f@in"));
  CHECK(has_line(main_body, "DC.B <out"));
  CHECK(has_line(main_body, "DC.B >out"));
  CHECK(has_line(main_body, "DC.B $03"));
  // The second call's arguments aren't constants, so it writes the slots
  // and calls `f` itself.
  CHECK(has_line(main_body, "JSR f"));
  // `f` has external linkage, so its entry is made whatever the calls.
  const auto entry = function_body(text, "f@in");
  REQUIRE_FALSE(entry.empty());
}

TEST_CASE("inline_args: a static function gets an entry only when its calls save its bytes") {
  const std::string once = compiled(
      "unsigned char out[4];\n"
      "static void f(unsigned char k [[c6502::inline_arg]]) { out[k & 3] = k; }\n"
      "int main(void) { f(3); return out[3]; }\n");
  CHECK_FALSE(contains(once, "f@in"));
  const std::string often = compiled(
      "unsigned char out[4];\n"
      "static void f(unsigned short k [[c6502::inline_arg]]) { out[k & 3] = (unsigned char)k; }\n"
      "int main(void) {\n"
      "    f(0x101); f(0x202); f(0x303); f(0x404); f(0x505); f(0x606); f(0x707); f(0x808);\n"
      "    return out[3];\n"
      "}\n");
  CHECK(contains(often, "JSR f@in"));
}

TEST_CASE("inline_args: the helper form calls inline_args and the self-contained form pulls the address") {
  // Three entries that copy 4 bytes each take 126 bytes in the
  // self-contained form, and 24 and the helper's 88 in the helper form.
  const std::string helper = compiled(
      "unsigned char out[4];\n"
      "void f(unsigned long k [[c6502::inline_arg]]) { out[k & 3] = (unsigned char)k; }\n"
      "void g(unsigned long k [[c6502::inline_arg]]) { out[k & 3] = (unsigned char)k + 1; }\n"
      "void h(unsigned long k [[c6502::inline_arg]]) { out[k & 3] = (unsigned char)k + 2; }\n"
      "int main(void) { f(1); g(2); h(3); return out[3]; }\n");
  CHECK(function_body(helper, "f@in").front() == "JSR inline_args");
  const std::string self = compiled(
      "unsigned char out[4];\n"
      "void f(unsigned char k [[c6502::inline_arg(self_contained)]]) { out[k & 3] = k; }\n"
      "int main(void) { f(1); return out[3]; }\n");
  const auto entry = function_body(self, "f@in");
  REQUIRE_FALSE(entry.empty());
  CHECK(entry.front() == "PLA");
  CHECK_FALSE(contains(self, "inline_args"));
}

TEST_CASE("inline_args sim: value arguments after the JSR, in both forms and both pipelines") {
  const int expected = expected_sum();
  for (const std::string attr : {"[[c6502::inline_arg]]", "[[c6502::inline_arg(self_contained)]]"}) {
    INFO(attr);
    for (const bool optimize : {false, true}) {
      INFO("optimize=" << optimize);
      CHECK(run(with_attr(attr), optimize) == expected);
    }
  }
}

TEST_CASE("inline_args sim: parameters in A, X, and Y beside value ones keep their values") {
  const std::string src = R"c(#include <stdint.h>
uint8_t out[16];
uint8_t n;
uint8_t mark;
void put(uint8_t c) { out[n++] = c; }
void f(uint8_t a [[c6502::in_a]], uint8_t v [[c6502::inline_arg]], uint8_t x [[c6502::in_x]],
       uint16_t w [[c6502::inline_arg]], uint8_t y [[c6502::in_y]]) {
    put(a); put(v); put(x); put((uint8_t)w); put((uint8_t)(w >> 8)); put(y);
}
void g(uint8_t a [[c6502::in_a]], uint8_t v [[c6502::inline_arg(self_contained)]],
       uint8_t y [[c6502::in_y]]) {
    put(a); put(v); put(y);
}
int main(void) {
    f(1, 2, 3, 0x0504, 6);
    g(7, 8, 9);
    // One constant in A for the store, the value slot, and the
    // register argument.
    mark = 4;
    g(4, 4, 4);
    put(mark);
    int sum = 0;
    for (uint8_t i = 0; i < n; i++) sum = sum * 3 + out[i];
    return sum & 0x3FFF;
}
)c";
  int sum = 0;
  for (const int b : {1, 2, 3, 4, 5, 6, 7, 8, 9, 4, 4, 4, 4}) sum = sum * 3 + b;
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(run(src, optimize) == (sum & 0x3FFF));
  }
}

TEST_CASE("inline_args sim: a unit calls another unit's function through its entry") {
  const TempDir tmp;
  REQUIRE(compile_object("#include <stdint.h>\n"
                         "uint8_t out[8];\n"
                         "uint8_t n;\n"
                         "void put2(const uint8_t *p [[c6502::inline_arg]], uint8_t k "
                         "[[c6502::inline_arg]]) {\n"
                         "    out[n++] = p[k];\n"
                         "    out[n++] = k;\n"
                         "}\n",
                         tmp.file("a.o")) == 0);
  REQUIRE(compile_object("#include <stdint.h>\n"
                         "extern uint8_t out[8];\n"
                         "extern uint8_t n;\n"
                         "const uint8_t digits[4] = {'0', '1', '2', '3'};\n"
                         "void put2(const uint8_t *p [[c6502::inline_arg]], uint8_t k "
                         "[[c6502::inline_arg]]);\n"
                         "int main(void) {\n"
                         "    put2(digits, 2);\n"
                         "    put2(digits, n & 3);\n"
                         "    return out[0] * 64 + out[1] * 16 + out[2] * 4 + out[3];\n"
                         "}\n",
                         tmp.file("b.o")) == 0);
  const std::string exe = tmp.file("prog");
  const auto linked = link({tmp.file("a.o"), tmp.file("b.o")}, exe);
  REQUIRE_MESSAGE(linked.status == 0, linked.err());
  CHECK(build_linked_sim(exe).run().return_int() == '2' * 64 + 2 * 16 + '2' * 4 + 2);
}

TEST_CASE("inline_args sim: a unit that defines the function without the attribute doesn't link") {
  const TempDir tmp;
  // Without the attribute `k` arrives in A, so the layouts differ.
  REQUIRE(compile_object("void f(unsigned char k) { (void)k; }\n", tmp.file("a.o")) == 0);
  REQUIRE(compile_object("void f(unsigned char k [[c6502::inline_arg]]);\n"
                         "int main(void) { f(3); return 0; }\n",
                         tmp.file("b.o")) == 0);
  const auto o = compile_main({"c6502", tmp.file("a.o"), tmp.file("b.o"), "-o", tmp.file("prog")});
  CHECK(o.status != 0);
  CHECK_MESSAGE(contains(o.err(), "the same calling convention"), o.err());
  // A `long` takes its slots with the attribute and without it, so the
  // link finds only the missing entry.
  REQUIRE(compile_object("void g(long k) { (void)k; }\n", tmp.file("c.o")) == 0);
  REQUIRE(compile_object("void g(long k [[c6502::inline_arg]]);\n"
                         "int main(void) { g(3); return 0; }\n",
                         tmp.file("d.o")) == 0);
  const auto o2 =
      compile_main({"c6502", tmp.file("c.o"), tmp.file("d.o"), "-o", tmp.file("prog2")});
  CHECK(o2.status != 0);
  CHECK_MESSAGE(contains(o2.err(), "undefined symbol `g@in` (the entry that copies"), o2.err());
}

TEST_CASE("inline_args sim: an entry keeps the registers its function promises") {
  // A stand-in routine at kProbe loads X and Y, calls `f@in` with the
  // bytes of 5 after the JSR, and stores X and Y at kOut. The
  // self-contained entry indexes the bytes with Y, so it saves Y first
  // for `preserves_y`, and the helper keeps every register. The second
  // program's three entries of 4 bytes take the helper form.
  constexpr std::int64_t kProbe = 0xD000;
  constexpr std::int64_t kOut = 0x3100;
  constexpr std::uint8_t kX = 0x5A;
  constexpr std::uint8_t kY = 0xA5;
  const std::string head = "[[c6502::address(0xD000)]] void probe(void);\n"
                           "unsigned char g;\n";
  const std::string loop = "    for (unsigned char i = 0; i < (unsigned char)v; ++i) "
                           "g = (unsigned char)(g + i);\n";
  struct Case {
    std::string src;
    Bytes args;
    std::string first;
  };
  const std::vector<Case> cases = {
      {head +
           "[[c6502::preserves_x, c6502::preserves_y]] void f(unsigned char v "
           "[[c6502::inline_arg(self_contained)]]) {\n" +
           loop + "}\nint main(void) { probe(); f(1); return g; }\n",
       {0x05},
       "STY HARGS+1"},
      {head +
           "[[c6502::preserves_x, c6502::preserves_y]] void f(unsigned long v "
           "[[c6502::inline_arg]]) {\n" +
           loop +
           "}\n"
           "void k(unsigned long v [[c6502::inline_arg]]) { g = (unsigned char)(g ^ v); }\n"
           "void m(unsigned long v [[c6502::inline_arg]]) { g = (unsigned char)(g | v); }\n"
           "int main(void) { probe(); f(1); k(0); m(0); return g; }\n",
       {0x05, 0x00, 0x00, 0x00},
       "JSR inline_args"},
  };
  for (const Case& c : cases) {
    INFO(c.src);
    CHECK(function_body(compiled(c.src), "f@in").front() == c.first);
    SimOptions options;
    options.optimize = true;
    options.inline_calls = false;
    auto s = build_sim(c.src, options);
    const std::int64_t entry = s.symbol("f@in");
    const auto lo = [](std::int64_t v) { return static_cast<std::uint8_t>(v & 0xFF); };
    const auto hi = [](std::int64_t v) { return static_cast<std::uint8_t>((v >> 8) & 0xFF); };
    Bytes probe = {0xA2, kX, 0xA0, kY, 0x20, lo(entry), hi(entry)};
    probe.insert(probe.end(), c.args.begin(), c.args.end());
    const Bytes tail = {0x8E, lo(kOut), hi(kOut), 0x8C, lo(kOut + 1), hi(kOut + 1), 0x60};
    probe.insert(probe.end(), tail.begin(), tail.end());
    poke(s.cpu.memory, kProbe, probe);
    const auto r = s.run(5'000'000);
    REQUIRE_FALSE(r.timed_out);
    CHECK(r.memory[kOut] == kX);
    CHECK(r.memory[kOut + 1] == kY);
    CHECK(r.return_int() == 0 + 1 + 2 + 3 + 4);
  }
}

}  // namespace c6502::suite
