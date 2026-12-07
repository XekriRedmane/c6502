/* The `(DPTR),Y` lowering of an access through a pointer puts its index
in Y, and `memory_value_propagation` turns the access into `name,Y`
when DPTR holds the address of `name`, such as a local array in zero
page. An index that was in X then reaches it through `TXA; TAY`:

    LDA #0; PHA; TXA; TAY; PLA; STA codes,Y

`STA codes,X` reads the same byte, and the 6502 has a zero-page form of
it where `codes,Y` is absolute.

An `INY` or a `DEY` after the `TAY` makes Y = X + d, and the access
`name+k,Y` becomes `name+k+d,X`. Absolute,Y adds Y to the address in 16
bits, so `name+k+d,X` reads another byte when X + d wraps past 0 or
255. Zero page,X wraps within page zero, so for an object in zero page
the two reach the same byte whenever the access is inside the object,
and the fold is made only for such an object. */
#include "passes/copied_y_index.h"

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "passes/asm_liveness.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

bool is_y_indexed(const ir::Type_operand& op) {
  const auto* ix = as<ir::IndexedData>(op);
  return ix != nullptr && isa<ir::Y>(ix->index);
}

// Returns the operand of `instr` that `,X` can index in place of `,Y`,
// or null when `instr` reads Y in some other way or the instruction has
// no `abs,X` form. LDX has `abs,Y` and no `abs,X`, so a load into X
// is left alone.
ir::Type_operand* y_slot(ir::Type_instruction& instr) {
  switch (ir::kind(instr)) {
    case ir::Kind_instruction::Mov: {
      auto& m = std::get<ir::Mov>(instr);
      if (is_y_indexed(m.src) && is_reg_a(m.dst)) {
        return &m.src;
      }
      if (is_y_indexed(m.dst) && is_reg_a(m.src)) {
        return &m.dst;
      }
      return nullptr;
    }
    case ir::Kind_instruction::Add: {
      auto& i = std::get<ir::Add>(instr);
      return is_y_indexed(i.src) && is_reg_a(i.dst) ? &i.src : nullptr;
    }
    case ir::Kind_instruction::Sub: {
      auto& i = std::get<ir::Sub>(instr);
      return is_y_indexed(i.src) && is_reg_a(i.dst) ? &i.src : nullptr;
    }
    case ir::Kind_instruction::And: {
      auto& i = std::get<ir::And>(instr);
      return is_y_indexed(i.src) && is_reg_a(i.dst) ? &i.src : nullptr;
    }
    case ir::Kind_instruction::Or: {
      auto& i = std::get<ir::Or>(instr);
      return is_y_indexed(i.src) && is_reg_a(i.dst) ? &i.src : nullptr;
    }
    case ir::Kind_instruction::Xor: {
      auto& i = std::get<ir::Xor>(instr);
      if (!is_reg_a(i.dst)) {
        return nullptr;
      }
      if (is_reg_a(i.src1) && is_y_indexed(i.src2)) {
        return &i.src2;
      }
      if (is_reg_a(i.src2) && is_y_indexed(i.src1)) {
        return &i.src1;
      }
      return nullptr;
    }
    case ir::Kind_instruction::Compare: {
      auto& i = std::get<ir::Compare>(instr);
      return is_reg_a(i.left) && is_y_indexed(i.right) ? &i.right : nullptr;
    }
    default:
      return nullptr;
  }
}

bool is_transfer(const ir::Type_instruction& instr, bool (*from)(const ir::Type_operand&),
                 bool (*to)(const ir::Type_operand&)) {
  const auto* m = as<ir::Mov>(instr);
  return m != nullptr && !m->is_volatile && from(m->src) && to(m->dst);
}

// Returns +1 for `INY`, -1 for `DEY`, and 0 for anything else.
int y_step(const ir::Type_instruction& instr) {
  if (const auto* i = as<ir::Inc>(instr); i != nullptr && is_reg_y(i->dst)) {
    return 1;
  }
  if (const auto* d = as<ir::Dec>(instr); d != nullptr && is_reg_y(d->dst)) {
    return -1;
  }
  return 0;
}

bool writes_x(const ir::Type_instruction& instr) {
  if (kills_x(instr) || isa<ir::StackPointerToX, ir::DecimalArith>(instr)) {
    return true;
  }
  if (const auto* i = as<ir::Inc>(instr)) {
    return is_reg_x(i->dst);
  }
  if (const auto* d = as<ir::Dec>(instr)) {
    return is_reg_x(d->dst);
  }
  if (const auto* p = as<ir::Pop>(instr)) {
    return is_reg_x(p->dst);
  }
  return false;
}

bool ends_block(const ir::Type_instruction& instr) {
  return isa<ir::Label, ir::Branch, ir::Jump, ir::JumpTable, ir::Call, ir::Ret, ir::Return>(instr);
}

struct Match {
  std::vector<std::size_t> dropped;
  // Each access to rewrite, with the Y - X difference at it.
  std::vector<std::pair<std::size_t, int>> uses;
};

std::optional<Match> match_at(const std::vector<ir::Type_instruction>& instrs,
                              const LabelMap& labels, std::size_t i,
                              const SymbolAddrs* zp_symbols) {
  if (i + 1 >= instrs.size() || !is_transfer(instrs[i], is_reg_x, is_reg_a) ||
      !is_transfer(instrs[i + 1], is_reg_a, is_reg_y)) {
    return std::nullopt;
  }
  if (!a_dead_at(instrs, labels, i + 2) || !flags_dead_at(instrs, labels, i + 2)) {
    return std::nullopt;
  }
  Match m;
  m.dropped = {i, i + 1};
  int d = 0;
  std::size_t j = i + 2;
  for (; j < instrs.size(); ++j) {
    const auto& ins = instrs[j];
    if (ends_block(ins) || writes_x(ins)) {
      break;
    }
    if (const int step = y_step(ins); step != 0) {
      if (!flags_dead_at(instrs, labels, j + 1)) {
        return std::nullopt;
      }
      d += step;
      m.dropped.push_back(j);
      continue;
    }
    if (kills_y(ins) || sets_up_y(ins)) {
      break;
    }
    if (!reads_y(ins)) {
      continue;
    }
    ir::Type_instruction copy = ins;
    const ir::Type_operand* slot = y_slot(copy);
    if (slot == nullptr) {
      return std::nullopt;
    }
    const auto& ix = std::get<ir::IndexedData>(*slot);
    // A numeric address names no object, so an access past $FF from a
    // base in page zero may be meant, and `zp,X` would wrap it.
    if (ix.name.empty() && (d != 0 || ix.offset < 0x100)) {
      return std::nullopt;
    }
    if (d != 0) {
      if (zp_symbols == nullptr) {
        return std::nullopt;
      }
      const auto it = zp_symbols->find(ix.name);
      if (it == zp_symbols->end() || it->second + ix.offset + d < 0 ||
          it->second + ix.offset + d >= 0x100) {
        return std::nullopt;
      }
    }
    m.uses.emplace_back(j, d);
  }
  if (m.uses.empty() || !y_dead_at(instrs, labels, j)) {
    return std::nullopt;
  }
  return m;
}

void rewrite_function(ir::Function& fn, const SymbolAddrs* zp_symbols) {
  auto& instrs = fn.instructions;
  const LabelMap labels(instrs);
  std::vector<bool> drop(instrs.size(), false);
  std::vector<std::optional<int>> shift(instrs.size());
  bool any = false;
  for (std::size_t i = 0; i + 1 < instrs.size(); ++i) {
    if (drop[i] || shift[i]) {
      continue;
    }
    const auto m = match_at(instrs, labels, i, zp_symbols);
    if (!m) {
      continue;
    }
    for (const std::size_t k : m->dropped) {
      drop[k] = true;
    }
    for (const auto& [k, d] : m->uses) {
      shift[k] = d;
    }
    any = true;
    i = m->uses.back().first;
  }
  if (!any) {
    return;
  }
  std::vector<ir::Type_instruction> out;
  out.reserve(instrs.size());
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (drop[k]) {
      continue;
    }
    if (shift[k]) {
      auto& ix = std::get<ir::IndexedData>(*y_slot(instrs[k]));
      ix.offset += *shift[k];
      ix.index = ir::X{};
    }
    out.push_back(std::move(instrs[k]));
  }
  instrs = std::move(out);
}

}  // namespace

asm_ast::Program apply_copied_y_index(asm_ast::Program prog, const SymbolAddrs* zp_symbols) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      rewrite_function(*fn, zp_symbols);
    }
  }
  return prog;
}

}  // namespace c6502::passes
