// Programs with `[[c6502::inline_arg(text)]]` parameters, run in the
// simulator in both pipelines, with each convention the attribute meets:
// results in A and X, in HARGS, in the carry flag, through a hidden
// struct pointer, and as N and Z; a parameter in Y; a call in a jump
// table's case; a string passed on; a routine at a fixed address; and
// the inference for `static` functions, each also in the self-contained
// form. The last case links two units that disagree on the attribute.
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

struct Standin {
  std::int64_t addr;
  std::vector<std::uint8_t> code;
};

void check_runs(const std::string& src, std::int64_t expected,
                const std::optional<Standin>& standin = std::nullopt) {
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    sim::Simulation s = build_sim(src, optimize);
    if (standin) {
      for (std::size_t k = 0; k < standin->code.size(); ++k) {
        s.cpu.memory[standin->addr + k] = standin->code[k];
      }
    }
    CHECK(s.run().return_int_signed() == expected);
  }
}

// A routine at $D200 that sums the bytes of the string after its JSR,
// modulo 256, into A, and returns past the string's NUL:
//
//     PLA; STA $F0; PLA; STA $F1      the return address, the JSR's
//                                     last byte
//     LDA #0; STA $3100; LDY #0
//   loop:
//     INY; LDA ($F0),Y; BEQ done
//     CLC; ADC $3100; STA $3100; CLV; BVC loop
//   done:
//     TYA; CLC; ADC $F0; STA $F0      the NUL's address
//     LDA $F1; ADC #0; PHA; LDA $F0; PHA
//     LDA $3100; RTS
const Standin kRomSum = {
    0xD200, {0x68, 0x85, 0xF0, 0x68, 0x85, 0xF1, 0xA9, 0x00, 0x8D, 0x00, 0x31, 0xA0, 0x00, 0xC8,
             0xB1, 0xF0, 0xF0, 0x0A, 0x18, 0x6D, 0x00, 0x31, 0x8D, 0x00, 0x31, 0xB8, 0x50, 0xF1,
             0x98, 0x18, 0x65, 0xF0, 0x85, 0xF0, 0xA5, 0xF1, 0x69, 0x00, 0x48, 0xA5, 0xF0, 0x48,
             0xAD, 0x00, 0x31, 0x60}};

}  // namespace

TEST_CASE("inline_string sim: strings after the JSR, a string passed on, and other parameters") {
  check_runs(R"c(#include <stdint.h>
uint8_t out[32];
uint8_t n;
void put(uint8_t c) { out[n++] = c; }
void say(const char *s [[c6502::inline_arg(text)]]) {
    while (*s) put((uint8_t)*s++);
}
void say_at(uint8_t col, uint8_t row, const char *s [[c6502::inline_arg(text)]]) {
    put(col);
    put(row);
    say(s);
}
uint8_t count(const char *s [[c6502::inline_arg(text)]], uint8_t k) {
    uint8_t t = k;
    while (*s++) t++;
    return t;
}
void ignore(const char *s [[c6502::inline_arg(text)]]) { put(9); }
int main(void) {
    say("AB");
    say_at(3, 4, "CD");
    uint8_t c = count("xyz", 10);
    say("");
    ignore("unused");
    put(c);
    say("\x7F\xC1");
    int sum = 0;
    for (uint8_t i = 0; i < n; i++) sum = sum * 3 + out[i];
    return sum;
}
)c",
             // out = A B 3 4 C D 9 13 $7F $C1, folded as sum * 3 + byte.
             [] {
               int sum = 0;
               for (const int b : {65, 66, 3, 4, 67, 68, 9, 13, 0x7F, 0xC1}) {
                 sum = static_cast<std::int16_t>(sum * 3 + b);
               }
               return sum;
             }());
}

TEST_CASE("inline_string sim: results in the carry flag, in HARGS, through a hidden pointer, and as N and Z") {
  check_runs(R"c(#include <stdint.h>
#include <stdbool.h>
struct big { uint8_t a; uint16_t b; uint8_t c; };
[[c6502::return_bool_in_carry]] bool has_q(const char *s [[c6502::inline_arg(text)]]) {
    while (*s) if (*s++ == 'Q') return true;
    return false;
}
uint32_t total(const char *s [[c6502::inline_arg(text)]]) {
    uint32_t t = 0;
    while (*s) t = t * 1000 + (uint8_t)*s++;
    return t;
}
struct big info(const char *s [[c6502::inline_arg(text)]], uint8_t k) {
    struct big r = {(uint8_t)s[0], (uint16_t)(s[1] * 256 + k), (uint8_t)(s[0] ^ k)};
    return r;
}
static uint8_t first(const char *s [[c6502::inline_arg(text)]]) { return (uint8_t)s[0] - 'a'; }
int main(void) {
    int r = 0;
    if (has_q("XQZ")) r += 1;
    if (!has_q("XYZ")) r += 2;
    if (total("ABC") == 65066067UL) r += 4;
    struct big b = info("PQ", 5);
    if (b.a == 'P' && b.b == 'Q' * 256 + 5 && b.c == ('P' ^ 5)) r += 8;
    if (first("a") == 0) r += 16;
    if (first("b") != 0) r += 32;
    return r;
}
)c",
             63);
}

TEST_CASE("inline_string sim: a parameter in Y, and calls in a jump table's cases") {
  check_runs(R"c(#include <stdint.h>
uint8_t acc;
void add(const char *s [[c6502::inline_arg(text)]], uint8_t k) {
    while (*s) acc += (uint8_t)*s++ + k;
}
void pick(uint8_t v) {
    switch (v) {
    case 0: add("a", 1); break;
    case 1: add("bb", 2); break;
    case 2: add("ccc", 3); break;
    case 3: add("d", 4); break;
    case 4: add("ee", 5); break;
    case 5: add("f", 6); break;
    case 6: add("gg", 7); break;
    case 7: add("h", 8); break;
    }
}
int main(void) {
    for (uint8_t i = 0; i < 8; i++) pick(i);
    return acc;
}
)c",
             [] {
               int acc = 0;
               const char* strs[] = {"a", "bb", "ccc", "d", "ee", "f", "gg", "h"};
               for (int i = 0; i < 8; ++i) {
                 for (const char* p = strs[i]; *p; ++p) acc = (acc + *p + i + 1) & 0xFF;
               }
               return acc;
             }());
}

TEST_CASE("inline_string sim: a string passed on from a branch of an if and the last case") {
  check_runs(R"c(unsigned char out[4];
void say(const char *s [[c6502::inline_arg(text)]]) { out[0] = s[0]; }
void shout(const char *s [[c6502::inline_arg(text)]]) { out[1] = s[1]; }
void only(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    if (k) say(s);
}
void both(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    if (k) say(s); else shout(s);
}
void last(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    switch (k) {
    case 1:
        shout(s);
    }
}
int main(void) {
    only(0, "XY");
    only(1, "A");
    both(0, "BC");
    last(2, "DE");
    last(1, "FG");
    out[2] = 9;
    return out[0] + out[1] * 2 + out[2];
}
)c",
             'A' + 'G' * 2 + 9);
}

TEST_CASE("inline_string sim: a string passed on from under a case or default label") {
  check_runs(R"c(unsigned char out[4];
void say(const char *s [[c6502::inline_arg(text)]]) { out[0] = s[0]; }
void shout(const char *s [[c6502::inline_arg(text)]]) { out[1] = s[1]; }
void pick(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    switch (k) {
    case 1:
        say(s);
        return;
    default:
        shout(s);
        return;
    }
}
int main(void) {
    pick(1, "A");
    pick(2, "BC");
    out[2] = 9;
    return out[0] + out[1] * 2 + out[2];
}
)c",
             'A' + 'C' * 2 + 9);
}

TEST_CASE("inline_string sim: a routine at a fixed address reads the string after the JSR") {
  check_runs(R"c(extern unsigned char scratch [[c6502::address(0xF0)]][2];
[[c6502::zp_abi, c6502::address(0xD200)]]
unsigned char rom_sum(const char *s [[c6502::inline_arg(text)]]);
int main(void) {
    unsigned char a = rom_sum("AB");
    unsigned char b = rom_sum("");
    return a * 2 + b;
}
)c",
             (65 + 66) * 2, kRomSum);
}

TEST_CASE("inline_string sim: a static function -O chooses runs as it did") {
  std::string calls;
  int expected = 0;
  for (int k = 0; k < 20; ++k) {
    calls += "    show(\"M" + std::to_string(k % 10) + "\");\n";
    expected = (expected + 'M' + '0' + k % 10) & 0xFF;
  }
  check_runs("unsigned char acc;\n"
             "static void show(const char *s) { while (*s) acc += *s++; }\n"
             "int main(void) {\n" + calls + "    return acc;\n}\n",
             expected);
}

TEST_CASE("inline_string sim: calls through a shared stub keep their arguments and results") {
  const std::string src = R"c(#include <stdint.h>
#include <stdbool.h>
uint8_t out[16];
uint8_t n;
void put(uint8_t c) { out[n++] = c; }
[[c6502::return_bool_in_carry]] bool has_q(const char *s [[c6502::inline_arg(text)]]) {
    while (*s) if (*s++ == 'Q') return true;
    return false;
}
uint8_t first(const char *s [[c6502::inline_arg(text)]]) { return (uint8_t)s[0] - 'A'; }
uint8_t mix(uint8_t a, uint8_t b, const char *s [[c6502::inline_arg(text)]], uint8_t y) {
    put(a);
    put(b);
    put(y);
    return (uint8_t)(s[1] + a);
}
uint32_t total(const char *s [[c6502::inline_arg(text)]]) {
    uint32_t t = 0;
    while (*s) t = t * 7 + (uint8_t)*s++;
    return t;
}
bool tail_q(void) { put(1); return has_q("QUERY"); }
uint8_t tail_first(void) { put(2); return first("ABCDE"); }
int main(void) {
    int r = 0;
    if (has_q("QUERY")) r += 1;
    if (has_q("QUERY")) r += 2;
    if (tail_q()) r += 4;
    if (first("ABCDE") == 0) r += 8;
    if (first("ABCDE")) r += 100;
    if (tail_first() == 0) r += 16;
    uint8_t m = mix(3, 4, "HELLO", 5);
    m += mix(6, 7, "HELLO", 8);
    uint32_t t = total("LONGER");
    t += total("LONGER");
    int sum = 0;
    for (uint8_t i = 0; i < n; i++) sum = sum * 3 + out[i];
    return (sum & 0x0FFF) + r + m + (int)(t & 0xFF);
}
)c";
  // Each literal has at least 4 characters and is passed at two or three
  // calls, so each gets a stub.
  const std::string text = codegen(src, true);
  for (const char* stub : {"has_q@str0", "first@str0", "mix@str0", "total@str0"}) {
    CHECK_MESSAGE(contains(text, std::string(stub) + ":"), stub);
  }
  const int expected = [] {
    int sum = 0;
    for (const int b : {1, 2, 3, 4, 5, 6, 7, 8}) sum = sum * 3 + b;
    std::uint32_t t = 0;
    for (const char c : std::string("LONGER")) t = t * 7 + static_cast<std::uint8_t>(c);
    t += t;
    const int m = ('E' + 3 + 'E' + 6) & 0xFF;
    return (sum & 0x0FFF) + 31 + m + static_cast<int>(t & 0xFF);
  }();
  check_runs(src, expected);
}

TEST_CASE("inline_string sim: the link keeps one copy of the units' identical stubs") {
  const TempDir tmp;
  // a.c and b.c each make a stub of say("MISSED!"). c.c makes one of the
  // same name with other bytes, and d.c one that calls a `static say`
  // of its own with the same bytes.
  REQUIRE(compile_object("#include <stdint.h>\n"
                         "uint8_t out[64];\n"
                         "uint8_t n;\n"
                         "void say(const char *s [[c6502::inline_arg(text)]]) {\n"
                         "    while (*s) out[n++] = (uint8_t)*s++;\n"
                         "}\n"
                         "void fb(void);\n"
                         "void fc(void);\n"
                         "void fd(void);\n"
                         "int main(void) {\n"
                         "    say(\"MISSED!\");\n"
                         "    fb();\n"
                         "    say(\"MISSED!\");\n"
                         "    fc();\n"
                         "    fd();\n"
                         "    int sum = 0;\n"
                         "    for (uint8_t i = 0; i < n; i++) sum = (sum * 3 + out[i]) & 0x3FFF;\n"
                         "    return sum;\n"
                         "}\n",
                         tmp.file("a.o")) == 0);
  REQUIRE(compile_object("#include <stdint.h>\n"
                         "void say(const char *s [[c6502::inline_arg(text)]]);\n"
                         "extern uint8_t n;\n"
                         "void fb(void) { say(\"MISSED!\"); n++; say(\"MISSED!\"); }\n",
                         tmp.file("b.o")) == 0);
  REQUIRE(compile_object("#include <stdint.h>\n"
                         "void say(const char *s [[c6502::inline_arg(text)]]);\n"
                         "extern uint8_t n;\n"
                         "void fc(void) { say(\"HELLO!!\"); n++; say(\"HELLO!!\"); }\n",
                         tmp.file("c.o")) == 0);
  REQUIRE(compile_object("#include <stdint.h>\n"
                         "extern uint8_t out[64];\n"
                         "extern uint8_t n;\n"
                         "static void say(const char *s [[c6502::inline_arg(text)]]) {\n"
                         "    while (*s) out[n++] = (uint8_t)(*s++ + 1);\n"
                         "}\n"
                         "void fd(void) { say(\"MISSED!\"); n++; say(\"MISSED!\"); }\n",
                         tmp.file("d.o")) == 0);
  const std::string exe = tmp.file("prog");
  const auto linked = link({tmp.file("a.o"), tmp.file("b.o"), tmp.file("c.o"), tmp.file("d.o")}, exe);
  REQUIRE_MESSAGE(linked.status == 0, linked.err());
  int stubs = 0;
  for (const auto& [name, addr] : symbols(exe)) {
    if (contains(name, "@str")) stubs += 1;
  }
  // The link drops b.c's stub for a.c's identical one, and keeps c.c's
  // and d.c's.
  CHECK(stubs == 3);
  const int expected = [] {
    std::vector<int> out;
    const std::string missed = "MISSED!";
    const std::string hello = "HELLO!!";
    const auto say = [&](const std::string& s, int add) {
      for (const char c : s) out.push_back(c + add);
    };
    say(missed, 0);
    say(missed, 0);
    out.push_back(0);  // the n++ in fb skips a byte, which stays 0
    say(missed, 0);
    say(missed, 0);
    say(hello, 0);
    out.push_back(0);
    say(hello, 0);
    say(missed, 1);
    out.push_back(0);
    say(missed, 1);
    int sum = 0;
    for (const int b : out) sum = (sum * 3 + b) & 0x3FFF;
    return sum;
  }();
  CHECK(build_linked_sim(exe).run().return_int() == expected);
}

TEST_CASE("inline_string sim: self_contained with a string over a page and parameters in A, X, and Y") {
  // The 300-byte string crosses a page wherever the code lands, so the
  // walk carries into the pointer's high byte and the return address
  // the function pushes is in another page than the one it pulled.
  std::string long_text;
  for (int k = 0; k < 30; ++k) long_text += "ABCDEFGHIJ";
  const std::string src = "#include <stdint.h>\n"
                          "uint16_t acc;\n"
                          "uint8_t walk(uint8_t a, uint8_t x, const char *t [[c6502::inline_arg(text, self_contained)]],\n"
                          "             uint8_t y) {\n"
                          "    uint8_t n = 0;\n"
                          "    for (; *t; ++t) { acc = acc * 3 + (uint8_t)*t; n++; }\n"
                          "    acc += a * 5 + x * 7 + y * 11;\n"
                          "    return n;\n"
                          "}\n"
                          "int main(void) {\n"
                          "    uint8_t n1 = walk(1, 2, \"" + long_text + "\", 3);\n"
                          "    uint8_t n2 = walk(4, 5, \"\", 6);\n"
                          "    uint8_t n3 = walk(7, 8, \"xyz\", 9);\n"
                          "    return (int)((acc ^ n1 ^ (uint16_t)(n2 << 8) ^ (uint16_t)(n3 << 4)) & 0x7FFF);\n"
                          "}\n";
  const std::int64_t expected = [&] {
    std::uint16_t acc = 0;
    const auto walk = [&](int a, int x, const std::string& t, int y) {
      std::uint8_t n = 0;
      for (const char c : t) {
        acc = static_cast<std::uint16_t>(acc * 3 + static_cast<std::uint8_t>(c));
        ++n;
      }
      acc = static_cast<std::uint16_t>(acc + a * 5 + x * 7 + y * 11);
      return n;
    };
    const std::uint8_t n1 = walk(1, 2, long_text, 3);
    const std::uint8_t n2 = walk(4, 5, "", 6);
    const std::uint8_t n3 = walk(7, 8, "xyz", 9);
    return static_cast<std::int64_t>(
        (acc ^ n1 ^ static_cast<std::uint16_t>(n2 << 8) ^ static_cast<std::uint16_t>(n3 << 4)) & 0x7FFF);
  }();
  check_runs(src, expected);
}

TEST_CASE("inline_string sim: self_contained results in the carry, in A and X, and as N and Z, beside the helper form") {
  check_runs(R"c(#include <stdint.h>
#include <stdbool.h>
uint8_t out[16];
uint8_t n;
[[c6502::return_bool_in_carry]] bool has_q(const char *s [[c6502::inline_arg(text, self_contained)]]) {
    bool q = false;
    for (; *s; ++s) if (*s == 'Q') q = true;
    return q;
}
uint16_t total(const char *s [[c6502::inline_arg(text, self_contained)]]) {
    uint16_t t = 0;
    while (*s) { t = t * 10 + (uint8_t)(*s - '0'); ++s; }
    return t;
}
uint8_t len(const char *s [[c6502::inline_arg(text, self_contained)]]) {
    uint8_t k = 0;
    while (s[0] != 0) { ++k; ++s; }
    return k;
}
void say(const char *s [[c6502::inline_arg(text)]]) {
    while (*s) out[n++] = (uint8_t)*s++;
}
void both(const char *s [[c6502::inline_arg(text, self_contained)]]) {
    for (; *s; ++s) { say("<"); out[n++] = (uint8_t)*s; }
}
int main(void) {
    int r = 0;
    if (has_q("ABQ")) r += 1;
    if (has_q("AB")) r += 2;
    r += total("1234");
    if (len("hello") == 5) r += 100;
    if (len("")) r += 1000;
    both("xy");
    say("!");
    for (uint8_t i = 0; i < n; i++) r = r * 3 + out[i];
    return r;
}
)c",
             [] {
               std::int16_t r = 1 + 1234 + 100;
               for (const int b : {'<', 'x', '<', 'y', '!'}) {
                 r = static_cast<std::int16_t>(r * 3 + b);
               }
               return r;
             }());
}

TEST_CASE("inline_string sim: the self-contained form with a jump table inside and outside, and a shared stub") {
  check_runs(R"c(#include <stdint.h>
uint8_t acc;
void add(const char *s [[c6502::inline_arg(text, self_contained)]], uint8_t k) {
    for (; *s; ++s) {
        switch (*s) {
        case 'a': acc += 1; break;
        case 'b': acc += 2; break;
        case 'c': acc += 3; break;
        case 'd': acc += 4; break;
        case 'e': acc += 5; break;
        case 'f': acc += 6; break;
        default: acc += k; break;
        }
    }
}
void pick(uint8_t v) {
    switch (v) {
    case 0: add("ab", 1); break;
    case 1: add("cxd", 2); break;
    case 2: add("MISSED", 3); break;
    case 3: add("e", 4); break;
    case 4: add("MISSED", 3); break;
    case 5: add("f", 6); break;
    case 6: add("", 7); break;
    case 7: add("MISSED", 3); break;
    }
}
int main(void) {
    for (uint8_t i = 0; i < 8; i++) pick(i);
    add("MISSED", 3);
    return acc;
}
)c",
             [] {
               int acc = 0;
               const auto add = [&](const std::string& s, int k) {
                 for (const char c : s) {
                   acc += c >= 'a' && c <= 'f' ? c - 'a' + 1 : k;
                 }
                 acc &= 0xFF;
               };
               add("ab", 1);
               add("cxd", 2);
               add("MISSED", 3);
               add("e", 4);
               add("MISSED", 3);
               add("f", 6);
               add("", 7);
               add("MISSED", 3);
               add("MISSED", 3);
               return acc;
             }());
}

TEST_CASE("inline_string sim: the self-contained form saves the second read of each string") {
  // `say` takes the self-contained form with `self_contained`, and the
  // helper form without it, since `other` steps past its NUL and links
  // the helpers in. In the helper form each of the ten calls of `say`
  // runs `inline_str_arg` (37 cycles) and `inline_str_ret` (60, and 12
  // for each of the 5 bytes before the NUL) in place of the pulls and
  // the increment (16) and the pushes (12). The self-contained loop
  // steps the pointer with `INC` and reloads Y, where the helper form's
  // loop steps Y, which costs about 5 cycles more for each byte, so each
  // call saves about 104 cycles.
  const auto source = [](const std::string& attr) {
    return "unsigned char out[64];\nunsigned char n;\n"
           "void say(const char *s [[" + attr + "]]) { for (; *s; ++s) out[n++] = *s; }\n"
           "void other(const char *s [[c6502::inline_arg(text)]]) {\n"
           "    for (unsigned char c; (c = *s++) != 0;) out[n++] = c;\n"
           "}\n"
           "int main(void) {\n"
           "    for (unsigned char i = 0; i < 10; i++) { say(\"HELLO\"); n -= 5; }\n"
           "    other(\"x\");\n"
           "    return n * 256 + out[4];\n"
           "}\n";
  };
  sim::Simulation helper = build_sim(source("c6502::inline_arg(text)"), true);
  sim::Simulation own = build_sim(source("c6502::inline_arg(text, self_contained)"), true);
  CHECK(helper.run().return_int_signed() == 1 * 256 + 'O');
  CHECK(own.run().return_int_signed() == 1 * 256 + 'O');
  const std::int64_t saved = static_cast<std::int64_t>(helper.cpu.cycles) -
                             static_cast<std::int64_t>(own.cpu.cycles);
  INFO("helper form " << helper.cpu.cycles << " cycles, self-contained " << own.cpu.cycles);
  CHECK(saved >= 10 * 100);
}

TEST_CASE("inline_string sim: a static function -O chooses in the self-contained form") {
  check_runs(R"c(#include <stdint.h>
uint8_t out[16];
uint8_t n;
static void show(const char *s) { while (*s) { out[n++] = (uint8_t)*s; ++s; } }
int main(void) {
    show("AB");
    show("");
    show("C");
    show("DE");
    int r = 0;
    for (uint8_t i = 0; i < n; i++) r = r * 3 + out[i];
    return r;
}
)c",
             [] {
               std::int16_t r = 0;
               for (const int b : {'A', 'B', 'C', 'D', 'E'}) {
                 r = static_cast<std::int16_t>(r * 3 + b);
               }
               return r;
             }());
}

TEST_CASE("inline_string sim: units that disagree on the attribute don't link") {
  const TempDir tmp;
  REQUIRE(compile_object("void say(const char *s [[c6502::inline_arg(text)]]) { (void)*s; }\n",
                         tmp.file("a.o")) == 0);
  REQUIRE(compile_object("void say(const char *s);\n"
                         "const char *m = \"X\";\n"
                         "int main(void) { say(m); return 0; }\n",
                         tmp.file("b.o")) == 0);
  const auto o = compile_main({"c6502", tmp.file("a.o"), tmp.file("b.o"), "-o", tmp.file("prog")});
  CHECK(o.status != 0);
  CHECK_MESSAGE(contains(o.err(), "takes an `[[c6502::inline_arg(text)]]` parameter in one unit"), o.err());
}

}  // namespace c6502::suite
