// Tail calls through a function pointer (passes/indirect_jump.h).
#include <memory>
#include <string>
#include <vector>

#include "asm_ast.h"
#include "compile_case.h"
#include "doctest.h"
#include "passes/indirect_jump.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

namespace ir = ::c6502::asm_ast;

ir::Type_operand data(const std::string& name, int offset) {
  return ir::Data{.name = name, .offset = offset};
}

ir::Type_operand reg_a() { return ir::Reg{.reg = ir::A{}}; }

ir::Type_instruction mov(ir::Type_operand src, ir::Type_operand dst) {
  return ir::Mov{.src = std::move(src), .dst = std::move(dst), .is_volatile = false};
}

ir::Type_instruction icall_jump() { return ir::Jump{.target = "icall", .reg_args = {}}; }

// `LDA lo; STA DPTR; LDA hi; STA DPTR+1`.
std::vector<ir::Type_instruction> staging(const ir::Type_operand& lo, const ir::Type_operand& hi) {
  return {mov(lo, reg_a()), mov(reg_a(), data("DPTR", 0)), mov(hi, reg_a()),
          mov(reg_a(), data("DPTR", 1))};
}

std::vector<ir::Type_instruction> run_pass(std::vector<ir::Type_instruction> body,
                                           const passes::AsmContext& ctx = {}) {
  ir::Program prog;
  prog.top_level.push_back(ir::Function{.name = "f", .is_global = true, .params = {},
                                        .instructions = std::move(body)});
  prog = passes::apply_indirect_jumps(std::move(prog), ctx);
  return std::get<ir::Function>(prog.top_level.at(0)).instructions;
}

passes::AsmContext fixed_at(asdl::Int addr) {
  passes::AsmContext ctx;
  ctx.fixed = std::make_shared<const passes::SymbolAddrs>(passes::SymbolAddrs{{"vec", addr}});
  return ctx;
}

TEST_CASE("indirect_jumps: a copy of a pointer at a fixed address into DPTR becomes JMP (ptr)") {
  std::vector<ir::Type_instruction> body = staging(data("vec", 0), data("vec", 1));
  body.push_back(icall_jump());
  const auto out = run_pass(body, fixed_at(0x1300));
  REQUIRE(out.size() == 1);
  CHECK(out[0] == ir::Type_instruction(ir::JumpIndirect{.src = data("vec", 0)}));
}

TEST_CASE("indirect_jumps: a zero-page pair goes straight to JMP ($zp)") {
  std::vector<ir::Type_instruction> body =
      staging(ir::ZP{.address = 0x80, .offset = 0}, ir::ZP{.address = 0x80, .offset = 1});
  body.push_back(icall_jump());
  const auto out = run_pass(body);
  REQUIRE(out.size() == 1);
  CHECK(out[0] == ir::Type_instruction(ir::JumpIndirect{.src = ir::ZP{.address = 0x80, .offset = 0}}));
}

TEST_CASE("indirect_jumps: a pointer that isn't a static pair keeps its copy and jumps through DPTR") {
  const ir::Type_instruction through_dptr = ir::JumpIndirect{.src = data("DPTR", 0)};
  SUBCASE("from the frame") {
    std::vector<ir::Type_instruction> body = staging(ir::Frame{.offset = 3}, ir::Frame{.offset = 4});
    body.push_back(icall_jump());
    const auto out = run_pass(body);
    REQUIRE(out.size() == 5);
    CHECK(out[4] == through_dptr);
  }
  SUBCASE("from two objects") {
    std::vector<ir::Type_instruction> body = staging(data("a", 0), data("b", 1));
    body.push_back(icall_jump());
    CHECK(run_pass(body).size() == 5);
  }
  SUBCASE("with a label between the copy and the jump") {
    std::vector<ir::Type_instruction> body = staging(data("vec", 0), data("vec", 1));
    body.push_back(ir::Label{.name = ".join"});
    body.push_back(icall_jump());
    const auto out = run_pass(body, fixed_at(0x1300));
    REQUIRE(out.size() == 6);
    CHECK(out[5] == through_dptr);
  }
  SUBCASE("at a fixed address whose low byte is $FF") {
    std::vector<ir::Type_instruction> body = staging(data("vec", 0), data("vec", 1));
    body.push_back(icall_jump());
    const auto out = run_pass(body, fixed_at(0x12FF));
    REQUIRE(out.size() == 5);
    CHECK(out[4] == through_dptr);
  }
  SUBCASE("in a static that the assembler places") {
    std::vector<ir::Type_instruction> body = staging(data("vec", 0), data("vec", 1));
    body.push_back(icall_jump());
    const auto out = run_pass(body);
    REQUIRE(out.size() == 5);
    CHECK(out[4] == through_dptr);
  }
  SUBCASE("at zero page's last byte") {
    std::vector<ir::Type_instruction> body =
        staging(ir::ZP{.address = 0xFF, .offset = 0}, ir::ZP{.address = 0x100, .offset = 0});
    body.push_back(icall_jump());
    const auto out = run_pass(body);
    REQUIRE(out.size() == 5);
    CHECK(out[4] == through_dptr);
  }
}

TEST_CASE("indirect_jumps: a direct tail call stays a JMP") {
  const auto out = run_pass({ir::Jump{.target = "g", .reg_args = {}}});
  REQUIRE(out.size() == 1);
  CHECK(out[0] == ir::Type_instruction(ir::Jump{.target = "g", .reg_args = {}}));
}

// `vhandler` and `handler` are in zero page, where the compiler places
// them, and `rhandler` is in the RAM that the assembler places.
const char* const kTailThroughPointers = R"c(
    typedef int (*fn_t)(int);
    typedef void (*vfn_t)(void);
    fn_t handler [[c6502::zeropage]];
    vfn_t vhandler [[c6502::zeropage]];
    vfn_t rhandler;
    unsigned char counter;
    int twice(int x) { return x * 2 + counter; }
    void bump(void) { counter += 5; }
    void call_v(void) { vhandler(); }
    void call_r(void) { rhandler(); }
    int call_h(void) { return handler(20); }
    int main(void) {
        handler = twice;
        vhandler = bump;
        rhandler = bump;
        call_v();
        call_r();
        return call_h();
    }
)c";

TEST_CASE("indirect_jumps: a tail call through a zero-page pointer is JMP (ptr) and runs") {
  const std::string text = codegen(kTailThroughPointers, true);
  const std::vector<std::string> call_v = function_body(text, "call_v");
  REQUIRE(call_v.size() == 1);
  CHECK(call_v[0] == "JMP (vhandler)");
  CHECK(function_body(text, "call_h").back() == "JMP (handler)");
  const std::vector<std::string> call_r = function_body(text, "call_r");
  CHECK(call_r.back() == "JMP (DPTR)");
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(kTailThroughPointers, optimize).run().return_int() == 20 * 2 + 10);
  }
}

TEST_CASE("indirect_jumps: an extern zero-page pointer keeps its copy unless it has an address") {
  // Another file places an `extern` pointer without an address, so the
  // unit's provisional address for it may not be the one it ends at.
  const std::string src = R"c(
    typedef void (*vfn_t)(void);
    extern vfn_t vhandler [[c6502::zeropage%s]];
    void call_v(void) { vhandler(); }
)c";
  const std::string unplaced = src.substr(0, src.find("%s")) + src.substr(src.find("%s") + 2);
  CHECK(function_body(codegen(unplaced, true), "call_v").back() == "JMP (DPTR)");
  const std::string at_40 =
      src.substr(0, src.find("%s")) + "(0x40)" + src.substr(src.find("%s") + 2);
  CHECK(function_body(codegen(at_40, true), "call_v") ==
        std::vector<std::string>{"JMP (vhandler)"});
}

TEST_CASE("indirect_jumps: a pointer at a fixed address on $xxFF keeps the copy into DPTR") {
  const std::string src =
      "typedef void (*vfn_t)(void);\n"
      "extern vfn_t vec [[c6502::address(%d)]];\n"
      "void call_v(void) { vec(); }\n"
      "int main(void) { call_v(); return 0; }\n";
  CHECK(function_body(codegen(format_d(src, {0x1300}), true), "call_v") ==
        std::vector<std::string>{"JMP (vec)"});
  const std::vector<std::string> body =
      function_body(codegen(format_d(src, {0x12FF}), true), "call_v");
  REQUIRE(body.size() == 5);
  CHECK(body.back() == "JMP (DPTR)");
}

}  // namespace
}  // namespace c6502::suite
