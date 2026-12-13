#include "emitted_forms.h"

#include "asm_emit.h"
#include "binutils/assembler.h"
#include "binutils/elf.h"
#include "doctest.h"
#include "passes/asm_to_asm2.h"

namespace c6502::emitted_forms {

namespace ir = ::c6502::asm_ast;

const std::map<std::string, std::int64_t> kAddresses = {
    {"SSP", 0x00}, {"FP", 0x02},    {"HARGS", 0x04}, {"DPTR", 0x24},
    {"m", 0x0300}, {"o", 0x0310}, {"tab", 0x0400}};

namespace {

const ir::Type_operand kA = ir::Reg{.reg = ir::A{}};
const ir::Type_operand kX = ir::Reg{.reg = ir::X{}};
const ir::Type_operand kY = ir::Reg{.reg = ir::Y{}};

std::string symbol_text() {
  std::string out;
  for (const auto& [name, address] : kAddresses) {
    out += name + "\tEQU\t" + std::to_string(address) + "\n";
  }
  return out;
}

}  // namespace

std::vector<ir::Type_operand> operands() {
  return {ir::Imm{.value = 5},
          ir::Imm{.value = 0},
          ir::Imm{.value = 0x80},
          kA,
          kX,
          kY,
          ir::Frame{.offset = 3},
          ir::Stack{.offset = 3},
          ir::Data{.name = "m", .offset = 1},
          ir::ZP{.address = 0x82, .offset = 1},
          ir::Indirect{.offset = 2},
          ir::IndirectY{},
          ir::IndirectZp{.address = 0x80, .offset = 2},
          ir::IndirectZpY{.address = 0x80},
          ir::ImmLabelLow{.name = "o", .offset = 1},
          ir::ImmLabelHigh{.name = "o", .offset = 0},
          ir::IndexedData{.name = "tab", .offset = 1, .index = ir::X{}},
          ir::IndexedData{.name = "tab", .offset = 1, .index = ir::Y{}}};
}

std::vector<ir::Type_instruction> instructions() {
  std::vector<ir::Type_instruction> out;
  const auto ops = operands();
  const ir::Type_operand o = ir::Data{.name = "o", .offset = 0};
  for (const auto& s : ops) {
    for (const auto& d : ops) {
      out.push_back(ir::Mov{.src = s, .dst = d});
      if (s == d) {
        out.push_back(ir::Mov{.src = s, .dst = d, .is_volatile = true});
      }
    }
    out.push_back(ir::Add{.src = s, .dst = kA});
    out.push_back(ir::Sub{.src = s, .dst = kA});
    // `AND #0`, `ORA #0`, and `EOR #0` give a result that doesn't show
    // whether they read or wrote A.
    if (s != ir::Type_operand{ir::Imm{.value = 0}}) {
      out.push_back(ir::And{.src = s, .dst = kA});
      out.push_back(ir::Or{.src = s, .dst = kA});
      out.push_back(ir::Xor{.src1 = kA, .src2 = s, .dst = kA});
      out.push_back(ir::Xor{.src1 = s, .src2 = kA, .dst = kA});
    }
    out.push_back(ir::Add{.src = s, .dst = kX});
    out.push_back(ir::And{.src = s, .dst = o});
    for (const auto& left : {kA, kX, kY}) {
      out.push_back(ir::Compare{.left = left, .right = s});
    }
    out.push_back(ir::BitTest{.src = s});
    out.push_back(ir::Inc{.dst = s});
    out.push_back(ir::Dec{.dst = s});
    out.push_back(ir::ArithmeticShiftLeft{.dst = s});
    out.push_back(ir::LogicalShiftRight{.dst = s});
    out.push_back(ir::RotateLeft{.dst = s});
    out.push_back(ir::RotateRight{.dst = s});
    out.push_back(ir::Push{.src = s});
    out.push_back(ir::Pop{.dst = s});
    out.push_back(ir::LoadAddress{.src = ir::Data{.name = "m", .offset = 2}, .dst = s});
    out.push_back(ir::LoadAddress{.src = ir::Frame{.offset = 4}, .dst = s});
  }
  out.push_back(ir::ClearCarry{});
  out.push_back(ir::SetCarry{});
  out.push_back(ir::StackPointerToX{});
  out.push_back(ir::AllocateStack{.bytes = 0});
  out.push_back(ir::AllocateStack{.bytes = 0x123});
  out.push_back(ir::FunctionPrologue{.arg_bytes = 0, .local_bytes = 0});
  out.push_back(ir::FunctionPrologue{.arg_bytes = 2, .local_bytes = 4});
  out.push_back(ir::FunctionPrologue{
      .arg_bytes = 0, .local_bytes = 3, .callee_saved_addrs = {0x90, 0x91}});
  for (const bool subtract : {false, true}) {
    out.push_back(ir::DecimalArith{
        .subtract = subtract,
        .left = {ir::Data{.name = "m", .offset = 0}, ir::Frame{.offset = 5}},
        .right = {ir::ZP{.address = 0x84, .offset = 0}, ir::Data{.name = "m", .offset = 3}},
        .dst = {o, ir::Stack{.offset = 6}}});
  }
  return out;
}

std::vector<ir::Type_instruction> returns() {
  std::vector<ir::Type_instruction> out;
  for (int saves = 0; saves < 16; ++saves) {
    const bool a = (saves & 1) != 0;
    const bool x = (saves & 2) != 0;
    const bool c = (saves & 4) != 0;
    const bool y = (saves & 8) != 0;
    out.push_back(ir::Return{.save_a = a, .save_x = x, .save_c = c, .save_y = y});
    out.push_back(ir::Ret{.save_a = a, .save_x = x, .save_c = c, .save_y = y});
    out.push_back(
        ir::Ret{.arg_bytes = 2, .save_a = a, .save_x = x, .save_c = c, .save_y = y});
    out.push_back(ir::Ret{.arg_bytes = 0x120,
                          .local_bytes = 4,
                          .save_a = a,
                          .save_x = x,
                          .callee_saved_addrs = {0x90, 0x91},
                          .save_c = c,
                          .save_y = y});
  }
  return out;
}

std::optional<std::string> code_of(const ir::Type_instruction& instr) {
  try {
    const ir::Program prog{.top_level = {ir::Function{
                               .name = "f", .is_global = true, .instructions = {instr}}}};
    const auto lowered = passes::lower_to_asm2(prog);
    std::string text = symbol_text();
    text += "f:\n";
    for (const auto& i : std::get<c6502::asm2_ast::Function>(lowered.top_level.at(0)).instructions) {
      for (const std::string& line : c6502::asm_emit::emit_instruction(i)) {
        text += line + "\n";
      }
    }
    const auto obj = c6502::binutils::assembler::assemble(text, "effects.s");
    std::string code = obj.sections.at(0)->data;
    // The assembler leaves some references to the linker even when the
    // symbol has an `EQU`.
    namespace elf = c6502::binutils::elf;
    for (const auto& r : obj.sections.at(0)->relocs) {
      std::int64_t value = r.addend;
      if (r.symbol) {
        const auto it = kAddresses.find(r.symbol->name);
        REQUIRE(it != kAddresses.end());
        value += it->second;
      }
      switch (r.type) {
        case elf::R_MOS_ADDR8:
        case elf::R_MOS_ADDR16_LO:
          code.at(r.offset) = static_cast<char>(value & 0xFF);
          break;
        case elf::R_MOS_ADDR16_HI:
          code.at(r.offset) = static_cast<char>(value >> 8);
          break;
        case elf::R_MOS_ADDR16:
          code.at(r.offset) = static_cast<char>(value & 0xFF);
          code.at(r.offset + 1) = static_cast<char>(value >> 8);
          break;
        default:
          FAIL("relocation of type " << int{r.type});
      }
    }
    return code;
  } catch (const std::exception&) {
    return std::nullopt;
  }
}

bool is_return(const ir::Type_instruction& instr) { return asdl::isa<ir::Ret, ir::Return>(instr); }

std::optional<std::string> run_code(const ir::Type_instruction& instr) {
  std::optional<std::string> code = code_of(instr);
  if (code && is_return(instr)) {
    REQUIRE(code->back() == '\x60');
    code->pop_back();
  }
  return code;
}

}  // namespace c6502::emitted_forms
