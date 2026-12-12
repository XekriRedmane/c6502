#include "passes/asm_dump.h"

#include <cstdio>
#include <ostream>
#include <string>
#include <utility>

#include "asdl/runtime.h"

namespace c6502::passes::asm_dump {

namespace {

namespace ir = ::c6502::asm_ast;

struct State {
  std::string function;
  std::ostream* out = nullptr;
  std::string last;
};

thread_local State* state = nullptr;

std::string hex(asdl::Int v, int digits) {
  char text[24];
  std::snprintf(text, sizeof text, "$%0*llX", digits, static_cast<unsigned long long>(v));
  return text;
}

std::string with_offset(std::string base, asdl::Int offset) {
  if (offset == 0) {
    return base;
  }
  return base + (offset > 0 ? "+" : "") + asdl::int_to_string(offset);
}

std::string reg(const ir::Type_reg& r) {
  switch (ir::kind(r)) {
    case ir::Kind_reg::A: return "A";
    case ir::Kind_reg::X: return "X";
    case ir::Kind_reg::Y: return "Y";
  }
  return "?";
}

// Returns `op` as an operand of 6502 assembly. A soft stack or frame
// byte is `(SSP)` or `(FP)` and its offset, which an `LDY #offset`
// reaches, as an `Indirect` byte is `(DPTR)` and its offset.
std::string operand(const ir::Type_operand& op) {
  using K = ir::Kind_operand;
  switch (ir::kind(op)) {
    case K::Imm: {
      const asdl::Int v = std::get<ir::Imm>(op).value;
      return "#" + (v >= 0 && v <= 0xFF ? hex(v, 2) : asdl::int_to_string(v));
    }
    case K::Reg: return reg(std::get<ir::Reg>(op).reg);
    case K::Pseudo: {
      const auto& p = std::get<ir::Pseudo>(op);
      return with_offset(p.name, p.offset);
    }
    case K::Stack: return with_offset("(SSP)", std::get<ir::Stack>(op).offset);
    case K::Frame: return with_offset("(FP)", std::get<ir::Frame>(op).offset);
    case K::Data: {
      const auto& d = std::get<ir::Data>(op);
      return with_offset(d.name, d.offset);
    }
    case K::Indirect: return with_offset("(DPTR)", std::get<ir::Indirect>(op).offset);
    case K::IndirectY: return "(DPTR),Y";
    case K::IndirectZp: {
      const auto& z = std::get<ir::IndirectZp>(op);
      return with_offset("(" + hex(z.address, 2) + ")", z.offset);
    }
    case K::IndirectZpY: return "(" + hex(std::get<ir::IndirectZpY>(op).address, 2) + "),Y";
    case K::ZP: {
      const auto& z = std::get<ir::ZP>(op);
      return with_offset(hex(z.address, 2), z.offset);
    }
    case K::ImmLabelLow: {
      const auto& l = std::get<ir::ImmLabelLow>(op);
      return "#<" + with_offset(l.name, l.offset);
    }
    case K::ImmLabelHigh: {
      const auto& l = std::get<ir::ImmLabelHigh>(op);
      return "#>" + with_offset(l.name, l.offset);
    }
    case K::IndexedData: {
      const auto& d = std::get<ir::IndexedData>(op);
      return with_offset(d.name, d.offset) + "," + reg(d.index);
    }
  }
  return "?";
}

const ir::Type_reg* reg_of(const ir::Type_operand& op) {
  const auto* r = std::get_if<ir::Reg>(&op);
  return r != nullptr ? &r->reg : nullptr;
}

std::string op_line(std::string_view opcode, const std::string& arg = {}) {
  std::string s = "    " + std::string(opcode);
  if (!arg.empty()) {
    s += " " + arg;
  }
  return s;
}

// Returns the line of an instruction on A, or of the same operation on
// memory, such as `ASL` and `ASL m`.
std::string on_a_or(std::string_view opcode, const ir::Type_operand& dst) {
  const ir::Type_reg* r = reg_of(dst);
  if (r != nullptr && ir::kind(*r) == ir::Kind_reg::A) {
    return op_line(opcode);
  }
  return op_line(opcode, operand(dst));
}

// Returns the line of `src` op `dst` into `dst`, where the 6502 has the
// operation only on A, as `ADC m`, or else the IR's form.
std::string into_a(std::string_view opcode, std::string_view name, const ir::Type_operand& src,
                   const ir::Type_operand& dst) {
  const ir::Type_reg* r = reg_of(dst);
  if (r != nullptr && ir::kind(*r) == ir::Kind_reg::A) {
    return op_line(opcode, operand(src));
  }
  return op_line(name, operand(src) + " -> " + operand(dst));
}

std::string mov(const ir::Mov& m) {
  const ir::Type_reg* from = reg_of(m.src);
  const ir::Type_reg* to = reg_of(m.dst);
  std::string s;
  if (from != nullptr && to != nullptr) {
    if (ir::kind(*from) == ir::kind(*to)) {
      s = op_line("MOV", reg(*from) + " -> " + reg(*to));
    } else {
      s = op_line("T" + reg(*from) + reg(*to));
    }
  } else if (to != nullptr) {
    s = op_line("LD" + reg(*to), operand(m.src));
  } else if (from != nullptr) {
    s = op_line("ST" + reg(*from), operand(m.dst));
  } else {
    s = op_line("MOV", operand(m.src) + " -> " + operand(m.dst));
  }
  return m.is_volatile ? s + "    ; volatile" : s;
}

const char* branch(const ir::Type_condition& c) {
  using K = ir::Kind_condition;
  switch (ir::kind(c)) {
    case K::CC: return "BCC";
    case K::CS: return "BCS";
    case K::EQ: return "BEQ";
    case K::MI: return "BMI";
    case K::NE: return "BNE";
    case K::PL: return "BPL";
    case K::VC: return "BVC";
    case K::VS: return "BVS";
  }
  return "B??";
}

std::string compare(const ir::Compare& c) {
  const ir::Type_reg* r = reg_of(c.left);
  if (r == nullptr) {
    return op_line("CMP", operand(c.left) + ", " + operand(c.right));
  }
  switch (ir::kind(*r)) {
    case ir::Kind_reg::X: return op_line("CPX", operand(c.right));
    case ir::Kind_reg::Y: return op_line("CPY", operand(c.right));
    default: return op_line("CMP", operand(c.right));
  }
}

std::string step(std::string_view opcode, const ir::Type_operand& dst) {
  const ir::Type_reg* r = reg_of(dst);
  if (r != nullptr && ir::kind(*r) != ir::Kind_reg::A) {
    return op_line(std::string(opcode.substr(0, 2)) + reg(*r));
  }
  return op_line(opcode, operand(dst));
}

}  // namespace

std::string line(const ir::Type_instruction& ins) {
  using K = ir::Kind_instruction;
  switch (ir::kind(ins)) {
    case K::Mov: return mov(std::get<ir::Mov>(ins));
    case K::Add: {
      const auto& a = std::get<ir::Add>(ins);
      return into_a("ADC", "ADD", a.src, a.dst);
    }
    case K::Sub: {
      const auto& s = std::get<ir::Sub>(ins);
      return into_a("SBC", "SUB", s.src, s.dst);
    }
    case K::And: {
      const auto& a = std::get<ir::And>(ins);
      return into_a("AND", "AND", a.src, a.dst);
    }
    case K::Or: {
      const auto& o = std::get<ir::Or>(ins);
      return into_a("ORA", "OR", o.src, o.dst);
    }
    case K::Xor: {
      const auto& x = std::get<ir::Xor>(ins);
      if (x.src1 == x.dst) {
        return into_a("EOR", "XOR", x.src2, x.dst);
      }
      return op_line("XOR", operand(x.src1) + ", " + operand(x.src2) + " -> " + operand(x.dst));
    }
    case K::ClearCarry: return op_line("CLC");
    case K::SetCarry: return op_line("SEC");
    case K::SetDecimal: return op_line("SED");
    case K::ClearDecimal: return op_line("CLD");
    case K::StackPointerToX: return op_line("TSX");
    case K::Inc: return step("INC", std::get<ir::Inc>(ins).dst);
    case K::Dec: return step("DEC", std::get<ir::Dec>(ins).dst);
    case K::ArithmeticShiftLeft:
      return on_a_or("ASL", std::get<ir::ArithmeticShiftLeft>(ins).dst);
    case K::LogicalShiftRight: return on_a_or("LSR", std::get<ir::LogicalShiftRight>(ins).dst);
    case K::RotateLeft: return on_a_or("ROL", std::get<ir::RotateLeft>(ins).dst);
    case K::RotateRight: return on_a_or("ROR", std::get<ir::RotateRight>(ins).dst);
    case K::Push: {
      const auto& p = std::get<ir::Push>(ins);
      const ir::Type_reg* r = reg_of(p.src);
      if (r != nullptr && ir::kind(*r) == ir::Kind_reg::A) {
        return op_line("PHA");
      }
      return op_line("PUSH", operand(p.src));
    }
    case K::Pop: {
      const auto& p = std::get<ir::Pop>(ins);
      const ir::Type_reg* r = reg_of(p.dst);
      if (r != nullptr && ir::kind(*r) == ir::Kind_reg::A) {
        return op_line("PLA");
      }
      return op_line("POP", operand(p.dst));
    }
    case K::Label: return std::get<ir::Label>(ins).name + ":";
    case K::Jump: return op_line("JMP", std::get<ir::Jump>(ins).target);
    case K::JumpIndirect:
      return op_line("JMP", "(" + operand(std::get<ir::JumpIndirect>(ins).src) + ")");
    case K::Branch: {
      const auto& b = std::get<ir::Branch>(ins);
      return op_line(branch(b.cond), b.target);
    }
    case K::Call: return op_line("JSR", std::get<ir::Call>(ins).name);
    case K::Compare: return compare(std::get<ir::Compare>(ins));
    case K::BitTest: return op_line("BIT", operand(std::get<ir::BitTest>(ins).src));
    default: return "    " + asdl::py_repr(ins);
  }
}

Scope::Scope(std::string function, std::ostream& out) {
  if (function.empty()) {
    return;
  }
  state = new State{.function = std::move(function), .out = &out};
  open_ = true;
}

Scope::~Scope() {
  if (open_) {
    delete state;
    state = nullptr;
  }
}

Pause::Pause() : paused_(state) { state = nullptr; }

Pause::~Pause() { state = static_cast<State*>(paused_); }

namespace {

// Writes `header` and `fn`'s listing, or `header` and ": no change".
void write(const std::string& header, const ir::Function& fn) {
  std::string text;
  for (const auto& ins : fn.instructions) {
    text += line(ins) + "\n";
  }
  if (text == state->last) {
    *state->out << header << ": no change\n";
    return;
  }
  *state->out << header << "\n" << text;
  state->last = std::move(text);
}

const ir::Function* dumped(const ir::Program& prog) {
  if (state == nullptr) {
    return nullptr;
  }
  for (const auto& tl : prog.top_level) {
    const auto* fn = std::get_if<ir::Function>(&tl);
    if (fn != nullptr && fn->name == state->function) {
      return fn;
    }
  }
  return nullptr;
}

}  // namespace

void after(std::string_view pass, const ir::Function& fn) {
  if (state != nullptr && fn.name == state->function) {
    write("after " + std::string(pass), fn);
  }
}

void after(std::string_view pass, const ir::Program& prog) {
  if (const ir::Function* fn = dumped(prog)) {
    write("after " + std::string(pass), *fn);
  }
}

void section(std::string_view title, const ir::Program& prog) {
  if (const ir::Function* fn = dumped(prog)) {
    write("== " + std::string(title), *fn);
  }
}

}  // namespace c6502::passes::asm_dump
