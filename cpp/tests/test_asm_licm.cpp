#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

#include "asm_ast.h"
#include "doctest.h"
#include "passes/asm_context.h"
#include "passes/asm_licm.h"

namespace ir = c6502::asm_ast;
using c6502::asdl::as;
using c6502::passes::apply_licm;
using c6502::passes::AsmContext;

namespace {

using Instrs = std::vector<ir::Type_instruction>;

const ir::Type_operand kA = ir::Reg{.reg = ir::A{}};

ir::Type_operand data(const char* name) { return ir::Data{.name = name}; }

ir::Type_instruction mov(ir::Type_operand src, ir::Type_operand dst,
                         bool is_volatile = false) {
  return ir::Mov{.src = src, .dst = dst, .is_volatile = is_volatile};
}

ir::Type_instruction imm_mov(int value, ir::Type_operand dst) {
  return mov(ir::Imm{.value = value}, dst);
}

Instrs run(const Instrs& instrs) {
  ir::Program prog{.top_level = {ir::Function{
                       .name = "f", .is_global = false, .instructions = instrs}}};
  prog = apply_licm(std::move(prog), AsmContext{});
  return std::get<ir::Function>(prog.top_level[0]).instructions;
}

std::size_t label_index(const Instrs& instrs, const std::string& name) {
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    const auto* label = as<ir::Label>(instrs[i]);
    if (label != nullptr && label->name == name) {
      return i;
    }
  }
  FAIL("no label " << name);
  return 0;
}

// Returns whether a Mov in `instrs[begin, end)` writes the Data cell
// `name`.
bool stores_to(const Instrs& instrs, std::size_t begin, std::size_t end,
               const std::string& name) {
  for (std::size_t i = begin; i < end; ++i) {
    const auto* m = as<ir::Mov>(instrs[i]);
    if (m == nullptr) {
      continue;
    }
    const auto* d = as<ir::Data>(m->dst);
    if (d != nullptr && d->name == name) {
      return true;
    }
  }
  return false;
}

}  // namespace

TEST_CASE("licm hoists a constant store pair to the preheader") {
  // LDA #c; STA M inside a loop body, with no other write of M in the
  // loop and no Call, goes to just before the loop header.
  const Instrs instrs = {
      ir::Label{.name = ".prehdr"},
      ir::Label{.name = ".loop_start"},
      imm_mov(0x42, kA),
      mov(kA, data("slot")),
      mov(data("counter"), kA),
      ir::Compare{.left = kA, .right = ir::Imm{.value = 0}},
      ir::Branch{.cond = ir::NE{}, .target = ".loop_start"},
      ir::Return{},
  };
  const Instrs out = run(instrs);
  const std::size_t loop = label_index(out, ".loop_start");
  CHECK_FALSE(stores_to(out, loop + 1, out.size(), "slot"));
  CHECK(stores_to(out, 0, loop, "slot"));
}

TEST_CASE("licm leaves a loop with a call alone") {
  // Any Call in the loop body disqualifies the hoist, because the
  // callee might write the dst.
  const Instrs instrs = {
      ir::Label{.name = ".loop_start"},
      imm_mov(0x42, kA),
      mov(kA, data("slot")),
      ir::Call{.name = "helper"},
      mov(data("counter"), kA),
      ir::Compare{.left = kA, .right = ir::Imm{.value = 0}},
      ir::Branch{.cond = ir::NE{}, .target = ".loop_start"},
      ir::Return{},
  };
  CHECK(run(instrs) == instrs);
}

TEST_CASE("licm leaves a store whose dst the loop writes again") {
  const Instrs instrs = {
      ir::Label{.name = ".loop_start"},
      imm_mov(0x42, kA),
      mov(kA, data("slot")),
      mov(data("other"), kA),
      mov(kA, data("slot")),
      ir::Branch{.cond = ir::NE{}, .target = ".loop_start"},
      ir::Return{},
  };
  CHECK(run(instrs) == instrs);
}

TEST_CASE("licm leaves a store to a pointer's high byte that a LoadAddress writes") {
  // The `LoadAddress` writes p and p+1, so a hoisted `p+1 = #$42` would
  // leave the address's high byte in p+1 from the second pass on.
  const Instrs instrs = {
      ir::Label{.name = ".loop_start"},
      imm_mov(0x42, ir::Data{.name = "p", .offset = 1}),
      mov(ir::Data{.name = "p", .offset = 1}, kA),
      mov(kA, data("out")),
      ir::LoadAddress{.src = data("arr"), .dst = data("p")},
      mov(data("counter"), kA),
      ir::Branch{.cond = ir::NE{}, .target = ".loop_start"},
      ir::Return{},
  };
  CHECK(run(instrs) == instrs);
}

TEST_CASE("licm leaves a store to a byte that a Pop writes") {
  const Instrs instrs = {
      ir::Label{.name = ".loop_start"},
      imm_mov(0x42, data("slot")),
      mov(data("slot"), kA),
      mov(kA, data("out")),
      mov(data("other"), kA),
      ir::Push{.src = kA},
      ir::Pop{.dst = data("slot")},
      mov(data("counter"), kA),
      ir::Branch{.cond = ir::NE{}, .target = ".loop_start"},
      ir::Return{},
  };
  CHECK(run(instrs) == instrs);
}

TEST_CASE("licm leaves a store to a ZP byte that the loop writes with an offset") {
  // ZP($90)+1 is ZP($91).
  const Instrs instrs = {
      ir::Label{.name = ".loop_start"},
      imm_mov(0x42, ir::ZP{.address = 0x91, .offset = 0}),
      mov(ir::ZP{.address = 0x91, .offset = 0}, kA),
      mov(kA, data("out")),
      mov(data("other"), kA),
      mov(kA, ir::ZP{.address = 0x90, .offset = 1}),
      mov(data("counter"), kA),
      ir::Branch{.cond = ir::NE{}, .target = ".loop_start"},
      ir::Return{},
  };
  CHECK(run(instrs) == instrs);
}

TEST_CASE("licm hoists a constant store to a ZP byte") {
  const Instrs instrs = {
      ir::Label{.name = ".loop_start"},
      imm_mov(0x07, ir::ZP{.address = 0x90, .offset = 0}),
      mov(data("counter"), kA),
      ir::Branch{.cond = ir::NE{}, .target = ".loop_start"},
      ir::Return{},
  };
  const Instrs out = run(instrs);
  const std::size_t loop = label_index(out, ".loop_start");
  const bool hoisted = std::any_of(
      out.begin(), out.begin() + static_cast<std::ptrdiff_t>(loop),
      [](const ir::Type_instruction& i) {
        const auto* m = as<ir::Mov>(i);
        return m != nullptr && c6502::asdl::isa<ir::Imm>(m->src) &&
               c6502::asdl::isa<ir::ZP>(m->dst);
      });
  CHECK(hoisted);
}

TEST_CASE("licm leaves a loop with a side entry alone") {
  // A label inside the loop body that a jump outside it names is a side
  // entry, which would bypass the hoisted store.
  const Instrs instrs = {
      ir::Jump{.target = ".side_entry"},
      ir::Label{.name = ".loop_start"},
      imm_mov(0x42, kA),
      mov(kA, data("slot")),
      ir::Label{.name = ".side_entry"},
      mov(data("counter"), kA),
      ir::Branch{.cond = ir::NE{}, .target = ".loop_start"},
      ir::Return{},
  };
  CHECK(run(instrs) == instrs);
}

TEST_CASE("licm hoists a copy of a stable byte") {
  // `LDA src; STA dst` where nothing in the loop writes src, as in the
  // DPTR staging for a volatile pointer dereference in an outer loop.
  const Instrs instrs = {
      ir::Label{.name = ".loop_start"},
      mov(data("sfx_click_ptr"), kA),
      mov(kA, data("DPTR")),
      mov(data("counter"), kA),
      ir::Compare{.left = kA, .right = ir::Imm{.value = 0}},
      ir::Branch{.cond = ir::NE{}, .target = ".loop_start"},
      ir::Return{},
  };
  const Instrs out = run(instrs);
  const std::size_t loop = label_index(out, ".loop_start");
  const bool hoisted = std::any_of(
      out.begin(), out.begin() + static_cast<std::ptrdiff_t>(loop),
      [](const ir::Type_instruction& i) {
        const auto* m = as<ir::Mov>(i);
        const auto* d = m != nullptr ? as<ir::Data>(m->src) : nullptr;
        return d != nullptr && d->name == "sfx_click_ptr";
      });
  CHECK(hoisted);
  CHECK_FALSE(stores_to(out, loop + 1, out.size(), "DPTR"));
}

TEST_CASE("licm leaves a copy whose source the loop writes") {
  // The `Inc(ptr)` changes the source on each iteration, and LICM can't
  // hoist it itself, so the test isolates the refusal.
  const Instrs instrs = {
      ir::Label{.name = ".loop_start"},
      mov(data("ptr"), kA),
      mov(kA, data("DPTR")),
      ir::Inc{.dst = data("ptr")},
      ir::Branch{.cond = ir::NE{}, .target = ".loop_start"},
      ir::Return{},
  };
  CHECK(run(instrs) == instrs);
}

TEST_CASE("licm leaves a volatile move in the loop") {
  // A volatile access happens on every iteration.
  const Instrs instrs = {
      ir::Label{.name = ".loop_start"},
      mov(data("ptr"), kA, true),
      mov(kA, data("DPTR")),
      ir::Branch{.cond = ir::NE{}, .target = ".loop_start"},
      ir::Return{},
  };
  CHECK(run(instrs) == instrs);
}

TEST_CASE("licm leaves a store whose dst the header reads first") {
  // `for (p = &x; p != 0; ) { ...; p = 0; }`: the header reads `p`
  // before the body's store, so the first iteration has to see the
  // value from before the loop.
  const ir::Type_operand p = data("p");
  const Instrs instrs = {
      imm_mov(7, p),
      ir::Label{.name = ".loop_start"},
      mov(p, kA),
      ir::Branch{.cond = ir::EQ{}, .target = ".loop_break"},
      imm_mov(0, p),
      ir::Jump{.target = ".loop_start"},
      ir::Label{.name = ".loop_break"},
      ir::Return{},
  };
  CHECK(run(instrs) == instrs);
}

TEST_CASE("licm leaves a store that an exit before it can skip") {
  // The loop can exit before the store runs, and `g` is read after the
  // loop, so hoisting would change what that read sees when the loop
  // runs zero times.
  const ir::Type_operand g = data("g");
  const Instrs instrs = {
      ir::Label{.name = ".loop_start"},
      mov(data("n"), kA),
      ir::Branch{.cond = ir::EQ{}, .target = ".loop_break"},
      imm_mov(5, g),
      ir::Dec{.dst = data("n")},
      ir::Jump{.target = ".loop_start"},
      ir::Label{.name = ".loop_break"},
      mov(g, kA),
      ir::Return{.save_a = true},
  };
  CHECK(run(instrs) == instrs);
}

TEST_CASE("licm hoists a store out of the inner loop and then the outer one") {
  const Instrs instrs = {
      ir::Label{.name = ".outer"},
      ir::Label{.name = ".inner"},
      imm_mov(1, kA),
      mov(kA, data("slot")),
      mov(data("c"), kA),
      ir::Compare{.left = kA, .right = ir::Imm{.value = 0}},
      ir::Branch{.cond = ir::NE{}, .target = ".inner"},
      mov(data("d"), kA),
      ir::Compare{.left = kA, .right = ir::Imm{.value = 0}},
      ir::Branch{.cond = ir::NE{}, .target = ".outer"},
      ir::Return{},
  };
  const Instrs out = run(instrs);
  const std::size_t outer = label_index(out, ".outer");
  CHECK_FALSE(stores_to(out, outer + 1, out.size(), "slot"));
  CHECK(stores_to(out, 0, outer, "slot"));
}

TEST_CASE("licm sends a branch into the loop's header to the hoisted store") {
  // Left on the header, the branch would skip the store put in front of it.
  const Instrs instrs = {
      mov(data("k"), kA),
      ir::Branch{.cond = ir::EQ{}, .target = ".loop_start"},
      imm_mov(5, data("x")),
      ir::Label{.name = ".loop_start"},
      imm_mov(0x42, kA),
      mov(kA, data("slot")),
      mov(data("counter"), kA),
      ir::Compare{.left = kA, .right = ir::Imm{.value = 0}},
      ir::Branch{.cond = ir::NE{}, .target = ".loop_start"},
      mov(data("slot"), kA),
      ir::Return{.save_a = true},
  };
  const Instrs expected = {
      mov(data("k"), kA),
      ir::Branch{.cond = ir::EQ{}, .target = ".loop_start@licm"},
      imm_mov(5, data("x")),
      ir::Label{.name = ".loop_start@licm"},
      imm_mov(0x42, kA),
      mov(kA, data("slot")),
      ir::Label{.name = ".loop_start"},
      mov(data("counter"), kA),
      ir::Compare{.left = kA, .right = ir::Imm{.value = 0}},
      ir::Branch{.cond = ir::NE{}, .target = ".loop_start"},
      mov(data("slot"), kA),
      ir::Return{.save_a = true},
  };
  CHECK(run(instrs) == expected);
}

namespace {

const ir::Type_operand kX = ir::Reg{.reg = ir::X{}};
const ir::Type_operand kY = ir::Reg{.reg = ir::Y{}};

// The nested loop of `for (hi = 0x40; hi < 0x60; hi++) for (i = 0x78;
// i < 0x80; i++) ((uint8_t *)(hi << 8))[i] = 0;` once the rotation and
// the sweeps have run. The pointer is $81 and $82, and its high byte is
// X, which the inner loop stores on every pass.
Instrs page_clear(ir::Type_instruction inner_extra) {
  return {
      imm_mov(0x40, kX),
      ir::Label{.name = ".outer"},
      imm_mov(0x78, ir::ZP{.address = 0x81}),
      imm_mov(0, kA),
      ir::Label{.name = ".inner"},
      mov(kX, ir::ZP{.address = 0x82}),
      mov(kA, ir::IndirectZpY{.address = 0x81}),
      std::move(inner_extra),
      ir::Inc{.dst = ir::ZP{.address = 0x81}},
      ir::Branch{.cond = ir::PL{}, .target = ".inner"},
      ir::Inc{.dst = kX},
      ir::Compare{.left = kX, .right = ir::Imm{.value = 0x60}},
      ir::Branch{.cond = ir::CC{}, .target = ".outer"},
      ir::Return{},
  };
}

}  // namespace

TEST_CASE("licm hoists a store of X that the loop doesn't change") {
  // A holds the 0 that the inner loop stores, and the `STX` can go
  // between the `LDA #0` and the inner loop because it leaves A alone.
  // The outer loop's `INX` keeps the store in the outer loop.
  const Instrs out = run(page_clear(ir::Label{.name = ".mid"}));
  const Instrs expected = {
      imm_mov(0x40, kX),
      ir::Label{.name = ".outer"},
      imm_mov(0x78, ir::ZP{.address = 0x81}),
      imm_mov(0, kA),
      mov(kX, ir::ZP{.address = 0x82}),
      ir::Label{.name = ".inner"},
      mov(kA, ir::IndirectZpY{.address = 0x81}),
      ir::Label{.name = ".mid"},
      ir::Inc{.dst = ir::ZP{.address = 0x81}},
      ir::Branch{.cond = ir::PL{}, .target = ".inner"},
      ir::Inc{.dst = kX},
      ir::Compare{.left = kX, .right = ir::Imm{.value = 0x60}},
      ir::Branch{.cond = ir::CC{}, .target = ".outer"},
      ir::Return{},
  };
  CHECK(out == expected);
}

TEST_CASE("licm leaves a store of X when the loop writes X") {
  const Instrs instrs = page_clear(ir::Dec{.dst = kX});
  CHECK(run(instrs) == instrs);
}

TEST_CASE("licm leaves a store of Y when an operand's setup in the loop writes Y") {
  // `LDA 3,FP` loads Y with the offset before the read, so Y doesn't
  // hold the same value on each pass.
  const Instrs instrs = {
      ir::Label{.name = ".loop"},
      mov(kY, data("slot")),
      mov(ir::Frame{.offset = 3}, kA),
      mov(kA, data("out")),
      ir::Dec{.dst = data("n")},
      ir::Branch{.cond = ir::NE{}, .target = ".loop"},
      ir::Return{},
  };
  CHECK(run(instrs) == instrs);
}

TEST_CASE("licm leaves a volatile store of X") {
  const Instrs instrs = {
      ir::Label{.name = ".loop"},
      mov(kX, data("port"), /*is_volatile=*/true),
      ir::Dec{.dst = data("n")},
      ir::Branch{.cond = ir::NE{}, .target = ".loop"},
      ir::Return{},
  };
  CHECK(run(instrs) == instrs);
}

TEST_CASE("licm moves a store of X past a test at the header that reads the flags") {
  // The `STX` sets no flag, so the `BEQ` still reads the `DEC` before it.
  const Instrs instrs = {
      ir::Dec{.dst = data("n")},
      ir::Label{.name = ".loop"},
      ir::Branch{.cond = ir::EQ{}, .target = ".done"},
      mov(kX, data("__local_f__slot")),
      ir::Dec{.dst = data("n")},
      ir::Jump{.target = ".loop"},
      ir::Label{.name = ".done"},
      ir::Return{},
  };
  const Instrs out = run(instrs);
  CHECK(stores_to(out, 0, label_index(out, ".loop"), "__local_f__slot"));
  CHECK_FALSE(stores_to(out, label_index(out, ".loop"), out.size(), "__local_f__slot"));
}

TEST_CASE("licm leaves a copy whose store would clobber the flags a header test reads") {
  // The same loop with `LDA src; STA slot`, which sets N and Z.
  const Instrs instrs = {
      ir::Dec{.dst = data("n")},
      ir::Label{.name = ".loop"},
      ir::Branch{.cond = ir::EQ{}, .target = ".done"},
      mov(data("src"), kA),
      mov(kA, data("__local_f__slot")),
      ir::Dec{.dst = data("n")},
      ir::Jump{.target = ".loop"},
      ir::Label{.name = ".done"},
      ir::Return{},
  };
  CHECK(run(instrs) == instrs);
}

TEST_CASE("licm leaves a store of X that a loop run zero times would skip") {
  // `slot` is read after the loop, and when the loop exits at once it
  // holds the value from before the loop.
  const Instrs instrs = {
      ir::Label{.name = ".loop"},
      mov(data("n"), kA),
      ir::Branch{.cond = ir::EQ{}, .target = ".done"},
      mov(kX, data("__local_f__slot")),
      ir::Dec{.dst = data("n")},
      ir::Jump{.target = ".loop"},
      ir::Label{.name = ".done"},
      mov(data("__local_f__slot"), kA),
      ir::Return{.save_a = true},
  };
  CHECK(run(instrs) == instrs);
}

TEST_CASE("licm hoists a store that a continue skips, and leaves one read before it") {
  // A `continue` goes back to the header before the store. The store
  // writes the same byte on every pass, so the passes after the first
  // see it either way, as long as nothing in the loop reads `slot`
  // before the store.
  const auto loop = [](bool read_first) {
    Instrs instrs = {ir::Label{.name = ".loop"}};
    if (read_first) {
      instrs.push_back(mov(data("__local_f__slot"), kA));
      instrs.push_back(mov(kA, data("out")));
    }
    for (auto ins : Instrs{
             ir::Dec{.dst = data("n")},
             ir::Branch{.cond = ir::EQ{}, .target = ".done"},
             mov(data("m"), kA),
             ir::Branch{.cond = ir::MI{}, .target = ".loop"},
             mov(kX, data("__local_f__slot")),
             mov(data("__local_f__slot"), kA),
             mov(kA, ir::IndexedData{.name = "buf", .index = ir::Y{}}),
             ir::Jump{.target = ".loop"},
             ir::Label{.name = ".done"},
             ir::Return{},
         }) {
      instrs.push_back(std::move(ins));
    }
    return instrs;
  };
  const Instrs hoisted = run(loop(false));
  CHECK(stores_to(hoisted, 0, label_index(hoisted, ".loop"), "__local_f__slot"));
  CHECK_FALSE(stores_to(hoisted, label_index(hoisted, ".loop"), hoisted.size(), "__local_f__slot"));
  // The copy to `out` may still move, since the range up to the
  // `continue` is a loop of its own that the `JMP` enters again.
  const Instrs kept = run(loop(true));
  CHECK_FALSE(stores_to(kept, 0, label_index(kept, ".loop"), "__local_f__slot"));
  CHECK(stores_to(kept, label_index(kept, ".loop"), kept.size(), "__local_f__slot"));
}

TEST_CASE("licm leaves a copy from a byte that a store through a pointer may write") {
  // `buf` is an ordinary global, which the pointer at $81 may point to.
  const Instrs instrs = {
      ir::Label{.name = ".loop"},
      mov(data("buf"), kA),
      mov(kA, data("slot")),
      mov(data("slot"), kA),
      mov(kA, ir::IndirectZpY{.address = 0x81}),
      ir::Inc{.dst = ir::ZP{.address = 0x81}},
      ir::Branch{.cond = ir::NE{}, .target = ".loop"},
      ir::Return{},
  };
  CHECK(run(instrs) == instrs);
}

TEST_CASE("licm leaves a keep loop alone") {
  Instrs instrs = page_clear(ir::Label{.name = ".mid"});
  instrs[4] = ir::Label{.name = ".loop@1_keep1_start"};
  instrs[9] = ir::Branch{.cond = ir::PL{}, .target = ".loop@1_keep1_start"};
  CHECK(run(instrs) == instrs);
}

TEST_CASE("licm hoists a copy into the function's own slot past a store through a pointer") {
  // `dst2 = dst1 ^ 0x2000` in `for (...) { *dst1 = b; *dst2 = b; dst1 +=
  // 0x400; }`: the low byte of dst2 is a copy of dst1's, and no pointer
  // reaches the slots, whose address the function doesn't take. With
  // `&lo` taken, the store through the pointer may write it.
  const auto loop = [](bool taken) {
    Instrs instrs;
    if (taken) {
      instrs.push_back(ir::LoadAddress{.src = data("__local_f__lo"), .dst = data("out")});
    }
    for (auto ins : Instrs{
             imm_mov(8, kX),
             ir::Label{.name = ".loop"},
             mov(data("__local_f__lo"), kA),
             mov(kA, data("__local_f__p")),
             mov(data("__local_f__hi"), kA),
             ir::Xor{.src1 = kA, .src2 = data("tgl"), .dst = kA},
             mov(kA, ir::Data{.name = "__local_f__p", .offset = 1}),
             mov(data("b"), kA),
             mov(kA, ir::IndirectZpY{.address = 0x86}),
             ir::Dec{.dst = kX},
             ir::Branch{.cond = ir::NE{}, .target = ".loop"},
             ir::Return{},
         }) {
      instrs.push_back(std::move(ins));
    }
    return instrs;
  };
  const Instrs out = run(loop(false));
  CHECK(stores_to(out, 0, label_index(out, ".loop"), "__local_f__p"));
  const Instrs taken = loop(true);
  CHECK(run(taken) == taken);
}

namespace {

// `for (;;) { if (n == 3) return h(n); dst = src; buf[n] = n; n--; }`
// after tail_call, with the store `store` in the place of `dst = src`
// and the way out `exit`.
Instrs tail_call_loop(const Instrs& store, ir::Type_instruction exit) {
  Instrs out = {
      ir::Label{.name = ".loop"},
      ir::Compare{.left = kX, .right = ir::Imm{.value = 3}},
      ir::Branch{.cond = ir::NE{}, .target = ".skip"},
      mov(kX, kA),
      std::move(exit),
      ir::Label{.name = ".skip"},
  };
  out.insert(out.end(), store.begin(), store.end());
  for (auto ins : Instrs{
           mov(kX, kA),
           mov(kA, ir::IndexedData{.name = "buf", .index = ir::X{}}),
           ir::Dec{.dst = kX},
           ir::Jump{.target = ".loop"},
       }) {
    out.push_back(std::move(ins));
  }
  return out;
}

}  // namespace

TEST_CASE("licm leaves a store that a tail call out of the loop can skip") {
  // `h` reads `glob`, and the first pass can leave through the `JMP h`
  // before the store has run.
  const ir::Type_instruction tail = ir::Jump{.target = "h", .reg_args = {"A"}};
  const Instrs constant = tail_call_loop({imm_mov(9, kA), mov(kA, data("glob"))}, tail);
  CHECK(run(constant) == constant);
  const Instrs of_y = tail_call_loop({mov(kY, data("glob"))}, tail);
  CHECK(run(of_y) == of_y);
  // A branch straight to another function leaves the same way.
  const Instrs branch = tail_call_loop({mov(kY, data("glob"))},
                                       ir::Branch{.cond = ir::EQ{}, .target = "h"});
  CHECK(run(branch) == branch);
}

TEST_CASE("licm hoists a store to its own slot past a tail call") {
  // No other function reads the caller's slot, whose address it doesn't
  // take.
  const Instrs loop = tail_call_loop({mov(kY, data("__local_f__slot"))},
                                     ir::Jump{.target = "h", .reg_args = {"A"}});
  const Instrs out = run(loop);
  CHECK(stores_to(out, 0, label_index(out, ".loop"), "__local_f__slot"));
  CHECK_FALSE(stores_to(out, label_index(out, ".loop"), out.size(), "__local_f__slot"));
}

TEST_CASE("licm counts the writes of a byte that two slot names share") {
  // The zero-page plan gives the parameter slots of g and h, which never
  // run at once, the same byte, so the `STX` writes the byte that the
  // `LDA` after the constant store reads.
  const ir::Type_operand p = data("__zpabi_g__p0");
  const ir::Type_operand q = data("__zpabi_h__p1");
  const Instrs loop = {
      imm_mov(3, kX),
      ir::Label{.name = ".loop"},
      imm_mov(1, p),
      mov(p, kA),
      mov(kA, ir::IndexedData{.name = "buf", .index = ir::X{}}),
      mov(kX, q),
      ir::Dec{.dst = kX},
      ir::Branch{.cond = ir::NE{}, .target = ".loop"},
      ir::Label{.name = ".done"},
      ir::Return{},
  };
  const auto licm = [&](const c6502::passes::SymbolAddrs& slots) {
    ir::Program prog{.top_level = {ir::Function{
                         .name = "f", .is_global = false, .instructions = loop}}};
    prog = apply_licm(std::move(prog), AsmContext{}, &slots, &slots);
    return std::get<ir::Function>(prog.top_level[0]).instructions;
  };
  CHECK(licm({{"__zpabi_g__p0", 0x87}, {"__zpabi_h__p1", 0x87}}) == loop);
  // At another address, nothing else in the loop writes the byte.
  const Instrs out = licm({{"__zpabi_g__p0", 0x87}, {"__zpabi_h__p1", 0x88}});
  CHECK(stores_to(out, 0, label_index(out, ".loop"), "__zpabi_g__p0"));
}

TEST_CASE("licm counts the writes of a byte that two slots in absolute memory share") {
  // The register allocator can give a local the byte of a pointer's high
  // half, which other code then names by the local. The `LoadAddress`
  // writes both bytes of the pointer, so the copy of the local has to
  // stay after it.
  const Instrs loop = {
      imm_mov(3, kX),
      ir::Label{.name = ".loop"},
      ir::LoadAddress{.src = ir::Frame{.offset = 30}, .dst = data("__local_f__p")},
      mov(data("__local_f__t"), kA),
      mov(kA, data("__local_f__copy")),
      ir::Dec{.dst = kX},
      ir::Branch{.cond = ir::NE{}, .target = ".loop"},
      ir::Return{},
  };
  const auto licm = [&](int t) {
    const c6502::passes::SymbolAddrs slots{
        {"__local_f__p", 0x200}, {"__local_f__t", t}, {"__local_f__copy", 0x210}};
    ir::Program prog{.top_level = {ir::Function{
                         .name = "f", .is_global = false, .instructions = loop}}};
    prog = apply_licm(std::move(prog), AsmContext{}, &slots, &slots);
    return std::get<ir::Function>(prog.top_level[0]).instructions;
  };
  CHECK(licm(0x201) == loop);
  // At another address, nothing in the loop writes the local.
  const Instrs out = licm(0x202);
  CHECK(stores_to(out, 0, label_index(out, ".loop"), "__local_f__copy"));
}
