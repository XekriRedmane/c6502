#include "passes/store_index_load.h"

#include <cstddef>
#include <utility>

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

bool is_reg(const ir::Type_operand& op, bool index) {
  const auto* r = as<ir::Reg>(op);
  return r != nullptr && (index ? isa<ir::X, ir::Y>(r->reg) : isa<ir::A>(r->reg));
}

}  // namespace

asm_ast::Program apply_store_index_load(asm_ast::Program prog) {
  for (auto& tl : prog.top_level) {
    auto* fn = std::get_if<ir::Function>(&tl);
    if (fn == nullptr) {
      continue;
    }
    auto& instrs = fn->instructions;
    for (std::size_t i = 0; i + 1 < instrs.size(); ++i) {
      const auto* store = as<ir::Mov>(instrs[i]);
      const auto* load = as<ir::Mov>(instrs[i + 1]);
      if (store == nullptr || load == nullptr || store->is_volatile || load->is_volatile ||
          !is_reg(store->src, false) || !is_reg(load->dst, true) ||
          !isa<ir::Data, ir::ZP, ir::IndexedData>(store->dst) || load->src != store->dst) {
        continue;
      }
      instrs[i + 1] =
          ir::Mov{.src = ir::Reg{.reg = ir::A{}}, .dst = load->dst, .is_volatile = false};
    }
  }
  return prog;
}

}  // namespace c6502::passes
