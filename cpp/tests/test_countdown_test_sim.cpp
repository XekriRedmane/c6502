// Runs each way C writes a loop that counts a byte down to its end, from
// every start value, in both pipelines, and compares the passes, the
// values the body saw, and the counter after the loop with a model of
// the C. Each loop runs in `f(n)` from `n`, behind no test of `n`, behind
// `if (n > 127) return;`, and behind `if (n > 128) return;`, so that
// value_range can prove the counter's range in two of the three, and in
// six functions from the constant starts 0, 1, 127, 128, 129, and 255.
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {

namespace {

struct Result {
  std::uint16_t passes = 0;
  std::uint16_t sum = 0;
  std::uint8_t after = 0;
};

// One loop form: its C, in which `START` is the counter's start, `BODY`
// the body that counts a pass and adds the counter's value, and `i` the
// counter, and a model of it that takes the start and `flag`.
struct Form {
  const char* name;
  const char* c;
  std::function<Result(std::uint8_t start, std::uint8_t flag)> model;
};

constexpr std::uint8_t kBreakAt = 70;

std::vector<Form> forms() {
  return {
      {"while (i--)", "uint8_t i = START; while (i--) BODY after = i;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::uint8_t i = s;
         while (i--) {
           r.passes++;
           r.sum += i;
         }
         r.after = i;
         return r;
       }},
      {"for (i = N; i != 0xFF; i--)", "uint8_t i; for (i = START; i != 0xFF; i--) BODY after = i;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::uint8_t i;
         for (i = s; i != 0xFF; i--) {
           r.passes++;
           r.sum += i;
         }
         r.after = i;
         return r;
       }},
      {"for (i = n; i-- > 0;)", "uint8_t i; for (i = START; i-- > 0;) BODY after = i;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::uint8_t i;
         for (i = s; i-- > 0;) {
           r.passes++;
           r.sum += i;
         }
         r.after = i;
         return r;
       }},
      {"do while (i-- != 0)", "uint8_t i = START; do BODY while (i-- != 0); after = i;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::uint8_t i = s;
         do {
           r.passes++;
           r.sum += i;
         } while (i-- != 0);
         r.after = i;
         return r;
       }},
      {"do { i--; } while (i != 0)",
       "uint8_t i = START; do { i--; passes++; sum += i; } while (i != 0); after = i;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::uint8_t i = s;
         do {
           i--;
           r.passes++;
           r.sum += i;
         } while (i != 0);
         r.after = i;
         return r;
       }},
      {"do { i--; } while (i != 0) from a nonzero start",
       "uint8_t i = START; if (i == 0) { after = 77; return; }"
       " do { i--; passes++; sum += i; } while (i != 0); after = i;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::uint8_t i = s;
         if (i == 0) {
           r.after = 77;
           return r;
         }
         do {
           i--;
           r.passes++;
           r.sum += i;
         } while (i != 0);
         r.after = i;
         return r;
       }},
      // The forms that move_countdown_steps_down rewrites read nothing of
      // the counter after the loop.
      {"do { i--; } while (i != 0) from a nonzero start, i dead after",
       "uint8_t i = START; if (i == 0) { after = 77; return; }"
       " do { i--; passes++; sum += i; } while (i != 0); after = 5;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::uint8_t i = s;
         if (i == 0) {
           r.after = 77;
           return r;
         }
         do {
           i--;
           r.passes++;
           r.sum += i;
         } while (i != 0);
         r.after = 5;
         return r;
       }},
      {"do { i--; } while (i != 0) from (n & 127) + 1, i dead after",
       "uint8_t i = (uint8_t)((START & 127) + 1);"
       " do { i--; passes++; sum += i; } while (i != 0); after = 5;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::uint8_t i = static_cast<std::uint8_t>((s & 127) + 1);
         do {
           i--;
           r.passes++;
           r.sum += i;
         } while (i != 0);
         r.after = 5;
         return r;
       }},
      {"signed do while (--i >= 0)",
       "int8_t i = (int8_t)START; do BODY while (--i >= 0); after = (uint8_t)i;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::int8_t i = static_cast<std::int8_t>(s);
         do {
           r.passes++;
           r.sum = static_cast<std::uint16_t>(r.sum + i);
         } while (--i >= 0);
         r.after = static_cast<std::uint8_t>(i);
         return r;
       }},
      {"signed for (i = N; i >= 0; i--)",
       "int8_t i; for (i = (int8_t)START; i >= 0; i--) BODY after = (uint8_t)i;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::int8_t i;
         for (i = static_cast<std::int8_t>(s); i >= 0; i--) {
           r.passes++;
           r.sum = static_cast<std::uint16_t>(r.sum + i);
         }
         r.after = static_cast<std::uint8_t>(i);
         return r;
       }},
      {"do tick(i) while (i-- != 0)", "uint8_t i = START; do tick(i); while (i-- != 0); after = i;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::uint8_t i = s;
         do {
           r.passes++;
           r.sum += i;
         } while (i-- != 0);
         r.after = i;
         return r;
       }},
      {"continue and break",
       "uint8_t i = START; while (i--) { if (i == 5) continue; if (i == brk) break; BODY } after = i;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::uint8_t i = s;
         while (i--) {
           if (i == 5) {
             continue;
           }
           if (i == kBreakAt) {
             break;
           }
           r.passes++;
           r.sum += i;
         }
         r.after = i;
         return r;
       }},
      {"counter changed in the body",
       "uint8_t i = START; while (i--) { BODY if (i == 60) i -= 7; } after = i;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::uint8_t i = s;
         while (i--) {
           r.passes++;
           r.sum += i;
           if (i == 60) {
             i -= 7;
           }
         }
         r.after = i;
         return r;
       }},
      {"nested",
       "uint8_t i = START; do { uint8_t j = 3; do { passes++; sum += j; } while (j-- != 0); BODY }"
       " while (i-- != 0); after = i;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::uint8_t i = s;
         do {
           std::uint8_t j = 3;
           do {
             r.passes++;
             r.sum += j;
           } while (j-- != 0);
           r.passes++;
           r.sum += i;
         } while (i-- != 0);
         r.after = i;
         return r;
       }},
      {"volatile", "volatile uint8_t i = START; while (i--) BODY after = i;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::uint8_t i = s;
         while (i--) {
           r.passes++;
           r.sum += i;
         }
         r.after = i;
         return r;
       }},
      {"global", "gi = START; do look(); while (gi-- != 0); after = gi;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::uint8_t i = s;
         do {
           r.passes++;
           r.sum += i;
         } while (i-- != 0);
         r.after = i;
         return r;
       }},
      {"address taken",
       "uint8_t i = START; uint8_t *p = &i; while (i--) { passes++; sum += *p; } after = i;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::uint8_t i = s;
         while (i--) {
           r.passes++;
           r.sum += i;
         }
         r.after = i;
         return r;
       }},
      {"goto into the body",
       "uint8_t i = START; if (flag) goto mid; while (i--) { mid: BODY } after = i;",
       [](std::uint8_t s, std::uint8_t flag) {
         Result r;
         std::uint8_t i = s;
         bool enter = flag != 0;
         while (enter || i--) {
           enter = false;
           r.passes++;
           r.sum += i;
         }
         r.after = i;
         return r;
       }},
      {"flags read after the loop",
       "uint8_t i = START; do BODY while (i-- != 0); after = i == 0xFF ? 9 : i < 200 ? 1 : 2;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::uint8_t i = s;
         do {
           r.passes++;
           r.sum += i;
         } while (i-- != 0);
         r.after = i == 0xFF ? 9 : i < 200 ? 1 : 2;
         return r;
       }},
      {"keep", "uint8_t i = START; [[c6502::keep]] for (; i != 0xFF; i--) BODY after = i;",
       [](std::uint8_t s, std::uint8_t) {
         Result r;
         std::uint8_t i = s;
         for (; i != 0xFF; i--) {
           r.passes++;
           r.sum += i;
         }
         r.after = i;
         return r;
       }},
  };
}

constexpr int kStarts[] = {0, 1, 127, 128, 129, 255};

// The program for `form` behind the test `n > limit`, or none when
// `limit` is 255. It records each start's result in P, S, and A, then
// those of the constant starts in KP, KS, and KA.
std::string program(const Form& form, int limit) {
  std::string src = R"c(
#include <stdint.h>
uint16_t passes, sum;
uint8_t after, gi, brk, flag;
uint16_t P[256], S[256], KP[6], KS[6];
uint8_t A[256], KA[6];
void tick_(uint8_t v) { passes++; sum += v; }
void look_(void) { passes++; sum += gi; }
/* Calls through the pointers stay calls, so the counter lives in memory
 * across them. */
void (*volatile tick)(uint8_t) = tick_;
void (*volatile look)(void) = look_;
#define BODY { passes++; sum += i; }
void f(uint8_t n) {
    if (n > LIMIT) { passes = 0xFFFF; return; }
#define START n
    FORM
#undef START
}
)c";
  for (std::size_t k = 0; k < std::size(kStarts); ++k) {
    src += "void k" + std::to_string(k) + "(void) {\n#define START " +
           std::to_string(kStarts[k]) + "\n    FORM\n#undef START\n}\n";
  }
  src += R"c(
int main(void) {
    brk = 70;
    uint8_t n = 0;
    do {
        passes = 0; sum = 0; after = 0;
        flag = n & 1;
        f(n);
        P[n] = passes; S[n] = sum; A[n] = after;
    } while (++n != 0);
    flag = 1;
)c";
  for (std::size_t k = 0; k < std::size(kStarts); ++k) {
    const std::string ks = std::to_string(k);
    src += "    passes = 0; sum = 0; after = 0; k" + ks + "(); KP[" + ks + "] = passes; KS[" + ks +
           "] = sum; KA[" + ks + "] = after;\n";
  }
  src += "    return 0;\n}\n";
  src = replace_all(src, "FORM", form.c);
  src = replace_all(src, "LIMIT", std::to_string(limit));
  return src;
}

void check_form(const Form& form, int limit, bool optimize) {
  const std::string what =
      std::string(form.name) + ", limit " + std::to_string(limit) + (optimize ? ", -O" : "");
  INFO(what);
  sim::Simulation sim = build_sim(program(form, limit), optimize);
  const sim::SimResult r = sim.run(400'000'000);
  const auto P = sim.symbol("P");
  const auto S = sim.symbol("S");
  const auto A = sim.symbol("A");
  int wrong = 0;
  for (int n = 0; n < 256 && wrong < 4; ++n) {
    Result want;
    if (n > limit) {
      want.passes = 0xFFFF;
    } else {
      want = form.model(static_cast<std::uint8_t>(n), static_cast<std::uint8_t>(n & 1));
    }
    const auto passes = r.word(P + 2 * n);
    const auto sum = r.word(S + 2 * n);
    const auto after = r.memory[A + n];
    INFO("n=" << n);
    CHECK(passes == want.passes);
    CHECK(sum == want.sum);
    CHECK(after == want.after);
    wrong += passes != want.passes || sum != want.sum || after != want.after;
  }
  for (std::size_t k = 0; k < std::size(kStarts); ++k) {
    const Result want = form.model(static_cast<std::uint8_t>(kStarts[k]), 1);
    INFO("start " << kStarts[k]);
    CHECK(r.word(sim.symbol("KP") + 2 * k) == want.passes);
    CHECK(r.word(sim.symbol("KS") + 2 * k) == want.sum);
    CHECK(r.memory[sim.symbol("KA") + k] == want.after);
  }
}

}  // namespace

TEST_CASE("countdown_test sim: every start of each countdown loop, in both pipelines") {
  for (const Form& form : forms()) {
    for (const int limit : {255, 127, 128}) {
      for (const bool optimize : {false, true}) {
        check_form(form, limit, optimize);
      }
    }
  }
}

}  // namespace c6502::suite
