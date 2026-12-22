#include <string>
#include <vector>

#include "asm_ast.h"
#include "doctest.h"
#include "passes/asm_context.h"
#include "passes/loop_invariant_a.h"

namespace ir = c6502::asm_ast;
using c6502::passes::apply_loop_invariant_a;
using c6502::passes::AsmContext;

namespace {

using Instrs = std::vector<ir::Type_instruction>;

const ir::Type_operand kA = ir::Reg{.reg = ir::A{}};
const ir::Type_operand kY = ir::Reg{.reg = ir::Y{}};
const ir::Type_operand kKey = ir::Data{.name = "key", .offset = 0};
const ir::Type_operand kKeyHi = ir::Data{.name = "key", .offset = 1};
const ir::Type_operand kCount = ir::Data{.name = "count", .offset = 0};

ir::Type_operand tab(int base) {
  return ir::IndexedData{.name = "", .offset = base, .index = ir::Y{}};
}

ir::Type_instruction lda(ir::Type_operand src) {
  return ir::Mov{.src = src, .dst = kA, .is_volatile = false};
}

ir::Type_instruction label(const char* name) { return ir::Label{.name = name}; }

Instrs run(Instrs instrs) {
  ir::Program prog{.top_level = {ir::Function{
                       .name = "f", .is_global = true, .instructions = instrs}}};
  prog = apply_loop_invariant_a(std::move(prog), AsmContext{});
  return std::get<ir::Function>(prog.top_level[0]).instructions;
}

// Returns the shape `find_index_of_page_table` compiles to before the
// pass, which compares table bytes against a two-byte key, with
// `extra` at the start of `.next`.
Instrs search_loop(const Instrs& extra = {}) {
  Instrs out = {
      ir::Mov{.src = ir::Imm{.value = 0}, .dst = kY, .is_volatile = false},
      label(".loop"),
      lda(tab(0x2200)),
      ir::Compare{.left = kA, .right = kKey},
      ir::Branch{.cond = ir::NE{}, .target = ".next"},
      lda(tab(0x2280)),
      ir::Compare{.left = kA, .right = kKeyHi},
      ir::Branch{.cond = ir::NE{}, .target = ".next"},
      ir::Mov{.src = kY, .dst = kA, .is_volatile = false},
      ir::Return{.save_a = true},
      label(".next"),
  };
  out.insert(out.end(), extra.begin(), extra.end());
  const Instrs tail = {
      ir::Inc{.dst = kY},
      ir::Dec{.dst = kCount},
      ir::Branch{.cond = ir::NE{}, .target = ".loop"},
      ir::Mov{.src = ir::Imm{.value = 0xFF}, .dst = kA, .is_volatile = false},
      ir::Return{.save_a = true},
  };
  out.insert(out.end(), tail.begin(), tail.end());
  return out;
}

// Returns a search for one key byte, with `extra` at the start of
// `.next`. A still holds the key at `.next` after the rewrite, so the
// back edge skips the reload unless `extra` writes A.
Instrs one_key_loop(const Instrs& extra) {
  Instrs out = {
      ir::Mov{.src = ir::Imm{.value = 0}, .dst = kY, .is_volatile = false},
      label(".loop"),
      lda(tab(0x2200)),
      ir::Compare{.left = kA, .right = kKey},
      ir::Branch{.cond = ir::NE{}, .target = ".next"},
      ir::Mov{.src = kY, .dst = kA, .is_volatile = false},
      ir::Return{.save_a = true},
      label(".next"),
  };
  out.insert(out.end(), extra.begin(), extra.end());
  const Instrs tail = {
      ir::Inc{.dst = kY},
      ir::Dec{.dst = kCount},
      ir::Branch{.cond = ir::NE{}, .target = ".loop"},
      ir::Mov{.src = ir::Imm{.value = 0xFF}, .dst = kA, .is_volatile = false},
      ir::Return{.save_a = true},
  };
  out.insert(out.end(), tail.begin(), tail.end());
  return out;
}

// Returns the target of the loop's back edge, the `BNE` after `DEC count`.
std::string back_edge(const Instrs& instrs) {
  for (std::size_t i = 0; i + 1 < instrs.size(); ++i) {
    if (instrs[i] == ir::Type_instruction{ir::Dec{.dst = kCount}}) {
      return std::get<ir::Branch>(instrs[i + 1]).target;
    }
  }
  return "";
}

long index_of(const Instrs& instrs, const ir::Type_instruction& ins) {
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    if (instrs[i] == ins) {
      return static_cast<long>(i);
    }
  }
  return -1;
}

}  // namespace

TEST_CASE("loop_invariant_a hoists the key with a reload on the clobbering path") {
  const Instrs out = run(search_loop());
  const long loop = index_of(out, label(".loop"));
  REQUIRE(loop > 0);
  // The key is loaded once before the loop, and the loop compares the
  // table against A.
  CHECK(out[loop - 1] == lda(kKey));
  CHECK(out[loop + 1] == ir::Type_instruction{ir::Compare{.left = kA, .right = tab(0x2200)}});
  // The branch on the high byte's mismatch goes through a reload stub
  // placed after the RTS, which falls into `.next`.
  const long next = index_of(out, label(".next"));
  REQUIRE(next > 1);
  CHECK(out[next - 1] == lda(kKey));
  const auto* stub = std::get_if<ir::Label>(&out[next - 2]);
  REQUIRE(stub != nullptr);
  CHECK(out[loop + 5] ==
        ir::Type_instruction{ir::Branch{.cond = ir::NE{}, .target = stub->name}});
  // The fast path, the low byte's mismatch, has no load.
  CHECK(out[loop + 2] == ir::Type_instruction{ir::Branch{.cond = ir::NE{}, .target = ".next"}});
}

TEST_CASE("loop_invariant_a reloads the key after the moves asm_emit writes through A") {
  const ir::Type_operand m = ir::Data{.name = "m", .offset = 0};
  const ir::Type_operand frame = ir::Frame{.offset = 2};
  const Instrs out = run(one_key_loop({}));
  REQUIRE(out != one_key_loop({}));
  CHECK(back_edge(out) == ".loop");
  for (const Instrs& extra : {
           Instrs{ir::Mov{.src = ir::Imm{.value = 7}, .dst = m, .is_volatile = false}},
           Instrs{ir::Mov{.src = kCount, .dst = m, .is_volatile = false}},
           Instrs{ir::Mov{.src = kY, .dst = frame, .is_volatile = false}},
           Instrs{ir::LoadAddress{.src = kCount, .dst = m}},
           Instrs{ir::ArithmeticShiftLeft{.dst = frame}},
       }) {
    CAPTURE(c6502::asdl::dump(extra.front()));
    // The `Frame` forms set up Y, the loop's index, and the pass leaves
    // the loop alone.
    const Instrs got = run(one_key_loop(extra));
    CHECK((got == one_key_loop(extra) || back_edge(got) != ".loop"));
  }
}

TEST_CASE("loop_invariant_a leaves loops it can't rewrite") {
  SUBCASE("the key written in the loop") {
    const Instrs instrs = search_loop({ir::Inc{.dst = kKey}});
    CHECK(run(instrs) == instrs);
  }
  SUBCASE("a store through a pointer in the loop") {
    // The pointer may point at the key.
    const Instrs instrs = search_loop(
        {ir::Mov{.src = ir::Imm{.value = 0}, .dst = ir::IndirectZpY{.address = 144},
                 .is_volatile = false}});
    CHECK(run(instrs) == instrs);
  }
  SUBCASE("a call in the loop") {
    const Instrs instrs = search_loop({ir::Call{.name = "g"}});
    CHECK(run(instrs) == instrs);
  }
  SUBCASE("A read after the compare") {
    // `.next` stores A, so A must still hold the table byte there.
    const Instrs instrs = search_loop(
        {ir::Mov{.src = kA, .dst = ir::Data{.name = "t", .offset = 0}, .is_volatile = false}});
    CHECK(run(instrs) == instrs);
  }
  SUBCASE("C read after the compare") {
    // Swapping the CMP's operands changes C, so a BCC after it keeps
    // the original order.
    const Instrs instrs = search_loop({ir::Branch{.cond = ir::CC{}, .target = ".loop"}});
    CHECK(run(instrs) == instrs);
  }
  SUBCASE("a LoadAddress whose high byte is the key") {
    // `LoadAddress` writes `key-1` and `key`, so the key changes in the
    // loop.
    const Instrs instrs = one_key_loop(
        {ir::LoadAddress{.src = ir::Frame{.offset = 1}, .dst = ir::Data{.name = "key", .offset = -1}}});
    CHECK(run(instrs) == instrs);
  }
  SUBCASE("C passed to a call after the loop") {
    // The loop's exit passes the compare's carry to `g` as an `in_carry`
    // argument, which the swapped compare would change.
    const Instrs instrs = {
        ir::Mov{.src = ir::Imm{.value = 0}, .dst = kY, .is_volatile = false},
        label(".loop"),
        lda(tab(0x2200)),
        ir::Compare{.left = kA, .right = kKey},
        ir::Branch{.cond = ir::NE{}, .target = ".next"},
        ir::Mov{.src = kY, .dst = kA, .is_volatile = false},
        ir::Return{.save_a = true},
        label(".next"),
        ir::Inc{.dst = kY},
        ir::Dec{.dst = kCount},
        ir::Branch{.cond = ir::NE{}, .target = ".loop"},
        ir::Call{.name = "g", .reg_args = {"C"}},
        ir::Return{},
    };
    CHECK(run(instrs) == instrs);
  }
}

TEST_CASE("loop_invariant_a puts no reload before a way out of the loop where A is read") {
  // `.q` doesn't touch A, but its `BEQ .done` leaves the loop with the
  // Y that `TYA` put in A, which the `RTS` returns. A reload at `.q`
  // would return the key (fuzz program loops9964).
  const Instrs out = run({
      ir::Mov{.src = ir::Imm{.value = 0}, .dst = kY, .is_volatile = false},
      label(".loop"),
      lda(ir::Imm{.value = 7}),
      ir::Compare{.left = kA, .right = kKey},
      ir::Branch{.cond = ir::NE{}, .target = ".next"},
      lda(tab(0x2200)),
      label(".next"),
      ir::Mov{.src = kY, .dst = kA, .is_volatile = false},
      label(".q"),
      ir::Dec{.dst = kCount},
      ir::Branch{.cond = ir::EQ{}, .target = ".done"},
      ir::Jump{.target = ".loop"},
      label(".done"),
      ir::Return{.save_a = true},
  });
  const long q = index_of(out, label(".q"));
  REQUIRE(q > 0);
  CHECK(out[q - 1] == ir::Type_instruction{ir::Mov{.src = kY, .dst = kA, .is_volatile = false}});
  CHECK(out[q + 1] == ir::Type_instruction{ir::Dec{.dst = kCount}});
}

TEST_CASE("loop_invariant_a puts no reload before a branch on the N and Z it would change") {
  // `.q` doesn't touch A, but its `BEQ` reads the Z that the load of the
  // second table byte set. The `LDA key` that the way into `.q` needs
  // would set Z from the key, so the pass leaves the loop alone.
  const Instrs instrs = {
      ir::Mov{.src = ir::Imm{.value = 0}, .dst = kY, .is_volatile = false},
      label(".loop"),
      lda(tab(0x2200)),
      ir::Compare{.left = kA, .right = kKey},
      ir::Branch{.cond = ir::NE{}, .target = ".next"},
      lda(tab(0x2280)),
      label(".q"),
      ir::Branch{.cond = ir::EQ{}, .target = ".loop"},
      label(".next"),
      ir::Inc{.dst = kY},
      ir::Dec{.dst = kCount},
      ir::Branch{.cond = ir::NE{}, .target = ".loop"},
      ir::Return{.save_a = false},
  };
  CHECK(run(instrs) == instrs);
}
