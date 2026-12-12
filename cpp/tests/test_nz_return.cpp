// Under -O, a zp_abi function that returns a one-byte integer in A
// returns with N and Z set from it, and a caller branches on the result
// without testing it again (cpp/src/passes/nz_return.h).
#include <string>

#include "asm_ast.h"
#include "compile_case.h"
#include "doctest.h"
#include "errors.h"
#include "passes/nz_return.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

namespace ir = ::c6502::asm_ast;

std::string compile_s(const std::string& src) {
  const auto o = compile_main({"c6502", "-", "-S", "-O"}, src);
  REQUIRE(o.status.has_value());
  CHECK_MESSAGE(*o.status == 0, o.err());
  return o.out();
}

// Returns the text of `fn` in `out`, from its label to the blank line
// that ends it.
std::string body_of(const std::string& out, const std::string& fn) {
  const std::size_t at = out.find("\n" + fn + ":");
  REQUIRE(at != std::string::npos);
  const std::size_t end = out.find("\n\n", out.find("SUBROUTINE", at) + 12);
  return out.substr(at, end - at);
}

// Returns the link metadata's `def` line of `fn` in `out`.
std::string def_line(const std::string& out, const std::string& fn) {
  const std::size_t at = out.find("; def " + fn + " ");
  REQUIRE(at != std::string::npos);
  return out.substr(at, out.find('\n', at) - at);
}

ir::Type_operand reg(char r) {
  if (r == 'A') return ir::Reg{.reg = ir::A{}};
  if (r == 'X') return ir::Reg{.reg = ir::X{}};
  return ir::Reg{.reg = ir::Y{}};
}

ir::Program program(std::vector<ir::Type_instruction> instrs) {
  ir::Program prog;
  prog.top_level.push_back(
      ir::Function{.name = "f", .is_global = true, .params = {}, .instructions = std::move(instrs)});
  return prog;
}

std::string error_of(const ir::Program& prog, const passes::NameSet& promised) {
  try {
    passes::check_nz_returns(prog, promised);
  } catch (const InternalError& e) {
    return e.what();
  }
  return "no error";
}

}  // namespace

TEST_CASE("nz_return: a caller branches on an extern function's byte without testing it") {
  const std::string out = compile_s(
      "unsigned char next_key(void);\n"
      "void beep(void);\n"
      "void wait(void) { if (next_key()) beep(); }\n");
  const std::string wait = body_of(out, "wait");
  CHECK(contains(wait, "JSR   next_key\n   BEQ"));
  CHECK_FALSE(contains(wait, "ORA   #$00"));
  CHECK(contains(out, "; ext next_key params= nz=true\n"));
}

TEST_CASE("nz_return: a caller tests a byte from a function without the promise") {
  // A routine at a fixed address sets its flags as its code does.
  const std::string out = compile_s(
      "[[c6502::zp_abi, c6502::address(0x9000)]] unsigned char rdkey(void);\n"
      "void beep(void);\n"
      "void wait(void) { if (rdkey()) beep(); }\n");
  CHECK(contains(body_of(out, "wait"), "JSR   rdkey\n   ORA   #$00"));
  CHECK_FALSE(contains(out, "nz=true"));
}

TEST_CASE("nz_return: a function whose declaration names a register makes no promise") {
  // A routine written in assembly is declared with its registers named,
  // as Ultima I's prodos_mli is, and its code sets the flags as it does.
  const std::string out = compile_s(
      "[[c6502::zp_abi]] unsigned char mli(unsigned char call [[c6502::in_a]], "
      "void *params [[c6502::in_xy]]);\n"
      "unsigned char block[4];\n"
      "void beep(void);\n"
      "void close(void) { if (mli(0xCC, block)) beep(); }\n");
  CHECK(contains(body_of(out, "close"), "JSR   mli\n   ORA   #$00"));
  CHECK_FALSE(contains(out, "nz=true"));
}

TEST_CASE("nz_return: a function that ends in a call of a routine without the promise sets the flags") {
  const std::string out = compile_s(
      "[[c6502::zp_abi, c6502::address(0x9000)]] unsigned char rdkey(void);\n"
      "unsigned char key(void) { return rdkey(); }\n");
  CHECK(contains(body_of(out, "key"), "JSR   rdkey\n   TAX\n   RTS"));
  CHECK(def_line(out, "key").ends_with(" nz=true"));
}

TEST_CASE("nz_return: a function whose return loads A needs nothing more") {
  const std::string out = compile_s(
      "unsigned char tab[8];\n"
      "unsigned char at(unsigned char i) { return tab[i]; }\n");
  const std::string at = body_of(out, "at");
  CHECK(contains(at, "LDA   tab,X\n   RTS"));
  CHECK_FALSE(contains(at, "TAX\n   RTS"));
}

TEST_CASE("nz_return: a static function whose result no caller tests makes no promise") {
  const std::string out = compile_s(
      "unsigned char out;\n"
      "[[c6502::zp_abi]] static unsigned char twice(unsigned char v) { return v + v; }\n"
      "void use(unsigned char v) { out = twice(v); }\n");
  CHECK_FALSE(contains(def_line(out, "twice"), "nz=true"));
}

TEST_CASE("nz_return: a static function whose result a caller tests makes the promise") {
  const std::string out = compile_s(
      "unsigned char out;\n"
      "[[c6502::zp_abi]] static unsigned char odd(unsigned char v) { return v & 1; }\n"
      "void use(unsigned char v) { if (odd(v)) out = v; }\n");
  CHECK(def_line(out, "odd").ends_with(" nz=true"));
  CHECK_FALSE(contains(body_of(out, "use"), "ORA   #$00"));
}

TEST_CASE("nz_return: the result is right when the caller branches on the callee's flags") {
  const std::string src =
      "unsigned char tab[4] = {0, 0x80, 7, 0};\n"
      "[[c6502::zp_abi]] unsigned char at(unsigned char i) { unsigned char v = tab[i]; tab[3] = i; return v; }\n"
      "[[c6502::zp_abi]] signed char sat(unsigned char i) { return (signed char)at(i); }\n"
      "int main(void) {\n"
      "    int r = 0;\n"
      "    for (unsigned char i = 0; i < 3; i++) {\n"
      "        if (at(i)) r += 1;\n"
      "        if (sat(i) < 0) r += 10;\n"
      "    }\n"
      "    return r;\n"
      "}\n";
  const sim::SimResult r = build_sim(src, Pipeline::kOptimized).run(5'000'000);
  CHECK_FALSE(r.timed_out);
  CHECK(r.return_int_signed() == 12);
}

TEST_CASE("nz_return: a loop counter restored in X after the call keeps the caller's test") {
  // `loop_counter_to_x` keeps `i` in X and restores it with `LDX` right
  // after each call, which sets N and Z from X, so the `ORA #$00` before
  // the branch on `either`'s result has to stay.
  const std::string src =
      "unsigned char s[6] = {'a', 'x', 'b', 'y', 'b', 'a'};\n"
      "[[c6502::zp_abi]] static unsigned char is_a(unsigned char c) { return c == 'a'; }\n"
      "[[c6502::zp_abi]] static unsigned char either(unsigned char c) {\n"
      "    if (is_a(c)) return 1;\n"
      "    return c == 'b';\n"
      "}\n"
      "int main(void) {\n"
      "    int n = 0;\n"
      "    for (unsigned char i = 0; i != 6; i++) {\n"
      "        if (either(s[i])) n += 10;\n"
      "        if (!is_a(s[i])) n += 1;\n"
      "    }\n"
      "    return n;\n"
      "}\n";
  CHECK(contains(body_of(compile_s(src), "main"), "JSR   either\n   LDX   __local_main__i\n   ORA   #$00"));
  const sim::SimResult r = build_sim(src, Pipeline::kOptimized).run(5'000'000);
  CHECK_FALSE(r.timed_out);
  CHECK(r.return_int_signed() == 44);
}

TEST_CASE("nz_return: a tail jump to a noreturn function needs no TAX") {
  const std::string out = compile_s(
      "[[noreturn]] void restart(void);\n"
      "unsigned char steps;\n"
      "unsigned char step(unsigned char n) {\n"
      "    if (++steps == 3) restart();\n"
      "    return n + 1;\n"
      "}\n");
  const std::string step = body_of(out, "step");
  CHECK(contains(step, "JMP   restart"));
  CHECK_FALSE(contains(step, "JSR   restart"));
}

TEST_CASE("nz_return: check_nz_returns names a function whose return leaves other flags") {
  // `LDX #0` sets N and Z from X after A was loaded.
  const ir::Program prog = program({ir::Mov{.src = ir::Imm{.value = 5}, .dst = reg('A')},
                                    ir::Mov{.src = ir::Imm{.value = 0}, .dst = reg('X')},
                                    ir::Return{.save_a = true}});
  CHECK(error_of(prog, {"f"}) ==
        "function 'f' promises to return its byte with N and Z set from it, and one of its "
        "returns doesn't");
  CHECK(error_of(prog, {}) == "no error");
  const ir::Program fixed = passes::apply_nz_returns(prog, {"f"});
  const auto& instrs = std::get<ir::Function>(fixed.top_level[0]).instructions;
  REQUIRE(instrs.size() == 4);
  CHECK(instrs[2] == ir::Type_instruction{ir::Mov{.src = reg('A'), .dst = reg('X')}});
  CHECK(error_of(fixed, {"f"}) == "no error");
}

TEST_CASE("nz_return: a move of a register to itself leaves the flags") {
  // `Mov(X, X)` emits nothing, so the flags at the return are the
  // `CMP #5`'s.
  const ir::Program prog = program({ir::Mov{.src = ir::Data{.name = "v", .offset = 0}, .dst = reg('A')},
                                    ir::Compare{.left = reg('A'), .right = ir::Imm{.value = 5}},
                                    ir::Mov{.src = reg('X'), .dst = reg('X')},
                                    ir::Return{.save_a = true}});
  CHECK(error_of(prog, {"f"}) != "no error");
  const ir::Program fixed = passes::apply_nz_returns(prog, {"f"});
  CHECK(error_of(fixed, {"f"}) == "no error");
  CHECK(fixed != prog);
}

TEST_CASE("nz_return: a store through a pointer and a label are followed") {
  // `STA (p),Y` with its `LDY #0` sets the flags from Y, and the path
  // that skips it doesn't, so the return after the label needs a `TAX`.
  const ir::Program prog = program({
      ir::Mov{.src = ir::Data{.name = "v", .offset = 0}, .dst = reg('A')},
      ir::Branch{.cond = ir::EQ{}, .target = ".skip"},
      ir::Mov{.src = reg('A'), .dst = ir::Indirect{.offset = 0}},
      ir::Label{.name = ".skip"},
      ir::Return{.save_a = true},
  });
  CHECK(error_of(prog, {"f"}) != "no error");
  const ir::Program fixed = passes::apply_nz_returns(prog, {"f"});
  CHECK(error_of(fixed, {"f"}) == "no error");
  const ir::Program plain = program({
      ir::Mov{.src = ir::Data{.name = "v", .offset = 0}, .dst = reg('A')},
      ir::Branch{.cond = ir::EQ{}, .target = ".skip"},
      ir::Mov{.src = reg('A'), .dst = ir::Data{.name = "w", .offset = 0}},
      ir::Label{.name = ".skip"},
      ir::Return{.save_a = true},
  });
  CHECK(error_of(plain, {"f"}) == "no error");
  CHECK(passes::apply_nz_returns(plain, {"f"}) == plain);
}

TEST_CASE("nz_return: a shared tail that branches on its caller's flags passes them on") {
  // `f@tail0` stands for a tail that `shared_tails` split off `f`, which
  // starts with a `BEQ` on the flags of `f`'s `AND`.
  ir::Program prog = program({
      ir::Mov{.src = ir::Data{.name = "w", .offset = 1}, .dst = reg('A')},
      ir::And{.src = ir::Imm{.value = 4}, .dst = reg('A')},
      ir::Jump{.target = "f@tail0", .reg_args = {}},
  });
  prog.top_level.push_back(ir::Function{
      .name = "f@tail0",
      .is_global = false,
      .params = {},
      .instructions = {ir::Branch{.cond = ir::EQ{}, .target = ".end"},
                       ir::Mov{.src = ir::Imm{.value = 1}, .dst = reg('A')},
                       ir::Label{.name = ".end"}, ir::Return{.save_a = true}}});
  CHECK(error_of(prog, {"f"}) == "no error");
  // Entered after a store through a pointer, the same tail returns with
  // the flags of the `LDY #0`.
  ir::Program bad = prog;
  std::get<ir::Function>(bad.top_level[0]).instructions.insert(
      std::get<ir::Function>(bad.top_level[0]).instructions.begin() + 2,
      ir::Mov{.src = reg('A'), .dst = ir::Indirect{.offset = 0}});
  CHECK(error_of(bad, {"f"}) != "no error");
}

TEST_CASE("nz_return: a tail call of a function without the promise becomes a call") {
  const ir::Program prog = program({ir::Jump{.target = "g", .reg_args = {}}});
  const ir::Program fixed = passes::apply_nz_returns(prog, {"f"});
  const auto& instrs = std::get<ir::Function>(fixed.top_level[0]).instructions;
  REQUIRE(instrs.size() == 3);
  CHECK(std::get<ir::Call>(instrs[0]).name == "g");
  CHECK(instrs[1] == ir::Type_instruction{ir::Mov{.src = reg('A'), .dst = reg('X')}});
  CHECK(std::holds_alternative<ir::Return>(instrs[2]));
  CHECK(passes::apply_nz_returns(prog, {"f", "g"}) == prog);
}

}  // namespace c6502::suite
