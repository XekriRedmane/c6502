#include <string>
#include <vector>

#include "asm_ast.h"
#include "doctest.h"
#include "passes/test_before_step.h"

namespace ir = c6502::asm_ast;

namespace {

using Instrs = std::vector<ir::Type_instruction>;

const ir::Type_operand kA = ir::Reg{.reg = ir::A{}};
const ir::Type_operand kY = ir::Reg{.reg = ir::Y{}};
const ir::Type_operand kLo = ir::Data{.name = "__local_f__p_0", .offset = 0};
const ir::Type_operand kHi = ir::Data{.name = "__local_f__p_1", .offset = 0};
const c6502::passes::SymbolAddrs kSymbols = {{"__local_f__p_0", 0x80},
                                             {"__local_f__p_1", 0x81}};

ir::Type_instruction mov(ir::Type_operand src, ir::Type_operand dst) {
  return ir::Mov{.src = src, .dst = dst};
}

ir::Type_operand imm(int v) { return ir::Imm{.value = v}; }

ir::Type_operand through(int address) { return ir::IndirectZp{.address = address, .offset = 0}; }

Instrs chain(const ir::Type_operand& lo, const ir::Type_operand& hi, const std::string& done) {
  return {ir::Inc{.dst = lo}, ir::Branch{.cond = ir::NE{}, .target = done}, ir::Inc{.dst = hi},
          ir::Label{.name = done}};
}

void insert_at(Instrs& v, std::size_t at, const Instrs& items) {
  v.insert(v.begin() + static_cast<std::ptrdiff_t>(at), items.begin(), items.end());
}

}  // namespace

namespace {

Instrs run_test_before_step(const Instrs& instrs) {
  ir::Program prog{.top_level = {ir::Function{
                       .name = "f", .is_global = false, .instructions = instrs}}};
  prog = c6502::passes::apply_test_before_step(std::move(prog), &kSymbols);
  return std::get<ir::Function>(prog.top_level[0]).instructions;
}

// The loop of `msg_print`, with a call that writes Y:
//
// .loop:
//     LDA (p),Y         (IndirectZp, with its LDY #0)
//     STA c
//     <step>
//     ORA #0
//     BEQ .break
//     JSR putch
//     JMP .loop
// .break:
//     <at_break>
//     RTS
Instrs print_loop(const Instrs& step, const Instrs& at_break = {}) {
  Instrs out = {ir::Label{.name = ".loop"}, mov(through(0x80), kA),
                mov(kA, ir::Data{.name = "c", .offset = 0})};
  out.insert(out.end(), step.begin(), step.end());
  out.push_back(ir::Or{.src = imm(0), .dst = kA});
  out.push_back(ir::Branch{.cond = ir::EQ{}, .target = ".break"});
  out.push_back(ir::Call{.name = "putch"});
  out.push_back(ir::Jump{.target = ".loop"});
  out.push_back(ir::Label{.name = ".break"});
  out.insert(out.end(), at_break.begin(), at_break.end());
  out.push_back(ir::Return{});
  return out;
}

}  // namespace

TEST_CASE("test_before_step tests the byte read before stepping the pointer") {
  const Instrs step = chain(kLo, kHi, ".done");
  Instrs expected = {ir::Label{.name = ".loop"}, mov(through(0x80), kA),
                     mov(kA, ir::Data{.name = "c", .offset = 0}),
                     ir::Branch{.cond = ir::EQ{}, .target = ".break"}};
  expected.insert(expected.end(), step.begin(), step.end());
  const Instrs rest = {ir::Call{.name = "putch"}, ir::Jump{.target = ".loop"},
                       ir::Label{.name = ".break"}, ir::Return{}};
  expected.insert(expected.end(), rest.begin(), rest.end());
  CHECK(run_test_before_step(print_loop(step)) == expected);
}

TEST_CASE("test_before_step moves a step of Y") {
  // After walking_y, the step is INY; BNE; INC p+1.
  const Instrs step = chain(kY, kHi, ".done");
  const Instrs out = run_test_before_step(print_loop(step));
  REQUIRE(out.size() == print_loop(step).size() - 1);
  CHECK(out[3] == ir::Type_instruction{ir::Branch{.cond = ir::EQ{}, .target = ".break"}});
  CHECK(out[4] == ir::Type_instruction{ir::Inc{.dst = kY}});
}

TEST_CASE("test_before_step leaves a step whose pointer is read at the branch's target") {
  const Instrs loop =
      print_loop(chain(kLo, kHi, ".done"), {mov(kHi, ir::Data{.name = "end", .offset = 0})});
  CHECK(run_test_before_step(loop) == loop);
}

TEST_CASE("test_before_step leaves a step of Y when Y is read at the target") {
  const Instrs loop =
      print_loop(chain(kY, kHi, ".done"), {mov(kY, ir::Data{.name = "end", .offset = 0})});
  CHECK(run_test_before_step(loop) == loop);
}

TEST_CASE("test_before_step leaves a step whose flags are read after the branch") {
  Instrs loop = print_loop(chain(kLo, kHi, ".done"));
  insert_at(loop, 9, {ir::Branch{.cond = ir::MI{}, .target = ".break"}});
  CHECK(run_test_before_step(loop) == loop);
}

TEST_CASE("test_before_step leaves a test whose flags came from elsewhere") {
  // An INC of a byte between the load and the step sets N and Z from
  // that byte, so the ORA #0 is what tests A.
  Instrs loop = print_loop(chain(kLo, kHi, ".done"));
  insert_at(loop, 3, {ir::Inc{.dst = ir::Data{.name = "count", .offset = 0}}});
  CHECK(run_test_before_step(loop) == loop);
}

TEST_CASE("test_before_step leaves a test after a move of A to itself") {
  // `Mov(A, A)` emits nothing, so the flags before the step are the
  // `CMP #5`'s.
  Instrs loop = print_loop(chain(kLo, kHi, ".done"));
  insert_at(loop, 3, {ir::Compare{.left = kA, .right = imm(5)}, mov(kA, kA)});
  CHECK(run_test_before_step(loop) == loop);
}

