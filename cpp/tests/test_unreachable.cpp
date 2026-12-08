// C23's `unreachable()` (include/stddef.h), and the ranges that the
// tests guarding it give the paths past them.
#include <string>
#include <string_view>

#include "compile_case.h"
#include "doctest.h"
#include "sim/runtime.h"
#include "sim_case.h"
#include "tac_sim.h"

namespace c6502::suite {

namespace {

std::string function_text(const std::string& asm_text, std::string_view name) {
  std::string out;
  for (const std::string& line : function_body(asm_text, name)) {
    out += line + "\n";
  }
  return out;
}

// Each attribute is under 100, as in Ultima I's character creation, so
// the bonuses add and subtract the low byte alone. `main` checks every
// sum and difference, and that the high bytes stay zero.
const std::string kStats = R"(
struct player { unsigned char race; unsigned int stats[7]; } player;
void bonus(unsigned char race) {
    switch (race) {
    case 1:
        if (player.stats[4] > 99) __c6502_unreachable();
        player.stats[4] += 5;
        break;
    case 2:
        if (player.stats[2] > 99) __c6502_unreachable();
        player.stats[2] += 10;
        break;
    default:
        if (player.stats[1] < 10 || player.stats[1] > 99) __c6502_unreachable();
        player.stats[1] -= 5;
        break;
    }
}
int main(void) {
    for (int i = 0; i < 7; i++) player.stats[i] = 90 + i;
    bonus(1);
    bonus(2);
    bonus(3);
    int out = 0;
    if (player.stats[4] != 99) out |= 1;
    if (player.stats[2] != 102) out |= 2;
    if (player.stats[1] != 86) out |= 4;
    return out;
}
)";

}  // namespace

TEST_CASE("unreachable: the guarded adds are byte adds that store one byte") {
  const std::string text = function_text(codegen(kStats, Pipeline::kOptimized), "bonus");
  // No test of the guards is left, no carry goes into a high byte, and
  // no high byte is written, since each is zero already.
  CHECK_FALSE(contains(text, "#$64"));
  CHECK_FALSE(contains(text, "ADC   #$00"));
  CHECK_FALSE(contains(text, "SBC   #$00"));
  CHECK_FALSE(contains(text, "player+10"));
  CHECK_FALSE(contains(text, "player+6"));
  CHECK_FALSE(contains(text, "player+4"));
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    sim::Simulation s = build_sim(kStats, pipeline);
    const sim::SimResult r = s.run(200000);
    REQUIRE_FALSE(r.timed_out);
    CHECK(r.return_int() == 0);
  }
}

TEST_CASE("unreachable: a high byte is written when a store comes between") {
  // kept_high_store counts the store through `other` as a possible
  // write to `player`, so the add's high byte is written, though the add
  // is still one byte's add.
  const std::string text = function_text(codegen(R"(
struct player { unsigned char race; unsigned int stats[7]; } player;
unsigned char *other;
void bump(void) {
    if (player.stats[4] > 99) __c6502_unreachable();
    *other = 1;
    player.stats[4] += 5;
}
)",
                                                 Pipeline::kOptimized),
                                         "bump");
  CHECK(contains(text, "player+10"));
}

TEST_CASE("unreachable: a high byte is written when a copy to the variable comes between") {
  // The load and the store through `p` name the scalar `x`, which the
  // `Copy` of 300 writes between them, so the store of 5 writes both
  // bytes.
  const std::string source = R"(
unsigned int x;
unsigned int sink;
int main(void) {
    unsigned int *p = &x;
    x = 7;
    unsigned int v = *p;
    if (v > 255)
        return 9;
    x = 300;
    sink = x;
    *p = 5;
    return (int)x;
}
)";
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    sim::Simulation s = build_sim(source, pipeline);
    const sim::SimResult r = s.run(200000);
    REQUIRE_FALSE(r.timed_out);
    CHECK(r.return_int() == 5);
  }
}

TEST_CASE("unreachable: a path that reaches it has no code") {
  const std::string source = R"(
int pick(int x) {
    if (x)
        return 3;
    __c6502_unreachable();
}
int main(void) { return pick(1) + pick(2); }
)";
  CHECK_FALSE(contains(function_text(codegen(source, Pipeline::kOptimized), "pick"), "BEQ"));
  CHECK_FALSE(contains(function_text(codegen(source, Pipeline::kOptimized), "pick"), "BNE"));
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    sim::Simulation s = build_sim(source, pipeline);
    const sim::SimResult r = s.run(200000);
    REQUIRE_FALSE(r.timed_out);
    CHECK(r.return_int() == 6);
  }
}

TEST_CASE("unreachable: the TAC interpreter stops where a program reaches it") {
  const Tac t = tac_program(R"(
int main(void) {
    __c6502_unreachable();
    return 1;
}
)");
  tac_sim::Simulator sim(t.program, t.symbols, &t.types);
  try {
    sim.call("main", {});
    FAIL("main returned");
  } catch (const tac_sim::SimError& e) {
    CHECK(e.python_type() == "TacSimError");
    CHECK(contains(e.what(), "unreachable()"));
  }
}

TEST_CASE("unreachable: <stddef.h> defines it as the builtin") {
  const std::string text = read_repo_file("include/stddef.h");
  CHECK(contains(text, "#define unreachable() __c6502_unreachable()"));
}

}  // namespace c6502::suite
