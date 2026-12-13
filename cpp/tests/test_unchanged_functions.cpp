// Tests of `UnchangedFunctions` and `rewrite_functions`, which let a pass
// of the peephole sweep skip the functions it left as they were.
#include <string>
#include <vector>

#include "asm_text.h"
#include "doctest.h"
#include "passes/asm_aliasing.h"
#include "passes/unchanged_functions.h"

namespace {

namespace ir = c6502::asm_ast;
using c6502::asm_text::top_level;
using c6502::passes::AsmContext;
using c6502::passes::NameSet;
using c6502::passes::UnchangedFunctions;
using c6502::passes::rewrite_functions;

const std::string kRet = "Return(false false false false)";

// Returns a program of the static `s` and the functions `f` and `g`,
// with `g_body` before `g`'s return.
ir::Program two_functions(const std::string& g_body = "") {
  return top_level(R"(StaticVariable("s" false []) Function("f" true [] [Mov(Data("s" 0) Reg(A) false) )" +
                   kRet + R"(]) Function("g" true [] [)" + g_body + " " + kRet + "])");
}

// Runs a rewrite that changes nothing and returns the names of the
// functions it was run on, with the pointer proof each was given.
std::vector<std::string> visited(ir::Program& prog, UnchangedFunctions* unchanged,
                                 std::vector<NameSet>* proofs = nullptr) {
  std::vector<std::string> out;
  prog = rewrite_functions(std::move(prog), AsmContext{}, unchanged,
                           [&](ir::Function& fn, const AsmContext& ctx) {
                             out.push_back(fn.name);
                             if (proofs != nullptr) {
                               proofs->push_back(*ctx.pointer_proof);
                             }
                             return false;
                           });
  return out;
}

}  // namespace

TEST_CASE("rewrite_functions gives each function the pointer proof of the program") {
  ir::Program prog = two_functions();
  std::vector<NameSet> proofs;
  CHECK(visited(prog, nullptr, &proofs) == std::vector<std::string>{"f", "g"});
  CHECK(proofs == std::vector<NameSet>{NameSet{"s"}, NameSet{"s"}});
}

TEST_CASE("rewrite_functions without a memo runs on every function every time") {
  ir::Program prog = two_functions();
  CHECK(visited(prog, nullptr) == std::vector<std::string>{"f", "g"});
  CHECK(visited(prog, nullptr) == std::vector<std::string>{"f", "g"});
}

TEST_CASE("rewrite_functions skips the functions an earlier run left as they were") {
  UnchangedFunctions memo;
  ir::Program prog = two_functions();
  CHECK(visited(prog, &memo) == std::vector<std::string>{"f", "g"});
  // Nothing changed the program since, so the run does nothing.
  CHECK(visited(prog, &memo).empty());
  // Another pass changes `g`, which leaves the proof as it was.
  prog = two_functions("Mov(Imm(1) Reg(A) false)");
  CHECK(visited(prog, &memo) == std::vector<std::string>{"g"});
  CHECK(visited(prog, &memo).empty());
}

TEST_CASE("rewrite_functions runs again on a function it changed") {
  UnchangedFunctions memo;
  ir::Program prog = two_functions("Mov(Imm(1) Reg(A) false)");
  std::vector<std::string> seen;
  const auto drop_g_load = [&](ir::Function& fn, const AsmContext&) {
    seen.push_back(fn.name);
    if (fn.name == "g" && fn.instructions.size() > 1) {
      fn.instructions.erase(fn.instructions.begin());
      return true;
    }
    return false;
  };
  prog = rewrite_functions(std::move(prog), AsmContext{}, &memo, drop_g_load);
  CHECK(seen == std::vector<std::string>{"f", "g"});
  CHECK(prog == two_functions());
  seen.clear();
  prog = rewrite_functions(std::move(prog), AsmContext{}, &memo, drop_g_load);
  CHECK(seen == std::vector<std::string>{"g"});
  seen.clear();
  prog = rewrite_functions(std::move(prog), AsmContext{}, &memo, drop_g_load);
  CHECK(seen.empty());
}

TEST_CASE("rewrite_functions forgets the functions when the pointer proof changes") {
  UnchangedFunctions memo;
  ir::Program prog = two_functions();
  CHECK(visited(prog, &memo) == std::vector<std::string>{"f", "g"});
  // `g` takes the address of `s`, so `s` leaves the proof, and `f`'s
  // result may differ.
  prog = two_functions(R"(Mov(ImmLabelLow("s" 0) Reg(A) false))");
  std::vector<NameSet> proofs;
  CHECK(visited(prog, &memo, &proofs) == std::vector<std::string>{"f", "g"});
  CHECK(proofs == std::vector<NameSet>{NameSet{}, NameSet{}});
}

TEST_CASE("rewrite_functions without a context skips the functions an earlier run left") {
  UnchangedFunctions memo;
  ir::Program prog = two_functions();
  std::vector<std::string> seen;
  const auto none = [&](ir::Function& fn) {
    seen.push_back(fn.name);
    return false;
  };
  prog = rewrite_functions(std::move(prog), &memo, none);
  CHECK(seen == std::vector<std::string>{"f", "g"});
  seen.clear();
  prog = two_functions(R"(Mov(ImmLabelLow("s" 0) Reg(A) false))");
  prog = rewrite_functions(std::move(prog), &memo, none);
  CHECK(seen == std::vector<std::string>{"g"});
}

TEST_CASE("PointerProofs gives the proof of the program it's given") {
  c6502::passes::PointerProofs proofs;
  ir::Program prog = two_functions();
  const auto first = proofs.of(prog);
  CHECK(*first == c6502::passes::unreachable_by_pointer(prog));
  CHECK(*first == NameSet{"s"});
  CHECK(proofs.of(prog).get() == first.get());
  CHECK(proofs.of(two_functions(R"(Mov(ImmLabelLow("s" 0) Reg(A) false))"))->empty());
  CHECK(*proofs.of(prog) == NameSet{"s"});
}
