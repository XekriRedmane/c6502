#include <memory>
#include <string>
#include <vector>

#include "asm_ast.h"
#include "compile_case.h"
#include "doctest.h"
#include "passes/reroll_copies.h"
#include "sim_case.h"

namespace ir = c6502::asm_ast;
using c6502::passes::apply_reroll_copies;

namespace {

using Instrs = std::vector<ir::Type_instruction>;

const ir::Type_operand kA = ir::Reg{.reg = ir::A{}};
const ir::Type_operand kX = ir::Reg{.reg = ir::X{}};
const ir::Type_operand kY = ir::Reg{.reg = ir::Y{}};

ir::Type_instruction mov(ir::Type_operand src, ir::Type_operand dst, bool is_volatile = false) {
  return ir::Mov{.src = src, .dst = dst, .is_volatile = is_volatile};
}

ir::Type_operand data(const std::string& name, int offset) {
  return ir::Data{.name = name, .offset = offset};
}

ir::Type_operand imm(int v) { return ir::Imm{.value = v}; }

// `n` copies `dst[k] = src[k]` through A, with the source bytes from
// `src_off` and the destination bytes from `dst_off`.
Instrs copies(const std::string& src, int src_off, const std::string& dst, int dst_off, int n) {
  Instrs out;
  for (int k = 0; k < n; ++k) {
    out.push_back(mov(data(src, src_off + k), kA));
    out.push_back(mov(kA, data(dst, dst_off + k)));
  }
  return out;
}

Instrs loop(const ir::Type_operand& counter, int n, ir::Type_operand src, ir::Type_operand dst) {
  return {mov(imm(n - 1), counter),
          ir::Label{.name = ".f@reroll@0"},
          mov(src, kA),
          mov(kA, dst),
          ir::Dec{.dst = counter},
          ir::Branch{.cond = ir::PL{}, .target = ".f@reroll@0"}};
}

ir::Program program(Instrs instrs, std::vector<ir::Type_top_level> statics = {}) {
  ir::Program prog{.top_level = {ir::Function{
                       .name = "f", .is_global = false, .instructions = std::move(instrs)}}};
  for (auto& s : statics) {
    prog.top_level.push_back(std::move(s));
  }
  return prog;
}

Instrs run(Instrs instrs, std::vector<ir::Type_top_level> statics = {}) {
  ir::Program prog = program(std::move(instrs), std::move(statics));
  prog = apply_reroll_copies(std::move(prog), c6502::passes::AsmContext{});
  return std::get<ir::Function>(prog.top_level[0]).instructions;
}

Instrs with_return(Instrs instrs, bool save_a = false) {
  instrs.push_back(ir::Return{.save_a = save_a});
  return instrs;
}

ir::Type_operand indexed(const std::string& name, int offset, ir::Type_reg index) {
  return ir::IndexedData{.name = name, .offset = offset, .index = index};
}

}  // namespace

TEST_CASE("reroll_copies counts X down through six absolute copies") {
  // 6 * (3 + 3) = 36 bytes, against the loop's 2 + 3 + 3 + 1 + 2 = 11.
  CHECK(run(with_return(copies("src", 0, "dst", 2, 6))) ==
        with_return(loop(kX, 6, indexed("src", 0, ir::X{}), indexed("dst", 2, ir::X{}))));
}

TEST_CASE("reroll_copies takes the copies in any order that grows the range") {
  Instrs in;
  for (int k : {3, 2, 4, 1, 0}) {
    in.push_back(mov(data("src", k), kA));
    in.push_back(mov(kA, data("dst", k)));
  }
  CHECK(run(with_return(in)) ==
        with_return(loop(kX, 5, indexed("src", 0, ir::X{}), indexed("dst", 0, ir::X{}))));
}

TEST_CASE("reroll_copies reads runtime bytes as consecutive addresses") {
  // This is `bin2bcd`'s copy of HARGS+2..4 into HARGS+8..10. The copies
  // take 3 * (2 + 2) = 12 bytes in zero page, and the loop 2 + 2 + 2 +
  // 1 + 2 = 9.
  CHECK(run(with_return(copies("HARGS", 2, "HARGS", 8, 3))) ==
        with_return(loop(kX, 3, indexed("HARGS", 2, ir::X{}), indexed("HARGS", 8, ir::X{}))));
  SUBCASE("two copies in zero page take less than the loop") {
    const Instrs two = with_return(copies("HARGS", 2, "HARGS", 8, 2));
    CHECK(run(two) == two);
  }
}

TEST_CASE("reroll_copies walks a pointer with Y into a static") {
  // `LDY #0; LDA (p),Y; STA buf` and three of `INY; LDA (p),Y; STA
  // buf+k` are 25 bytes, against the loop's 10.
  Instrs in;
  for (int k = 0; k < 4; ++k) {
    in.push_back(mov(ir::IndirectZp{.address = 0x80, .offset = k}, kA));
    in.push_back(mov(kA, data("buf", k)));
  }
  const ir::Type_top_level buf =
      ir::StaticVariable{.name = "buf", .is_global = false, .init = {ir::ZeroInit{.bytes = 4}}};
  CHECK(run(with_return(in), {buf}) ==
        with_return(loop(kY, 4, ir::IndirectZpY{.address = 0x80}, indexed("buf", 0, ir::Y{}))));
  SUBCASE("a global that the pointer may reach") {
    CHECK(run(with_return(in)) == with_return(in));
  }
  SUBCASE("offsets that don't start at 0") {
    Instrs from_one;
    for (int k = 1; k < 5; ++k) {
      from_one.push_back(mov(ir::IndirectZp{.address = 0x80, .offset = k}, kA));
      from_one.push_back(mov(kA, data("buf", k)));
    }
    CHECK(run(with_return(from_one), {buf}) == with_return(from_one));
  }
}

TEST_CASE("reroll_copies leaves copies that the loop would change") {
  SUBCASE("a destination that a later copy reads") {
    // `a[k] = a[k + 1]`, which the loop's order would read after writing.
    const Instrs shift = with_return(copies("a", 1, "a", 0, 4));
    CHECK(run(shift) == shift);
  }
  SUBCASE("a volatile load") {
    // The volatile copy splits the run into two copies of one byte.
    Instrs in = copies("src", 0, "dst", 0, 3);
    in[2] = mov(data("src", 1), kA, true);
    in = with_return(in);
    CHECK(run(in) == in);
  }
  SUBCASE("A read after the copies") {
    const Instrs in = with_return(copies("src", 0, "dst", 0, 4), true);
    CHECK(run(in) == in);
  }
  SUBCASE("X and Y both read after the copies") {
    Instrs in = copies("src", 0, "dst", 0, 4);
    in.push_back(mov(kX, data("out", 0)));
    in.push_back(mov(kY, data("out", 1)));
    in = with_return(in);
    CHECK(run(in) == in);
  }
  SUBCASE("N and Z read after the copies") {
    Instrs in = copies("src", 0, "dst", 0, 4);
    in.push_back(ir::Branch{.cond = ir::EQ{}, .target = ".z"});
    in.push_back(ir::Label{.name = ".z"});
    in = with_return(in);
    CHECK(run(in) == in);
  }
}

TEST_CASE("reroll_copies leaves stores through a pointer that a pointer may reach") {
  // `q` is a user zero-page pointer at $40, so `q` may point at its own
  // bytes, and the store to `q[0]` or `q[1]` then sends the stores after
  // it elsewhere. The loop stores from the last byte down, so it would
  // send other stores elsewhere.
  Instrs in;
  for (int k = 0; k < 4; ++k) {
    in.push_back(mov(data("buf", k), kA));
    in.push_back(mov(kA, ir::IndirectZp{.address = 0x40, .offset = k}));
  }
  in = with_return(in);
  const ir::Type_top_level buf =
      ir::StaticVariable{.name = "buf", .is_global = false, .init = {ir::ZeroInit{.bytes = 4}}};
  c6502::passes::UserZpGlobals user;
  user.addrs = {{"q", 0x40}};
  user.bytes = {0x40, 0x41};
  user.pinned = {"q"};
  c6502::passes::AsmContext ctx;
  ctx.user_zp = std::make_shared<const c6502::passes::UserZpGlobals>(user);
  const ir::Program out = apply_reroll_copies(program(in, {buf}), ctx);
  CHECK(std::get<ir::Function>(out.top_level[0]).instructions == in);
  // `p` is a local in the compiler slot at $80, which the code sets
  // before the copies through it.
  Instrs slot = {mov(imm(0), kA), mov(kA, data("__local_f__p", 0)), mov(kA, data("__local_f__p", 1))};
  for (int k = 0; k < 4; ++k) {
    slot.push_back(mov(data("buf", k), kA));
    slot.push_back(mov(kA, ir::IndirectZp{.address = 0x80, .offset = k}));
  }
  slot = with_return(slot);
  const c6502::passes::SymbolAddrs slots = {{"__local_f__p", 0x80}, {"__local_f__q", 0x82}};
  const auto rolled = [&](const Instrs& code, const c6502::passes::SymbolAddrs* symbols) {
    const ir::Program out = apply_reroll_copies(program(code, {buf}), ctx, symbols);
    return std::get<ir::Function>(out.top_level[0]).instructions != code;
  };
  SUBCASE("a compiler slot whose address isn't taken rerolls") {
    CHECK(rolled(slot, &slots));
  }
  SUBCASE("a compiler slot whose address is taken may point at itself") {
    // `p = (char *)&p;` would make the store to `p[0]` change `p`.
    Instrs taken = slot;
    taken.insert(taken.begin(), mov(ir::ImmLabelLow{.name = "__local_f__p", .offset = 0},
                                    data("__local_f__q", 0)));
    CHECK_FALSE(rolled(taken, &slots));
  }
  SUBCASE("a slot below p whose address is taken may extend over p") {
    // The slots carry no size, so the 4-byte struct `s` of another
    // function at $7E may hold the bytes $80 and $81, which `p` shares,
    // and `&s.c[2]` is then the address of p.
    const c6502::passes::SymbolAddrs below = {
        {"__local_g__s", 0x7E}, {"__local_f__p", 0x80}, {"__local_f__q", 0x82}};
    Instrs taken = slot;
    taken.insert(taken.begin(), mov(ir::ImmLabelLow{.name = "__local_g__s", .offset = 0},
                                    data("__local_f__q", 0)));
    CHECK_FALSE(rolled(taken, &below));
  }
  SUBCASE("without the slots' addresses, a pointer in zero page may point at itself") {
    CHECK_FALSE(rolled(slot, nullptr));
  }
}

TEST_CASE("reroll_copies counts Y when X is read after the copies") {
  Instrs in = copies("src", 0, "dst", 0, 4);
  in.push_back(mov(kX, data("out", 0)));
  Instrs want = loop(kY, 4, indexed("src", 0, ir::Y{}), indexed("dst", 0, ir::Y{}));
  want.push_back(mov(kX, data("out", 0)));
  CHECK(run(with_return(in)) == with_return(want));
}

namespace c6502::suite {
namespace {

TEST_CASE("reroll_copies: copies through a loop give the bytes the source wrote") {
  const std::string src = R"c(
#include <stdint.h>
static uint8_t from[6];
static uint8_t to[8];
static uint8_t shifted[5];
void save(void) {
    to[1] = from[0];
    to[2] = from[1];
    to[3] = from[2];
    to[4] = from[3];
    to[5] = from[4];
    to[6] = from[5];
}
void load(const uint8_t *p) {
    from[0] = p[0];
    from[1] = p[1];
    from[2] = p[2];
    from[3] = p[3];
    from[4] = p[4];
    from[5] = p[5];
}
void shift(void) {
    shifted[0] = shifted[1];
    shifted[1] = shifted[2];
    shifted[2] = shifted[3];
    shifted[3] = shifted[4];
}
int main(void) {
    static uint8_t init[6] = {3, 5, 7, 11, 13, 17};
    for (uint8_t i = 0; i < 5; i++) {
        shifted[i] = (uint8_t)(i + 1);
    }
    load(init);
    save();
    shift();
    uint16_t sum = to[0] + to[7];
    for (uint8_t i = 1; i < 7; i++) {
        sum = sum * 3 + to[i];
    }
    for (uint8_t i = 0; i < 5; i++) {
        sum = sum * 2 + shifted[i];
    }
    return sum % 1000;
}
)c";
  unsigned sum = 0;
  for (unsigned v : {3u, 5u, 7u, 11u, 13u, 17u}) {
    sum = (sum * 3 + v) & 0xFFFF;
  }
  for (unsigned v : {2u, 3u, 4u, 5u, 5u}) {
    sum = (sum * 2 + v) & 0xFFFF;
  }
  const std::string text = codegen(src, Pipeline::kOptimized);
  CHECK(text.find(".save@reroll@0:") != std::string::npos);
  for (const Pipeline pipeline : kBothPipelines) {
    CAPTURE(pipeline);
    CHECK(build_sim(src, pipeline).run().return_int() == static_cast<int>(sum % 1000));
  }
}

}  // namespace
}  // namespace c6502::suite
