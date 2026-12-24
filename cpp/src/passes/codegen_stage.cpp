#include "passes/codegen_stage.h"

#include <algorithm>
#include <memory>
#include <stdexcept>
#include <utility>
#include <variant>

#include "errors.h"
#include "passes/abi_selection.h"
#include "passes/asm_dump.h"
#include "passes/call_edges.h"
#include "passes/inline_string.h"
#include "passes/ir_check.h"
#include "passes/optimization/split_tables.h"
#include "passes/optimized_front.h"
#include "passes/register_promises.h"
#include "passes/replace_pseudoregisters.h"
#include "passes/return_order.h"
#include "passes/slot_prefix.h"
#include "passes/slot_sharing.h"
#include "passes/translate_for_codegen.h"
#include "passes/zp_link_metadata.h"
#include "sim/assembler.h"
#include "tac_to_asm.h"

namespace c6502::passes {

namespace {

namespace c99 = ::c6502::c99_ast;

OrderedSymbolAddrs pairs_of(const OrderedMap<std::string, asdl::Int>& map) {
  return OrderedSymbolAddrs(map.begin(), map.end());
}

SymbolAddrs map_of(const OrderedMap<std::string, asdl::Int>& map) {
  return SymbolAddrs(map.begin(), map.end());
}

// Returns the `EQU` lines of the unit's text. An `extern` object's
// provisional address stays out (`extern_zp`), so that the name is left
// for the linker to place, or for an assembler that sees the text alone
// to report as undefined.
OrderedSymbolAddrs zp_equs(const ZpGlobals& zp) {
  OrderedSymbolAddrs out = {{"SSP", zp.layout.ssp},
                            {"FP", zp.layout.fp},
                            {"HARGS", zp.layout.hargs},
                            {"DPTR", zp.layout.dptr}};
  OrderedMap<std::string, asdl::Int> placed;
  for (const auto& [name, addr] : zp.addrs) {
    if (!zp.external.contains(name)) {
      placed.insert_or_assign(name, addr);
    }
  }
  out = merged_symbol_addrs(std::move(out), pairs_of(placed));
  return merged_symbol_addrs(std::move(out), pairs_of(zp.fixed));
}

// Returns the `extern` zero-page objects at their provisional addresses.
OrderedSymbolAddrs extern_zp(const ZpGlobals& zp) {
  OrderedSymbolAddrs out;
  for (const auto& [name, addr] : zp.addrs) {
    if (zp.external.contains(name)) {
      out.emplace_back(name, addr);
    }
  }
  return out;
}

// Returns the spelling that the slot symbols of the function `fn` give
// it (asm_context.h).
std::string spelling(std::string_view fn) {
  const std::string prefix = zpabi_slot_prefix(fn);
  return prefix.substr(8, prefix.size() - 10);
}

// Returns the functions each function of `tac` reaches by its calls,
// keyed and named by their slot spelling. The edges are those that the
// link metadata records, so the linker's graph holds every one of them.
Reaches unit_reaches(const tac_ast::Program& tac) {
  Reaches direct;
  for (const auto& tl : tac.top_level) {
    if (const auto* fn = asdl::as<tac_ast::Function>(tl)) {
      NameSet& callees = direct[spelling(fn->name)];
      for (const tac_ast::FunctionCall* call : graph_calls(*fn)) {
        callees.insert(spelling(call->name));
      }
    }
  }
  Reaches out;
  for (const auto& [name, callees] : direct) {
    NameSet seen;
    std::vector<std::string> stack(callees.begin(), callees.end());
    while (!stack.empty()) {
      std::string c = std::move(stack.back());
      stack.pop_back();
      if (!seen.insert(c).second) {
        continue;
      }
      if (const auto it = direct.find(c); it != direct.end()) {
        stack.insert(stack.end(), it->second.begin(), it->second.end());
      }
    }
    out.emplace(name, std::move(seen));
  }
  return out;
}

// Returns the functions of each share of `shares` by their slot
// spelling, for each slot symbol of the share.
Reaches share_users(const std::vector<SlotShare>& shares) {
  Reaches out;
  for (const SlotShare& share : shares) {
    NameSet users;
    for (const std::string& f : share.functions()) {
      users.insert(spelling(f));
    }
    for (const auto& member : share.members) {
      for (const std::string& s : member.second) {
        out[s].insert(users.begin(), users.end());
      }
    }
  }
  return out;
}

// Returns the parameter bytes of the functions of `tac` with external
// linkage that `changes`, the bytes the source assigns, leaves out.
// Another unit may declare such a parameter `const` and keep a value in
// its bytes across a call, which the function's source allows.
NameSet kept_params(const tac_ast::Program& tac, const AbiLayouts& abi,
                    const OrderedMap<std::string, std::vector<std::string>>& changes) {
  NameSet out;
  for (const auto& tl : tac.top_level) {
    const auto* fn = asdl::as<tac_ast::Function>(tl);
    if (fn == nullptr || !fn->is_global) {
      continue;
    }
    const auto it = std::find_if(abi.begin(), abi.end(),
                                 [&](const auto& entry) { return entry.first == fn->name; });
    if (it == abi.end() || !it->second) {
      continue;
    }
    const std::vector<std::string>* changed = changes.find(fn->name);
    for (const std::string& s : it->second->slot_symbols) {
      if (changed == nullptr || std::find(changed->begin(), changed->end(), s) == changed->end()) {
        out.insert(s);
      }
    }
  }
  return out;
}

// Returns the registers that the C function `name` promises to give
// back, which the link checks every unit agrees on. A routine at a fixed
// address is left out, since no unit compiles its code.
std::vector<std::string> linked_promise(const SymbolTable& symbols, const std::string& name) {
  const Symbol* sym = symbols.find(name);
  const auto* fun = sym != nullptr ? std::get_if<FunAttr>(&sym->attrs) : nullptr;
  if (fun == nullptr || fun->address) {
    return {};
  }
  return {fun->preserves.begin(), fun->preserves.end()};
}

AsmContext context_of(const ZpGlobals& zp, const SymbolTable& symbols) {
  AsmContext ctx;
  if (RegisterPromises promises = register_promises(symbols); !promises.empty()) {
    ctx.promises = std::make_shared<const RegisterPromises>(std::move(promises));
  }
  ctx.layout = zp.layout;
  auto user = std::make_shared<UserZpGlobals>();
  user->addrs = map_of(zp.addrs);
  user->bytes = zp.reserved;
  user->pinned = zp.pinned;
  for (const auto& [name, weight] : zp.promoted) {
    user->promoted.insert(name);
  }
  for (const auto& [name, size] : zp.external) {
    user->external.insert(name);
  }
  ctx.user_zp = std::move(user);
  if (!zp.fixed.empty()) {
    ctx.fixed = std::make_shared<const SymbolAddrs>(map_of(zp.fixed));
  }
  return ctx;
}

// Returns `plan_zero_page` of `tac`, with HARGS sized by a trial
// lowering of `lowered`, the TAC that codegen goes on to lower. Under
// -O, `lowered` is the optimized TAC, since the TAC optimizer can turn
// an inline sequence into a helper call, such as a byte product
// narrowed to `mul8`, which touches more of HARGS.
ZpGlobals plan(const tac_ast::Program& tac, const tac_ast::Program& lowered, StageTables& tables,
               bool promote) {
  const HargsNeed need = [&]() -> asdl::Int {
    const asm_ast::Program trial =
        tac_to_asm::translate_program(lowered, &tables.symbols, &tables.types, AsmContext{});
    return hargs_need(trial, tables.footprints);
  };
  return plan_zero_page(tac, tables.symbols, &tables.types, promote, need);
}

bool is_const(const c99::Type_data_type& t) {
  const c99::Type_data_type* at = &t;
  while (true) {
    if (asdl::isa<c99::Const>(*at)) {
      return true;
    }
    if (const auto* v = asdl::as<c99::Volatile>(*at)) {
      at = &*v->referenced_type;
    } else if (const auto* a = asdl::as<c99::Array>(*at)) {
      at = &*a->element_type;
    } else {
      return false;
    }
  }
}

SectionInfos section_info(const asm_ast::Program& prog, const SymbolTable& symbols) {
  SectionInfos out;
  for (const auto& tl : prog.top_level) {
    const std::string& name = asm_ast::kind(tl) == asm_ast::Kind_top_level::Function
                                  ? std::get<asm_ast::Function>(tl).name
                                  : std::get<asm_ast::StaticVariable>(tl).name;
    const Symbol* sym = symbols.find(name);
    if (sym == nullptr) {
      continue;
    }
    SectionInfo info;
    if (const auto* fun = std::get_if<FunAttr>(&sym->attrs)) {
      info.section = fun->section;
    } else if (const auto* st = std::get_if<StaticAttr>(&sym->attrs)) {
      info.section = st->section;
      info.merge = st->mergeable;
      info.align = st->align;
    }
    info.is_const = is_const(sym->type);
    out[name] = std::move(info);
  }
  return out;
}

// The objects the unit declares `extern` with an alignment above 1 and
// doesn't define, in the order of their names, for the linker to check
// against their definitions.
std::vector<ExternAlignMeta> extern_alignments(const SymbolTable& symbols) {
  std::vector<ExternAlignMeta> out;
  for (const auto& [name, sym] : symbols) {
    const auto* st = std::get_if<StaticAttr>(&sym.attrs);
    if (st != nullptr && st->align > 1 &&
        std::holds_alternative<NoInitializer>(st->initial_value)) {
      out.push_back(ExternAlignMeta{.name = name, .align = st->align});
    }
  }
  std::sort(out.begin(), out.end(),
            [](const ExternAlignMeta& a, const ExternAlignMeta& b) { return a.name < b.name; });
  return out;
}

// Returns whether the unit declares an object with an alignment above
// 1, which only the link metadata carries into an object.
bool uses_alignment(const SymbolTable& symbols) {
  for (const auto& [name, sym] : symbols) {
    const auto* st = std::get_if<StaticAttr>(&sym.attrs);
    if (st != nullptr && st->align > 1) {
      return true;
    }
  }
  return false;
}

NameSet carry_functions(const SymbolTable& symbols) {
  NameSet out;
  for (const auto& [name, sym] : symbols) {
    const auto* fun = std::get_if<FunAttr>(&sym.attrs);
    if (fun != nullptr && fun->carry_return) {
      out.insert(name);
    }
  }
  return out;
}

NameSet stack_reset_functions(const SymbolTable& symbols) {
  NameSet out;
  for (const auto& [name, sym] : symbols) {
    const auto* fun = std::get_if<FunAttr>(&sym.attrs);
    if (fun != nullptr && fun->reset_stack) {
      out.insert(name);
    }
  }
  return out;
}

NameSet static_names(const SymbolTable& symbols) {
  NameSet out;
  for (const auto& [name, sym] : symbols) {
    if (std::holds_alternative<StaticAttr>(sym.attrs)) {
      out.insert(name);
    }
  }
  return out;
}

// Returns each zp_abi function of `abi` with `[[c6502::inline_arg]]`
// value parameters, by the markers of its declaration in `prog`.
inline_args::Callees inline_callees(const Abi& abi, const c99::Program& prog,
                                    const SymbolTable& symbols, const TypeTable* types) {
  OrderedMap<std::string, const c99::Type_function_decl*> decls;
  for (const auto& d : prog.declaration) {
    if (const auto* fd = std::get_if<c99::FunctionDecl>(&d)) {
      decls.insert_or_assign(fd->function_decl->name, &*fd->function_decl);
    }
  }
  inline_args::Callees out;
  for (const auto& [name, layout] : abi) {
    const auto* zp = std::get_if<ZpLayout>(&layout);
    const c99::Type_function_decl* const* fd = decls.find(name);
    if (zp == nullptr || fd == nullptr) {
      continue;
    }
    const std::vector<bool> values = inline_value_bytes(**fd, types);
    inline_args::Callee callee;
    for (std::size_t k = 0; k < values.size() && k < zp->slot_symbols.size(); ++k) {
      if (values[k]) {
        callee.slots.push_back(zp->slot_symbols[k]);
      }
    }
    if (callee.slots.empty()) {
      continue;
    }
    for (const auto& r : zp->param_registers) {
      if (inline_string::is_register(r)) {
        callee.takes_text = true;
      } else if (r && !r->empty() &&
                 std::find(callee.reg_args.begin(), callee.reg_args.end(), *r) ==
                     callee.reg_args.end()) {
        callee.reg_args.push_back(*r);
      }
    }
    for (const auto& m : (*fd)->param_registers) {
      callee.self_required = callee.self_required || m == inline_string::kValueSelfMarker;
    }
    const std::vector<std::string> promise = linked_promise(symbols, name);
    callee.keeps_y = std::find(promise.begin(), promise.end(), "Y") != promise.end();
    out.insert_or_assign(name, std::move(callee));
  }
  return out;
}

AbiLayouts abi_layouts(const Abi& abi) {
  AbiLayouts out;
  for (const auto& [name, layout] : abi) {
    const auto* zp = std::get_if<ZpLayout>(&layout);
    out.emplace_back(name, zp != nullptr ? std::optional<ZpLayout>(*zp) : std::nullopt);
  }
  return out;
}

StageResult optimized_with(const tac_ast::Program& unoptimized_tac, const tac_ast::Program& tac,
                           StageTables& tables, bool emit,
                           const tac_to_asm::ReturnOrders& return_orders);

// Returns the bytes of the functions of `r`, the result of a stage run
// without `emit`, with each operand that names a zero-page symbol of its
// harness symbols counted as one byte.
long code_size(const StageResult& r) {
  NameSet zp_names{"SSP", "FP", "HARGS", "DPTR"};
  for (const auto& [name, addr] : r.harness_symbols) {
    if (addr <= 0xFF) {
      zp_names.insert(name);
    }
  }
  long total = 0;
  for (const auto& tl : r.emitted.asm_prog.top_level) {
    if (const auto* fn = std::get_if<asm_ast::Function>(&tl)) {
      for (const auto& ins : fn->instructions) {
        total += sim::instruction_size(ins, &zp_names);
      }
    }
  }
  return total;
}

// Returns the return orders `choose_return_orders` finds, each trial a
// run of the stage on a copy of `tables`, which the stage changes.
tac_to_asm::ReturnOrders chosen_return_orders(const tac_ast::Program& unoptimized_tac,
                                              const tac_ast::Program& tac,
                                              const StageTables& tables) {
  const std::vector<ReturnOrderCandidate> candidates =
      return_order_candidates(tac, tables.c99, tables.symbols, &tables.types);
  if (candidates.empty()) {
    return {};
  }
  const MeasureOrders measure = [&](const tac_to_asm::ReturnOrders& orders) {
    StageTables trial = tables;
    const asm_dump::Pause pause;
    return code_size(optimized_with(unoptimized_tac, tac, trial, /*emit=*/false, orders));
  };
  return choose_return_orders(candidates, return_order_groups(tac, candidates), measure);
}

}  // namespace

StageResult optimized_stage(const tac_ast::Program& unoptimized_tac, const tac_ast::Program& tac,
                            StageTables& tables, bool emit) {
  return optimized_with(unoptimized_tac, tac, tables, emit,
                        chosen_return_orders(unoptimized_tac, tac, tables));
}

namespace {

StageResult optimized_with(const tac_ast::Program& unoptimized_tac, const tac_ast::Program& tac,
                           StageTables& tables, bool emit,
                           const tac_to_asm::ReturnOrders& return_orders) {
  const ZpGlobals zp = plan(unoptimized_tac, tac, tables, /*promote=*/true);
  AsmContext ctx = context_of(zp, tables.symbols);
  // The text under -O carries link metadata, so the linker may place
  // its slots anew.
  ctx.reaches = std::make_shared<const Reaches>(unit_reaches(tac));
  OptimizedFront front = optimized_front(tac, tables.c99, tables.symbols, tables.types, zp,
                                         tables.statics, ctx, return_orders);
  AsmContext region_ctx = ctx.with_nz_returns(front.nz_returns);
  region_ctx.share_users = std::make_shared<const Reaches>(share_users(front.shares));
  RegionArgs region;
  region.slot_symbols = map_of(front.slot_symbols);
  region.zp_addrs = map_of(zp.addrs);
  region.noreturn = front.noreturn;
  region.abi = abi_layouts(front.abi);
  region.shares = front.shares;
  region.ret_eligible = front.ret_eligible;
  region.zp_names = front.zp_names;
  region.slot_addrs = front.slot_addrs;
  region.sections = section_info(front.prog, tables.symbols);
  region.stack_resets = stack_reset_functions(tables.symbols);
  region.inline_callees = inline_callees(front.abi, tables.c99, tables.symbols, &tables.types);
  // The optimized code may copy a parameter into a local before it
  // changes it, so the parameters that the source assigns come from the
  // unoptimized code.
  region.kept_params = kept_params(
      tac, region.abi,
      changed_param_slots(unoptimized_tac, front.abi, tables.symbols, &tables.types));
  StageResult out;
  if (emit) {
    const OrderedMap<std::string, std::vector<std::string>> changes =
        changed_param_slots(tac, front.abi, tables.symbols, &tables.types);
    const NameSet carry = carry_functions(tables.symbols);
    EmitArgs args;
    args.meta = build_metadata(tac, front.abi, front.local_pools, &front.slot_names_by_fn,
                               &changes, &carry);
    args.meta->shares = front.shares;
    for (auto& d : args.meta->defs) {
      d.nz = front.nz_returns.contains(d.name);
      d.preserves = linked_promise(tables.symbols, d.name);
    }
    for (auto& e : args.meta->externs) {
      e.nz = front.nz_returns.contains(e.name);
      e.preserves = linked_promise(tables.symbols, e.name);
    }
    for (const auto& [name, sym] : tables.symbols) {
      if (const auto s = split_tables::split_of(name, sym)) {
        args.meta->splits.push_back(
            SplitMeta{.name = name, .table = s->table, .width = s->width, .count = s->count});
      }
    }
    args.meta->hargs_size = zp.layout.hargs_size;
    args.meta->extern_aligns = extern_alignments(tables.symbols);
    args.zp = zp;
    args.footprints = tables.footprints;
    args.sections = region.sections;
    args.slot_symbols = pairs_of(front.slot_symbols);
    args.equs = zp_equs(zp);
    args.extern_zp = extern_zp(zp);
    for (const auto& [fn, names] : preferred_symbols(front.bindings)) {
      args.preferred_symbols[fn] = names;
    }
    out.emitted = optimized_text(std::move(front.prog), region_ctx, region, args);
  } else {
    OptimizedProgram finished =
        optimized_program(std::move(front.prog), region_ctx, region, zp, tables.footprints);
    out.emitted.asm_prog = std::move(finished.prog);
    out.emitted.new_functions = std::move(finished.new_functions);
    out.harness_symbols = merged_symbol_addrs(pairs_of(front.slot_symbols), zp_equs(zp));
  }
  return out;
}

}  // namespace

StageResult unoptimized_stage(const tac_ast::Program& tac, StageTables& tables,
                              bool link_metadata, bool emit) {
  const ZpGlobals zp = plan(tac, tac, tables, /*promote=*/false);
  const AsmContext ctx = context_of(zp, tables.symbols);
  const OrderedMap<std::string, ZpLayout> fixed = fixed_address_layouts(tac, tables.c99, &tables.types);
  Abi fixed_abi;
  for (const auto& [name, layout] : fixed) {
    fixed_abi.insert_or_assign(name, layout);
  }
  const tac_to_asm::Options lowering{.abi = &fixed_abi};
  asm_ast::Program asm0 =
      tac_to_asm::translate_program(tac, &tables.symbols, &tables.types, ctx, lowering);
  if (emit) {
    ir_check::check_asm(asm0, "tac_to_asm", /*pseudos=*/true);
  }
  asm_ast::Program asm1 =
      replace_program(std::move(asm0), tables.statics, &tables.symbols, &tables.types);
  const OrderedSymbolAddrs equs =
      merged_symbol_addrs(pairs_of(pinned_slot_symbols(fixed_abi)), zp_equs(zp));
  StageResult out;
  if (emit) {
    EmitArgs args;
    // The `-S` text of a unit with an aligned object carries the
    // metadata too, so that assembling the text keeps the alignment.
    if (link_metadata || uses_alignment(tables.symbols)) {
      std::vector<std::pair<std::string, const ZpLayout*>> sorted;
      for (const auto& [name, layout] : fixed) {
        sorted.emplace_back(name, &layout);
      }
      std::sort(sorted.begin(), sorted.end(),
                [](const auto& a, const auto& b) { return a.first < b.first; });
      LinkMetadata meta;
      for (const auto& [name, layout] : sorted) {
        ExternMeta ext;
        ext.name = name;
        ext.params = layout->slot_symbols;
        for (const auto& reg : layout->param_registers) {
          ext.param_regs.push_back(reg.value_or(""));
        }
        ext.pinned = layout->pinned;
        meta.externs.push_back(std::move(ext));
      }
      meta.hargs_size = zp.layout.hargs_size;
      meta.unoptimized = true;
      meta.extern_aligns = extern_alignments(tables.symbols);
      args.meta = std::move(meta);
    }
    args.zp = zp;
    args.footprints = tables.footprints;
    args.sections = section_info(asm1, tables.symbols);
    args.equs = equs;
    args.extern_zp = extern_zp(zp);
    args.stack_resets = stack_reset_functions(tables.symbols);
    out.emitted = unoptimized_text(std::move(asm1), ctx, map_of(zp.addrs), args);
  } else {
    asm_ast::Program tail = unoptimized_region(std::move(asm1), ctx, map_of(zp.addrs));
    out.emitted.asm_prog =
        apply_stack_resets(place_zp_globals(std::move(tail), zp, tables.footprints),
                           stack_reset_functions(tables.symbols), /*soft_stack=*/true);
    out.harness_symbols = equs;
  }
  return out;
}

StageResult codegen(StageTables& tables, const CodegenOptions& options) {
  tac_ast::Program tac = translate_for_codegen(tables.c99, tables.symbols, tables.types,
                                               options.optimize, options.inline_calls);
  tables.statics = static_names(tables.symbols);
  StageResult out;
  if (!options.optimize) {
    out = unoptimized_stage(tac, tables, options.link_metadata, options.emit);
    out.tac = std::move(tac);
    return out;
  }
  const tac_ast::Program unoptimized = tac;
  tac = optimized_tac(std::move(tac), tables.symbols, tables.types, tables.c99);
  out = optimized_stage(unoptimized, tac, tables, options.emit);
  out.tac = std::move(tac);
  return out;
}

}  // namespace c6502::passes
