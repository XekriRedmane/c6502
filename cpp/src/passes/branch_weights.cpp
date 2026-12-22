#include "passes/branch_weights.h"

#include <algorithm>
#include <string>
#include <unordered_map>

namespace c6502::passes::branch_weights {

namespace {

constexpr int kMaxDepth = 6;

}  // namespace

std::vector<std::int64_t> weights(const std::vector<keep_loops::Node>& nodes,
                                  const std::vector<bool>& branch) {
  std::vector<std::int64_t> out(nodes.size(), 0);
  if (std::none_of(branch.begin(), branch.end(), [](bool b) { return b; })) return out;
  const std::vector<std::vector<bool>> loops = keep_loops::loops(nodes);
  if (loops.empty()) return out;
  std::unordered_map<std::string, std::size_t> at;
  for (std::size_t i = 0; i < nodes.size(); ++i) {
    if (!nodes[i].label.empty()) at.try_emplace(nodes[i].label, i);
  }
  for (std::size_t i = 0; i < nodes.size(); ++i) {
    if (!branch[i] || nodes[i].targets.size() != 1) continue;
    const auto it = at.find(nodes[i].targets[0]);
    if (it == at.end()) continue;
    const std::size_t j = it->second;
    const auto depth = std::count_if(loops.begin(), loops.end(),
                                     [&](const std::vector<bool>& body) { return body[i] && body[j]; });
    if (depth == 0) continue;
    const int shift = 3 * (static_cast<int>(std::min<std::ptrdiff_t>(depth, kMaxDepth)) - 1);
    out[i] = (std::int64_t{1} << shift) * (j <= i ? 2 : 1);
  }
  return out;
}

std::vector<BranchMeta> records(const asm2_ast::Program& prog) {
  std::vector<BranchMeta> out;
  for (const auto& tl : prog.top_level) {
    const auto* fn = std::get_if<asm2_ast::Function>(&tl);
    if (fn == nullptr) continue;
    std::vector<bool> branch;
    branch.reserve(fn->instructions.size());
    for (const auto& instr : fn->instructions) {
      branch.push_back(asdl::isa<asm2_ast::Branch>(instr));
    }
    const std::vector<std::int64_t> w = weights(keep_loops::nodes(fn->instructions), branch);
    BranchMeta record{.function = fn->name};
    for (std::size_t i = 0; i < w.size(); ++i) {
      if (!branch[i]) continue;
      if (w[i] != 0) record.weights.emplace_back(record.count, w[i]);
      ++record.count;
    }
    if (!record.weights.empty()) out.push_back(std::move(record));
  }
  return out;
}

}  // namespace c6502::passes::branch_weights
