// Tests of helpers that the asm passes and code generation keep to
// themselves: apply_coloring's chains of transfers, redundant_load's
// `same_index_apart`, prologue synthesis's entry stubs, the registers
// an instruction writes for the register allocation, the plan of
// members computed in place, and tac_to_asm's shift loop, unary atoms,
// and labels. Each helper is declared in its module's header for these
// cases.
#include <set>
#include <string>
#include <vector>

#include "asdl/runtime.h"
#include "asm_ast.h"
#include "doctest.h"
#include "passes/asm_context.h"
#include "passes/asm_effects.h"
#include "passes/in_place_member_update.h"
#include "passes/optimization_asm/apply_coloring.h"
#include "passes/optimization_asm/regalloc.h"
#include "passes/prologue_synthesis.h"
#include "passes/redundant_load.h"
#include "tac_ast.h"
#include "tac_to_asm.h"
#include "tac_to_asm_translator.h"

namespace ir = c6502::asm_ast;
namespace tac = c6502::tac_ast;
using List = std::vector<ir::Type_instruction>;

namespace {

ir::Type_operand reg(ir::Type_reg r) { return ir::Reg{.reg = r}; }
const ir::Type_operand kA = reg(ir::A{});
const ir::Type_operand kX = reg(ir::X{});
const ir::Type_operand kY = reg(ir::Y{});

ir::Type_instruction mov(ir::Type_operand src, ir::Type_operand dst) {
  return ir::Mov{.src = src, .dst = dst};
}
ir::Type_operand data(const char* name, int off = 0) {
  return ir::Data{.name = name, .offset = off};
}

}  // namespace

// --- apply_coloring's chains of transfers ---

TEST_CASE("hwreg_pinning: TestApplyColoringHwReg::test_self_transfer_chain_dropped") {
  // `TXA; TAX` does nothing to X, so both moves go and the LDA stays.
  const List result = c6502::passes::rewrite_redundant_transfers(
      {mov(kX, kA), mov(kA, kX), mov(ir::ZP{.address = 0x80, .offset = 0}, kA)});
  REQUIRE(result.size() == 1);
  CHECK(std::get<ir::Mov>(result[0]).src == ir::Type_operand{ir::ZP{.address = 0x80}});
}

TEST_CASE("hwreg_pinning: TestApplyColoringHwReg::test_cross_transfer_rewrites_indexed_data") {
  // `TYA; TAX; LDA arr,X` becomes `LDA arr,Y`.
  const List result = c6502::passes::rewrite_redundant_transfers(
      {mov(kY, kA), mov(kA, kX),
       mov(ir::IndexedData{.name = "arr", .offset = 0, .index = ir::X{}}, kA)});
  REQUIRE(result.size() == 1);
  CHECK(std::get<ir::Mov>(result[0]).src ==
        ir::Type_operand{ir::IndexedData{.name = "arr", .offset = 0, .index = ir::Y{}}});
}

TEST_CASE("hwreg_pinning: a chain stays when the run ends before an access that reads X") {
  // `TYA; TAX; LDA arr,X; TAY; LDA arr+1,X`: the `TAY` of another value
  // pinned to Y ends the run, and `arr+1,X` still needs the X the chain
  // set. Dropping the chain left `LDA arr,Y; TAY; LDA arr+1,X`.
  const ir::Type_operand lo = ir::IndexedData{.name = "arr", .offset = 0, .index = ir::X{}};
  const ir::Type_operand hi = ir::IndexedData{.name = "arr", .offset = 1, .index = ir::X{}};
  const List in = {mov(kY, kA), mov(kA, kX), mov(lo, kA),           mov(kA, kY),
                   mov(hi, kA), mov(kA, data("out")), ir::Return{}};
  CHECK(c6502::passes::rewrite_redundant_transfers(in) == in);
}

TEST_CASE("hwreg_pinning: a chain stays when a split load ends the run before an X read") {
  // `TYA; TAX; LDY arr,X; LDA arr+1,X`: indexed by Y, the `LDY` can't
  // be encoded and becomes `LDA arr,Y; TAY`, which writes Y and ends the
  // run, and `arr+1,X` still needs the X the chain set.
  const ir::Type_operand lo = ir::IndexedData{.name = "arr", .offset = 0, .index = ir::X{}};
  const ir::Type_operand hi = ir::IndexedData{.name = "arr", .offset = 1, .index = ir::X{}};
  const List in = {mov(kY, kA), mov(kA, kX), mov(lo, kY), mov(hi, kA), mov(kA, data("out")),
                   mov(kY, data("out", 1)), ir::Return{}};
  CHECK(c6502::passes::rewrite_redundant_transfers(in) == in);
}

TEST_CASE("hwreg_pinning: a chain goes when X is dead where the run ends") {
  // The same run with `LDX #0` after the `TAY`: X's old value is dead, so
  // `arr,X` is indexed by Y and the chain goes.
  const ir::Type_operand lo = ir::IndexedData{.name = "arr", .offset = 0, .index = ir::X{}};
  const List result = c6502::passes::rewrite_redundant_transfers(
      {mov(kY, kA), mov(kA, kX), mov(lo, kA), mov(kA, kY), mov(ir::Imm{.value = 0}, kX),
       ir::Return{}});
  REQUIRE(result.size() == 4);
  CHECK(std::get<ir::Mov>(result[0]).src ==
        ir::Type_operand{ir::IndexedData{.name = "arr", .offset = 0, .index = ir::Y{}}});
}

TEST_CASE("hwreg_pinning: a Phi's edge decides whether X is read after the run") {
  // The run ends at the branch. On the path through L1 the Phi gets
  // `Imm(10)`, a write of X, and on the path through L2 the `LDX #5`
  // comes first, so X is dead and the chain goes, although the Phi's
  // argument from L2 is `Reg(X)`.
  const ir::Type_operand lo = ir::IndexedData{.name = "arr", .offset = 0, .index = ir::X{}};
  const ir::Type_operand t = ir::IndexedData{.name = "t", .offset = 0, .index = ir::X{}};
  const List in = {
      ir::Label{.name = "L0"},
      mov(kY, kA),
      mov(kA, kX),
      mov(lo, kA),
      ir::Branch{.cond = ir::EQ{}, .target = "L2"},
      ir::Label{.name = "L1"},
      ir::Jump{.target = "L3"},
      ir::Label{.name = "L2"},
      mov(ir::Imm{.value = 5}, kX),
      ir::Label{.name = "L3"},
      ir::Phi{.dst = kX,
              .args = {ir::AsmPhiArg{.pred_label = "L1", .source = ir::Imm{.value = 10}},
                       ir::AsmPhiArg{.pred_label = "L2", .source = kX}}},
      mov(t, kA),
      ir::Return{}};
  const List result = c6502::passes::rewrite_redundant_transfers(in);
  REQUIRE(result.size() == in.size() - 2);
  CHECK(std::get<ir::Mov>(result[1]).src ==
        ir::Type_operand{ir::IndexedData{.name = "arr", .offset = 0, .index = ir::Y{}}});
}

TEST_CASE("hwreg_pinning: a read of a pseudo ends the run only when it may be in the frame") {
  // `TYA; TAX; LDA p; STA arr,X`. A frame slot `p` is read by
  // `LDY #off; LDA (FP),Y`, so with no homes given the read ends the run
  // and the chain stays. With `p` at an absolute address it reads no
  // register, and the store is indexed by Y. spa_main.c in
  // examples/ultima1 has this shape.
  const ir::Type_operand p = ir::Pseudo{.name = "p", .offset = 0};
  const ir::Type_operand arr = ir::IndexedData{.name = "arr", .offset = 0, .index = ir::X{}};
  const List in = {mov(kY, kA), mov(kA, kX), mov(p, kA), mov(kA, arr), ir::Return{}};
  CHECK(c6502::passes::rewrite_redundant_transfers(in) == in);
  c6502::passes::PseudoHomes absolute;
  absolute.others = c6502::passes::kHomeAbsolute;
  const List result = c6502::passes::rewrite_redundant_transfers(in, absolute);
  REQUIRE(result.size() == 3);
  CHECK(std::get<ir::Mov>(result[1]).dst ==
        ir::Type_operand{ir::IndexedData{.name = "arr", .offset = 0, .index = ir::Y{}}});
  c6502::passes::PseudoHomes frame = absolute;
  frame.named.insert_or_assign("p", c6502::passes::kHomeFrame);
  CHECK(c6502::passes::rewrite_redundant_transfers(in, frame) == in);
}

TEST_CASE("hwreg_pinning: TestApplyColoringHwReg::test_match_transfer_chain_returns_letters") {
  // The chain's two letters and its length, which is always 2, are
  // ("Y", "X", 2).
  const auto chain = c6502::passes::match_transfer_chain({mov(kY, kA), mov(kA, kX)}, 0);
  REQUIRE(chain.has_value());
  CHECK(chain->src == 'Y');
  CHECK(chain->dst == 'X');
}

TEST_CASE("hwreg_pinning: TestApplyColoringHwReg::test_match_returns_none_for_non_chain") {
  CHECK_FALSE(c6502::passes::match_transfer_chain({mov(kY, kA), ir::ClearCarry{}}, 0));
}

// --- redundant_load ---

namespace {

// The join storing a slot and then `m` (or the slot) to two bytes of
// `z` indexed by `index`.
List indexed_join(ir::Type_reg index, const ir::Type_operand* m) {
  const auto z = [&](int k) {
    return ir::Type_operand{ir::IndexedData{.name = "z", .offset = k, .index = index}};
  };
  const ir::Type_operand t = data("__local_f__t");
  return {mov(data("hi"), kA),
          mov(kA, t),
          mov(data("__local_f__lo"), kA),
          mov(kA, z(0)),
          mov(m != nullptr ? *m : t, kA),
          mov(kA, z(1)),
          mov(ir::Imm{.value = 1}, kA),
          ir::Return{}};
}

}  // namespace

TEST_CASE("redundant_load: TestSwapPairs::test_indexed_bytes_through_y_setup") {
  // The `LDY #off` of a soft-stack load between the stores changes Y,
  // so `z,Y` and `z+1,Y` may be one byte.
  const auto z = [](int k) {
    return ir::Type_operand{ir::IndexedData{.name = "z", .offset = k, .index = ir::Y{}}};
  };
  const List plain = indexed_join(ir::Y{}, nullptr);
  CHECK(c6502::passes::same_index_apart(z(0), z(1),
                                        std::span(plain).subspan(2, 4)));
  const ir::Type_operand frame = ir::Frame{.offset = 3};
  const List setup = indexed_join(ir::Y{}, &frame);
  CHECK_FALSE(c6502::passes::same_index_apart(z(0), z(1),
                                              std::span(setup).subspan(2, 4)));
}

// --- prologue synthesis ---

TEST_CASE("param_registers: TestPrologue::test_y_stub_goes_before_the_prologue") {
  // The soft-stack prologue writes Y, so the store of a parameter that
  // arrives in Y has to come first.
  const ir::Type_instruction stub = mov(kY, data("__zpabi_f__lo"));
  const List rest = {ir::Return{}};
  List all = {stub};
  all.insert(all.end(), rest.begin(), rest.end());
  const auto [stubs, body] = c6502::passes::split_entry_stubs(all);
  CHECK(stubs == List{stub});
  CHECK(body == rest);
}

// --- register allocation ---

TEST_CASE("asm_regalloc: TestFrameAccessWritesY::test_frame_name_counts_as_y_write") {
  // A pseudo that `replace_pseudoregisters` puts in the frame is read
  // with `LDY #off; LDA (FP),Y`.
  namespace p = c6502::passes;
  const ir::Type_instruction read = mov(ir::Pseudo{.name = "@1.p0"}, kA);
  p::PseudoHomes homes{.others = p::kHomeAbsolute};
  CHECK((p::effects(read, homes).writes & (p::kLocX | p::kLocY)) == 0);
  homes.named.insert_or_assign("@1.p0", p::kHomeFrame);
  CHECK((p::effects(read, homes).writes & (p::kLocX | p::kLocY)) == p::kLocY);
}

// --- tac_to_asm's shift loop ---

TEST_CASE("narrow_byte_range: TestShiftLoop::test_count_in_destination_is_read_first") {
  // The count that's also the destination is read before the copy into
  // the destination overwrites it.
  const ir::Type_operand x = ir::Pseudo{.name = "x"};
  const ir::Type_operand n = ir::Pseudo{.name = "n"};
  const List out = c6502::tac_to_asm::shift_loop(x, n, std::nullopt, n, 1,
                                                 c6502::tac_to_asm::ShiftKind::kAsl, ".l", ".d",
                                                 true);
  REQUIRE(out.size() >= 3);
  CHECK(List(out.begin(), out.begin() + 3) == List{mov(n, kA), mov(kA, kX), mov(x, n)});
}

// --- the plan of members computed in place ---

namespace {

// `u = src1 + 1; P[0] = u`, planned with every name but P and W a local
// and every value 2 bytes.
std::vector<c6502::passes::InPlaceUpdate> plan(const char* src1) {
  const std::vector<tac::Type_instruction> instrs = {
      c6502::asdl::load<tac::Type_instruction>(std::string("Binary(Add Var(\"") + src1 +
                                               "\") Constant(ConstUInt(1)) Var(\"u\"))"),
      c6502::asdl::load<tac::Type_instruction>(
          "IndexedSymbolStore(\"P\" Constant(ConstUChar(0)) Var(\"u\") false 0)"),
  };
  return c6502::passes::plan_in_place_updates(
      instrs, {}, [](std::string_view name) { return name != "P" && name != "W"; },
      [](const tac::Type_val&) { return 2; });
}

}  // namespace

TEST_CASE("in_place_member_update: TestPlan::test_value_from_elsewhere_is_computed_in_place") {
  const auto out = plan("W");
  REQUIRE(out.size() == 1);
  CHECK(out[0].store == 1);
  CHECK(out[0].u == "u");
  CHECK(out[0].obj == "P");
  CHECK(out[0].base == 0);
  CHECK_FALSE(out[0].load.has_value());
  CHECK_FALSE(out[0].t.has_value());
}

TEST_CASE("in_place_member_update: TestPlan::test_value_that_reads_the_object_isnt") {
  CHECK(plan("P").empty());
}

// --- tac_to_asm ---

TEST_CASE("tac_to_asm: TestTranslateUnopAtoms::test_complement_emits_xor_with_ff") {
  CHECK(c6502::tac_to_asm::unop_atoms(tac::Complement{}) ==
        List{ir::Xor{.src1 = kA, .src2 = ir::Imm{.value = 0xFF}, .dst = kA}});
}

TEST_CASE("tac_to_asm: TestTranslateUnopAtoms::test_negate_emits_xor_clearcarry_add_one") {
  CHECK(c6502::tac_to_asm::unop_atoms(tac::Negate{}) ==
        List{ir::Xor{.src1 = kA, .src2 = ir::Imm{.value = 0xFF}, .dst = kA}, ir::ClearCarry{},
             ir::Add{.src = ir::Imm{.value = 1}, .dst = kA}});
}

TEST_CASE("tac_to_asm: TestTranslateComparisons::test_labels_are_unique_across_compares_in_one_translator") {
  // A Translator used again, as within a program, keeps counting its
  // labels, so two compares get disjoint ones.
  const c6502::passes::AsmContext ctx;
  const c6502::tac_to_asm::Options options;
  c6502::tac_to_asm::Translator t(nullptr, nullptr, ctx, options);
  const tac::Type_val src1 = tac::Var{.name = "%0"};
  const tac::Type_val src2 = tac::Constant{.const_ = tac::ConstInt{.value = 5}};
  const tac::Type_val dst = tac::Var{.name = "%1"};
  const auto labels = [](const List& instrs) {
    std::set<std::string> out;
    for (const auto& i : instrs) {
      if (const auto* l = std::get_if<ir::Label>(&i)) out.insert(l->name);
    }
    return out;
  };
  const auto first = labels(t.translate_binary(tac::Equal{}, src1, src2, dst));
  const auto second = labels(t.translate_binary(tac::Equal{}, src1, src2, dst));
  CHECK_FALSE(first.empty());
  for (const auto& name : first) {
    CHECK(second.count(name) == 0);
  }
}
