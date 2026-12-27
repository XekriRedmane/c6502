// `__c6502_reset_stack()` (docs/builtins.md, "Restarting at a function").
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>

#include "compile_case.h"
#include "doctest.h"
#include "sim/runtime.h"
#include "sim_case.h"
#include "tac_sim.h"

namespace c6502::suite {

namespace {

// `dig` recurses, so it keeps a frame on the soft stack in both
// pipelines, and `again` restarts from five calls down on each of its
// first two laps. The hardware stack then holds six return addresses
// and the soft stack six frames, which only the reset takes away.
const std::string kNested = R"(
unsigned char laps;
[[noreturn]] void again(void);

unsigned char dig(unsigned char n) {
    unsigned char here[3];
    if (n == 0)
        again();
    here[0] = n;
    return dig(n - 1) + here[0];
}

[[noreturn]] void again(void) {
    __c6502_reset_stack();
    laps++;
    if (laps < 3)
        dig(5);
    for (;;) {
    }
}

int main(void) {
    dig(5);
    return 0;
}
)";

Error error_of(Stage stage, const std::string& body) { return compile_error(stage, body); }

std::string function_text(const std::string& asm_text, std::string_view name) {
  std::string out;
  for (const std::string& line : function_body(asm_text, name)) {
    out += line + "\n";
  }
  return out;
}

}  // namespace

TEST_CASE("reset_stack: a restart from nested calls leaves both stacks where they started") {
  // `once` enters `again` once from `main`, with nothing below it on
  // either stack, and gives the stacks that the restarts of `kNested`
  // have to match. Without -O, `again` keeps its own frame on the soft
  // stack, so SSP is below `kSspInit` in its loop.
  std::string once = kNested;
  once.replace(once.find("unsigned char laps;"), 19, "unsigned char laps = 2;");
  once.replace(once.find("    dig(5);\n    return 0;"), 11, "    again();");
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    const auto stacks = [&](const std::string& source) {
      sim::Simulation s = build_sim(source, pipeline);
      const std::int64_t ssp = s.symbol("SSP");
      const sim::SimResult r = s.run(200000, sim::AtLimit::kReturn);
      REQUIRE(r.timed_out);
      CHECK(r.memory[s.symbol("laps")] == 3);
      return std::pair<int, int>(r.sp, r.memory[ssp] | r.memory[ssp + 1] << 8);
    };
    const auto [sp, ssp] = stacks(kNested);
    const auto [sp_once, ssp_once] = stacks(once);
    CHECK(sp == 0xFF);
    CHECK(sp_once == 0xFF);
    CHECK(ssp == ssp_once);
    if (optimized(pipeline)) {
      CHECK(ssp == sim::kSspInit);
    }
  }
}

TEST_CASE("reset_stack: the reset is first in the function, and sets SSP when the soft stack is used") {
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    const std::string text = function_text(codegen(kNested, pipeline), "again");
    CHECK(text.starts_with(
        "LDX #$FF\nTXS\nLDA #<__ssp_init\nSTA SSP\nLDA #>__ssp_init\nSTA SSP+1\n"));
  }
  // With -O, a program whose functions all use zp_abi never moves SSP,
  // and its calls of the function are jumps.
  const std::string zp = codegen(R"(
unsigned char laps;
[[noreturn]] void again(void) {
    __c6502_reset_stack();
    laps++;
    for (;;) {
    }
}
void deeper(unsigned char n) {
    if (n == 0)
        again();
    laps += n;
}
int main(void) {
    deeper(laps);
    return 0;
}
)",
                                 Pipeline::kOptimized);
  const std::string again = function_text(zp, "again");
  CHECK(again.starts_with("LDX #$FF\nTXS\n"));
  CHECK_FALSE(contains(again, "SSP"));
  CHECK(contains(function_text(zp, "deeper"), "JMP again\n"));
}

TEST_CASE("reset_stack: an aligned area counts as a use of the soft stack") {
  // Neither function has a frame with -O. The leaf only reads SSP, which
  // has to be set for it, and `again` allocates its area after the reset,
  // so each lap finds SSP and the area where the first one did.
  const std::string leaf = R"(
unsigned char get(unsigned char i) {
    alignas(8) unsigned char a[8];
    for (unsigned char k = 0; k < 8; k++)
        a[k] = k ^ i;
    return a[i & 7];
}
)";
  CHECK(contains(codegen(leaf, Pipeline::kOptimized), "\n; soft_stack\n"));
  const std::string laps = R"(
unsigned char laps, faults;
unsigned char *volatile area;
void bump(unsigned char *p) { p[1] += laps; }
[[noreturn]] void again(void) {
    __c6502_reset_stack();
    alignas(64) unsigned char a[3] = {laps, 1};
    if (laps != 0 && area != a)
        faults++;
    if ((unsigned)a & 63)
        faults++;
    area = a;
    bump(a);
    if (a[0] != laps || a[1] != laps + 1)
        faults++;
    if (++laps < 5)
        again();
    for (;;) {
    }
}
int main(void) {
    again();
}
)";
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    CHECK(function_text(codegen(laps, pipeline), "again")
              .starts_with("LDX #$FF\nTXS\nLDA #<__ssp_init\nSTA SSP\nLDA #>__ssp_init\nSTA SSP+1\n"));
    sim::Simulation s = build_sim(laps, pipeline);
    const sim::SimResult r = s.run(200000, sim::AtLimit::kReturn);
    REQUIRE(r.timed_out);
    CHECK(r.memory[s.symbol("laps")] == 5);
    CHECK(r.memory[s.symbol("faults")] == 0);
  }
}

TEST_CASE("reset_stack: a reset that leaves SSP alone doesn't link with a unit that moves SSP") {
  const TempDir tmp;
  const std::string reset = tmp.file("reset.o");
  const std::string zp = tmp.file("zp.o");
  const std::string soft = tmp.file("soft.o");
  REQUIRE(compile_object(R"(
unsigned char laps;
void work(void);
[[noreturn]] void again(void) {
    __c6502_reset_stack();
    laps++;
    work();
    for (;;) {
    }
}
int main(void) {
    again();
}
)",
                         reset) == 0);
  REQUIRE(compile_object("extern unsigned char laps;\nvoid work(void) { laps += 2; }\n", zp) == 0);
  // The 70 bytes of `first`'s argument don't fit zp_abi's 64, so they
  // go on the soft stack.
  REQUIRE(compile_object(R"(
extern unsigned char laps;
struct big {
    unsigned char b[70];
};
struct big table;
unsigned char first(struct big x) {
    return x.b[0];
}
void work(void) {
    laps += first(table);
}
)",
                         soft) == 0);
  const auto good = link({reset, zp}, tmp.file("good"));
  CHECK_MESSAGE(good.status == 0, good.err());
  const auto bad = link({reset, soft}, tmp.file("bad"));
  CHECK(bad.status == 1);
  CHECK(contains(bad.err(), "'again' in " + reset +
                                " starts with __c6502_reset_stack(), and resets only the hardware "
                                "stack"));
}

TEST_CASE("reset_stack: the TAC interpreter drops every caller at a restart") {
  // Each lap would leave two frames behind, so 60,000 laps would go past
  // `kMaxCallDepth` if the restart kept them.
  const Tac t = tac_program(R"(
unsigned int laps = 60000;
[[noreturn]] void again(void);
void hop(void) {
    again();
}
[[noreturn]] void again(void) {
    __c6502_reset_stack();
    if (laps != 0) {
        laps--;
        hop();
    }
    for (;;) {
    }
}
int main(void) {
    hop();
    return 0;
}
)");
  tac_sim::Simulator sim(t.program, t.symbols, &t.types);
  sim.set_step_limit(3000000);
  try {
    sim.call("main", {});
    FAIL("main returned");
  } catch (const tac_sim::SimError& e) {
    CHECK(e.python_type() == "TimeoutError");
  }
  CHECK(sim.read_static("laps") == 0);
}

TEST_CASE("reset_stack: an endless loop on a constant condition ends a path") {
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    CHECK_NOTHROW(codegen(R"(
unsigned char n;
[[noreturn]] void again(void) {
    __c6502_reset_stack();
    while (1) {
        n++;
    }
}
int main(void) {
    again();
}
)",
                          pipeline));
  }
}

TEST_CASE("reset_stack: the builtin goes only first in the body") {
  const Error later = error_of(Stage::kTac, R"(
unsigned char n;
[[noreturn]] void again(void) {
    n++;
    __c6502_reset_stack();
    for (;;) {
    }
}
)");
  CHECK(later.type == "TypeCheckError");
  CHECK(contains(later.message, "can only be the first statement of a function's body"));
  const Error cast = error_of(Stage::kTac, R"(
[[noreturn]] void again(void) {
    (void)__c6502_reset_stack();
    for (;;) {
    }
}
)");
  CHECK(contains(cast.message, "can only be the first statement of a function's body"));
  const Error args = error_of(Stage::kTac, R"(
[[noreturn]] void again(void) {
    __c6502_reset_stack(1);
    for (;;) {
    }
}
)");
  CHECK(contains(args.message, "__c6502_reset_stack takes 0 arguments, got 1"));
}

TEST_CASE("reset_stack: the function is a [[noreturn]] void f(void)") {
  const Error returning = error_of(Stage::kTac, R"(
void again(void) {
    __c6502_reset_stack();
    for (;;) {
    }
}
)");
  CHECK(returning.type == "TypeCheckError");
  CHECK(contains(returning.message, "'again' starts with __c6502_reset_stack()"));
  CHECK(contains(returning.message, "it has to be declared `[[noreturn]]`"));
  const Error valued = error_of(Stage::kTac, R"(
[[noreturn]] int again(void) {
    __c6502_reset_stack();
    for (;;) {
    }
}
)");
  CHECK(contains(valued.message, "has to return void"));
  const Error params = error_of(Stage::kTac, R"(
[[noreturn]] void again(unsigned char n) {
    __c6502_reset_stack();
    for (;;) {
    }
}
)");
  CHECK(contains(params.message, "it can't take parameters"));
  // `[[noreturn]]` on an earlier declaration counts.
  CHECK_NOTHROW(codegen(R"(
[[noreturn]] void again(void);
void again(void) {
    __c6502_reset_stack();
    for (;;) {
    }
}
int main(void) {
    again();
}
)"));
}

TEST_CASE("reset_stack: no path through the function returns") {
  const Error ret = error_of(Stage::kTac, R"(
unsigned char n;
[[noreturn]] void again(void) {
    __c6502_reset_stack();
    if (n)
        return;
    for (;;) {
    }
}
)");
  CHECK(ret.type == "StackResetError");
  CHECK(contains(ret.message, "a path through it reaches a return or the end of its body"));
  const Error end = error_of(Stage::kTac, R"(
unsigned char n;
[[noreturn]] void again(void) {
    __c6502_reset_stack();
    while (n) {
        n--;
    }
}
)");
  CHECK(end.type == "StackResetError");
  // A call of a `[[noreturn]]` function ends a path.
  CHECK_NOTHROW(codegen(R"(
unsigned char n;
[[noreturn]] void stop(void);
[[noreturn]] void again(void) {
    __c6502_reset_stack();
    if (n)
        stop();
    again();
}
)"));
}

}  // namespace c6502::suite
