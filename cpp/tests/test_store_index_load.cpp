#include <string>

#include "asm_text.h"
#include "compile_case.h"
#include "doctest.h"
#include "passes/store_index_load.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;

std::string run(const std::string& instrs) {
  return instructions(passes::apply_store_index_load(program(instrs)));
}

void check_kept(const std::string& instrs) { CHECK(run(instrs) == expect(instrs)); }

const std::string kSta = R"(Mov(Reg(A) Data("__local_f__1" 0) false) )";
const std::string kRest = R"(Mov(IndexedData("HP" 0 X) Reg(A) false) Return(true false false false) )";

TEST_CASE("store_index_load turns a load of the byte just stored into a transfer") {
  SUBCASE("into X") {
    CHECK(run(kSta + R"(Mov(Data("__local_f__1" 0) Reg(X) false) )" + kRest) ==
          expect(kSta + "Mov(Reg(A) Reg(X) false) " + kRest));
  }
  SUBCASE("into Y, from zero page") {
    CHECK(run("Mov(Reg(A) ZP(128 0) false) Mov(ZP(128 0) Reg(Y) false) Return(true false false false)") ==
          expect("Mov(Reg(A) ZP(128 0) false) Mov(Reg(A) Reg(Y) false) Return(true false false false)"));
  }
  SUBCASE("from an element indexed by the register loaded") {
    const std::string sta = R"(Mov(Reg(A) IndexedData("t" 0 X) false) )";
    CHECK(run(sta + R"(Mov(IndexedData("t" 0 X) Reg(X) false) )" + kRest) ==
          expect(sta + "Mov(Reg(A) Reg(X) false) " + kRest));
  }
}

TEST_CASE("store_index_load leaves the load alone when it has to") {
  SUBCASE("another byte") {
    check_kept(kSta + R"(Mov(Data("__local_f__1" 1) Reg(X) false) )" + kRest);
  }
  SUBCASE("a volatile store") {
    check_kept(R"(Mov(Reg(A) Data("io" 0) true) Mov(Data("io" 0) Reg(X) false) )" + kRest);
  }
  SUBCASE("a volatile load") {
    check_kept(R"(Mov(Reg(A) Data("io" 0) false) Mov(Data("io" 0) Reg(X) true) )" + kRest);
  }
  SUBCASE("a label between them") {
    check_kept(kSta + R"(Label(".l") Mov(Data("__local_f__1" 0) Reg(X) false) )" + kRest);
  }
  SUBCASE("a store of X") {
    check_kept(R"(Mov(Reg(X) Data("m" 0) false) Mov(Data("m" 0) Reg(Y) false) )" + kRest);
  }
}

// `mon_hit` in examples/ultima1/out_combat.c indexes a table by the byte
// it has just stored, and reads the byte again after a call.
TEST_CASE("store_index_load: a table indexed by a byte that's read again runs as before") {
  const std::string src = R"c(
        #include <stdint.h>
        const uint8_t TIER[4] = {2, 0, 3, 1};
        const uint8_t HP[4] = {10, 20, 30, 40};
        volatile uint8_t idx = 2;
        uint8_t out;
        uint8_t r(void) { return 5; }
        void f(void) {
            uint8_t t = TIER[idx];
            uint8_t h = HP[t] >> 1;
            if (h >= 2) h += r();
            out += h;
            out += TIER[t];
        }
        int main(void) { f(); return out; }
        )c";
  const std::string text = codegen(src, true);
  CHECK_FALSE(search("STA\\s+(\\S+)\\n\\s+LDX\\s+\\1\\n", text));
  for (const Pipeline pipeline : {Pipeline::kUnoptimized, Pipeline::kOptimized}) {
    auto s = build_sim(src, pipeline);
    const auto r = s.run(200'000);
    CHECK_FALSE(r.timed_out);
    // TIER[2] is 3, HP[3] >> 1 is 20, plus 5, plus TIER[3].
    CHECK(r.return_int() == 20 + 5 + 1);
  }
}

}  // namespace
}  // namespace c6502::suite
