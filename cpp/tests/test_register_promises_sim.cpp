// C functions declared `[[c6502::preserves_x]]` or `preserves_y`
// (docs/attributes.md), called from a stand-in routine that loads X and
// Y, calls each function, and stores what X and Y hold after it. Each
// function keeps its promise by proof or by a save, in each pipeline,
// and a caller in another unit keeps a value in X across its calls. The
// last case runs check_register_promises on hand-written asm.
#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "asm_ast.h"
#include "compile_case.h"
#include "doctest.h"
#include "errors.h"
#include "passes/asm_context.h"
#include "passes/register_promises.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

constexpr std::int64_t kProbe = 0xD000;
constexpr std::int64_t kOut = 0x3100;
constexpr std::uint8_t kX = 0x5A;
constexpr std::uint8_t kY = 0xA5;

const std::string kProbeDecl = "[[c6502::address(0xD000)]] void probe(void);\n";

std::uint8_t lo(std::int64_t v) { return static_cast<std::uint8_t>(v & 0xFF); }
std::uint8_t hi(std::int64_t v) { return static_cast<std::uint8_t>((v >> 8) & 0xFF); }

// For each function in turn, LDX #kX ; LDY #kY ; JSR f ; STX out ;
// STY out+1, with out at kOut + 2 * its index, and then RTS.
Bytes probe(const sim::Simulation& s, const std::vector<std::string>& fns) {
  Bytes out;
  for (std::size_t i = 0; i < fns.size(); ++i) {
    const std::int64_t f = s.symbol(fns[i]);
    const std::int64_t at = kOut + 2 * static_cast<std::int64_t>(i);
    const Bytes call = {0xA2, kX,    0xA0,   kY,     0x20, lo(f),      hi(f),
                        0x8E, lo(at), hi(at), 0x8C, lo(at + 1), hi(at + 1)};
    out.insert(out.end(), call.begin(), call.end());
  }
  out.push_back(0x60);
  return out;
}

// Runs `main`, which calls the probe.
sim::SimResult run_probe(const std::string& src, bool optimize,
                         const std::vector<std::string>& fns) {
  SimOptions options;
  options.optimize = optimize;
  options.inline_calls = false;
  auto s = build_sim(kProbeDecl + src, options);
  poke(s.cpu.memory, kProbe, probe(s, fns));
  auto result = s.run(5'000'000);
  REQUIRE_FALSE(result.timed_out);
  return result;
}

std::vector<std::string> body(const std::string& src, bool optimize, const std::string& fn) {
  Options options;
  options.optimize = optimize;
  options.inline_calls = false;
  return function_body(codegen(kProbeDecl + src, options), fn);
}

bool has(const std::vector<std::string>& lines, const std::string& prefix) {
  for (const auto& l : lines) {
    if (l.rfind(prefix, 0) == 0) return true;
  }
  return false;
}

TEST_CASE("register_promises: a function that never writes X keeps it with no save") {
  const std::string src = R"c(unsigned char g;
[[c6502::preserves_x]] void bump(void) { g += 3; }
int main(void) { probe(); return g; }
)c";
  const auto lines = body(src, true, "bump");
  CHECK_FALSE(has(lines, "PHA"));
  CHECK_FALSE(has(lines, "TXA"));
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    const auto r = run_probe(src, optimize, {"bump"});
    CHECK(r.memory[kOut] == kX);
    CHECK(r.return_int() == 3);
  }
}

TEST_CASE("register_promises: a function that writes X and Y saves and restores them") {
  // The loop indexes `t`, and the frame of the unoptimized code is torn
  // down through X and Y.
  const std::string src = R"c(unsigned char t[8];
unsigned char k = 10;
[[c6502::preserves_x, c6502::preserves_y]] void fill(void) {
    for (unsigned char i = 0; i != 8; i++) t[i] = (unsigned char)(t[i] + i + k);
}
int main(void) { probe(); return t[7]; }
)c";
  CHECK(has(body(src, true, "fill"), "PHA"));
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    const auto r = run_probe(src, optimize, {"fill"});
    CHECK(r.memory[kOut] == kX);
    CHECK(r.memory[kOut + 1] == kY);
    CHECK(r.return_int() == 17);
  }
}

TEST_CASE("register_promises: a function that returns a byte and its flags keeps X") {
  // Under -O, a zp_abi function that returns a byte sets N and Z from it
  // at its return, which it does with TAY when it gives X back.
  const std::string src = R"c(unsigned char buf[4] = {7, 0, 9, 0};
unsigned char k;
[[c6502::zp_abi, c6502::preserves_x]] unsigned char next(void) { return buf[k++]; }
int main(void) {
    unsigned char n = 0;
    probe();
    while (k != 4) {
        if (next()) n++;
    }
    return n;
}
)c";
  // One that gives both X and Y back sets N and Z with `ORA #0`, or
  // with the `LDA` that ends its restore.
  const std::string both = replace_all(src, "c6502::preserves_x]]",
                                       "c6502::preserves_x, c6502::preserves_y]]");
  for (const auto& text : {src, both}) {
    CHECK(search("; def next .*nz=true", codegen(kProbeDecl + text, true)));
    // The probe takes the 7, and the loop finds the 9.
    for (bool optimize : {false, true}) {
      INFO("optimize=" << optimize);
      const auto r = run_probe(text, optimize, {"next"});
      CHECK(r.memory[kOut] == kX);
      if (text == both) {
        CHECK(r.memory[kOut + 1] == kY);
      }
      CHECK(r.return_int() == 1);
    }
  }
}

TEST_CASE("register_promises: a tail call keeps the promise only to a function that makes it") {
  // `outer` ends by calling `inner`, which gives X back too, so the call
  // stays a tail call. `other` ends by calling `plain`, which writes X,
  // so the call becomes a JSR followed by the restore. `third` ends by
  // calling `quiet`, which makes no promise but never writes X, so the
  // call stays a tail call, and so does the call in `fourth`, whose RTS
  // a branch reaches as well.
  const std::string src = R"c(unsigned char t[4];
unsigned char k = 2;
unsigned char g;
[[c6502::preserves_x]] void inner(void) { t[k] = 5; }
void plain(void) { t[k] = 6; }
void quiet(void) { t[0] = 7; }
[[c6502::preserves_x]] void outer(void) { g++; inner(); }
[[c6502::preserves_x]] void other(void) { g++; plain(); }
[[c6502::preserves_x]] void third(void) { g++; quiet(); }
[[c6502::preserves_x]] void fourth(void) {
    g++;
    if (k == 2) quiet();
}
int main(void) { probe(); return g; }
)c";
  // The JMP may fall through into `inner`, which follows `outer`.
  const auto outer = body(src, true, "outer");
  CHECK_FALSE(has(outer, "JSR inner"));
  CHECK_FALSE(has(outer, "PHA"));
  const auto other = body(src, true, "other");
  CHECK(has(other, "JSR plain"));
  CHECK_FALSE(has(other, "JMP plain"));
  for (const char* fn : {"third", "fourth"}) {
    INFO(fn);
    const auto lines = body(src, true, fn);
    CHECK_FALSE(has(lines, "JSR quiet"));
    CHECK_FALSE(has(lines, "PHA"));
  }
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    const auto r = run_probe(src, optimize, {"outer", "other", "third", "fourth"});
    for (int i = 0; i != 4; ++i) {
      CHECK(r.memory[kOut + 2 * i] == kX);
    }
    CHECK(r.return_int() == 4);
  }
}

TEST_CASE("register_promises: a callee that saves one register in the other") {
  // `kx` gives X back by `TAY; TXA; PHA; TYA`, since its argument is in
  // A, so it writes Y. Each `*_y` function calls it, by a tail call, by
  // a JSR, or through `mid`, and promises Y, so it has to save Y itself.
  // They used to take `kx` for a function that writes Y nowhere.
  const std::string src = R"c(unsigned char t[16];
[[c6502::preserves_x]] void kx(unsigned char p0) { t[p0]++; }
void mid(unsigned char a) { kx(a); }
[[c6502::preserves_y]] void tail_y(void) { kx(5); }
[[c6502::preserves_y]] void jsr_y(void) { kx(5); t[1] = 3; }
[[c6502::preserves_y]] void chain_y(void) { mid(6); }
int main(void) { probe(); return t[5] + t[6] + t[1]; }
)c";
  // `ky` saves Y in X the same way, and the `*_x` functions promise X.
  const std::string mirror = R"c(unsigned char t[16];
unsigned char *gp = t;
[[c6502::preserves_y]] void ky(unsigned char v) { gp[3] += v; }
void mid(unsigned char a) { ky(a); }
[[c6502::preserves_x]] void tail_x(void) { ky(5); }
[[c6502::preserves_x]] void jsr_x(void) { ky(5); t[1] = 3; }
[[c6502::preserves_x]] void chain_x(void) { mid(6); }
int main(void) { probe(); return t[3] + t[1]; }
)c";
  CHECK(has(body(src, true, "kx"), "TAY"));
  CHECK(has(body(mirror, true, "ky"), "TAX"));
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    const auto r = run_probe(src, optimize, {"tail_y", "jsr_y", "chain_y"});
    const auto m = run_probe(mirror, optimize, {"tail_x", "jsr_x", "chain_x"});
    for (int i = 0; i != 3; ++i) {
      CHECK(r.memory[kOut + 2 * i + 1] == kY);
      CHECK(m.memory[kOut + 2 * i] == kX);
    }
    CHECK(r.return_int() == 6);
    CHECK(m.return_int() == 19);
  }
}

TEST_CASE("register_promises: a save that parks nothing in the other register") {
  // `ky` has nothing in A at its save, so it saves Y by `TYA; PHA` and
  // writes X nowhere. `kx` calls it and promises X, and used to save X
  // around the call because `ky` counted as writing X.
  const std::string src = R"c(unsigned char t[16], n;
unsigned char *p = t;
[[c6502::preserves_y]] void ky(void) { p[3] += 5; }
[[c6502::preserves_x]] void kx(void) { ky(); n++; }
int main(void) { probe(); probe(); return t[3] + n; }
)c";
  CHECK_FALSE(has(body(src, true, "ky"), "TAX"));
  CHECK_FALSE(has(body(src, true, "kx"), "TXA"));
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    const auto r = run_probe(src, optimize, {"ky", "kx"});
    CHECK(r.memory[kOut + 1] == kY);
    CHECK(r.memory[kOut + 2] == kX);
    CHECK(r.return_int() == 22);
  }
}

TEST_CASE("register_promises: a select of constants after the save keeps out of X") {
  // Under -O, late_select_constant runs after the save code is placed.
  // It used to build `g2 != p3` as `LDX #0` ... `LDX #1`, and `main`'s
  // loop, which counts in X across the call, never ended.
  const std::string src = R"c(unsigned char g2 = 52;
unsigned char t[8];
[[c6502::preserves_x]] bool f5(signed char p1, unsigned char p3) {
    return p1 == (g2 != p3);
}
int main(void) {
    probe();
    for (unsigned char i = 0; i < 8; i++) t[i] = f5(i & 1, i);
    unsigned s = 0;
    for (unsigned char i = 0; i < 8; i++) s = s * 3 + t[i] + i;
    return s;
}
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    const auto r = run_probe(src, optimize, {"f5"});
    CHECK(r.memory[kOut] == kX);
    CHECK(r.return_int() == 2456);
  }
}

TEST_CASE("register_promises: a select of constants keeps out of X in a callee of a keeper") {
  // `f6` calls `f5`, which wrote no X when register_promises found that
  // `f6` needs no save of X. late_select_constant then built
  // `g2 != p3` in `f5` as `LDX #0` ... `LDX #1`, and `main`'s loop,
  // which counts in X across the call of `f6`, never ended
  // (`fuzz.mixed` seed 257689).
  const std::string src = R"c(unsigned char g2 = 52;
unsigned char t[8];
bool f5(signed char p1, unsigned char p3) {
    return p1 == (g2 != p3);
}
[[c6502::preserves_x]] bool f6(signed char p1, unsigned char p3) {
    bool r = f5(p1, p3);
    g2 ^= 1;
    return r;
}
int main(void) {
    probe();
    for (unsigned char i = 0; i < 8; i++) t[i] = f6(i & 1, i);
    unsigned s = 0;
    for (unsigned char i = 0; i < 8; i++) s = s * 3 + t[i] + i;
    return s;
}
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    const auto r = run_probe(src, optimize, {"f6"});
    CHECK(r.memory[kOut] == kX);
    CHECK(r.return_int() == 2456);
  }
}

// A caller in another unit keeps its loop counter in X across calls of
// `put`, which the defining unit makes give X back.
const std::string kLib = R"c(unsigned char seen[8];
unsigned char total;
[[c6502::zp_abi, c6502::preserves_x]] void put(register unsigned char c) {
    seen[c & 7]++;
    total += c;
}
)c";
const std::string kMain = R"c([[c6502::zp_abi, c6502::preserves_x]] void put(register unsigned char c);
extern unsigned char total;
unsigned char buf[8] = {1, 2, 3, 4, 5, 6, 7, 8};
int main(void) {
    for (unsigned char i = 0; i != 8; i++) put(buf[i]);
    return total;
}
)c";

std::string compile_unit(const std::string& src, const std::string& path, bool optimize) {
  std::vector<std::string> argv{"c6502", "-", "-S", "-o", path};
  if (optimize) argv.push_back("-O");
  const auto o = compile_main(argv, src);
  CHECK_MESSAGE(o.status == 0, o.err());
  return read_file(path);
}

TEST_CASE("register_promises: a caller in another unit takes the promise from the declaration") {
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    TempDir tmp;
    const std::string lib = compile_unit(kLib, tmp.file("lib.asm"), optimize);
    const std::string main_text = compile_unit(kMain, tmp.file("main.asm"), optimize);
    if (optimize) {
      CHECK(search("; def put .*preserves=X", lib));
      CHECK(search("; ext put .*preserves=X", main_text));
    }
    const std::string out = tmp.file("out");
    CHECK(compile_main({"c6502", tmp.file("lib.asm"), tmp.file("main.asm"), "-o", out}).status ==
          0);
    CHECK(build_linked_sim(out).run().return_int() == 36);
  }
}

TEST_CASE("register_promises: a function that writes the register can't take an inline string") {
  // Only under -O, since without it the string arrives as a pointer
  // and the function never reads its return address.
  const std::string src = R"c(unsigned char out[16];
unsigned char n;
[[c6502::preserves_x, c6502::preserves_y]] void say(const char *s [[c6502::inline_arg(text)]]) {
    while (*s) out[n++] = *s++;
}
)c";
  // The second takes the self-contained form, which pulls the return
  // address itself and calls no helper.
  const std::string self_contained = R"c(void putch(unsigned char c);
[[c6502::preserves_x]] void print(const char *s [[c6502::inline_arg(text, self_contained)]]) {
    for (; *s != 0; ++s) putch((unsigned char)*s);
}
)c";
  for (const auto& text : {src, self_contained}) {
    Options options;
    options.optimize = true;
    const Error e = compile_error(Stage::kCodegen, text, options);
    CHECK(e.type == "RegisterPromiseError");
    CHECK_MESSAGE(contains(e.message, "hide the return address"), e.message);
    CHECK_NOTHROW(codegen(text, false));
  }
}

namespace ir = asm_ast;
using passes::AsmContext;
using passes::NameSet;
using passes::RegisterPromises;

const ir::Type_operand kRegA = ir::Reg{.reg = ir::A{}};
const ir::Type_operand kRegX = ir::Reg{.reg = ir::X{}};
const ir::Type_operand kRegY = ir::Reg{.reg = ir::Y{}};

ir::Type_instruction mov(ir::Type_operand src, ir::Type_operand dst) {
  return ir::Mov{.src = std::move(src), .dst = std::move(dst)};
}
ir::Type_operand imm(int v) { return ir::Imm{.value = v}; }
ir::Type_instruction ret() { return ir::Return{}; }

// `f` promises Y and ends with what it leaves in Y. `g` pushes Y and
// pulls it back. `h` tail-calls `k`, which writes Y, and `s` jumps into
// `tail`, which pulls the X that `s` pushed.
TEST_CASE("check_register_promises follows the registers to each exit") {
  using List = std::vector<ir::Type_instruction>;
  const auto fn = [](const char* name, List instrs) {
    return ir::Function{.name = name, .is_global = true, .instructions = std::move(instrs)};
  };
  const auto program = [&](const char* promised, const char* reg, List instrs) {
    AsmContext ctx;
    ctx.promises = std::make_shared<const RegisterPromises>(
        RegisterPromises{{promised, NameSet{reg}}});
    ir::Program prog{.top_level = {fn(promised, std::move(instrs)),
                                   fn("k", {mov(kRegA, kRegY), ret()}),
                                   fn("tail", {ir::Pop{.dst = kRegA}, mov(kRegA, kRegX), ret()})}};
    return std::pair{prog, ctx};
  };
  const auto check = [](const std::pair<ir::Program, AsmContext>& p) {
    passes::check_register_promises(p.first, p.second, {});
  };
  CHECK_THROWS_AS(check(program("f", "Y", {mov(kRegA, kRegY), ret()})), InternalError);
  CHECK_NOTHROW(check(program("g", "Y",
                              {mov(kRegY, kRegA), ir::Push{.src = kRegA}, mov(imm(1), kRegY),
                               ir::Pop{.dst = kRegA}, mov(kRegA, kRegY), ret()})));
  CHECK_THROWS_AS(check(program("h", "Y", {ir::Jump{.target = "k"}})), InternalError);
  CHECK_NOTHROW(check(program("s", "X",
                              {mov(kRegX, kRegA), ir::Push{.src = kRegA}, mov(imm(1), kRegX),
                               ir::Jump{.target = "tail"}})));
  CHECK_THROWS_AS(check(program("s", "X", {mov(imm(1), kRegX), ir::Jump{.target = "tail"}})),
                  InternalError);
}

// The `BCC` after `CLC` is what `short_jumps` makes of a `JMP`. Its way
// past the branch, which a run never takes, has one more byte on the
// stack than the way into `.join`, so the entry's X, two bytes down,
// would be lost where the two meet (`fuzz.loops` seed 242785).
TEST_CASE("check_register_promises doesn't follow a branch past itself when its flag is known") {
  const std::vector<ir::Type_instruction> instrs{mov(kRegX, kRegA),
                    ir::Push{.src = kRegA},
                    mov(imm(1), kRegX),
                    ir::ClearCarry{},
                    ir::Push{.src = kRegA},
                    ir::Branch{.cond = ir::CC{}, .target = ".join"},
                    ir::Push{.src = kRegA},
                    ir::Label{.name = ".join"},
                    ir::Pop{.dst = kRegA},
                    ir::Pop{.dst = kRegA},
                    mov(kRegA, kRegX),
                    ret()};
  AsmContext ctx;
  ctx.promises = std::make_shared<const RegisterPromises>(RegisterPromises{{"b", NameSet{"X"}}});
  const ir::Program prog{
      .top_level = {ir::Function{.name = "b", .is_global = true, .instructions = instrs}}};
  CHECK_NOTHROW(passes::check_register_promises(prog, ctx, {}));
}

}  // namespace
}  // namespace c6502::suite
