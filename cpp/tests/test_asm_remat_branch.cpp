// A read of a slot after a branch out of the block reads the slot's
// source again, as a read before the branch does
// (src/passes/asm_remat.h).
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "pass_case.h"
#include "sim_case.h"

using c6502::testing::check_pass_case;

namespace {

constexpr const char* kArgs =
    "{\"args\": [], \"kwargs\": {\"zp_slot_symbols\": {\"dict\": [[\"__local_f__1\", 129]]}}}";
constexpr const char* kContext =
    "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}";

// `cls != 2` on 16 bits, with the low byte parked in a slot while the
// high byte is tested. `skipped` runs where the high byte isn't 0.
std::string compare16(const std::string& skipped) {
  return "Program([\n"
         "  Function(\"f\" false [] [\n"
         "    Mov(Data(\"cls\" 0) Reg(A) false)\n"
         "    Mov(Reg(A) Data(\"__local_f__1\" 0) false)\n"
         "    Mov(Data(\"cls\" 1) Reg(A) false)\n"
         "    Branch(NE \".skip\")\n"
         "    Mov(Data(\"__local_f__1\" 0) Reg(A) false)\n"
         "    Compare(Reg(A) Imm(2))\n"
         "    Branch(EQ \".end\")\n"
         "    Label(\".skip\")\n" +
         skipped +
         "    Mov(Imm(1) Data(\"r\" 0) false)\n"
         "    Label(\".end\")\n"
         "    Return(false false false false)\n"
         "  ])\n"
         "])\n";
}

}  // namespace

TEST_CASE("remat: a slot read after a branch reads its source, and its store goes") {
  check_pass_case("remat", kArgs, kContext, compare16(""),
                  "Program([\n"
                  "  Function(\"f\" false [] [\n"
                  "    Mov(Data(\"cls\" 0) Reg(A) false)\n"
                  "    Mov(Data(\"cls\" 1) Reg(A) false)\n"
                  "    Branch(NE \".skip\")\n"
                  "    Mov(Data(\"cls\" 0) Reg(A) false)\n"
                  "    Compare(Reg(A) Imm(2))\n"
                  "    Branch(EQ \".end\")\n"
                  "    Label(\".skip\")\n"
                  "    Mov(Imm(1) Data(\"r\" 0) false)\n"
                  "    Label(\".end\")\n"
                  "    Return(false false false false)\n"
                  "  ])\n"
                  "])\n");
}

TEST_CASE("remat: a slot read on the way a branch goes keeps its store and its reads") {
  // The slot is in zero page and `cls` isn't, so reading `cls` in the
  // slot's place costs a byte more, which pays off only when the store
  // goes.
  const std::string read = compare16("    Mov(Data(\"__local_f__1\" 0) Reg(X) false)\n");
  check_pass_case("remat", kArgs, kContext, read, read);
}

namespace c6502::suite {

TEST_CASE("remat sim: a 16-bit compare with a constant after a branch on its high byte") {
  const char* src = R"c(
#include <stdint.h>
struct player { uint8_t hp; uint16_t cls; } p;
uint8_t calls;
static uint8_t roll(void) { return (uint8_t)(++calls * 3); }
uint8_t fails(void) {
    if (p.cls != 2 && roll() >= 6) return 1;
    return 0;
}
int main(void) {
    static const uint16_t classes[] = {2, 0x102, 5, 2, 0x200, 1};
    uint8_t bits = 0;
    for (uint8_t i = 0; i < 6; i++) {
        p.cls = classes[i];
        bits = (uint8_t)(bits << 1 | fails());
    }
    return bits | calls << 8;
}
)c";
  // Each class but 2 rolls once, giving 3, 6, 9, and 12, so the classes
  // 5, 0x200, and 1 fail.
  const int expected = 0b001011 | 4 << 8;
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == expected);
  }
}

}  // namespace c6502::suite
