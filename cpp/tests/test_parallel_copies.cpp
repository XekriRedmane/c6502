// The ordering of the moves of a parallel copy around the moves that
// load Y with a frame slot's offset (keep_y_through_copies).
#include <set>
#include <string>
#include <vector>

#include "asm_ast.h"
#include "doctest.h"
#include "passes/optimization_asm/parallel_copies.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace ir = c6502::asm_ast;
using c6502::passes::keep_y_through_copies;

namespace {

const ir::Type_operand kY = ir::Reg{.reg = ir::Y{}};

ir::Type_operand data(const char* name) { return ir::Data{.name = name, .offset = 0}; }

ir::Mov mov(ir::Type_operand src, ir::Type_operand dst) {
  return ir::Mov{.src = std::move(src), .dst = std::move(dst), .is_volatile = false};
}

}  // namespace

TEST_CASE("keep_y_through_copies puts the copy of Y after every move that reads Y") {
  // `c -> d` reads c before `Y -> c` writes it, so `Y -> c` can't go
  // before the frame load, and reads a copy of Y. The copy's own move
  // loads Y for the frame byte, so it has to come after `Y -> b`. It once
  // went first, and `Y -> b` stored the temporary's offset (f1 of the
  // second loops review, loops seed 301701).
  const ir::Pseudo copy{.name = ".f@asm_cycle_tmp@1", .offset = 0};
  const std::vector<ir::Mov> in = {mov(kY, data("b")), mov(ir::Frame{.offset = 1}, data("a")),
                                   mov(data("c"), data("d")), mov(kY, data("c"))};
  int counter = 0;
  const std::vector<ir::Mov> out = keep_y_through_copies(in, {}, "f", counter);
  CHECK(out == std::vector<ir::Mov>{mov(kY, data("b")), mov(kY, copy),
                                    mov(ir::Frame{.offset = 1}, data("a")),
                                    mov(data("c"), data("d")), mov(copy, data("c"))});
  CHECK(counter == 1);
}

TEST_CASE("keep_y_through_copies gives two blocked moves one copy of Y") {
  const ir::Pseudo copy{.name = ".f@asm_cycle_tmp@1", .offset = 0};
  const std::vector<ir::Mov> in = {mov(ir::Frame{.offset = 1}, data("a")),
                                   mov(data("c"), data("d")), mov(data("e"), data("g")),
                                   mov(kY, data("c")), mov(kY, data("e"))};
  int counter = 0;
  const std::vector<ir::Mov> out = keep_y_through_copies(in, {}, "f", counter);
  CHECK(out == std::vector<ir::Mov>{mov(kY, copy), mov(ir::Frame{.offset = 1}, data("a")),
                                    mov(data("c"), data("d")), mov(data("e"), data("g")),
                                    mov(copy, data("c")), mov(copy, data("e"))});
  CHECK(counter == 1);
}

namespace c6502::suite {
namespace {

TEST_CASE("keep_y_through_copies: a phi copy of Y keeps Y for the moves before it") {
  // f1 of the second loops review.
  const char* src = R"c(#include <stdint.h>
uint8_t g0 = 1;
uint8_t g1 = 7, g2;
[[c6502::zeropage]] static uint8_t m0 = 3;
[[c6502::preserves_y]] static uint8_t f0(uint8_t a, uint8_t b) {
  uint8_t t0 = 7;
  uint8_t s;
  uint8_t t1 = 0x20;
  uint8_t i1 = 0;
  uint8_t i2 = 0;
  if (a != i1) goto mid1;
  do {
    switch (i1 & 7) {
      case 0: if (t1 == 0x20) {
      }
      case 1: if (g1 == 0xFF) {
        if (g1 < 0) {
        }
      }
      case 5: if (t0 > 0x80) {
      }
      case 6: g1 = a;
    }
    if (m0 == 5) {
      s = a;
      a = t1;
      t1 = s;
    } else {
    }
    for (i2 = 0; i2 < 3; i2++) {
    }
    i2 = t1;
    mid1: g2 = i2;
  } while (--i1);
  return b;
}
unsigned acc = 1;
void mix(uint8_t v) {
  acc = acc * 5 + v + (acc >> 9);
}
int main(void) {
  mix(f0(3, 5));
  if (f0(3, 5)) mix(1);
  mix(g2);
  return acc & 0x7FFF;
}
)c";
  const int want = build_sim(src, false).run().return_int();
  CHECK(build_sim(src, true).run().return_int() == want);
}

}  // namespace
}  // namespace c6502::suite
