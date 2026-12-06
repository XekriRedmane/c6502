// The tables of `apply_jump_tables` whose cases only call a function.
// The entries name the functions, the dispatch pushes the code after
// the switch as `return_to`, and every other case pops that address.
#include <string>
#include <vector>

#include "asm_text.h"
#include "compile_case.h"
#include "doctest.h"
#include "passes/asm_context.h"
#include "passes/copy_through_index.h"
#include "passes/jump_table.h"
#include "sim_case.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;

// A switch on `n` with a case for each of 0 to 8, whose bodies are
// `bodies[k]` after the label `.c<k>`, and a default that calls `huh`
// and falls into `.brk`, the switch's continuation.
std::string switch_of(const std::vector<std::string>& bodies) {
  std::string chain = R"(Mov(Data("n" 0) Reg(A) false) )";
  std::string cases;
  for (std::size_t k = 0; k < bodies.size(); ++k) {
    const std::string v = std::to_string(k);
    chain += "Compare(Reg(A) Imm(" + v + ")) Branch(EQ \".c" + v + "\") ";
    cases += "Label(\".c" + v + "\") " + bodies[k] + " ";
  }
  return chain + R"(Jump(".def" []) )" + cases +
         R"(Label(".def") Call("huh" [] [] None) Label(".brk") Return(false false false))";
}

std::string call_case(int k) {
  return "Call(\"f" + std::to_string(k) + "\" [] [] None) Jump(\".brk\" [])";
}

std::string run(const std::vector<std::string>& bodies) {
  return instructions(c6502::passes::apply_jump_tables(program(switch_of(bodies))));
}

}  // namespace

TEST_CASE("jump_tables names the functions of cases that only call one, and returns to the switch's end") {
  std::vector<std::string> bodies;
  for (int k = 0; k < 9; ++k) {
    bodies.push_back(call_case(k));
  }
  CHECK(run(bodies) == expect(R"(
    Mov(Data("n" 0) Reg(A) false)
    Compare(Reg(A) Imm(9))
    Branch(CS ".def")
    JumpTable(".jtab@0" "Y" 0 ["f0" "f1" "f2" "f3" "f4" "f5" "f6" "f7" "f8"] ".brk")
    Label(".def")
    Call("huh" [] [] None)
    Label(".brk")
    Return(false false false)
  )"));
}

TEST_CASE("jump_tables pops the pushed address at the start of a case only the table enters, and through a stub otherwise") {
  std::vector<std::string> bodies;
  for (int k = 0; k < 7; ++k) {
    bodies.push_back(call_case(k));
  }
  // Case 7 falls into case 8, so code other than the table enters
  // case 8.
  bodies.emplace_back(R"(Mov(Imm(1) Data("m" 0) false))");
  bodies.emplace_back(R"(Mov(Imm(2) Data("m" 0) false) Jump(".brk" []))");
  CHECK(run(bodies) == expect(R"(
    Mov(Data("n" 0) Reg(A) false)
    Compare(Reg(A) Imm(9))
    Branch(CS ".def")
    JumpTable(".jtab@0" "Y" 0 ["f0" "f1" "f2" "f3" "f4" "f5" "f6" ".c7" ".jtpop@1"] ".brk")
    Label(".jtpop@1")
    Pop(Reg(A))
    Pop(Reg(A))
    Jump(".c8" [])
    Label(".c7")
    Pop(Reg(A))
    Pop(Reg(A))
    Mov(Imm(1) Data("m" 0) false)
    Label(".c8")
    Mov(Imm(2) Data("m" 0) false)
    Jump(".brk" [])
    Label(".def")
    Call("huh" [] [] None)
    Label(".brk")
    Return(false false false)
  )"));
}

TEST_CASE("jump_tables keeps the stubs when the pops would cost more than they save") {
  std::vector<std::string> bodies;
  for (int k = 0; k < 9; ++k) {
    bodies.push_back(k < 2 ? call_case(k)
                           : "Mov(Imm(" + std::to_string(k) + R"() Data("m" 0) false) Jump(".brk" []))");
  }
  const std::string out = run(bodies);
  CHECK(out.find("JumpTable") != std::string::npos);
  CHECK(out.find("Pop") == std::string::npos);
  CHECK(out.find(R"(Call("f0" [] [] None))") != std::string::npos);
}

// A case that only jumps to a function costs its pops and the 3 bytes
// that short jumps would save by naming the function in the table. The
// push and the five such cases here cost 31 bytes, and the four
// call-only stubs save 24.
TEST_CASE("jump_tables counts a case that only jumps to a function as the stub short jumps would drop") {
  std::vector<std::string> bodies;
  for (int k = 0; k < 9; ++k) {
    bodies.push_back(k < 4 ? call_case(k) : "Jump(\"g" + std::to_string(k) + "\" [])");
  }
  const std::string out = run(bodies);
  CHECK(out.find("JumpTable") != std::string::npos);
  CHECK(out.find("Pop") == std::string::npos);
}

// A zp_abi callee whose parameter is in X or Y reads that register at
// its `JSR` (`Call.reg_args`). Named in the table, the call is no
// longer in the function, so the register walks would find the
// register dead at the dispatch, and a pass after the tables could
// clobber it between where it's set and the dispatch.
TEST_CASE("jump_tables keeps the stub of a case whose call reads X or Y") {
  for (const char* reg : {"X", "Y"}) {
    INFO(reg);
    std::vector<std::string> bodies;
    for (int k = 0; k < 9; ++k) {
      bodies.push_back(k == 0 ? std::string("Call(\"f0\" [\"") + reg + "\"] [] None) Jump(\".brk\" [])"
                              : call_case(k));
    }
    const std::string out = run(bodies);
    CHECK(out.find(R"(["f0" )") == std::string::npos);
    CHECK(out.find(std::string("Call(\"f0\" [\"") + reg + "\"] [] None)") != std::string::npos);
  }
}

TEST_CASE("jump_tables keeps the register an argument of a case's call holds at the dispatch") {
  // X holds f0's argument across the dispatch, while A is parked around
  // a copy that copy_through_index would make through a dead X.
  std::vector<std::string> bodies;
  for (int k = 0; k < 9; ++k) {
    bodies.push_back(k == 0 ? R"(Call("f0" ["X"] [] None) Jump(".brk" []))" : call_case(k));
  }
  const std::string text =
      R"(Mov(Imm(5) Reg(X) false) Mov(Data("n" 0) Reg(A) false)
         Mov(Reg(A) Data("__local_f__t" 0) false) Mov(Data("m" 0) Reg(A) false)
         Mov(Reg(A) Data("d" 0) false) )" +
      switch_of(bodies).replace(0, std::string(R"(Mov(Data("n" 0) Reg(A) false) )").size(),
                                R"(Mov(Data("__local_f__t" 0) Reg(A) false) )");
  const auto tables = c6502::passes::apply_jump_tables(program(text));
  const std::string out = instructions(
      c6502::passes::apply_copy_through_index(tables, c6502::passes::AsmContext{}));
  CHECK(out.find(R"(Mov(Data("m" 0) Reg(X) false))") == std::string::npos);
  CHECK(out.find(R"(Mov(Imm(5) Reg(X) false))") != std::string::npos);
}

TEST_CASE("jump_tables leaves a case that sets its call's argument register first as it is") {
  std::vector<std::string> bodies;
  for (int k = 0; k < 9; ++k) {
    bodies.push_back(k == 0 ? R"(Mov(Imm(7) Reg(X) false) Call("f0" ["X"] [] None) Jump(".brk" []))"
                            : call_case(k));
  }
  const std::string out = run(bodies);
  CHECK(out.find("Mov(Imm(7) Reg(X) false)\nCall(\"f0\" [\"X\"] [] None)") != std::string::npos);
  CHECK(out.find(R"(["f0" )") == std::string::npos);
}

TEST_CASE("jump_tables returns to no function that a register is passed to") {
  // `JSR f; JMP g` with g reading X: through the table, the walk at the
  // dispatch wouldn't see g's read, which f may leave X for.
  std::vector<std::string> bodies;
  for (int k = 0; k < 9; ++k) {
    bodies.push_back("Call(\"f" + std::to_string(k) + R"(" [] ["X"] None) Jump("g" ["X"]))");
  }
  const std::string out = run(bodies);
  CHECK(out.find("JumpTable") != std::string::npos);
  CHECK(out.find(R"(] "g")") == std::string::npos);
}

namespace c6502::suite {

// A command loop whose cases mostly call a handler. Every lap goes
// through the table, so a case that left the pushed address on the
// stack would overflow it within 128 laps.
TEST_CASE("jump_tables: a dispatch loop with call-only cases runs as without -O") {
  const std::string src = R"c(
unsigned char acc;
unsigned char laps;
void h0(void) { acc += 1; }
void h1(void) { acc += 3; }
void h2(void) { acc ^= 0x55; }
void h3(void) { acc -= 7; }
void h4(void) { acc += acc; }
void h5(void) { acc += 11; }
void h6(void) { acc = (unsigned char)(acc >> 1); }
void huh(void) { acc += 100; }
void step(unsigned char cmd) {
    switch (cmd) {
    case 0: h0(); break;
    case 1: h1(); break;
    case 2: h2(); break;
    case 3: h3(); break;
    case 4: h4(); break;
    case 5: h5(); break;
    case 6: h6(); break;
    case 7: acc += 7; laps += 1; break;
    case 9: acc ^= laps; break;
    default: huh(); break;
    }
    laps += 1;
}
int main(void) {
    for (unsigned int i = 0; i < 600; i++) {
        step((unsigned char)(i % 11));
    }
    return acc * 256 + laps;
}
)c";
  const std::string text = codegen(src, true);
  CHECK(contains(text, "LDA   #>("));
  const auto plain = build_sim(src, false).run().return_int();
  CHECK(build_sim(src, true).run().return_int() == plain);
}

namespace {

// A linear congruential generator, so that the programs are the same
// on every platform.
struct Lcg {
  unsigned long long state;
  unsigned next(unsigned n) {
    state = state * 6364136223846793005ULL + 1442695040888963407ULL;
    return static_cast<unsigned>((state >> 33) % n);
  }
};

// Returns a program whose `step` dispatches on a byte through a switch
// of 6 to 14 cases of random kinds: a call that breaks, a call with an
// argument, an assignment, a call that falls into the next case, a
// return, a call that returns, a call under a condition, and an empty
// case. `main` calls `step` 300 times, so a case that left an address
// on the hardware stack would overflow it.
std::string dispatch_program(unsigned seed) {
  Lcg r{seed * 2654435761ULL + 1};
  std::string src =
      "unsigned char acc;\nunsigned char laps;\n"
      "void huh(void) { acc += 100; }\n"
      "unsigned char k(unsigned char x) { acc ^= x; return acc; }\n";
  const char* const ops[] = {"acc += 1", "acc += 3", "acc ^= 0x55", "acc -= 7",
                             "acc += acc", "acc += 11", "acc = (unsigned char)(acc >> 1)",
                             "laps += 2"};
  for (int h = 0; h < 8; ++h) {
    src += "void h" + std::to_string(h) + "(void) { " + ops[h] + "; }\n";
  }
  const unsigned span = 16;
  std::vector<bool> used(span, false);
  const unsigned n = 6 + r.next(9);
  std::string cases;
  for (unsigned c = 0, placed = 0; placed < n && c < 64; ++c) {
    const unsigned v = r.next(span);
    if (used[v]) {
      continue;
    }
    used[v] = true;
    placed += 1;
  }
  std::vector<unsigned> values;
  for (unsigned v = 0; v < span; ++v) {
    if (used[v]) {
      values.push_back(v);
    }
  }
  for (std::size_t i = 0; i < values.size(); ++i) {
    const std::string v = std::to_string(values[i]);
    const std::string h = "h" + std::to_string(r.next(8)) + "()";
    std::string body;
    // Half the cases only call a function, so that most switches take
    // the form under test.
    switch (r.next(i + 1 < values.size() ? 15 : 14)) {
      case 0:
      case 1:
      case 2:
      case 3:
      case 4:
      case 5:
      case 6:
        body = h + "; break;";
        break;
      case 7:
        body = "k(" + v + "); break;";
        break;
      case 8:
        body = "acc += " + v + "; break;";
        break;
      case 9:
        body = "return;";
        break;
      case 10:
        body = h + "; return;";
        break;
      case 11:
        body = "if (acc & 1) { " + h + "; break; } acc ^= " + v + "; break;";
        break;
      case 12:
        body = "break;";
        break;
      default:
        body = h + ";";
        break;
    }
    cases += "    case " + v + ": " + body + "\n";
  }
  switch (r.next(3)) {
    case 0:
      cases += "    default: huh(); break;\n";
      break;
    case 1:
      cases += "    default: acc += 3; break;\n";
      break;
    default:
      break;
  }
  const char* const tails[] = {"laps += 1;", "h0();", ""};
  src += "void step(unsigned char cmd) {\n    switch (cmd) {\n" + cases + "    }\n    " +
         tails[r.next(3)] + "\n}\n";
  src += "int main(void) {\n"
         "    for (unsigned int i = 0; i < 300; i++) step((unsigned char)((i * 7 + 3) % 19));\n"
         "    return acc * 256 + laps;\n}\n";
  return src;
}

}  // namespace

TEST_CASE("jump_tables: random dispatch switches run as without -O") {
  int resumed = 0;
  for (unsigned seed = 0; seed < 60; ++seed) {
    const std::string src = dispatch_program(seed);
    INFO(src);
    resumed += contains(codegen(src, true), "LDA   #>(") ? 1 : 0;
    const auto plain = build_sim(src, false).run().return_int();
    CHECK(build_sim(src, true).run().return_int() == plain);
  }
  // A quarter of the programs or more take the form under test, or the
  // run would test little of it.
  CHECK(resumed >= 15);
}

}  // namespace c6502::suite
