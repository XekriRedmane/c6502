#include <vector>

#include "asm_ast.h"
#include "doctest.h"
#include "passes/loop_constant_a.h"

namespace ir = c6502::asm_ast;
using c6502::passes::apply_loop_constant_a;

namespace {

using Instrs = std::vector<ir::Type_instruction>;

const ir::Type_operand kA = ir::Reg{.reg = ir::A{}};
const ir::Type_operand kX = ir::Reg{.reg = ir::X{}};
const ir::Type_operand kY = ir::Reg{.reg = ir::Y{}};

ir::Type_instruction mov(ir::Type_operand src, ir::Type_operand dst) {
  return ir::Mov{.src = src, .dst = dst};
}

ir::Type_operand imm(int v) { return ir::Imm{.value = v}; }

Instrs run(const Instrs& instrs) {
  ir::Program prog{.top_level = {ir::Function{
                       .name = "f", .is_global = false, .instructions = instrs}}};
  prog = apply_loop_constant_a(std::move(prog));
  return std::get<ir::Function>(prog.top_level[0]).instructions;
}

// The loop `c99_to_tac._emit_zero_bytes` leaves under -O:
//
//     LDY #20
// .clear:
//     DEY
//     LDA #0
//     STA v,Y
//     TYA
//     BNE .clear
//     <after>
//     RTS
Instrs clear_loop(const Instrs& after = {}) {
  Instrs out = {
      mov(imm(20), kY),
      ir::Label{.name = ".clear"},
      ir::Dec{.dst = kY},
      mov(imm(0), kA),
      mov(kA, ir::IndexedData{.name = "v", .offset = 0, .index = ir::Y{}}),
      mov(kY, kA),
      ir::Branch{.cond = ir::NE{}, .target = ".clear"},
  };
  out.insert(out.end(), after.begin(), after.end());
  out.push_back(ir::Return{});
  return out;
}

void insert_at(Instrs& v, std::size_t at, const Instrs& items) {
  v.insert(v.begin() + static_cast<std::ptrdiff_t>(at), items.begin(), items.end());
}

}  // namespace

TEST_CASE("loop_constant_a moves the clearing loop's load in front of it") {
  // The load goes in front of the header, and the TYA goes, since the
  // BNE reads the flags DEY set.
  CHECK(run(clear_loop()) ==
        Instrs{
            mov(imm(20), kY),
            mov(imm(0), kA),
            ir::Label{.name = ".clear"},
            ir::Dec{.dst = kY},
            mov(kA, ir::IndexedData{.name = "v", .offset = 0, .index = ir::Y{}}),
            ir::Branch{.cond = ir::NE{}, .target = ".clear"},
            ir::Return{},
        });
}

TEST_CASE("loop_constant_a leaves a loop whose transfer's A is read") {
  // A store between the TYA and the branch reads the TYA's A.
  Instrs loop = clear_loop();
  insert_at(loop, 6, {mov(kA, ir::Data{.name = "out"})});
  CHECK(run(loop) == loop);
  // In a loop that stores 1, the TYA leaves 0 in A for the store after
  // the loop, where a hoisted `LDA #1` would leave 1.
  loop = clear_loop({mov(kA, ir::Data{.name = "out"})});
  std::get<ir::Mov>(loop[3]).src = imm(1);
  CHECK(run(loop) == loop);
}

TEST_CASE("loop_constant_a moves the load out of a loop whose transfer leaves the constant for a read after it") {
  // The BNE falls through when Y is 0, so the TYA leaves 0 in A for the
  // store after the loop, which the hoisted `LDA #0` leaves there too.
  CHECK(run(clear_loop({mov(kA, ir::Data{.name = "out"})})) ==
        Instrs{
            mov(imm(20), kY),
            mov(imm(0), kA),
            ir::Label{.name = ".clear"},
            ir::Dec{.dst = kY},
            mov(kA, ir::IndexedData{.name = "v", .offset = 0, .index = ir::Y{}}),
            ir::Branch{.cond = ir::NE{}, .target = ".clear"},
            mov(kA, ir::Data{.name = "out"}),
            ir::Return{},
        });
}

TEST_CASE("loop_constant_a leaves a loop with two constants") {
  // Loads of 0 and of $FF in one loop leave A changing.
  Instrs loop = clear_loop();
  insert_at(loop, 4, {mov(imm(0xFF), kA), mov(kA, ir::Data{.name = "w"})});
  CHECK(run(loop) == loop);
}

TEST_CASE("loop_constant_a leaves a loop with another write of A") {
  // An LDA of a byte in the loop is another value in A.
  Instrs loop = clear_loop();
  insert_at(loop, 2,
            {mov(ir::Data{.name = "m"}, kA), mov(kA, ir::Data{.name = "w"})});
  CHECK(run(loop) == loop);
}

TEST_CASE("loop_constant_a leaves a loop with a call") {
  Instrs loop = clear_loop();
  insert_at(loop, 2, {ir::Call{.name = "g"}});
  CHECK(run(loop) == loop);
}

TEST_CASE("loop_constant_a leaves a loop with A live at the header") {
  // A read before the load in the loop reads the value A had before the
  // loop on the first pass.
  Instrs loop = clear_loop();
  insert_at(loop, 2, {mov(kA, ir::Data{.name = "w"})});
  CHECK(run(loop) == loop);
}

TEST_CASE("loop_constant_a keeps a load whose flags are read") {
  Instrs loop = clear_loop();
  insert_at(loop, 4, {ir::Branch{.cond = ir::EQ{}, .target = ".clear"}});
  CHECK(run(loop) == loop);
}

TEST_CASE("loop_constant_a leaves a loop entered by a jump") {
  // A jump to the header from outside the loop would skip the new load.
  Instrs loop = {ir::Jump{.target = ".clear"}, ir::Label{.name = ".other"}};
  const Instrs tail = clear_loop();
  loop.insert(loop.end(), tail.begin(), tail.end());
  CHECK(run(loop) == loop);
}

TEST_CASE("loop_constant_a leaves a header after a terminator") {
  // Code before the header that ends in RTS doesn't fall into the loop,
  // so nothing would run the new load.
  Instrs loop = clear_loop();
  insert_at(loop, 1, {ir::Return{}});
  CHECK(run(loop) == loop);
}

TEST_CASE("loop_constant_a leaves an INC indexed by Y") {
  // There's no INC abs,Y, so `asm_emit` goes through A for it.
  Instrs loop = clear_loop();
  insert_at(loop, 2,
            {ir::Inc{.dst = ir::IndexedData{.name = "w", .offset = 0, .index = ir::Y{}}}});
  CHECK(run(loop) == loop);
}

TEST_CASE("loop_constant_a moves the load of a loop with no transfer") {
  // LDX #0; .l: LDA #0; STA v,X; INX; BNE .l moves the load only.
  const Instrs loop = {
      mov(imm(0), kX),
      ir::Label{.name = ".l"},
      mov(imm(0), kA),
      mov(kA, ir::IndexedData{.name = "v", .offset = 0, .index = ir::X{}}),
      ir::Inc{.dst = kX},
      ir::Branch{.cond = ir::NE{}, .target = ".l"},
      ir::Return{},
  };
  CHECK(run(loop) ==
        Instrs{loop[0], loop[2], loop[1], loop[3], loop[4], loop[5], loop[6]});
}

namespace {

const ir::Type_operand kBg = ir::Data{.name = "__local_f__bg"};

// The inner loop of `do { dst1[x] = bg; dst2[x] = bg; } while (++x <
// width);`, with the two pointers at $8E and $8B. `extra` goes after the
// stores.
Instrs row_loop(const ir::Type_operand& bg, const Instrs& extra = {}) {
  Instrs out = {
      mov(ir::Data{.name = "from"}, kY),
      ir::Label{.name = ".row"},
      mov(bg, kA),
      mov(kA, ir::IndirectZpY{.address = 0x8E}),
      mov(kA, ir::IndirectZpY{.address = 0x8B}),
  };
  out.insert(out.end(), extra.begin(), extra.end());
  for (auto ins : Instrs{
           ir::Inc{.dst = kY},
           ir::Compare{.left = kY, .right = ir::Data{.name = "width"}},
           ir::Branch{.cond = ir::CC{}, .target = ".row"},
           ir::Return{},
       }) {
    out.push_back(std::move(ins));
  }
  return out;
}

}  // namespace

TEST_CASE("loop_constant_a moves the load of a byte the loop doesn't write in front of it") {
  // No pointer reaches the function's own slot `bg`, since nothing takes
  // its address.
  CHECK(run(row_loop(kBg)) == Instrs{
                                  mov(ir::Data{.name = "from"}, kY),
                                  mov(kBg, kA),
                                  ir::Label{.name = ".row"},
                                  mov(kA, ir::IndirectZpY{.address = 0x8E}),
                                  mov(kA, ir::IndirectZpY{.address = 0x8B}),
                                  ir::Inc{.dst = kY},
                                  ir::Compare{.left = kY, .right = ir::Data{.name = "width"}},
                                  ir::Branch{.cond = ir::CC{}, .target = ".row"},
                                  ir::Return{},
                              });
}

TEST_CASE("loop_constant_a leaves the load of a byte a store through a pointer may write") {
  // `bg` is a global, which either pointer may point to.
  const Instrs loop = row_loop(ir::Data{.name = "bg"});
  CHECK(run(loop) == loop);
  // The function takes the address of its slot, so a pointer may reach it.
  Instrs taken = row_loop(kBg);
  insert_at(taken, 0, {ir::LoadAddress{.src = kBg, .dst = ir::Data{.name = "out"}}});
  CHECK(run(taken) == taken);
}

TEST_CASE("loop_constant_a leaves the load of a byte the loop writes") {
  const Instrs loop = row_loop(kBg, {ir::Inc{.dst = kBg}});
  CHECK(run(loop) == loop);
}

TEST_CASE("loop_constant_a leaves a volatile load") {
  Instrs loop = row_loop(kBg);
  std::get<ir::Mov>(loop[2]).is_volatile = true;
  CHECK(run(loop) == loop);
}

TEST_CASE("loop_constant_a leaves the load of a byte whose flags are read") {
  Instrs loop = row_loop(kBg);
  insert_at(loop, 3, {ir::Branch{.cond = ir::EQ{}, .target = ".row"}});
  CHECK(run(loop) == loop);
}

TEST_CASE("loop_constant_a leaves a keep loop") {
  Instrs loop = row_loop(kBg);
  loop[1] = ir::Label{.name = ".loop@1_keep1_start"};
  std::get<ir::Branch>(loop[7]).target = ".loop@1_keep1_start";
  CHECK(run(loop) == loop);
}

TEST_CASE("loop_constant_a moves the load of a byte out of the inner loop only") {
  // The outer loop writes A with the high byte's arithmetic, so the load
  // stays in the outer loop, in front of the inner one.
  Instrs inner = row_loop(kBg);
  inner.pop_back();
  Instrs loop = {mov(imm(8), kX), ir::Label{.name = ".outer"}};
  loop.insert(loop.end(), inner.begin(), inner.end());
  for (auto ins : Instrs{
           mov(ir::Data{.name = "__local_f__hi"}, kA),
           ir::ClearCarry{},
           ir::Add{.src = imm(4), .dst = kA},
           mov(kA, ir::Data{.name = "__local_f__hi"}),
           ir::Dec{.dst = kX},
           ir::Branch{.cond = ir::NE{}, .target = ".outer"},
           ir::Return{},
       }) {
    loop.push_back(std::move(ins));
  }
  const Instrs out = run(loop);
  Instrs expected = loop;
  std::swap(expected[3], expected[4]);
  CHECK(out == expected);
}

TEST_CASE("loop_constant_a keeps a transfer whose A is read after the loop for a byte") {
  // The clearing loop with `LDA bg` and a store through a pointer. The
  // `TYA` leaves 0 in A for the store after the loop, which isn't what
  // `bg` holds.
  const auto fill = [](const Instrs& after) {
    Instrs out = {
        mov(imm(20), kY),
        ir::Label{.name = ".clear"},
        ir::Dec{.dst = kY},
        mov(kBg, kA),
        mov(kA, ir::IndirectZpY{.address = 0x8E}),
        mov(kY, kA),
        ir::Branch{.cond = ir::NE{}, .target = ".clear"},
    };
    out.insert(out.end(), after.begin(), after.end());
    out.push_back(ir::Return{});
    return out;
  };
  const Instrs loop = fill({mov(kA, ir::Data{.name = "out"})});
  CHECK(run(loop) == loop);
  // `m = i; return i;` after the loop. The `TYA` leaves 0 in A, and the
  // store makes `bg` hold 0 too, so an analysis that compared A with `bg`
  // at the return would take the `TYA` out and return what `bg` held
  // before the loop.
  Instrs written = fill({mov(kY, kBg)});
  written.back() = ir::Return{.save_a = true};
  CHECK(run(written) == written);
  // With nothing reading A after it, the `TYA` goes, as for a constant.
  CHECK(run(fill({})) == Instrs{
                             mov(imm(20), kY),
                             mov(kBg, kA),
                             ir::Label{.name = ".clear"},
                             ir::Dec{.dst = kY},
                             mov(kA, ir::IndirectZpY{.address = 0x8E}),
                             ir::Branch{.cond = ir::NE{}, .target = ".clear"},
                             ir::Return{},
                         });
}
