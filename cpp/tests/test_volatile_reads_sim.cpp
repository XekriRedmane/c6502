// Expressions that read one volatile byte twice, run in the simulator
// with the byte behind an IO hook that counts the reads and returns 1,
// 2, 3, ... in turn. C99 6.7.3p6 makes each read an access the program
// performs, so each expression reads the byte twice and combines the
// two values the reads returned.
#include <cstdint>
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

struct Shape {
  const char* op;
  int result;  // of 1 op 2
};

constexpr Shape kShapes[] = {{"+", 3}, {"&", 0}, {"|", 3}, {"^", 3}, {"==", 0}, {"!=", 1}};

// Runs `src`, with every read of the byte at `name` counted and
// answered by the IO hook, and checks the result and the count.
void check_reads(const std::string& src, Pipeline pipeline, const char* name, int result) {
  sim::Simulation s = build_sim(src, pipeline);
  const auto addr = static_cast<std::uint16_t>(s.symbol(name));
  int reads = 0;
  s.cpu.set_io(addr, addr, [&](std::uint16_t) { return static_cast<std::uint8_t>(++reads); }, {});
  CHECK(s.run().return_int() == result);
  CHECK(reads == 2);
}

// Runs `src`, with every read of the byte at `addr` counted and
// answered by the IO hook, and checks the result and the count.
void check_count(const std::string& src, Pipeline pipeline, std::uint16_t addr, int result,
                 int count) {
  sim::Simulation s = build_sim(src, pipeline);
  int reads = 0;
  s.cpu.set_io(addr, addr, [&](std::uint16_t) { return static_cast<std::uint8_t>(++reads); }, {});
  CHECK(s.run().return_int() == result);
  CHECK(reads == count);
}

}  // namespace

TEST_CASE("volatile reads: a device register read twice in one expression") {
  for (const Shape& shape : kShapes) {
    for (const Pipeline pipeline : kBothPipelines) {
      const std::string src = std::string(R"c(
          extern volatile unsigned char port [[c6502::address(0xC800)]];
          int main(void) { return port )c") +
                              shape.op + " port; }\n";
      INFO(pipeline << " " << shape.op);
      check_reads(src, pipeline, "port", shape.result);
    }
  }
}

// Under -O a volatile local has a zero-page byte of its own. The
// coloring used to give that byte to the temporaries after the local's
// last read, and known_state then took the second read to give the
// value stored before the first, so `x != x` came out 0.
TEST_CASE("volatile reads: a volatile local read twice in one expression") {
  for (const Shape& shape : kShapes) {
    const std::string src = std::string(R"c(
        unsigned char g = 7;
        int main(void) {
            volatile unsigned char x = g;
            return x )c") + shape.op +
                            " x;\n}\n";
    INFO(shape.op);
    check_reads(src, Pipeline::kOptimized, "__local_main__x", shape.result);
  }
}

// Each read happens though nothing uses the value it returns. A read
// folded into an operation, which carries no volatile bit, before the
// last pass that drops dead operations would go with its result.
TEST_CASE("volatile reads: two reads whose values nothing uses") {
  const char* ops[] = {"+", "-", "&", "|", "^", "==", "<"};
  const char* bodies[] = {
      "g = (unsigned char)(v OP (unsigned char)(3 ^ v)); g = 1; return g;",
      "(void)(v OP v); return 1;",
      "unsigned char t = v; t = t OP v; return 1;",
      "if (v OP v) { g = 1; } return 1;",
  };
  for (const char* op : ops) {
    for (const char* body : bodies) {
      std::string text = body;
      text.replace(text.find("OP"), 2, op);
      const std::string src =
          "volatile unsigned char v;\nunsigned char g;\nint main(void) { " + text + " }\n";
      for (const Pipeline pipeline : kBothPipelines) {
        INFO(pipeline << " " << text);
        check_reads(src, pipeline, "v", 1);
      }
    }
  }
}

// cmp_through_tmp_fold folded the second read into the compare, which
// carries no volatile bit, and the known store of 5 then made the
// compare's result a constant, so one read was left and `x != x` gave
// 0.
TEST_CASE("volatile reads: a volatile local that holds a constant") {
  for (const Shape& shape : kShapes) {
    const std::string src = std::string(R"c(
        int main(void) {
            volatile unsigned char x = 5;
            return x )c") + shape.op +
                            " x;\n}\n";
    INFO(shape.op);
    check_reads(src, Pipeline::kOptimized, "__local_main__x", shape.result);
  }
}

// A read of v in the else arm folded into `CPX __local_main__v`, which
// carries no volatile bit, would make known_state take v for ordinary
// memory, and memory_value_propagation would then give both reads of
// `v != v` the 16 stored before them. The device here gives 1 and 2 for
// those reads, so the then arm runs, and its `v--` reads v once more.
TEST_CASE("volatile reads: a volatile local read by a compare in another arm") {
  const std::string src = R"c(
      unsigned char g = 5, h = 129;
      unsigned w;
      int main(void) {
        volatile unsigned char v = 16;
        if (v != v) {
          v--;
        } else if (v == (unsigned char)((unsigned char)((unsigned char)v >> 3) +
                                        (unsigned char)(v + v))) {
          switch ((unsigned char)((unsigned char)v >> 5) & 3) {
            case 0: g = v; break;
            case 1: h ^= v; break;
            case 3: g = (unsigned char)(v | (unsigned char)((unsigned char)(v < v ? g : v) != v ? v : v));
          }
          w += v * 256u;
        }
        return (int)((w + g + h * 3) & 0x7FFF);
      }
  )c";
  sim::Simulation s = build_sim(src, Pipeline::kOptimized);
  const auto addr = static_cast<std::uint16_t>(s.symbol("__local_main__v"));
  int reads = 0;
  s.cpu.set_io(addr, addr, [&](std::uint16_t) { return static_cast<std::uint8_t>(++reads); }, {});
  CHECK(s.run().return_int() == 5 + 129 * 3);
  CHECK(reads == 3);
}

// A `CPX v` made in the sweep carries no volatile bit, so
// redundant_compare would drop the second one, as a compare that sets
// the flags the first one set, and its read of v with it. The device
// gives 1, 2, 3, ... so each `i < v` holds, and each pass reads v twice.
TEST_CASE("volatile reads: a loop counter compared twice with a volatile global") {
  const std::string src = R"c(
      unsigned char t[8], g;
      extern volatile unsigned char v [[c6502::address(0xC800)]];
      int main(void) {
        for (unsigned char i = 0; i < 8; i++) {
          t[i] = i;
          if (i < v) {
            if (i < v) g++;
          }
        }
        return g;
      }
  )c";
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    check_count(src, pipeline, 0xC800, 8, 16);
  }
}

// volatile_void_read_cmp turns the unused read of `*p` into `CMP (p),Y`,
// which carries no volatile bit. x < 3 holds the first time, so
// rotate_loop_test would enter the loop at its body, and skip the
// test's first read of `*p`, if it took the `CMP` to have no effect.
TEST_CASE("volatile reads: an unused read through a pointer in a loop's test") {
  const std::string src = R"c(
      volatile unsigned char *p = (volatile unsigned char *)0xC800;
      unsigned char out;
      int main(void) {
        unsigned char x = 0;
        while ((void)*p, x < 3) {
          out += x;
          ++x;
        }
        return out;
      }
  )c";
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    check_count(src, pipeline, 0xC800, 3, 4);
  }
}

}  // namespace c6502::suite
