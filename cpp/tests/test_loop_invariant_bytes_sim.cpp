// Loops that store or load a byte that doesn't change in the loop, and
// loops where moving such a store or load to before the loop would be
// wrong, run in both pipelines.
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "doctest.h"
#include "passes/asm_dump.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

// Returns the passes that ran on the function `fn` of `source` under
// `-O`, in order, each with whether it changed the function, as
// `--dump-asm` reports them.
std::vector<std::pair<std::string, bool>> pass_changes(const std::string& source,
                                                       const std::string& fn) {
  std::ostringstream dump;
  {
    const passes::asm_dump::Scope dumping(fn, dump);
    codegen(source, true);
  }
  std::vector<std::pair<std::string, bool>> out;
  constexpr std::string_view kAfter = "after ";
  constexpr std::string_view kNoChange = ": no change";
  for (const std::string& line : lines(dump.str())) {
    if (!line.starts_with(kAfter)) {
      continue;
    }
    std::string name = line.substr(kAfter.size());
    const bool changed = !name.ends_with(kNoChange);
    if (!changed) {
      name.resize(name.size() - kNoChange.size());
    }
    out.emplace_back(std::move(name), changed);
  }
  return out;
}

// Returns whether the `nth` run (from 0) of the pass `pass` changed the
// function.
bool run_changed(const std::vector<std::pair<std::string, bool>>& runs,
                 std::string_view pass, int nth) {
  int seen = 0;
  for (const auto& [name, changed] : runs) {
    if (name == pass && seen++ == nth) {
      return changed;
    }
  }
  FAIL("the pass " << pass << " ran " << seen << " times, not " << nth + 1);
  return false;
}

// Returns whether any run of the pass `pass` changed the function.
bool any_run_changed(const std::vector<std::pair<std::string, bool>>& runs,
                     std::string_view pass) {
  for (const auto& [name, changed] : runs) {
    if (name == pass && changed) {
      return true;
    }
  }
  return false;
}

}  // namespace

TEST_CASE("loop invariant bytes sim: each pass moves its byte and the results stay") {
  // Each function has one loop with one entry, which the pass named in
  // its comment changes.
  const char* src = R"c(
    #include <stdint.h>
    #define buf ((uint8_t *)0x5000)
    uint8_t flag;
    uint8_t width = 6;
    /* The first licm stores 5 to flag once, before the loop. */
    void consts(uint8_t n) {
        do {
            flag = 5;
            buf[n] = n;
        } while (--n);
    }
    /* The sweeps reduce dst2's low byte to a copy of dst1's, which the
     * loop doesn't change, and the second licm makes that copy once. */
    void copies(uint8_t v, uint8_t n) {
        uint8_t *dst1 = buf + 3;
        do {
            uint8_t *dst2 = (uint8_t *)((uint16_t)dst1 ^ 0x0200);
            *dst1 = v;
            *dst2 = v + 1;
            dst1 += 0x100;
        } while (--n);
    }
    /* loop_constant_a loads 0x20 into A once. */
    void clear(uint8_t *p, uint8_t y) {
        do {
            --y;
            p[y] = 0x20;
        } while (y != 0);
    }
    /* loop_constant_a loads bg, a parameter, into A once, since no
     * pointer reaches it. */
    void fill(uint8_t *dst1, uint8_t bg, uint8_t from) {
        uint8_t *dst2 = dst1 + 0x100;
        uint8_t x = from;
        do {
            dst1[x] = bg;
            dst2[x] = bg;
        } while (++x < width);
    }
    int main(void) {
        for (uint16_t i = 0; i < 0x400; i++) buf[i] = 0;
        consts(3);
        copies(0x10, 3);
        clear(buf + 0x40, 8);
        fill(buf + 0x80, 0xA0, 2);
        uint16_t sum = flag;
        for (uint16_t i = 0; i < 0x400; i++) sum += buf[i] * (uint8_t)(i | 1);
        return sum;
    }
    )c";
  CHECK(run_changed(pass_changes(src, "consts"), "licm", 0));
  const auto copies = pass_changes(src, "copies");
  CHECK_FALSE(run_changed(copies, "licm", 0));
  CHECK(run_changed(copies, "licm", 1));
  CHECK(any_run_changed(pass_changes(src, "clear"), "loop_constant_a"));
  CHECK(any_run_changed(pass_changes(src, "fill"), "loop_constant_a"));
  // The code below computes the same buffer on the host.
  unsigned char buf[0x400] = {};
  for (unsigned n = 3; n != 0; n--) buf[n] = static_cast<unsigned char>(n);
  for (unsigned d = 3, n = 3; n != 0; n--, d += 0x100) {
    buf[d] = 0x10;
    buf[d ^ 0x200] = 0x11;
  }
  for (unsigned y = 8; y != 0; y--) buf[0x40 + y - 1] = 0x20;
  for (unsigned x = 2; x < 6; x++) {
    buf[0x80 + x] = 0xA0;
    buf[0x180 + x] = 0xA0;
  }
  unsigned sum = 5;
  for (unsigned i = 0; i < 0x400; i++) sum += buf[i] * ((i | 1) & 0xFF);
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    const sim::SimResult out = build_sim(src, optimize).run(20'000'000);
    CHECK_FALSE(out.timed_out);
    CHECK((out.return_int() & 0xFFFF) == static_cast<int>(sum & 0xFFFF));
  }
}

TEST_CASE("loop invariant bytes sim: the hoisted stores and loads keep the results") {
  const char* src = R"c(
    #include <stdint.h>
    /* A buffer that starts a page, so that flipping a bit of a pointer's
     * high byte stays in it. */
    #define buf ((uint8_t *)0x5000)
    uint8_t zero = 0;
    uint8_t width = 6;
    uint8_t bg = 0xA0;
    volatile uint8_t port;
    /* dst2's low byte is dst1's, and dst1 moves by whole pages. */
    static void two_copies(uint8_t v, uint8_t n) {
        uint8_t *dst1 = buf + 3;
        for (uint8_t i = 0; i < n; i++) {
            uint8_t *dst2 = (uint8_t *)((uint16_t)dst1 ^ 0x0200);
            *dst1 = v + i;
            *dst2 = v - i;
            dst1 += 0x100;
        }
    }
    /* The pointer's high byte is the outer counter. */
    static void pages(uint8_t base, uint8_t v) {
        for (uint8_t hi = 0; hi < 4; hi++) {
            uint8_t *page = buf + (uint16_t)hi * 0x100;
            for (uint8_t i = base; i < base + 8; i++)
                page[i] = v + hi;
        }
    }
    /* The stores through dst1 and dst2 may write bg, which is a global,
     * so each pass loads it again. */
    static void fill_rows(uint8_t from) {
        uint8_t *dst1 = buf + 0x40;
        for (uint8_t n = 2; n != 0; n--) {
            uint8_t *dst2 = (uint8_t *)((uint16_t)dst1 ^ 0x0100);
            uint8_t x = from;
            do {
                dst1[x] = bg;
                dst2[x] = bg;
            } while (++x < width);
            dst1 += 0x200;
        }
    }
    /* A store through the pointer reaches bg, so bg is loaded again in
     * each pass. */
    static void self_alias(uint8_t *p) {
        for (uint8_t x = 0; x < 4; x++) {
            buf[0x80 + x] = bg;
            *p += 1;
        }
    }
    /* A loop entered at its middle by a goto. */
    static uint8_t entered(uint8_t n) {
        uint8_t s = 0;
        uint8_t k = bg;
        goto mid;
        do {
            s += k;
        mid:
            buf[0x90 + n] = k;
        } while (n-- != 0);
        return s;
    }
    /* The volatile store happens on every pass. */
    static void ticks(uint8_t n) {
        uint8_t v = bg;
        while (n-- != 0) port = v;
    }
    int main(void) {
        for (uint16_t i = 0; i < 0x400; i++) buf[i] = 0;
        two_copies(0x10, 3);
        two_copies(0x55, zero);
        pages(0x78, 1);
        fill_rows(2);
        fill_rows(width);
        self_alias(&bg);
        uint8_t e = entered(2);
        ticks(3);
        uint16_t sum = 0;
        for (uint16_t i = 0; i < 0x400; i++) sum += buf[i] * (uint8_t)(i | 1);
        return (sum ^ e) + port;
    }
    )c";
  // The code below computes the same buffer on the host.
  unsigned char buf[0x400] = {};
  unsigned char bg = 0xA0;
  {
    unsigned d = 3;
    for (unsigned i = 0; i < 3; i++) {
      buf[d] = static_cast<unsigned char>(0x10 + i);
      buf[d ^ 0x200] = static_cast<unsigned char>(0x10 - i);
      d += 0x100;
    }
  }
  for (unsigned hi = 0; hi < 4; hi++) {
    for (unsigned i = 0x78; i < 0x80; i++) buf[hi * 0x100 + i] = static_cast<unsigned char>(1 + hi);
  }
  {
    unsigned d = 0x40;
    for (int n = 2; n != 0; n--) {
      for (unsigned x = 2; x < 6; x++) {
        buf[d + x] = bg;
        buf[(d ^ 0x100) + x] = bg;
      }
      d += 0x200;
    }
  }
  {
    // fill_rows(width) still stores once at x = 6, since it's a do loop.
    unsigned d = 0x40;
    for (int n = 2; n != 0; n--) {
      buf[d + 6] = bg;
      buf[(d ^ 0x100) + 6] = bg;
      d += 0x200;
    }
  }
  for (unsigned x = 0; x < 4; x++) {
    buf[0x80 + x] = bg;
    bg = static_cast<unsigned char>(bg + 1);
  }
  unsigned e = 0;
  for (int n = 2;; n--) {
    buf[0x90 + n] = bg;
    if (n == 0) break;
    e += bg;
  }
  unsigned sum = 0;
  for (unsigned i = 0; i < 0x400; i++) sum += buf[i] * ((i | 1) & 0xFF);
  const unsigned expected = (((sum & 0xFFFF) ^ (e & 0xFF)) + bg) & 0xFFFF;
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    const sim::SimResult out = build_sim(src, optimize).run(20'000'000);
    CHECK_FALSE(out.timed_out);
    CHECK((out.return_int() & 0xFFFF) == static_cast<int>(expected));
  }
}

TEST_CASE("loop invariant bytes sim: a tail call out of the loop sees the store not yet made") {
  // The first pass of each loop leaves through a tail call before the
  // store to glob, and the callee reads glob. f stores a constant and f2
  // stores the register that holds k.
  const char* src = R"c(
    #include <stdint.h>
    uint8_t glob = 1;
    uint8_t buf[256];
    uint8_t h(uint8_t q) { uint8_t s = 0; do { s += glob; buf[q] = s; } while (--q); return s; }
    uint8_t f(uint8_t n) {
        for (;;) {
            if (n == 3) return h(n);
            glob = 9; buf[n] = n; n--;
        }
    }
    uint8_t g2(void) { return glob; }
    uint8_t f2(uint8_t n, uint8_t k) {
        do {
            if (buf[n] == k) return g2();
            glob = k;
        } while (--n);
        return 0;
    }
    int main(void) {
        uint8_t a = f(3);
        glob = 2;
        uint8_t b = f(3);
        uint8_t c = h(2);
        buf[5] = 7;
        glob = 1;
        return a * 16 + b + c + f2(5, 7) * 64;
    }
    )c";
  // f(3) is h(3) with glob 1, which is 3, then h(3) with glob 2 is 6,
  // h(2) is 4, and f2(5, 7) returns glob, 1, at once.
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    const sim::SimResult out = build_sim(src, optimize).run(5'000'000);
    CHECK_FALSE(out.timed_out);
    CHECK(out.return_int() == 3 * 16 + 6 + 4 + 64);
  }
}

TEST_CASE("loop invariant bytes sim: a byte written after the loop isn't the value the loop read") {
  // The loop reads m, and m = i after it writes the 0 that the loop
  // leaves in i. f returns i.
  const char* src = R"c(
    #include <stdint.h>
    static uint8_t m = 7;
    uint8_t buf[32];
    uint8_t f(uint8_t n) {
        uint8_t i = n;
        do {
            --i;
            buf[i] = m;
        } while (i != 0);
        m = i;
        return i;
    }
    int main(void) { return f(5) + buf[4] * 2 + m; }
    )c";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    const sim::SimResult out = build_sim(src, optimize).run(1'000'000);
    CHECK_FALSE(out.timed_out);
    CHECK(out.return_int() == 14);
  }
}

}  // namespace c6502::suite
