// Tests of the choice and the order that `apply_fall_through_order`
// (src/passes/fall_through_order.*) gives the functions of a unit.
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "asm_text.h"
#include "doctest.h"
#include "passes/fall_through_order.h"

namespace {

namespace ir = c6502::asm_ast;
using namespace c6502::passes;
using c6502::asm_text::top_level;

// A function `name` that loads A and then ends in `end`.
std::string fn(const std::string& name, const std::string& end) {
  return R"(Function(")" + name + R"(" true [] [Mov(Imm(1) Reg(A) false) )" + end + "])";
}

std::string jump(const std::string& target) { return R"(Jump(")" + target + R"(" []))"; }

const std::string kReturn = "Return(false false false false)";

struct Result {
  // The names in the new order, with `-` after each function whose
  // final `JMP` was dropped.
  std::string order;
  FallThroughs falls;
};

Result run(const std::string& text, const SectionInfos& sections = {},
           const NameSet& merged = {}) {
  const ir::Program in = top_level(text);
  std::map<std::string, std::size_t> sizes;
  for (const auto& tl : in.top_level) {
    if (const auto* f = std::get_if<ir::Function>(&tl)) sizes[f->name] = f->instructions.size();
  }
  FallThroughs falls;
  const ir::Program out = apply_fall_through_order(in, sections, merged, &falls);
  std::string order;
  for (const auto& tl : out.top_level) {
    if (const auto* f = std::get_if<ir::Function>(&tl)) {
      const bool dropped = sizes.at(f->name) == f->instructions.size() + 1;
      order += f->name + (dropped ? "- " : " ");
    } else {
      order += std::get<ir::StaticVariable>(tl).name + " ";
    }
  }
  return {order, falls};
}

}  // namespace

TEST_CASE("fall_through_order: a chain runs on from function to function") {
  // c is called by b and b by a, each as its last instruction, so the
  // chain goes where a is, and the object d stays in its place.
  const Result r = run(fn("c", kReturn) + R"( StaticVariable("d" true [ZeroInit(1)]) )" +
                       fn("a", jump("b")) + fn("b", jump("c")));
  CHECK(r.order == "d a- b- c ");
  CHECK(r.falls == FallThroughs{{"a", "b"}, {"b", "c"}});
}

TEST_CASE("fall_through_order: the first of several callers runs on into the callee") {
  const Result r = run(fn("a", jump("g")) + fn("b", jump("g")) + fn("g", kReturn));
  CHECK(r.order == "a- g b ");
  CHECK(r.falls == FallThroughs{{"a", "g"}});
}

TEST_CASE("fall_through_order: a loop takes a caller from outside it") {
  // x and y end by jumping to each other, and w jumps to y. w runs on
  // into y and y into x, which keeps its jump, so no pair is lost.
  const Result r = run(fn("x", jump("y")) + fn("y", jump("x")) + fn("w", jump("y")));
  CHECK(r.order == "w- y- x ");
  CHECK(r.falls == FallThroughs{{"w", "y"}, {"y", "x"}});
  // With nothing outside, the loop loses the pair into its first
  // function.
  const Result alone = run(fn("x", jump("y")) + fn("y", jump("x")));
  CHECK(alone.order == "x- y ");
  CHECK(alone.falls == FallThroughs{{"x", "y"}});
}

TEST_CASE("fall_through_order: a table's last case runs on into the function it jumps to") {
  // `apply_jump_table_returns` leaves the table's `.after` on the stack
  // and ends each case with a `JMP` to a function, which then returns to
  // `.after`. The last case is the end of `t`, and running on into `g`
  // leaves the same address on the stack for `g`'s `RTS`.
  const Result r = run(fn("g", kReturn) + R"(Function("t" true [] [
    JumpTable(".jtab@0" "Y" 0 [".a" ".b"] ".after") Label(".after") Return(false false false false)
    Label(".a") Jump("h" []) Label(".b") Jump("g" [])]))");
  CHECK(r.order == "t- g ");
  CHECK(r.falls == FallThroughs{{"t", "g"}});
}

TEST_CASE("fall_through_order: leaves pairs it can't make") {
  // g is in another section, s may be replaced by another unit's copy,
  // h isn't in the unit, and a jump to a label stays.
  SectionInfos sections;
  sections["g"] = SectionInfo{.section = ".text.other"};
  const Result r = run(fn("a", jump("g")) + fn("g", kReturn) + fn("b", jump("s")) +
                           fn("s", kReturn) + fn("c", jump("h")) +
                           R"(Function("e" true [] [Jump(".x" []) Label(".x") Return(false false false false)]))",
                       sections, {"s"});
  CHECK(r.order == "a g b s c e ");
  CHECK(r.falls.empty());
}
