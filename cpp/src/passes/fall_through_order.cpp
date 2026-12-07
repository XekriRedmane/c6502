/*
Placing each function that ends in `JMP g` right before `g`, without
the `JMP`.

Each function that ends in a jump to a function of the unit in the same
section is a candidate to run on into that function. A function is the
target of at most one pair, since only one function can come right
before it. Every pair saves the same 3 bytes, and 3 cycles each time
the jump would have run, which the compiler can't count, so the choice
maximizes the number of pairs and takes the first function in the
program's order among equals. Since each function ends in at most one
jump, the candidates form chains that can end in a loop, such as two
functions that each end by jumping to the other. A function on a loop
takes a caller from outside the loop over its neighbor on the loop when
it has one, which breaks the loop and loses no pair. A loop with no
caller from outside loses the pair into its first function in the
program's order.

Each chain of pairs is laid down where its first function is, and
every other function and object keeps its place, as the linker lays
out its own chains (link_layout's `fall_through`). Dropping the jump
keeps any label on it, which then names the first instruction of the
function after it, the address the jump went to. The link metadata's
`into` tells the linker to keep each pair together.
*/
#include "passes/fall_through_order.h"

#include <cstddef>
#include <map>
#include <optional>

#include "passes/zp_globals.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;

std::optional<std::string> tail_target(const ir::Function& fn) {
  if (fn.instructions.empty()) {
    return std::nullopt;
  }
  const auto* jump = as<ir::Jump>(fn.instructions.back());
  if (jump == nullptr || jump->target.starts_with('.')) {
    return std::nullopt;
  }
  return jump->target;
}

}  // namespace

asm_ast::Program apply_fall_through_order(asm_ast::Program prog, const SectionInfos& sections,
                                          const NameSet& merged, FallThroughs* falls) {
  // The functions in the program's order, by their place in `top_level`.
  std::vector<std::size_t> at;
  std::map<std::string, std::size_t, std::less<>> number;
  for (std::size_t k = 0; k < prog.top_level.size(); ++k) {
    if (const auto* fn = as<ir::Function>(prog.top_level[k])) {
      number.emplace(fn->name, at.size());
      at.push_back(k);
    }
  }
  const std::size_t n = at.size();
  const auto fn_of = [&](std::size_t f) -> ir::Function& {
    return std::get<ir::Function>(prog.top_level[at[f]]);
  };
  const auto may_pair = [&](const std::string& name) {
    return name != kZpInitFunction && !merged.contains(name);
  };
  std::vector<std::optional<std::size_t>> tail(n);
  for (std::size_t f = 0; f < n; ++f) {
    const ir::Function& fn = fn_of(f);
    const std::optional<std::string> target = tail_target(fn);
    if (!target || !may_pair(fn.name) || !may_pair(*target)) {
      continue;
    }
    const auto it = number.find(*target);
    if (it == number.end() || it->second == f ||
        function_section(&sections, fn.name) != function_section(&sections, *target)) {
      continue;
    }
    tail[f] = it->second;
  }

  // Marks the functions on a loop of candidates: a walk from each
  // function that comes back to a function of the same walk.
  std::vector<bool> on_loop(n, false);
  {
    enum class Seen { kNo, kWalking, kDone };
    std::vector<Seen> seen(n, Seen::kNo);
    for (std::size_t s = 0; s < n; ++s) {
      std::vector<std::size_t> path;
      std::optional<std::size_t> v = s;
      while (v && seen[*v] == Seen::kNo) {
        seen[*v] = Seen::kWalking;
        path.push_back(*v);
        v = tail[*v];
      }
      if (v && seen[*v] == Seen::kWalking) {
        for (auto it = path.rbegin(); it != path.rend(); ++it) {
          on_loop[*it] = true;
          if (*it == *v) {
            break;
          }
        }
      }
      for (const std::size_t p : path) {
        seen[p] = Seen::kDone;
      }
    }
  }

  // A function on a loop has only the jump to its neighbor on the loop,
  // so the pair from it into its target is a pair of the loop.
  std::vector<std::optional<std::size_t>> before(n);
  for (std::size_t f = 0; f < n; ++f) {
    if (!tail[f]) {
      continue;
    }
    std::optional<std::size_t>& chosen = before[*tail[f]];
    if (!chosen || (on_loop[*chosen] && !on_loop[f])) {
      chosen = f;
    }
  }
  {
    std::vector<bool> walked(n, false);
    for (std::size_t c = 0; c < n; ++c) {
      if (!on_loop[c] || walked[c]) {
        continue;
      }
      bool closed = true;
      std::size_t v = c;
      do {
        walked[v] = true;
        closed = closed && on_loop[*before[v]];
        v = *tail[v];
      } while (v != c);
      if (closed) {
        before[c].reset();
      }
    }
  }
  std::vector<std::optional<std::size_t>> after(n);
  for (std::size_t g = 0; g < n; ++g) {
    if (before[g]) {
      after[*before[g]] = g;
    }
  }

  std::vector<std::size_t> function_at(prog.top_level.size(), n);
  for (std::size_t f = 0; f < n; ++f) {
    function_at[at[f]] = f;
  }
  std::vector<ir::Type_top_level> top;
  top.reserve(prog.top_level.size());
  for (std::size_t k = 0; k < prog.top_level.size(); ++k) {
    const std::size_t f = function_at[k];
    if (f == n) {
      top.push_back(std::move(prog.top_level[k]));
      continue;
    }
    if (before[f]) {
      continue;
    }
    for (std::optional<std::size_t> v = f; v; v = after[*v]) {
      ir::Function& fn = fn_of(*v);
      if (after[*v]) {
        fn.instructions.pop_back();
        falls->emplace_back(fn.name, fn_of(*after[*v]).name);
      }
      top.push_back(std::move(prog.top_level[at[*v]]));
    }
  }
  prog.top_level = std::move(top);
  return prog;
}

}  // namespace c6502::passes
