// Finding the `[[c6502::keep]]` loops in a function's code.
//
// A taken branch costs one cycle more when its target is in another
// page than the instruction after it, so a delay loop's time depends on
// where the linker puts it. The linker keeps each `keep` loop in one
// page (passes/link_layout.cpp), and reads the loop's bytes from two
// labels that the compiler puts around it, `.keep@<n>_lo` before the
// loop's first instruction and `.keep@<n>_hi` after its last. A `keep`
// record of the link metadata names the pair.
//
// The labels of a `keep` loop carry `c99_to_tac::kKeepLoopMark` and the
// loop's place in its function (`.loop@3_keep2_start`), and the asm
// passes move and rename the loop's code, so the loop is found again in
// the final code. Its start and continue labels lie inside it, and so
// does a label that `rotate_loop_test` names after the start label when
// it drops it. Each such label that survives is an anchor. The loop is
// the innermost loop that holds an anchor, which is the one with the
// fewest instructions. The loops of a function form a nesting forest by
// Steensgaard's method ("Sequentializing Program Dependence Graphs for
// Irreducible Programs"). A loop is a strongly connected set of
// instructions, its entries are those with a predecessor outside it, and
// the loops nested in it are those left once its headers are taken out.
// A loop with two entries is common in the final code. `short_jumps`
// turns the `JMP` in front of a nested pair of loops, which goes to the
// outer loop's test, into a branch that falls into the inner loop
// (`show_anim_line` in examples/lode_runner/wipe.c), and that
// fall-through, which no run takes, enters the outer loop at the inner
// loop's start. An entry that lies on a cycle avoiding the other entries
// starts an inner loop, so it isn't a header, which keeps the inner loop
// a loop of its own. When every entry lies on such a cycle, every entry
// is a header. Several anchors of one loop give the union of their
// loops. The loop's bytes run from the first of its instructions in the
// function to the last, so code that a pass shares with another place in
// the function, such as `cross_jump`'s, stays inside, and so does code
// of the function that the loop's instructions lie around.
//
// A pass that moves code into another function, `outline_runs` and
// `shared_tails`, leaves the instructions from the first to the last of
// a `keep` loop where they are (`inside`). A pass that drops or renames
// every anchor of a loop makes `check_anchors` throw, which is how a
// new such pass shows up.
#include "passes/keep_loops.h"

#include <algorithm>
#include <unordered_map>
#include <utility>

#include "c99_to_tac.h"
#include "errors.h"

namespace c6502::passes::keep_loops {

namespace {

using ::c6502::asdl::as;

bool is_digit(char c) { return c >= '0' && c <= '9'; }

// The instructions `node_of` tells apart, in each of the two IRs.
struct AsmIr {
  using Label = asm_ast::Label;
  using Jump = asm_ast::Jump;
  using Branch = asm_ast::Branch;
  using JumpTable = asm_ast::JumpTable;
  using Return = asm_ast::Return;
};
struct Asm2Ir {
  using Label = asm2_ast::Label;
  using Jump = asm2_ast::Jump;
  using Branch = asm2_ast::Branch;
  using JumpTable = asm2_ast::JumpTable;
  using Return = asm2_ast::Return;
};

template <typename Ir, typename Instr>
Node node_of(const Instr& instr) {
  Node n;
  if (const auto* label = as<typename Ir::Label>(instr)) {
    n.label = label->name;
  } else if (const auto* jump = as<typename Ir::Jump>(instr)) {
    n.targets.push_back(jump->target);
    n.falls = false;
  } else if (const auto* branch = as<typename Ir::Branch>(instr)) {
    n.targets.push_back(branch->target);
  } else if (const auto* table = as<typename Ir::JumpTable>(instr)) {
    // A target that is a function returns to `return_to`.
    n.targets = table->targets;
    if (table->return_to) n.targets.push_back(*table->return_to);
    n.falls = false;
  } else if (as<typename Ir::Return>(instr) != nullptr) {
    n.falls = false;
  }
  return n;
}

// Returns the strongly connected components of the instructions that
// `within` holds, along the edges between them, by Tarjan's method. A
// component is kept only if it has a cycle, that is, more than one
// instruction or one that branches to itself. Each component is sorted.
std::vector<std::vector<std::size_t>> cycles(const std::vector<std::vector<std::size_t>>& succs,
                                             const std::vector<bool>& within) {
  const std::size_t n = succs.size();
  constexpr std::size_t kNone = static_cast<std::size_t>(-1);
  std::vector<std::size_t> index(n, kNone);
  std::vector<std::size_t> low(n, 0);
  std::vector<bool> on(n, false);
  std::vector<std::size_t> stack;
  std::vector<std::pair<std::size_t, std::size_t>> walk;
  std::vector<std::vector<std::size_t>> out;
  std::size_t next = 0;
  const auto visit = [&](std::size_t v) {
    index[v] = low[v] = next++;
    stack.push_back(v);
    on[v] = true;
    walk.emplace_back(v, 0);
  };
  for (std::size_t root = 0; root < n; ++root) {
    if (!within[root] || index[root] != kNone) continue;
    visit(root);
    while (!walk.empty()) {
      const std::size_t v = walk.back().first;
      const std::size_t k = walk.back().second;
      if (k < succs[v].size()) {
        walk.back().second = k + 1;
        const std::size_t w = succs[v][k];
        if (!within[w]) continue;
        if (index[w] == kNone) {
          visit(w);
        } else if (on[w]) {
          low[v] = std::min(low[v], index[w]);
        }
        continue;
      }
      walk.pop_back();
      if (!walk.empty()) {
        const std::size_t u = walk.back().first;
        low[u] = std::min(low[u], low[v]);
      }
      if (low[v] != index[v]) continue;
      std::vector<std::size_t> comp;
      std::size_t w = kNone;
      while (w != v) {
        w = stack.back();
        stack.pop_back();
        on[w] = false;
        comp.push_back(w);
      }
      if (comp.size() > 1 || std::find(succs[v].begin(), succs[v].end(), v) != succs[v].end()) {
        std::sort(comp.begin(), comp.end());
        out.push_back(std::move(comp));
      }
    }
  }
  return out;
}

std::string ordinal(asdl::Int n) {
  const asdl::Int tens = n % 100;
  const asdl::Int ones = n % 10;
  const char* suffix = "th";
  if (tens < 11 || tens > 13) {
    if (ones == 1) suffix = "st";
    if (ones == 2) suffix = "nd";
    if (ones == 3) suffix = "rd";
  }
  return asdl::int_to_string(n) + suffix;
}

}  // namespace

std::optional<std::string> anchor_loop(std::string_view label) {
  static constexpr std::string_view kLoop = "loop@";
  const std::string_view mark = c99_to_tac::kKeepLoopMark;
  for (std::size_t at = label.find(mark); at != std::string_view::npos;
       at = label.find(mark, at + 1)) {
    std::size_t number = at;
    while (number > 0 && is_digit(label[number - 1])) --number;
    if (number == at || number < kLoop.size() ||
        label.substr(number - kLoop.size(), kLoop.size()) != kLoop) {
      continue;
    }
    std::size_t end = at + mark.size();
    const std::size_t digits = end;
    while (end < label.size() && is_digit(label[end])) ++end;
    if (end == digits) continue;
    const std::string_view rest = label.substr(end);
    if (rest.starts_with("_start") || rest.starts_with("_continue")) {
      return std::string(label.substr(0, end));
    }
  }
  return std::nullopt;
}

std::vector<Node> nodes(const std::vector<asm_ast::Type_instruction>& instrs) {
  std::vector<Node> out;
  out.reserve(instrs.size());
  for (const auto& instr : instrs) {
    Node n = node_of<AsmIr>(instr);
    if (asdl::isa<asm_ast::Ret>(instr)) n.falls = false;
    out.push_back(std::move(n));
  }
  return out;
}

std::vector<Node> nodes(const std::vector<asm2_ast::Type_instruction>& instrs) {
  std::vector<Node> out;
  out.reserve(instrs.size());
  for (const auto& instr : instrs) {
    out.push_back(node_of<Asm2Ir>(instr));
  }
  return out;
}

namespace {

// Returns the instructions each instruction of `nodes` can go to next,
// by index.
std::vector<std::vector<std::size_t>> successors(const std::vector<Node>& nodes) {
  const std::size_t n = nodes.size();
  std::unordered_map<std::string, std::size_t> at;
  for (std::size_t i = 0; i < n; ++i) {
    if (!nodes[i].label.empty()) at.try_emplace(nodes[i].label, i);
  }
  std::vector<std::vector<std::size_t>> succs(n);
  for (std::size_t i = 0; i < n; ++i) {
    if (nodes[i].falls && i + 1 < n) succs[i].push_back(i + 1);
    for (const std::string& t : nodes[i].targets) {
      if (const auto it = at.find(t); it != at.end()) succs[i].push_back(it->second);
    }
  }
  return succs;
}

}  // namespace

std::vector<std::vector<bool>> loops(const std::vector<Node>& nodes) {
  const std::size_t n = nodes.size();
  if (n == 0) return {};
  const std::vector<std::vector<std::size_t>> succs = successors(nodes);
  std::vector<std::vector<std::size_t>> preds(n);
  for (std::size_t i = 0; i < n; ++i) {
    for (const std::size_t s : succs[i]) preds[s].push_back(i);
  }
  std::vector<bool> reached(n, false);
  {
    std::vector<std::size_t> work = {0};
    reached[0] = true;
    while (!work.empty()) {
      const std::size_t v = work.back();
      work.pop_back();
      for (const std::size_t w : succs[v]) {
        if (!reached[w]) {
          reached[w] = true;
          work.push_back(w);
        }
      }
    }
  }
  std::vector<std::vector<bool>> loops;
  std::vector<std::vector<bool>> regions = {reached};
  while (!regions.empty()) {
    const std::vector<bool> region = std::move(regions.back());
    regions.pop_back();
    for (const std::vector<std::size_t>& comp : cycles(succs, region)) {
      std::vector<bool> body(n, false);
      for (const std::size_t v : comp) body[v] = true;
      std::vector<std::size_t> entries;
      for (const std::size_t v : comp) {
        const bool entered = v == 0 || std::any_of(preds[v].begin(), preds[v].end(),
                                                   [&](std::size_t p) { return reached[p] && !body[p]; });
        if (entered) entries.push_back(v);
      }
      std::vector<std::size_t> headers;
      if (entries.size() > 1) {
        for (const std::size_t e : entries) {
          std::vector<bool> rest = body;
          for (const std::size_t other : entries) {
            if (other != e) rest[other] = false;
          }
          const auto around = cycles(succs, rest);
          if (std::none_of(around.begin(), around.end(), [&](const std::vector<std::size_t>& c) {
                return std::binary_search(c.begin(), c.end(), e);
              })) {
            headers.push_back(e);
          }
        }
      }
      if (headers.empty()) headers = entries;
      std::vector<bool> nested = body;
      for (const std::size_t h : headers) nested[h] = false;
      loops.push_back(std::move(body));
      regions.push_back(std::move(nested));
    }
  }
  return loops;
}

std::vector<Loop> find(const std::vector<Node>& nodes) {
  const std::size_t n = nodes.size();
  std::vector<std::pair<std::string, std::size_t>> anchors;
  for (std::size_t i = 0; i < n; ++i) {
    if (nodes[i].label.empty()) continue;
    if (auto id = anchor_loop(nodes[i].label)) anchors.emplace_back(std::move(*id), i);
  }
  if (anchors.empty()) return {};
  const std::vector<std::vector<bool>> loops = keep_loops::loops(nodes);
  std::vector<std::pair<std::string, std::vector<bool>>> found;
  for (const auto& [id, a] : anchors) {
    const std::vector<bool>* best = nullptr;
    std::size_t best_size = 0;
    for (const std::vector<bool>& body : loops) {
      if (!body[a]) continue;
      const auto size = static_cast<std::size_t>(std::count(body.begin(), body.end(), true));
      if (best == nullptr || size < best_size) {
        best = &body;
        best_size = size;
      }
    }
    if (best == nullptr) continue;
    auto it = std::find_if(found.begin(), found.end(), [&](const auto& f) { return f.first == id; });
    if (it == found.end()) {
      found.emplace_back(id, *best);
    } else {
      for (std::size_t i = 0; i < n; ++i) {
        if ((*best)[i]) it->second[i] = true;
      }
    }
  }
  std::vector<Loop> out;
  for (const auto& [id, body] : found) {
    const auto first = static_cast<std::size_t>(std::find(body.begin(), body.end(), true) - body.begin());
    const auto last = static_cast<std::size_t>(
        n - 1 - static_cast<std::size_t>(std::find(body.rbegin(), body.rend(), true) - body.rbegin()));
    out.push_back(Loop{.id = id, .first = first, .last = last});
  }
  std::stable_sort(out.begin(), out.end(),
                   [](const Loop& a, const Loop& b) { return a.first < b.first; });
  return out;
}

std::vector<bool> inside(const std::vector<asm_ast::Type_instruction>& instrs) {
  std::vector<bool> out(instrs.size(), false);
  for (const Loop& loop : find(nodes(instrs))) {
    for (std::size_t i = loop.first; i <= loop.last; ++i) out[i] = true;
  }
  return out;
}

std::set<std::string> anchored(const std::vector<asm_ast::Type_instruction>& instrs) {
  std::set<std::string> out;
  for (const auto& instr : instrs) {
    if (const auto* label = as<asm_ast::Label>(instr)) {
      if (auto id = anchor_loop(label->name)) out.insert(std::move(*id));
    }
  }
  return out;
}

std::vector<std::pair<std::string, std::set<std::string>>> anchored(const asm_ast::Program& prog) {
  std::vector<std::pair<std::string, std::set<std::string>>> out;
  for (const auto& tl : prog.top_level) {
    if (const auto* fn = std::get_if<asm_ast::Function>(&tl)) {
      std::set<std::string> ids = anchored(fn->instructions);
      if (!ids.empty()) out.emplace_back(fn->name, std::move(ids));
    }
  }
  return out;
}

void check_anchors(const std::vector<std::pair<std::string, std::set<std::string>>>& before,
                   const asm_ast::Program& final, const std::string& pipeline) {
  for (const auto& tl : final.top_level) {
    const auto* fn = std::get_if<asm_ast::Function>(&tl);
    if (fn == nullptr) continue;
    for (const auto& [name, ids] : before) {
      if (name != fn->name) continue;
      const std::set<std::string> now = anchored(fn->instructions);
      for (const std::string& id : ids) {
        if (!now.contains(id)) {
          throw InternalError("a pass of " + pipeline + " dropped every label of the `keep` loop " +
                              id + " in `" + name +
                              "`, so the linker can't keep the loop in one page");
        }
      }
    }
  }
}

std::vector<KeepMeta> mark(asm2_ast::Program& prog) {
  std::vector<KeepMeta> out;
  int counter = 0;
  for (auto& tl : prog.top_level) {
    auto* fn = std::get_if<asm2_ast::Function>(&tl);
    if (fn == nullptr) continue;
    const std::vector<Loop> loops = find(nodes(fn->instructions));
    if (loops.empty()) continue;
    // The labels that go before each instruction, and after the last. A
    // loop's `_hi` label goes before the `_lo` label of a loop that
    // starts right after it.
    std::vector<std::vector<std::string>> his(fn->instructions.size() + 1);
    std::vector<std::vector<std::string>> los(fn->instructions.size() + 1);
    for (const Loop& loop : loops) {
      const std::string base = ".keep@" + std::to_string(counter);
      ++counter;
      los[loop.first].push_back(base + "_lo");
      his[loop.last + 1].push_back(base + "_hi");
      // The loop's place in its function follows the mark, and a loop
      // that `-O` inlined from another function has a prefix in front of
      // its `.loop@`.
      const std::size_t digits = loop.id.rfind(c99_to_tac::kKeepLoopMark) +
                                 c99_to_tac::kKeepLoopMark.size();
      const bool inlined = !loop.id.starts_with(".loop@");
      std::string label;
      for (std::size_t i = loop.first; i <= loop.last && label.empty(); ++i) {
        if (const auto* l = as<asm2_ast::Label>(fn->instructions[i]);
            l != nullptr && anchor_loop(l->name) == loop.id) {
          label = l->name;
        }
      }
      out.push_back(KeepMeta{.function = fn->name,
                             .lo = base + "_lo",
                             .hi = base + "_hi",
                             .nth = inlined ? 0 : asdl::Int(std::stoi(loop.id.substr(digits))),
                             .label = label});
    }
    std::vector<asm2_ast::Type_instruction> instrs;
    instrs.reserve(fn->instructions.size() + 2 * loops.size());
    for (std::size_t i = 0; i <= fn->instructions.size(); ++i) {
      for (const std::string& name : his[i]) instrs.push_back(asm2_ast::Label{.name = name});
      for (const std::string& name : los[i]) instrs.push_back(asm2_ast::Label{.name = name});
      if (i < fn->instructions.size()) instrs.push_back(std::move(fn->instructions[i]));
    }
    fn->instructions = std::move(instrs);
  }
  return out;
}

std::string describe(const KeepMeta& keep) {
  if (keep.nth == 0) {
    return "a `keep` loop that -O inlined into `" + keep.function + "` (" + keep.label +
           " in its -S text)";
  }
  return "the " + ordinal(keep.nth) + " `keep` loop of `" + keep.function + "`";
}

}  // namespace c6502::passes::keep_loops
