#include "passes/translate_for_codegen.h"

#include <functional>
#include <set>
#include <string>
#include <utility>
#include <variant>

#include "c99_to_tac.h"
#include "pass_order.h"
#include "passes/abi_selection.h"
#include "passes/inline_string_choice.h"
#include "passes/inline_string_form.h"
#include "passes/optimization/dead_functions.h"
#include "passes/optimization/dispatch_pointer_array.h"
#include "passes/optimization/inline_functions.h"
#include "passes/optimization/optimizer.h"
#include "passes/optimization/row_address_tables.h"
#include "passes/optimization/split_tables.h"
#include "passes/optimization/sret_elision.h"
#include "passes/return_in_zero_page.h"

namespace c6502::passes {

tac_ast::Program translate_for_codegen(c99_ast::Program& prog, SymbolTable& symbols,
                                       TypeTable& types, bool optimize, bool inline_calls) {
  if (optimize) {
    choose_inline_strings(prog);
  }
  tac_ast::Program tac = c99_to_tac::translate_program(prog, symbols, &types);
  if (optimize) {
    inline_string::apply_self_contained(tac, prog,
                                        inline_string::self_contained_functions(prog));
    if (inline_calls) {
      tac = inline_functions(std::move(tac), symbols, prog);
    }
    tac = drop_dead_functions(std::move(tac), symbols);
    tac = return_pointers_in_zero_page(std::move(tac), symbols);
  }
  return tac;
}

tac_ast::Program optimized_tac(tac_ast::Program tac, SymbolTable& symbols, const TypeTable& types,
                               const c99_ast::Program& c99) {
  const pass_order::Run pass_run("optimized_tac");
  pass_order::ran("row_address_tables");
  tac = apply_row_address_tables(std::move(tac), &symbols, &types);
  pass_order::ran("optimize_tac");
  tac = optimize_program(std::move(tac), &symbols);
  pass_order::ran("elide_sret_copies");
  // `optimized_front` makes the same choice of conventions later, since
  // none of the passes from here on changes what `select_abi` reads,
  // which is the parameters, the calls, and the functions whose address
  // is taken.
  std::set<std::string, std::less<>> zp_functions;
  for (const auto& [name, layout] : select_abi(tac, c99, &types)) {
    if (std::holds_alternative<ZpLayout>(layout)) {
      zp_functions.insert(name);
    }
  }
  tac = elide_sret_copies(std::move(tac), &symbols, &types, zp_functions);
  pass_order::ran("dispatch_const_pointer_arrays");
  tac = dispatch_const_pointer_arrays(std::move(tac), &symbols);
  pass_order::ran("split_tables");
  return apply_split_tables(std::move(tac), &symbols);
}

}  // namespace c6502::passes
