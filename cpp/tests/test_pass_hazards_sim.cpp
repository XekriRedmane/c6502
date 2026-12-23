// Random code over the operands whose reads depend on other state, run
// through each pass of the peephole sweep, through each registered asm
// pass that runs without arguments, and through the whole of
// `optimized_region`. The code before and after a pass runs in
// the simulator from the same random states, and the memory below the
// code must come out the same. Each program mixes reads through the
// pointer at $80 (`(zp),Y`) and reads of `tab` indexed by X and by Y with
// the writes that change what those reads see. Those writes are stores
// into the pointer's low byte, loads and steps of X and Y, and stores
// into `tab` and through the pointer. A pass that moves, repeats, or
// folds such a read past one of those writes changes the memory the
// program leaves.
#include <cstdint>
#include <cstdlib>
#include <map>
#include <optional>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "asdl/runtime.h"
#include "asm_ast.h"
#include "doctest.h"
#include "emitted_forms.h"
#include "json.h"
#include "passes/asm_dump.h"
#include "passes/asm_effects.h"
#include "passes/optimized_asm.h"
#include "passes/peephole_fixedpoint.h"
#include "passes/registry.h"
#include "sim/cpu.h"

namespace {

namespace ir = c6502::asm_ast;
using c6502::emitted_forms::code_of;
using c6502::emitted_forms::kCode;
using c6502::sim::Cpu;
using Instrs = std::vector<ir::Type_instruction>;

const ir::Type_operand kA = ir::Reg{.reg = ir::A{}};
const ir::Type_operand kX = ir::Reg{.reg = ir::X{}};
const ir::Type_operand kY = ir::Reg{.reg = ir::Y{}};
// The pointer's low byte. Its high byte stays $06, so an access through
// it stays in $0600-$07FE, under the code. It sits in the zero page from
// $80 up, which the passes take as the compiler's scratch, so that the
// passes that rely on a scratch temporary see it. The comparison leaves
// that zero page out, since it is dead at a return.
const ir::Type_operand kPtrLo = ir::ZP{.address = 0x80, .offset = 0};
const ir::Type_operand kThrough = ir::IndirectZpY{.address = 0x80};
constexpr std::size_t kScratch = 0x80;
const ir::Type_operand kTabX = ir::IndexedData{.name = "tab", .offset = 0, .index = ir::X{}};
const ir::Type_operand kTabY = ir::IndexedData{.name = "tab", .offset = 1, .index = ir::Y{}};
const ir::Type_operand kM = ir::Data{.name = "m", .offset = 0};
const ir::Type_operand kO = ir::Data{.name = "o", .offset = 0};
const ir::Type_operand kP = ir::Data{.name = "P", .offset = 0};
const ir::Type_operand kQ = ir::Data{.name = "Q", .offset = 0};

// The address an `RTS` from the code returns to, which holds a `BRK`.
constexpr std::uint16_t kEnd = 0x0F00;
// The memory the comparison covers, which the code's accesses stay in.
constexpr std::size_t kState = 0x0800;

class Gen {
 public:
  explicit Gen(std::uint32_t seed) : rng_(seed) {}

  int pick(int n) { return std::uniform_int_distribution<int>(0, n - 1)(rng_); }

  ir::Type_operand imm() { return ir::Imm{.value = pick(256)}; }

  // An operand an `LDA` or an operation on A reads.
  ir::Type_operand read() {
    const ir::Type_operand ops[] = {kM, kO, kP, kPtrLo, kTabX, kTabY, kThrough, kThrough, kTabX};
    return pick(6) == 0 ? imm() : ops[pick(9)];
  }

  // An operand an `STA` writes.
  ir::Type_operand store() {
    const ir::Type_operand ops[] = {kM, kO, kP, kPtrLo, kTabX, kTabY, kThrough};
    return ops[pick(7)];
  }

  ir::Type_instruction instruction() {
    switch (pick(22)) {
      case 0:
      case 1:
      case 2:
        return ir::Mov{.src = read(), .dst = kA, .is_volatile = false};
      case 3:
      case 4:
        return ir::Mov{.src = kA, .dst = store(), .is_volatile = false};
      case 5: {
        const ir::Type_operand ops[] = {imm(), kM, kPtrLo, kTabY};
        return ir::Mov{.src = ops[pick(4)], .dst = kX, .is_volatile = false};
      }
      case 6: {
        const ir::Type_operand ops[] = {imm(), kM, kPtrLo, kTabX};
        return ir::Mov{.src = ops[pick(4)], .dst = kY, .is_volatile = false};
      }
      case 7: {
        const ir::Type_operand regs[] = {kX, kY};
        const ir::Type_operand dsts[] = {kM, kO, kPtrLo};
        return ir::Mov{.src = regs[pick(2)], .dst = dsts[pick(3)], .is_volatile = false};
      }
      case 8: {
        const ir::Type_operand pairs[][2] = {{kA, kX}, {kA, kY}, {kX, kA}, {kY, kA}};
        const int k = pick(4);
        return ir::Mov{.src = pairs[k][0], .dst = pairs[k][1], .is_volatile = false};
      }
      case 9: {
        const ir::Type_operand ops[] = {kX, kY, kM, kTabX, kPtrLo};
        return pick(2) == 0 ? ir::Type_instruction(ir::Inc{.dst = ops[pick(5)]})
                            : ir::Type_instruction(ir::Dec{.dst = ops[pick(5)]});
      }
      case 10:
        return ir::Add{.src = read(), .dst = kA};
      case 11:
        return ir::Sub{.src = read(), .dst = kA};
      case 12:
        return ir::And{.src = read(), .dst = kA};
      case 13:
        return ir::Or{.src = read(), .dst = kA};
      case 14:
        return ir::Xor{.src1 = kA, .src2 = read(), .dst = kA};
      case 15:
        return ir::Compare{.left = kA, .right = read()};
      case 16: {
        const ir::Type_operand regs[] = {kX, kY};
        const ir::Type_operand ops[] = {imm(), kM};
        return ir::Compare{.left = regs[pick(2)], .right = ops[pick(2)]};
      }
      case 17:
        return pick(2) == 0 ? ir::Type_instruction(ir::ClearCarry{})
                            : ir::Type_instruction(ir::SetCarry{});
      case 18: {
        const ir::Type_operand ops[] = {kA, kM, kTabX};
        const ir::Type_operand& op = ops[pick(3)];
        switch (pick(4)) {
          case 0:
            return ir::ArithmeticShiftLeft{.dst = op};
          case 1:
            return ir::LogicalShiftRight{.dst = op};
          case 2:
            return ir::RotateLeft{.dst = op};
          default:
            return ir::RotateRight{.dst = op};
        }
      }
      case 19: {
        // A constant goes to an indexed byte only through A.
        const ir::Type_operand ops[] = {kM, kO, kP, kPtrLo, kThrough};
        return ir::Mov{.src = imm(), .dst = ops[pick(5)], .is_volatile = false};
      }
      case 20:
        return ir::Mov{.src = kM, .dst = kO, .is_volatile = false};
      default:
        return ir::BitTest{.src = kM};
    }
  }

  // A write that changes what `read` sees: a store into a byte it may
  // read or into the pointer's low byte, or a change to its index
  // register.
  ir::Type_instruction hazard(const ir::Type_operand& read) {
    const bool by_x = std::holds_alternative<ir::IndexedData>(read) &&
                      std::holds_alternative<ir::X>(std::get<ir::IndexedData>(read).index);
    const ir::Type_operand index = by_x ? kX : kY;
    switch (pick(6)) {
      case 0:
        return ir::Mov{.src = kA, .dst = kPtrLo, .is_volatile = false};
      case 1:
        return ir::Inc{.dst = index};
      case 2:
        return ir::Mov{.src = kM, .dst = index, .is_volatile = false};
      case 3:
        return ir::Mov{.src = kA, .dst = read, .is_volatile = false};
      case 4:
        return ir::Inc{.dst = kPtrLo};
      default:
        return ir::Mov{.src = kA, .dst = index, .is_volatile = false};
    }
  }

  // The shape the folds look for, `LDA read; STA temp`, then possibly a
  // write that changes what `read` sees, then a use of `temp` or a
  // second read of `read`. `temp` is sometimes the pointer's low byte,
  // which the store changes.
  Instrs pattern() {
    const ir::Type_operand reads[] = {kThrough, kTabX, kTabY};
    const ir::Type_operand& read = reads[pick(3)];
    const ir::Type_operand temps[] = {kPtrLo, kM, kO, kX, kY};
    const ir::Type_operand& temp = temps[pick(5)];
    const bool reg = std::holds_alternative<ir::Reg>(temp);
    Instrs out{ir::Mov{.src = read, .dst = kA, .is_volatile = false},
               ir::Mov{.src = kA, .dst = temp, .is_volatile = false}};
    if (pick(3) != 0) {
      out.push_back(hazard(read));
    }
    if (pick(3) != 0) {
      const ir::Type_operand others[] = {imm(), kX, kY, kM};
      out.push_back(ir::Mov{.src = others[pick(4)], .dst = kA, .is_volatile = false});
    }
    // A register `temp` is read back through a transfer to A.
    const ir::Type_operand& use = reg ? kA : temp;
    if (reg) {
      out.push_back(ir::Mov{.src = temp, .dst = kA, .is_volatile = false});
    }
    switch (pick(7)) {
      case 0:
        out.push_back(ir::ClearCarry{});
        out.push_back(ir::Add{.src = reg ? read : use, .dst = kA});
        break;
      case 1:
        out.push_back(ir::Compare{.left = kA, .right = reg ? read : use});
        break;
      case 2:
        out.push_back(ir::And{.src = reg ? read : use, .dst = kA});
        break;
      case 3:
        out.push_back(ir::Mov{.src = read, .dst = kA, .is_volatile = false});
        break;
      case 4:
        out.push_back(ir::Or{.src = read, .dst = kA});
        break;
      case 5:
        out.push_back(ir::SetCarry{});
        out.push_back(ir::Sub{.src = reg ? read : use, .dst = kA});
        break;
      default:
        out.push_back(ir::Mov{.src = reg ? read : use, .dst = kA, .is_volatile = false});
        break;
    }
    out.push_back(ir::Mov{.src = kA, .dst = kP, .is_volatile = false});
    return out;
  }

  // Puts a loop around part of `out` that runs 1 to 3 times, so that the
  // loop passes see a loop and every program stops. The counter is `Q`,
  // which nothing else writes, or X counted down, or Y counted up. The
  // instructions in a loop counted by a register that write the register
  // are left out.
  void loop(Instrs& out) {
    const int size = static_cast<int>(out.size());
    const int from = pick(size);
    const int to = from + 1 + pick(size - from);
    const ir::Type_operand count = ir::Imm{.value = 1 + pick(3)};
    const ir::Label top{.name = ".top"};
    const ir::Branch back{.cond = ir::NE{}, .target = ".top"};
    Instrs body(out.begin() + from, out.begin() + to);
    Instrs init;
    Instrs step;
    c6502::passes::Locs counter = 0;
    switch (pick(3)) {
      case 0:
        init = {ir::Mov{.src = count, .dst = kQ, .is_volatile = false}};
        step = {ir::Dec{.dst = kQ}};
        break;
      case 1:
        counter = c6502::passes::kLocX;
        init = {ir::Mov{.src = count, .dst = kX, .is_volatile = false}};
        step = {ir::Dec{.dst = kX}};
        break;
      default:
        counter = c6502::passes::kLocY;
        init = {ir::Mov{.src = ir::Imm{.value = 0}, .dst = kY, .is_volatile = false}};
        step = {ir::Inc{.dst = kY}, ir::Compare{.left = kY, .right = count}};
        break;
    }
    std::erase_if(body, [&](const ir::Type_instruction& ins) {
      return (c6502::passes::effects(ins).writes & counter) != 0;
    });
    Instrs looped(out.begin(), out.begin() + from);
    looped.insert(looped.end(), init.begin(), init.end());
    looped.push_back(top);
    looped.insert(looped.end(), body.begin(), body.end());
    looped.insert(looped.end(), step.begin(), step.end());
    looped.push_back(back);
    looped.insert(looped.end(), out.begin() + to, out.end());
    out = std::move(looped);
  }

  // A body of 3 to 12 random instructions, with the shape `pattern`
  // makes among them in half of the bodies, a loop from `loop` around
  // part of the body in a third of them, a forward branch over part of
  // the body in a third of them, and a return that gives nothing back.
  Instrs program() {
    Instrs out;
    const int n = 3 + pick(10);
    for (int k = 0; k < n; ++k) {
      out.push_back(instruction());
    }
    if (pick(2) == 0) {
      const Instrs shape = pattern();
      out.insert(out.begin() + static_cast<std::ptrdiff_t>(pick(n + 1)), shape.begin(),
                 shape.end());
    }
    if (pick(3) == 0) {
      loop(out);
    }
    if (pick(3) == 0) {
      const ir::Type_condition conds[] = {ir::EQ{}, ir::NE{}, ir::CC{},
                                          ir::CS{}, ir::MI{}, ir::PL{}};
      const auto at = static_cast<std::ptrdiff_t>(pick(n));
      out.insert(out.begin() + at, ir::Branch{.cond = conds[pick(6)], .target = ".skip"});
      out.push_back(ir::Label{.name = ".skip"});
    }
    out.push_back(ir::Return{.save_a = false, .save_x = false, .save_c = false, .save_y = false});
    return out;
  }

  std::vector<std::uint8_t> state() {
    std::vector<std::uint8_t> memory(0x10000, 0);
    for (std::size_t k = 0; k < kState; ++k) {
      memory[k] = static_cast<std::uint8_t>(pick(256));
    }
    memory[kScratch + 1] = 0x06;
    return memory;
  }

 private:
  std::mt19937 rng_;
};

ir::Program program_of(const Instrs& body) {
  return ir::Program{
      .top_level = {ir::Function{.name = "f", .is_global = true, .instructions = body}}};
}

const Instrs& body_of(const ir::Program& prog) {
  return std::get<ir::Function>(prog.top_level.at(0)).instructions;
}

// Runs `code` at `kCode` from `memory` and the registers `regs`, and
// returns the memory under `kState` once its `RTS` returns, with the
// scratch zero page and the stack page left out.
std::vector<std::uint8_t> run(Cpu& cpu, const std::string& code,
                              const std::vector<std::uint8_t>& memory, const std::uint8_t regs[4]) {
  cpu.memory = memory;
  for (std::size_t k = 0; k < code.size(); ++k) {
    cpu.memory[kCode + k] = static_cast<std::uint8_t>(code[k]);
  }
  cpu.memory[kEnd] = 0;  // BRK
  cpu.memory[0x1FF] = static_cast<std::uint8_t>((kEnd - 1) >> 8);
  cpu.memory[0x1FE] = static_cast<std::uint8_t>((kEnd - 1) & 0xFF);
  cpu.sp = 0xFD;
  cpu.pc = kCode;
  cpu.a = regs[0];
  cpu.x = regs[1];
  cpu.y = regs[2];
  cpu.p = static_cast<std::uint8_t>((regs[3] & 0xC3) | Cpu::kBreak | Cpu::kUnused);
  const auto result = cpu.run(Cpu::Limits{.max_instructions = 1000});
  REQUIRE(result.stop == Cpu::Stop::kBrk);
  std::vector<std::uint8_t> out(cpu.memory.begin(), cpu.memory.begin() + kState);
  std::fill(out.begin() + kScratch, out.begin() + 0x200, std::uint8_t{0});
  return out;
}

struct Outcome {
  int changed = 0;
  int unemitted = 0;
  // The rewrites run, by pass.
  std::map<std::string, int> by_pass;
  std::vector<std::string> wrong;
};

// Runs `before` and `after` from six random states of `gen`, and adds
// the program to `out.wrong`, with `name`, when they leave different
// memory.
void compare(const std::string& name, const Instrs& before, const Instrs& after, Gen& gen,
             Outcome& out) {
  ++out.changed;
  const std::optional<std::string> a = code_of(before, false);
  const std::optional<std::string> b = code_of(after, false);
  if (!a || !b) {
    ++out.unemitted;
    return;
  }
  ++out.by_pass[name];
  Cpu cpu;
  for (int k = 0; k < 6; ++k) {
    const std::vector<std::uint8_t> memory = gen.state();
    const std::uint8_t regs[4] = {static_cast<std::uint8_t>(gen.pick(256)),
                                  static_cast<std::uint8_t>(gen.pick(256)),
                                  static_cast<std::uint8_t>(gen.pick(256)),
                                  static_cast<std::uint8_t>(gen.pick(256))};
    if (run(cpu, *a, memory, regs) != run(cpu, *b, memory, regs)) {
      out.wrong.push_back(name + "\n" + c6502::asdl::dump(program_of(before)) + "\n->\n" +
                          c6502::asdl::dump(program_of(after)));
      return;
    }
  }
}

}  // namespace

TEST_CASE("pass hazards sim: no pass changes what an indexed or indirect read sees") {
  const c6502::passes::AsmContext ctx;
  static const c6502::passes::NameSet noreturn;
  const auto sweep = c6502::passes::peephole_sweep(ctx, nullptr, nullptr, noreturn);
  const c6502::json::Value no_args{.kind = c6502::json::Value::Kind::kArray};
  const c6502::json::Value no_kwargs{.kind = c6502::json::Value::Kind::kObject};
  Outcome out;
  Gen gen(6502);
  // C6502_HAZARD_PROGRAMS sets a longer run, which also lists the
  // rewrites run by each pass.
  const char* programs = std::getenv("C6502_HAZARD_PROGRAMS");
  const int count = programs != nullptr ? std::atoi(programs) : 1500;
  // The rewrites that each pass of the region made, by pass, for the
  // programs whose region result was compared.
  std::map<std::string, int> region_passes;
  for (int p = 0; p < count; ++p) {
    const Instrs body = gen.program();
    const ir::Program prog = program_of(body);
    const std::string text = c6502::asdl::dump(prog);
    for (const auto& pass : sweep) {
      const ir::Program after = pass.run(prog);
      if (c6502::asdl::dump(after) != text) {
        compare(std::string(pass.name), body, body_of(after), gen, out);
      }
    }
    for (const auto& pass : c6502::passes::registered_passes()) {
      if (pass.run == nullptr || pass.output_is_json || pass.output_module != "asm_ast") {
        continue;
      }
      std::string got;
      try {
        got = pass.run(prog, ctx, no_args, no_kwargs);
      } catch (const std::exception&) {
        continue;
      }
      if (got != text) {
        const auto after = c6502::asdl::load<ir::Program>(got);
        compare(std::string(pass.name), body, body_of(after), gen, out);
      }
    }
    const ir::Program fixed = c6502::passes::run_to_fixed_point(prog, sweep);
    if (c6502::asdl::dump(fixed) != text) {
      compare("peephole fixed point", body, body_of(fixed), gen, out);
    }
    // The region runs the passes that take arguments, such as
    // `walking_y` and `store_index_load`. A program it splits into
    // several functions is left out.
    std::ostringstream dump;
    const auto region = [&] {
      // The dump of `f` names the passes in the region that changed it.
      const c6502::passes::asm_dump::Scope scope(programs != nullptr ? "f" : "", dump);
      return c6502::passes::optimized_region(prog, ctx, {});
    }();
    if (region.new_functions.empty() && c6502::asdl::dump(region.prog) != text) {
      compare("optimized region", body, body_of(region.prog), gen, out);
      std::istringstream lines(dump.str());
      for (std::string line; std::getline(lines, line);) {
        if (line.starts_with("after ") && !line.ends_with("no change")) {
          ++region_passes[line.substr(6)];
        }
      }
    }
  }
  MESSAGE(out.changed << " rewrites, " << out.unemitted << " not emitted, " << out.wrong.size()
                      << " wrong");
  if (programs != nullptr) {
    for (const auto& [name, n] : out.by_pass) {
      MESSAGE(name << " " << n);
    }
    for (const auto& [name, n] : region_passes) {
      MESSAGE("region: " << name << " " << n);
    }
  }
  for (const std::string& w : out.wrong) {
    FAIL_CHECK(w);
  }
  CHECK(out.changed > 1000);
}
