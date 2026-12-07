#include <string>
#include <vector>

#include "asm_ast.h"
#include "compile_case.h"
#include "doctest.h"
#include "passes/walking_y.h"
#include "sim_case.h"

namespace ir = c6502::asm_ast;
using c6502::passes::apply_walking_y;

namespace {

using Instrs = std::vector<ir::Type_instruction>;

const ir::Type_operand kA = ir::Reg{.reg = ir::A{}};
const ir::Type_operand kX = ir::Reg{.reg = ir::X{}};
const ir::Type_operand kY = ir::Reg{.reg = ir::Y{}};
const ir::Type_operand kLo = ir::Data{.name = "__local_f__p_0", .offset = 0};
const ir::Type_operand kHi = ir::Data{.name = "__local_f__p_1", .offset = 0};
const ir::Type_operand kQLo = ir::Data{.name = "__local_f__q_0", .offset = 0};
const ir::Type_operand kQHi = ir::Data{.name = "__local_f__q_1", .offset = 0};
const c6502::passes::SymbolAddrs kSymbols = {{"__local_f__p_0", 0x80},
                                             {"__local_f__p_1", 0x81},
                                             {"__local_f__q_0", 0x82},
                                             {"__local_f__q_1", 0x83}};

ir::Type_instruction mov(ir::Type_operand src, ir::Type_operand dst) {
  return ir::Mov{.src = src, .dst = dst};
}

ir::Type_operand imm(int v) { return ir::Imm{.value = v}; }

ir::Type_operand through(int address) { return ir::IndirectZp{.address = address, .offset = 0}; }

ir::Type_operand walked(int address) { return ir::IndirectZpY{.address = address}; }

Instrs run(const Instrs& instrs) {
  ir::Program prog{.top_level = {ir::Function{
                       .name = "f", .is_global = false, .instructions = instrs}}};
  prog = apply_walking_y(std::move(prog), &kSymbols);
  return std::get<ir::Function>(prog.top_level[0]).instructions;
}

Instrs chain(const ir::Type_operand& lo, const ir::Type_operand& hi, const std::string& done) {
  return {ir::Inc{.dst = lo}, ir::Branch{.cond = ir::NE{}, .target = done}, ir::Inc{.dst = hi},
          ir::Label{.name = done}};
}

// `while ((c = *p++) != 0) out = c;` with the pointer in A and X:
//
//     STA p
//     STX p+1
// .loop:
//     LDY #0
//     LDA (p),Y
//     INC p
//     BNE .done
//     INC p+1
// .done:
//     STA out
//     ORA #0
//     BNE .loop
//     <after>
//     RTS
Instrs string_loop(const Instrs& after = {}) {
  Instrs out = {mov(kA, kLo), mov(kX, kHi), ir::Label{.name = ".loop"},
                mov(through(0x80), kA)};
  const Instrs inc = chain(kLo, kHi, ".done");
  out.insert(out.end(), inc.begin(), inc.end());
  out.push_back(mov(kA, ir::Data{.name = "out", .offset = 0}));
  out.push_back(ir::Or{.src = imm(0), .dst = kA});
  out.push_back(ir::Branch{.cond = ir::NE{}, .target = ".loop"});
  out.insert(out.end(), after.begin(), after.end());
  out.push_back(ir::Return{});
  return out;
}

void insert_at(Instrs& v, std::size_t at, const Instrs& items) {
  v.insert(v.begin() + static_cast<std::ptrdiff_t>(at), items.begin(), items.end());
}

}  // namespace

TEST_CASE("walking_y walks the pointer of a string loop with Y") {
  CHECK(run(string_loop()) ==
        Instrs{
            mov(kA, kLo),
            mov(kX, kHi),
            mov(imm(0), kY),
            ir::Label{.name = ".loop"},
            mov(walked(0x80), kA),
            ir::Inc{.dst = kY},
            ir::Branch{.cond = ir::NE{}, .target = ".done"},
            ir::Inc{.dst = kHi},
            ir::Label{.name = ".done"},
            mov(kA, ir::Data{.name = "out", .offset = 0}),
            ir::Or{.src = imm(0), .dst = kA},
            ir::Branch{.cond = ir::NE{}, .target = ".loop"},
            ir::Return{},
        });
}

TEST_CASE("walking_y keeps the pointer in memory when it's read after the loop") {
  // Only the load of Y leaves the loop, since `p` must hold the address
  // the loop reached.
  Instrs loop = string_loop({mov(kLo, ir::Data{.name = "end", .offset = 0})});
  Instrs expected = loop;
  expected[3] = mov(walked(0x80), kA);
  insert_at(expected, 2, {mov(imm(0), kY)});
  CHECK(run(loop) == expected);
}

TEST_CASE("walking_y takes Y as 0 after the loop falls out") {
  // In the emitted text, y_peephole drops the LDY #0 of the store through
  // q after the loop, since the load in the loop set Y to 0. With that
  // load gone, the store reads the 0 that the loop leaves in Y.
  Instrs loop = string_loop(
      {mov(kA, through(0x82)), mov(kLo, ir::Data{.name = "end", .offset = 0})});
  Instrs expected = loop;
  expected[3] = mov(walked(0x80), kA);
  expected[11] = mov(kA, walked(0x82));
  insert_at(expected, 2, {mov(imm(0), kY)});
  CHECK(run(loop) == expected);
}

TEST_CASE("walking_y leaves a loop with a call that writes Y") {
  Instrs loop = string_loop();
  insert_at(loop, 9, {ir::Call{.name = "putch"}});
  CHECK(run(loop) == loop);
}

TEST_CASE("walking_y walks across a call that preserves Y") {
  Instrs loop = string_loop();
  insert_at(loop, 9, {ir::Call{.name = "putch", .preserves = {"Y"}}});
  const Instrs out = run(loop);
  REQUIRE(out.size() == loop.size() + 1);
  CHECK(out[2] == mov(imm(0), kY));
  CHECK(out[5] == ir::Type_instruction{ir::Inc{.dst = kY}});
}

TEST_CASE("walking_y leaves a loop that reads the Y from before it") {
  Instrs loop = string_loop();
  insert_at(loop, 3, {mov(kY, ir::Data{.name = "w", .offset = 0})});
  CHECK(run(loop) == loop);
}

TEST_CASE("walking_y leaves a loop with another value in Y") {
  Instrs loop = string_loop();
  insert_at(loop, 9,
            {mov(imm(3), kY), mov(kA, ir::IndexedData{.name = "v", .offset = 0, .index = ir::Y{}})});
  CHECK(run(loop) == loop);
}

TEST_CASE("walking_y leaves a loop whose exit reads Y") {
  Instrs loop = string_loop({mov(kY, ir::Data{.name = "w", .offset = 0})});
  CHECK(run(loop) == loop);
}

TEST_CASE("walking_y keeps Y at 0 for two pointers without walking either") {
  // `*q = *p; p++; q++;` reads two pointers with Y = 0, so Y can't step
  // for one of them.
  Instrs loop = {mov(kA, kLo), mov(kX, kHi), ir::Label{.name = ".loop"},
                 mov(through(0x80), kA), mov(kA, through(0x82))};
  for (const Instrs& c : {chain(kLo, kHi, ".d1"), chain(kQLo, kQHi, ".d2")}) {
    loop.insert(loop.end(), c.begin(), c.end());
  }
  loop.push_back(ir::Dec{.dst = kX});
  loop.push_back(ir::Branch{.cond = ir::NE{}, .target = ".loop"});
  loop.push_back(ir::Return{});
  Instrs expected = loop;
  expected[3] = mov(walked(0x80), kA);
  expected[4] = mov(kA, walked(0x82));
  insert_at(expected, 2, {mov(imm(0), kY)});
  CHECK(run(loop) == expected);
}

TEST_CASE("walking_y puts the load of a rotated loop before its entry jump") {
  // JMP .test; .loop: LDY #0; LDA (p),Y; <chain>; STA out; .test: DEX;
  // BNE .loop
  Instrs loop = {mov(kA, kLo), ir::Jump{.target = ".test"}, ir::Label{.name = ".loop"},
                 mov(through(0x80), kA)};
  const Instrs inc = chain(kLo, kHi, ".done");
  loop.insert(loop.end(), inc.begin(), inc.end());
  loop.push_back(mov(kA, ir::Data{.name = "out", .offset = 0}));
  loop.push_back(ir::Label{.name = ".test"});
  loop.push_back(ir::Dec{.dst = kX});
  loop.push_back(ir::Branch{.cond = ir::NE{}, .target = ".loop"});
  loop.push_back(ir::Return{});
  const Instrs out = run(loop);
  REQUIRE(out.size() == loop.size() + 1);
  CHECK(out[1] == mov(imm(0), kY));
  CHECK(out[2] == ir::Type_instruction{ir::Jump{.target = ".test"}});
  CHECK(out[4] == mov(walked(0x80), kA));
  CHECK(out[5] == ir::Type_instruction{ir::Inc{.dst = kY}});
}

TEST_CASE("walking_y leaves a loop entered by a branch from outside") {
  // A branch can't take the new load in front of it, since the load
  // sets the flags it reads.
  Instrs loop = string_loop();
  insert_at(loop, 0, {ir::Branch{.cond = ir::EQ{}, .target = ".done"}});
  CHECK(run(loop) == loop);
}

TEST_CASE("walking_y keeps the load of a store whose flags are read") {
  // STA (p),Y leaves the N and Z of its LDY #0, and the BNE reads them.
  Instrs loop = {mov(kA, kLo), ir::Label{.name = ".loop"}, mov(kA, through(0x80)),
                 ir::Branch{.cond = ir::NE{}, .target = ".loop"}, ir::Return{}};
  CHECK(run(loop) == loop);
}

TEST_CASE("walking_y leaves a pointer that is a user zero-page global") {
  // Its value after the function returns is visible, so it must be
  // stepped in memory.
  const ir::Type_operand lo = ir::Data{.name = "src", .offset = 0};
  const ir::Type_operand hi = ir::Data{.name = "src", .offset = 1};
  Instrs loop = {mov(kA, lo), ir::Label{.name = ".loop"}, mov(through(0x90), kA)};
  const Instrs inc = chain(lo, hi, ".done");
  loop.insert(loop.end(), inc.begin(), inc.end());
  loop.push_back(ir::Or{.src = imm(0), .dst = kA});
  loop.push_back(ir::Branch{.cond = ir::NE{}, .target = ".loop"});
  loop.push_back(ir::Return{});
  ir::Program prog{.top_level = {ir::Function{
                       .name = "f", .is_global = false, .instructions = loop}}};
  const c6502::passes::SymbolAddrs symbols = {{"src", 0x90}};
  prog = apply_walking_y(std::move(prog), &symbols);
  Instrs expected = loop;
  expected[2] = mov(walked(0x90), kA);
  insert_at(expected, 1, {mov(imm(0), kY)});
  CHECK(std::get<ir::Function>(prog.top_level[0]).instructions == expected);
}

namespace c6502::suite {
namespace {

// A walk of more than 256 bytes from an address that isn't on a page
// boundary, so Y wraps in the middle of the buffer and again near its
// end, and `p+1` has to step inside the loop.
TEST_CASE("walking_y: a long walk crosses pages") {
  const std::string src = R"c(
#include <stdint.h>
uint8_t buf[700];
static void fill(uint8_t *p, uint16_t n) {
    do {
        *p++ = (uint8_t)n;
    } while (--n != 0);
}
static uint16_t sum(const uint8_t *p, uint16_t n) {
    uint16_t s = 0;
    do {
        s += *p++;
    } while (--n != 0);
    return s;
}
int main(void) {
    fill(buf + 37, 600);
    return sum(buf, 700) % 1000u;
}
)c";
  // The sum of the low bytes of 1..600, in 16 bits.
  unsigned expected = 0;
  for (unsigned n = 1; n <= 600; ++n) {
    expected += n & 0xFF;
  }
  CHECK(build_sim(src, Pipeline::kOptimized).run().return_int() ==
        static_cast<int>((expected & 0xFFFF) % 1000));
}

// The string loop of `msg_print` in examples/ultima1/engine_text.c,
// without its call, over a string that crosses a page.
TEST_CASE("walking_y: a string loop stops at the terminator") {
  const std::string src = R"c(
#include <stdint.h>
uint8_t text[400];
static uint8_t count(const uint8_t *p) {
    uint8_t n = 0;
    uint8_t c;
    while ((c = *p++) != 0) {
        n += c;
    }
    return n;
}
int main(void) {
    for (uint16_t i = 0; i < 300; i++) {
        text[i] = (uint8_t)(i | 1);
    }
    text[300] = 0;
    return count(text + 5);
}
)c";
  unsigned expected = 0;
  for (unsigned i = 5; i < 300; ++i) {
    expected += (i | 1) & 0xFF;
  }
  CHECK(build_sim(src, Pipeline::kOptimized).run().return_int() ==
        static_cast<int>(expected & 0xFF));
}

}  // namespace
}  // namespace c6502::suite
