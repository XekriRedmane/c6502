// A slot that holds a byte read through a zero-page pointer is read
// through the pointer again when nothing in between can change the byte
// (src/passes/asm_remat.h).
#include <cstdint>
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "pass_case.h"
#include "sim_case.h"

using c6502::testing::check_pass_case;

namespace {

constexpr const char* kArgs =
    "{\"args\": [], \"kwargs\": {\"zp_slot_symbols\": {\"dict\": [[\"__local_f__0\", 128], "
    "[\"__local_f__1\", 129], [\"__local_f__p\", 64]]}}}";
constexpr const char* kContext =
    "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}";

// The masked merge `s ^ ((c ^ s) & m)`, with `s` read through the
// pointer at $40 and `c` in X. `between` runs between the second and
// the third read of `s`.
std::string merge(const std::string& between) {
  return "Program([\n"
         "  Function(\"f\" true [] [\n"
         "    Mov(IndirectZpY(64) Reg(A) false)\n"
         "    Mov(Reg(A) Data(\"__local_f__1\" 0) false)\n"
         "    Mov(Reg(X) Reg(A) false)\n"
         "    Xor(Reg(A) Data(\"__local_f__1\" 0) Reg(A))\n"
         "    Mov(Data(\"x\" 0) Reg(X) false)\n"
         "    And(IndexedData(\"mask\" 0 X) Reg(A))\n"
         "    Mov(Reg(A) Data(\"__local_f__0\" 0) false)\n" +
         between +
         "    Mov(Data(\"__local_f__1\" 0) Reg(A) false)\n"
         "    Xor(Reg(A) Data(\"__local_f__0\" 0) Reg(A))\n"
         "    Mov(Reg(A) IndirectZpY(64) false)\n"
         "    Return(false false false)\n"
         "  ])\n"
         "])\n";
}

}  // namespace

TEST_CASE("remat: a byte read through a pointer is read again in place of its slot") {
  check_pass_case("remat", kArgs, kContext, merge(""),
                  "Program([\n"
                  "  Function(\"f\" true [] [\n"
                  "    Mov(IndirectZpY(64) Reg(A) false)\n"
                  "    Mov(Reg(X) Reg(A) false)\n"
                  "    Xor(Reg(A) IndirectZpY(64) Reg(A))\n"
                  "    Mov(Data(\"x\" 0) Reg(X) false)\n"
                  "    And(IndexedData(\"mask\" 0 X) Reg(A))\n"
                  "    Mov(Reg(A) Data(\"__local_f__0\" 0) false)\n"
                  "    Mov(IndirectZpY(64) Reg(A) false)\n"
                  "    Xor(Reg(A) Data(\"__local_f__0\" 0) Reg(A))\n"
                  "    Mov(Reg(A) IndirectZpY(64) false)\n"
                  "    Return(false false false)\n"
                  "  ])\n"
                  "])\n");
}

TEST_CASE("remat: a byte read through a pointer stays in its slot across what may change it") {
  // A store to memory other than a slot may reach the byte, including a
  // `ZP` cell at $90 that the pointer may point at, a store to the slot
  // at $40 changes the pointer, and a write of Y moves it, as
  // does the `LDY #3` that reads a frame byte. The store to the slot then
  // stays for the read after it, and so does the `EOR` of the slot before
  // it, which costs the same as an `EOR` through the pointer.
  for (const std::string between :
       {"    Mov(Reg(A) Data(\"g\" 0) false)\n",
        "    Mov(Reg(A) ZP(144 0) false)\n",
        "    Mov(Reg(A) Data(\"__local_f__p\" 0) false)\n",
        "    Inc(Reg(Y))\n",
        "    Or(Frame(3) Reg(A))\n",
        "    Mov(Reg(A) IndirectZpY(66) false)\n"}) {
    INFO(between);
    check_pass_case("remat", kArgs, kContext, merge(between), merge(between));
  }
}

namespace c6502::suite {

TEST_CASE("remat sim: the masked merge reads its byte through the pointer twice") {
  const char* src = R"c(
#include <stdint.h>
uint8_t mask_tbl[8] = {1, 2, 4, 8, 16, 32, 64, 128};
uint8_t odd_c = 0x55, even_c = 0xAA;
uint8_t buf[16];
uint8_t *ptr;
void plot_dot(uint8_t x, uint8_t col) {
    uint8_t color = (col & 1) ? odd_c : even_c;
    uint8_t s = ptr[col];
    ptr[col] = s ^ ((color ^ s) & mask_tbl[x]);
}
int main(void) {
    ptr = buf;
    for (uint8_t i = 0; i < 16; i++) buf[i] = (uint8_t)(i * 37);
    plot_dot(0, 3);
    plot_dot(5, 4);
    plot_dot(7, 3);
    plot_dot(2, 9);
    uint16_t sum = 0;
    for (uint8_t i = 0; i < 16; i++) sum = (uint16_t)(sum * 3 + buf[i]);
    return sum & 0x7FFF;
}
)c";
  std::uint8_t buf[16];
  for (int i = 0; i < 16; ++i) buf[i] = static_cast<std::uint8_t>(i * 37);
  const auto plot = [&](int x, int col) {
    const std::uint8_t color = (col & 1) ? 0x55 : 0xAA;
    const std::uint8_t s = buf[col];
    buf[col] = static_cast<std::uint8_t>(s ^ ((color ^ s) & (1 << x)));
  };
  plot(0, 3);
  plot(5, 4);
  plot(7, 3);
  plot(2, 9);
  std::uint16_t sum = 0;
  for (const std::uint8_t b : buf) sum = static_cast<std::uint16_t>(sum * 3 + b);
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == (sum & 0x7FFF));
  }
}

TEST_CASE("remat sim: a byte read through a pointer before a store through another is kept") {
  // `q` points at the byte `s` came from, so `s` has to be the value
  // read before the store.
  const char* src = R"c(
#include <stdint.h>
uint8_t buf[4] = {10, 20, 30, 40};
uint8_t *ptr;
uint8_t *q;
void f(uint8_t col) {
    uint8_t s = ptr[col];
    *q = 0;
    ptr[col] = (uint8_t)(s ^ (s >> 1));
}
int main(void) {
    ptr = buf;
    q = buf + 2;
    f(2);
    return buf[2];
}
)c";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == (30 ^ 15));
  }
}

TEST_CASE("remat sim: a byte in zero page written between two reads through a pointer") {
  // Each pointer points at a zero-page byte that the code then writes
  // directly, a user object with `[[c6502::zeropage]]` in `f` and `g`,
  // and a local whose address escapes in `h`, so the second read has to
  // see the new value. Each returns 0x33 ^ ((0x5A ^ 0x33) & 0x0F).
  const char* src = R"c(
#include <stdint.h>
uint8_t z [[c6502::zeropage]];
uint8_t pair [[c6502::zeropage]][2];
uint8_t m = 0x0F;
uint8_t *p;
uint8_t *gp;
uint8_t f(uint8_t c) {
    uint8_t s = *p;
    z = c;
    return s ^ ((*p ^ s) & m);
}
uint8_t g(uint8_t *q, uint8_t c) {
    uint8_t s = *q;
    *q = c;
    return s ^ ((*q ^ s) & m);
}
void take(uint8_t *q) { gp = q; }
uint8_t h(uint8_t c) {
    uint8_t local = 0x33;
    take(&local);
    uint8_t s = *gp;
    local = c;
    return s ^ ((*gp ^ s) & m);
}
int main(void) {
    z = 0x33;
    p = &z;
    pair[0] = 0x33;
    return f(0x5A) == 0x3A && g(pair, 0x5A) == 0x3A && h(0x5A) == 0x3A;
}
)c";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 1);
  }
}

}  // namespace c6502::suite
