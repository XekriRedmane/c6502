#include "passes/codegen.h"

#include <algorithm>
#include <utility>

#include "asm_emit.h"
#include "passes/asm_to_asm2.h"
#include "passes/branch_weights.h"
#include "passes/ir_check.h"
#include "passes/keep_loops.h"
#include "passes/slot_sharing.h"

namespace c6502::passes {

OrderedSymbolAddrs merged_symbol_addrs(OrderedSymbolAddrs first, const OrderedSymbolAddrs& second) {
  for (const auto& [name, addr] : second) {
    bool found = false;
    for (auto& entry : first) {
      if (entry.first == name) {
        entry.second = addr;
        found = true;
        break;
      }
    }
    if (!found) {
      first.emplace_back(name, addr);
    }
  }
  return first;
}

bool uses_soft_stack(const asm_ast::Program& prog) {
  const auto is_ssp = [](const asm_ast::Type_operand& op) {
    const auto* data = std::get_if<asm_ast::Data>(&op);
    return data != nullptr && data->name == "SSP";
  };
  for (const auto& tl : prog.top_level) {
    const auto* fn = std::get_if<asm_ast::Function>(&tl);
    if (fn == nullptr) {
      continue;
    }
    for (const auto& instr : fn->instructions) {
      const auto* p = std::get_if<asm_ast::FunctionPrologue>(&instr);
      if ((p != nullptr && p->arg_bytes + p->local_bytes != 0) ||
          std::holds_alternative<asm_ast::AllocateStack>(instr)) {
        return true;
      }
      // A function with an aligned area takes the area's address from SSP
      // (tac_to_asm's `AllocateAligned`). One that calls nothing leaves
      // SSP as it was, but SSP has to be set for it too.
      const auto* mov = std::get_if<asm_ast::Mov>(&instr);
      if (mov != nullptr && (is_ssp(mov->src) || is_ssp(mov->dst))) {
        return true;
      }
    }
  }
  return false;
}

asm_ast::Program apply_stack_resets(asm_ast::Program prog, const NameSet& resets, bool soft_stack) {
  for (auto& tl : prog.top_level) {
    auto* fn = std::get_if<asm_ast::Function>(&tl);
    if (fn != nullptr && resets.contains(fn->name)) {
      fn->instructions.insert(fn->instructions.begin(), asm_ast::ResetStack{.soft_stack = soft_stack});
    }
  }
  return prog;
}

OptimizedProgram optimized_program(asm_ast::Program prog, const AsmContext& ctx,
                                   const RegionArgs& region, const ZpGlobals& zp,
                                   const HelperFootprints& footprints) {
  RegionResult r = optimized_region(std::move(prog), ctx, region);
  OptimizedProgram out;
  out.coalesced_params = std::move(r.coalesced_params);
  out.new_functions = std::move(r.new_functions);
  out.falls = std::move(r.falls);
  out.zp_records = link_records(r.prog, zp);
  out.prog = place_zp_globals(std::move(r.prog), zp, footprints);
  out.soft_stack = uses_soft_stack(out.prog);
  out.prog = apply_stack_resets(std::move(out.prog), region.stack_resets, out.soft_stack);
  ir_check::check_asm(out.prog, "the -O pipeline");
  check_shares(out.prog, region.shares);
  return out;
}

EmitResult optimized_text(asm_ast::Program prog, const AsmContext& ctx, const RegionArgs& region,
                          const EmitArgs& args) {
  const auto anchors = keep_loops::anchored(prog);
  OptimizedProgram r = optimized_program(std::move(prog), ctx, region, args.zp, args.footprints);
  EmitResult out;
  out.new_functions = r.new_functions;
  std::vector<ZpObjectMeta> zp_records = std::move(r.zp_records);
  out.asm_prog = std::move(r.prog);
  keep_loops::check_anchors(anchors, out.asm_prog, "the -O pipeline");
  const OrderedSymbolAddrs emit_slot_symbols = prune_unused_locals(out.asm_prog, args.slot_symbols);
  out.asm2_prog = lower_to_asm2(out.asm_prog);
  LinkMetadata meta = args.meta.value_or(LinkMetadata{});
  meta.keeps = keep_loops::mark(out.asm2_prog);
  meta.branches = branch_weights::records(out.asm2_prog);
  for (auto& def : meta.defs) {
    for (const auto& [fn, slots] : r.coalesced_params) {
      if (fn != def.name) {
        continue;
      }
      const std::vector<std::string> before = def.changes;
      for (const auto& s : slots) {
        bool seen = false;
        for (const auto& b : before) {
          if (b == s) {
            seen = true;
            break;
          }
        }
        if (!seen) {
          def.changes.push_back(s);
        }
      }
    }
  }
  meta.zp_objects = std::move(zp_records);
  meta.hargs_need = hargs_need(out.asm_prog, args.footprints);
  SectionInfos sections = args.sections;
  for (const auto& made : r.new_functions) {
    if (const auto it = sections.find(made.owner); it != sections.end()) {
      SectionInfo info = it->second;
      info.merge = made.merge;
      sections[made.name] = std::move(info);
    }
  }
  meta.items = section_items(out.asm_prog, sections);
  meta.soft_stack = r.soft_stack;
  if (!r.soft_stack) {
    meta.hardware_resets.assign(region.stack_resets.begin(), region.stack_resets.end());
    std::sort(meta.hardware_resets.begin(), meta.hardware_resets.end());
  }
  for (const auto& [fn, next] : r.falls) {
    for (ItemMeta& it : meta.items) {
      if (it.name == fn) {
        it.into = next;
      }
    }
  }
  asm_emit::EmitOptions options;
  options.zp_slot_symbols = merged_symbol_addrs(emit_slot_symbols, args.equs);
  options.unlisted_zp_symbols = args.extern_zp;
  options.link_metadata_lines = format_metadata(meta);
  options.preferred_symbols = args.preferred_symbols;
  out.text = asm_emit::emit_program(out.asm2_prog, ctx.layout, options);
  return out;
}

EmitResult unoptimized_text(asm_ast::Program prog, const AsmContext& ctx,
                            const SymbolAddrs& zp_addrs, const EmitArgs& args) {
  const auto anchors = keep_loops::anchored(prog);
  asm_ast::Program unplaced = unoptimized_region(std::move(prog), ctx, zp_addrs);
  EmitResult out;
  out.asm_prog = apply_stack_resets(place_zp_globals(unplaced, args.zp, args.footprints),
                                    args.stack_resets, /*soft_stack=*/true);
  ir_check::check_asm(out.asm_prog, "the pipeline");
  keep_loops::check_anchors(anchors, out.asm_prog, "the pipeline");
  out.asm2_prog = lower_to_asm2(out.asm_prog);
  std::vector<KeepMeta> keeps = keep_loops::mark(out.asm2_prog);
  asm_emit::EmitOptions options;
  options.zp_slot_symbols = args.equs;
  options.unlisted_zp_symbols = args.extern_zp;
  if (args.meta) {
    LinkMetadata meta = *args.meta;
    meta.keeps = std::move(keeps);
    meta.items = section_items(out.asm_prog, args.sections);
    meta.zp_objects = link_records(unplaced, args.zp);
    meta.hargs_need = hargs_need(out.asm_prog, args.footprints);
    meta.soft_stack = uses_soft_stack(out.asm_prog);
    options.link_metadata_lines = format_metadata(meta);
  }
  out.text = asm_emit::emit_program(out.asm2_prog, ctx.layout, options);
  return out;
}

}  // namespace c6502::passes
