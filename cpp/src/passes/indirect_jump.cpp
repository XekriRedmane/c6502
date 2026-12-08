#include "passes/indirect_jump.h"

#include <array>
#include <cstddef>
#include <iterator>
#include <optional>
#include <utility>
#include <vector>

#include "rtlib/helpers.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;
using Operand = ir::Type_operand;

bool is_icall_jump(const ir::Type_instruction& instr) {
  const auto* jump = as<ir::Jump>(instr);
  return jump != nullptr && jump->target == rtlib::kIcall;
}

std::optional<std::size_t> dptr_byte(const Operand& op) {
  const auto* d = as<ir::Data>(op);
  if (d == nullptr || d->name != "DPTR" || d->offset < 0 || d->offset > 1) {
    return std::nullopt;
  }
  return static_cast<std::size_t>(d->offset);
}

// Returns whether `op` is a byte of zero page or of a static object
// other than DPTR.
bool is_memory_byte(const Operand& op) {
  if (const auto* d = as<ir::Data>(op)) {
    return d->name != "DPTR";
  }
  return isa<ir::ZP>(op);
}

std::optional<std::size_t> reg_index(const Operand& op) {
  const auto* r = as<ir::Reg>(op);
  if (r == nullptr) {
    return std::nullopt;
  }
  switch (ir::kind(r->reg)) {
    case ir::Kind_reg::A:
      return 0;
    case ir::Kind_reg::X:
      return 1;
    case ir::Kind_reg::Y:
      return 2;
  }
  return std::nullopt;
}

// Returns whether `instr` loads a register from memory or stores a
// register or a byte of memory into DPTR, the only instructions that a
// copy of a pointer into DPTR is made of.
bool is_staging(const ir::Type_instruction& instr) {
  const auto* mov = as<ir::Mov>(instr);
  if (mov == nullptr || mov->is_volatile) {
    return false;
  }
  if (reg_index(mov->dst)) {
    return is_memory_byte(mov->src);
  }
  return dptr_byte(mov->dst) && (reg_index(mov->src) || is_memory_byte(mov->src));
}

bool next_byte(const Operand& lo, const Operand& hi) {
  if (const auto* a = as<ir::Data>(lo)) {
    const auto* b = as<ir::Data>(hi);
    return b != nullptr && a->name == b->name && b->offset == a->offset + 1;
  }
  const auto& a = std::get<ir::ZP>(lo);
  const auto* b = as<ir::ZP>(hi);
  return b != nullptr && b->address + b->offset == a.address + a.offset + 1;
}

// Returns whether `op` is at an address whose low byte isn't $FF in
// every placement of its object: a raw zero-page byte or an address its
// declaration gives, checked, or a byte of a zero-page object that lies
// below $80 wherever it's placed.
bool known_clear_of_page_end(const Operand& op, const AsmContext& ctx) {
  std::optional<asdl::Int> addr;
  if (const auto* z = as<ir::ZP>(op)) {
    addr = z->address + z->offset;
  } else {
    const auto& d = std::get<ir::Data>(op);
    if (const asdl::Int* a = ctx.fixed_address(d.name)) {
      addr = *a + d.offset;
    } else if (const asdl::Int* zp = ctx.final_zp_address(d.name)) {
      addr = *zp + d.offset;
    } else if (ctx.always_below_0x80(d.name)) {
      // Both bytes of the pointer are in the object, so neither is at
      // $FF.
      return true;
    }
  }
  return addr && (*addr & 0xFF) != 0xFF;
}

// Returns the low byte of the pointer that the copies in
// `instrs[from, to)` leave in DPTR, when DPTR's two bytes are copies of
// two consecutive bytes of memory, else none. A copy from a register
// that the run hasn't loaded gives none.
std::optional<Operand> pointer_source(const std::vector<ir::Type_instruction>& instrs,
                                      std::size_t from, std::size_t to) {
  std::array<std::optional<Operand>, 3> regs;
  std::array<std::optional<Operand>, 2> dptr;
  for (std::size_t k = from; k < to; ++k) {
    const auto& mov = std::get<ir::Mov>(instrs[k]);
    if (const auto dst = reg_index(mov.dst)) {
      regs[*dst] = mov.src;
    } else if (const auto src = reg_index(mov.src)) {
      dptr[*dptr_byte(mov.dst)] = regs[*src];
    } else {
      dptr[*dptr_byte(mov.dst)] = mov.src;
    }
  }
  if (dptr[0] && dptr[1] && next_byte(*dptr[0], *dptr[1])) {
    return dptr[0];
  }
  return std::nullopt;
}

void rewrite_function(ir::Function& fn, const AsmContext& ctx) {
  std::vector<ir::Type_instruction>& instrs = fn.instructions;
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    if (!is_icall_jump(instrs[i])) {
      continue;
    }
    std::size_t from = i;
    while (from > 0 && is_staging(instrs[from - 1])) {
      from -= 1;
    }
    std::optional<Operand> src = pointer_source(instrs, from, i);
    if (src && !known_clear_of_page_end(*src, ctx)) {
      src.reset();
    }
    if (!src) {
      instrs[i] = ir::JumpIndirect{.src = ir::Data{.name = "DPTR", .offset = 0}};
      continue;
    }
    instrs[i] = ir::JumpIndirect{.src = std::move(*src)};
    instrs.erase(instrs.begin() + static_cast<std::ptrdiff_t>(from),
                 instrs.begin() + static_cast<std::ptrdiff_t>(i));
    i = from;
  }
}

}  // namespace

asm_ast::Program apply_indirect_jumps(asm_ast::Program prog, const AsmContext& ctx) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      rewrite_function(*fn, ctx);
    }
  }
  return prog;
}

}  // namespace c6502::passes
