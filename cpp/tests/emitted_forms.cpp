#include "emitted_forms.h"

#include <algorithm>

#include "asm_emit.h"
#include "binutils/assembler.h"
#include "binutils/elf.h"
#include "doctest.h"
#include "passes/asm_operands.h"
#include "passes/asm_to_asm2.h"
#include "passes/operand_rewrite.h"

namespace c6502::emitted_forms {

namespace ir = ::c6502::asm_ast;

const std::map<std::string, std::int64_t> kAddresses = {
    {"SSP", 0x00}, {"FP", 0x02},    {"HARGS", 0x04}, {"DPTR", 0x24},
    {"m", 0x0300}, {"o", 0x0310}, {"P", 0x0320}, {"Q", 0x0330}, {"tab", 0x0400}};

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

namespace {

// The forms of `instructions()` over the operands `ops`, of the kinds
// that take an operand, for which `keep` returns true.
template <class Keep>
std::vector<ir::Type_instruction> forms_over(const std::vector<ir::Type_operand>& ops, Keep keep) {
  std::vector<ir::Type_instruction> out;
  const ir::Type_operand o = ir::Data{.name = "o", .offset = 0};
  const auto add = [&](ir::Type_instruction instr) {
    if (keep(instr)) out.push_back(std::move(instr));
  };
  for (const auto& s : ops) {
    for (const auto& d : ops) {
      add(ir::Mov{.src = s, .dst = d});
      if (s == d) {
        add(ir::Mov{.src = s, .dst = d, .is_volatile = true});
      }
    }
    add(ir::Add{.src = s, .dst = kA});
    add(ir::Sub{.src = s, .dst = kA});
    // `AND #0`, `ORA #0`, and `EOR #0` give a result that doesn't show
    // whether they read or wrote A.
    if (s != ir::Type_operand{ir::Imm{.value = 0}}) {
      add(ir::And{.src = s, .dst = kA});
      add(ir::Or{.src = s, .dst = kA});
      add(ir::Xor{.src1 = kA, .src2 = s, .dst = kA});
      add(ir::Xor{.src1 = s, .src2 = kA, .dst = kA});
    }
    add(ir::Add{.src = s, .dst = kX});
    add(ir::And{.src = s, .dst = o});
    for (const auto& left : {kA, kX, kY}) {
      add(ir::Compare{.left = left, .right = s});
    }
    add(ir::BitTest{.src = s});
    add(ir::Inc{.dst = s});
    add(ir::Dec{.dst = s});
    add(ir::ArithmeticShiftLeft{.dst = s});
    add(ir::LogicalShiftRight{.dst = s});
    add(ir::RotateLeft{.dst = s});
    add(ir::RotateRight{.dst = s});
    add(ir::Push{.src = s});
    add(ir::Pop{.dst = s});
    add(ir::LoadAddress{.src = ir::Data{.name = "m", .offset = 2}, .dst = s});
    add(ir::LoadAddress{.src = ir::Frame{.offset = 4}, .dst = s});
  }
  return out;
}

const ir::Type_operand kP = ir::Pseudo{.name = "p", .offset = 0};
const ir::Type_operand kP1 = ir::Pseudo{.name = "p", .offset = 1};
const ir::Type_operand kQ = ir::Pseudo{.name = "q", .offset = 0};

std::vector<ir::Type_operand> operands_and_pseudos() {
  std::vector<ir::Type_operand> ops = operands();
  ops.insert(ops.end(), {kP, kP1, kQ});
  return ops;
}

}  // namespace

std::vector<ir::Type_instruction> instructions_before_allocation() {
  const auto ops = operands_and_pseudos();
  std::vector<ir::Type_instruction> out = forms_over(ops, [](const ir::Type_instruction& instr) {
    bool any = false;
    passes::for_each_operand<true>(instr, [&](const ir::Type_operand& op) {
      any = any || asdl::isa<ir::Pseudo>(op);
    });
    return any;
  });
  for (const auto& d : ops) {
    out.push_back(ir::LoadAddress{.src = kP, .dst = d});
  }
  for (const bool subtract : {false, true}) {
    out.push_back(ir::DecimalArith{.subtract = subtract,
                                   .left = {kP, kP1},
                                   .right = {kQ, ir::Data{.name = "m", .offset = 3}},
                                   .dst = {ir::Data{.name = "o", .offset = 0}, kQ}});
  }
  return out;
}

std::vector<ir::Type_instruction> phis() {
  std::vector<ir::Type_instruction> out;
  const auto arg = [](const char* pred, ir::Type_operand source) {
    return ir::AsmPhiArg{.pred_label = pred, .source = std::move(source)};
  };
  for (const auto& dst : {kP, kQ, kX}) {
    for (const auto& first : operands_and_pseudos()) {
      for (const auto& second : {kP, ir::Type_operand{ir::Imm{.value = 5}}}) {
        out.push_back(ir::Phi{.dst = dst, .args = {arg(".a", first), arg(".b", second)}});
      }
    }
  }
  return out;
}

std::vector<Colored> colorings(const ir::Type_instruction& instr) {
  std::vector<std::string> names;
  std::map<std::string, bool> at_offset;
  passes::for_each_operand<true>(instr, [&](const ir::Type_operand& op) {
    if (const auto* p = asdl::as<ir::Pseudo>(op)) {
      if (std::find(names.begin(), names.end(), p->name) == names.end()) names.push_back(p->name);
      at_offset[p->name] = at_offset[p->name] || p->offset != 0;
    }
  });
  REQUIRE(names.size() <= 2);
  // Each home a pseudo takes, with the operand that stands for the k-th
  // pseudo's byte at `offset` there.
  struct Pick {
    passes::Homes home;
    ir::Type_operand (*operand)(std::size_t k, asdl::Int offset);
  };
  static constexpr Pick kPicks[] = {
      {passes::kHomeAbsolute,
       [](std::size_t k, asdl::Int offset) -> ir::Type_operand {
         return ir::ZP{.address = 0x86 + 2 * static_cast<asdl::Int>(k), .offset = offset};
       }},
      {passes::kHomeAbsolute,
       [](std::size_t k, asdl::Int offset) -> ir::Type_operand {
         return ir::Data{.name = k == 0 ? "P" : "Q", .offset = offset};
       }},
      {passes::kHomeFrame,
       [](std::size_t k, asdl::Int offset) -> ir::Type_operand {
         return ir::Frame{.offset = 8 + 2 * static_cast<asdl::Int>(k) + offset};
       }},
      {passes::kHomeX, [](std::size_t, asdl::Int) -> ir::Type_operand { return kX; }},
      {passes::kHomeY, [](std::size_t, asdl::Int) -> ir::Type_operand { return kY; }},
  };
  std::vector<Colored> out;
  std::vector<std::size_t> pick(names.size(), 0);
  while (true) {
    Colored c{.instr = instr};
    passes::for_each_operand_mut(c.instr, [&](ir::Type_operand& op) {
      const auto* p = asdl::as<ir::Pseudo>(op);
      if (p == nullptr) return;
      const auto k = static_cast<std::size_t>(
          std::find(names.begin(), names.end(), p->name) - names.begin());
      op = kPicks[pick[k]].operand(k, p->offset);
    });
    for (std::size_t k = 0; k < names.size(); ++k) c.homes[names[k]] = kPicks[pick[k]].home;
    out.push_back(std::move(c));
    std::size_t k = 0;
    for (; k < names.size(); ++k) {
      // X and Y hold only a pseudo's byte at offset 0, so a pseudo named
      // at another offset skips them.
      do {
        ++pick[k];
      } while (pick[k] < std::size(kPicks) && at_offset[names[k]] &&
               (kPicks[pick[k]].home & passes::kHomesInMemory) == 0);
      if (pick[k] < std::size(kPicks)) break;
      pick[k] = 0;
    }
    if (k == names.size()) break;
  }
  return out;
}

std::vector<ir::Type_instruction> instructions() {
  std::vector<ir::Type_instruction> out =
      forms_over(operands(), [](const ir::Type_instruction&) { return true; });
  const ir::Type_operand o = ir::Data{.name = "o", .offset = 0};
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
  return code_of(std::vector<ir::Type_instruction>{instr}, true);
}

std::optional<std::string> code_of(const std::vector<ir::Type_instruction>& instrs,
                                   bool strict) {
  try {
    const ir::Program prog{.top_level = {ir::Function{
                               .name = "f", .is_global = true, .instructions = instrs}}};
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
        if (!strict && it == kAddresses.end()) {
          return std::nullopt;
        }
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
          if (!strict) {
            return std::nullopt;
          }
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
