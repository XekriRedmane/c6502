#include "passes/tail_merge.h"

#include <algorithm>
#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "passes/asm_liveness.h"
#include "passes/long_branches.h"
#include "sim/assembler.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

constexpr long kBranchReach = 120;

using Instructions = std::vector<ir::Type_instruction>;
using LabelSet = std::unordered_set<std::string>;

bool is_control(const ir::Type_instruction& ins) {
  return isa<ir::Label, ir::Branch, ir::Jump, ir::Return, ir::Ret>(ins);
}

// The return tail that starts at each instruction: its length, which is
// 0 where no tail starts, and a hash of its instructions, which the
// copies of one tail share. A tail is the instructions up to and
// including the next `Return`, at least 2 of them, with no label,
// branch, jump, or other exit before the end. The hashes are built from
// the `Return` backwards, so finding every tail takes time linear in
// the function's length.
struct Tails {
  std::vector<std::size_t> length;
  std::vector<std::size_t> hash;

  explicit Tails(const Instructions& instrs)
      : length(instrs.size(), 0), hash(instrs.size(), 0) {
    std::optional<std::size_t> ret;
    std::size_t h = 0;
    for (std::size_t k = instrs.size(); k-- > 0;) {
      const auto& ins = instrs[k];
      const std::size_t own = std::hash<std::string>{}(asdl::dump(ins));
      if (isa<ir::Return>(ins)) {
        ret = k;
        h = own;
        continue;
      }
      if (is_control(ins)) {
        ret.reset();
        continue;
      }
      if (ret) {
        h = own ^ (h + 0x9E3779B97F4A7C15ULL + (own << 6) + (own >> 2));
        hash[k] = h;
        length[k] = *ret - k + 1;
      }
    }
  }

  std::optional<std::size_t> at(std::size_t i) const {
    if (i >= length.size() || length[i] == 0) {
      return std::nullopt;
    }
    return length[i];
  }
};

bool same_tail(const Instructions& instrs, std::size_t a, std::size_t b, std::size_t n) {
  for (std::size_t k = 0; k < n; ++k) {
    if (!(instrs[a + k] == instrs[b + k])) {
      return false;
    }
  }
  return true;
}

// The copies of each tail, by hash and length, in the order of the
// function.
class Copies {
 public:
  void add(const Tails& tails, std::size_t i) {
    by_key_[key(tails, i)].push_back(i);
  }

  // Returns the last copy of the tail at `i`, which may be `i` itself.
  std::optional<std::size_t> last(const Instructions& instrs, const Tails& tails,
                                  std::size_t i) const {
    const auto it = by_key_.find(key(tails, i));
    if (it == by_key_.end()) {
      return std::nullopt;
    }
    for (auto c = it->second.rbegin(); c != it->second.rend(); ++c) {
      if (*c == i || same_tail(instrs, *c, i, tails.length[i])) {
        return *c;
      }
    }
    return std::nullopt;
  }

  // Returns whether the tail at `i` has a copy other than `i`.
  bool other(const Instructions& instrs, const Tails& tails, std::size_t i) const {
    const auto it = by_key_.find(key(tails, i));
    if (it == by_key_.end()) {
      return false;
    }
    return std::any_of(it->second.begin(), it->second.end(), [&](std::size_t c) {
      return c != i && same_tail(instrs, c, i, tails.length[i]);
    });
  }

  bool empty() const { return by_key_.empty(); }

 private:
  static std::pair<std::size_t, std::size_t> key(const Tails& tails, std::size_t i) {
    return {tails.hash[i], tails.length[i]};
  }

  struct KeyHash {
    std::size_t operator()(const std::pair<std::size_t, std::size_t>& k) const {
      return k.first ^ (k.second * 0x9E3779B97F4A7C15ULL);
    }
  };

  std::unordered_map<std::pair<std::size_t, std::size_t>, std::vector<std::size_t>, KeyHash>
      by_key_;
};

bool in_reach(const Instructions& instrs, std::size_t b, std::size_t keep) {
  const std::size_t lo = std::min(b + 1, keep);
  const std::size_t hi = std::max(b + 1, keep);
  long dist = 0;
  try {
    for (std::size_t k = lo; k < hi; ++k) {
      if (!isa<ir::Label>(instrs[k])) {
        dist += sim::instruction_size(instrs[k]);
      }
    }
  } catch (const std::exception&) {
    return false;
  }
  return dist <= kBranchReach;
}

std::string fresh_label(long& counter, LabelSet& labels) {
  std::string name = ".tail@" + std::to_string(counter);
  while (labels.contains(name)) {
    counter += 1;
    name = ".tail@" + std::to_string(counter);
  }
  labels.insert(name);
  counter += 1;
  return name;
}

void retarget_function(ir::Function& fn, long& counter, LabelSet& labels) {
  Instructions& instrs = fn.instructions;
  const Tails tails(instrs);
  Copies copies;
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    if (tails.at(i)) {
      copies.add(tails, i);
    }
  }
  if (copies.empty()) {
    return;
  }
  const LabelMap position(instrs);
  std::map<std::size_t, std::string> insert_label;
  std::map<std::size_t, ir::Type_instruction> rewrite;
  for (std::size_t b = 0; b < instrs.size(); ++b) {
    const auto& ins = instrs[b];
    const auto* branch = as<ir::Branch>(ins);
    const auto* jump = as<ir::Jump>(ins);
    if (branch == nullptr && jump == nullptr) {
      continue;
    }
    const long at = position.find(branch ? branch->target : jump->target);
    if (at < 0) {
      continue;
    }
    std::size_t start = static_cast<std::size_t>(at);
    while (start < instrs.size() && isa<ir::Label>(instrs[start])) {
      start += 1;
    }
    if (!tails.at(start)) {
      continue;
    }
    const std::size_t keep = *copies.last(instrs, tails, start);
    if (keep == start) {
      continue;
    }
    if (branch != nullptr && !in_reach(instrs, b, keep)) {
      continue;
    }
    std::string target;
    const ir::Label* prev = keep > 0 ? as<ir::Label>(instrs[keep - 1]) : nullptr;
    if (prev != nullptr) {
      target = prev->name;
    } else if (const auto it = insert_label.find(keep); it != insert_label.end()) {
      target = it->second;
    } else {
      target = fresh_label(counter, labels);
      insert_label[keep] = target;
    }
    if (branch != nullptr) {
      rewrite[b] = ir::Branch{.cond = branch->cond, .target = target};
    } else {
      rewrite[b] = ir::Jump{.target = target};
    }
  }
  if (rewrite.empty()) {
    return;
  }
  Instructions out;
  out.reserve(instrs.size() + insert_label.size());
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    if (const auto it = insert_label.find(i); it != insert_label.end()) {
      out.push_back(ir::Label{.name = it->second});
    }
    if (auto it = rewrite.find(i); it != rewrite.end()) {
      out.push_back(std::move(it->second));
    } else {
      out.push_back(std::move(instrs[i]));
    }
  }
  instrs = std::move(out);
}

void rewrite_function(ir::Function& fn, long& counter, LabelSet& labels) {
  Instructions& instrs = fn.instructions;
  const Tails tails(instrs);
  std::vector<std::pair<std::size_t, std::size_t>> sites;
  for (std::size_t b = 0; b < instrs.size(); ++b) {
    const auto* branch = as<ir::Branch>(instrs[b]);
    if (branch == nullptr) {
      continue;
    }
    const auto n = tails.at(b + 1);
    if (!n) {
      continue;
    }
    const std::size_t after = b + 1 + *n;
    if (!(after < instrs.size() && isa<ir::Label>(instrs[after]) &&
          std::get<ir::Label>(instrs[after]).name == branch->target)) {
      continue;
    }
    sites.emplace_back(b, *n);
  }
  // A site whose tail has no copy elsewhere is dropped, which keeps its
  // instructions out of `inside`, so that a shorter tail within it can
  // still be the copy that another site's branch goes to.
  Copies every;
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    if (tails.at(i)) {
      every.add(tails, i);
    }
  }
  std::erase_if(sites, [&](const std::pair<std::size_t, std::size_t>& site) {
    return !every.other(instrs, tails, site.first + 1);
  });
  if (sites.empty()) {
    return;
  }
  std::vector<bool> inside(instrs.size(), false);
  for (const auto& [b, n] : sites) {
    for (std::size_t k = b + 2; k < b + 1 + n; ++k) {
      inside[k] = true;
    }
  }
  Copies copies;
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    if (!inside[i] && tails.at(i)) {
      copies.add(tails, i);
    }
  }
  std::map<std::size_t, std::string> insert_label;
  std::unordered_map<std::size_t, std::string> target_of;
  std::map<std::size_t, ir::Branch> rewrite;
  std::map<std::size_t, std::size_t> site_length;
  for (const auto& [b, n] : sites) {
    site_length[b] = n;
    const auto kept = copies.last(instrs, tails, b + 1);
    if (!kept) {
      continue;
    }
    const std::size_t keep = *kept;
    if (keep == b + 1) {
      continue;
    }
    if (!target_of.contains(keep)) {
      const ir::Label* prev =
          keep > 0 ? as<ir::Label>(instrs[keep - 1]) : nullptr;
      if (prev != nullptr) {
        target_of[keep] = prev->name;
      } else {
        const std::string name = fresh_label(counter, labels);
        insert_label[keep] = name;
        target_of[keep] = name;
      }
    }
    if (!in_reach(instrs, b, keep)) {
      continue;
    }
    rewrite[b] = ir::Branch{
        .cond = long_branches::invert(std::get<ir::Branch>(instrs[b]).cond),
        .target = target_of[keep]};
  }
  if (rewrite.empty()) {
    return;
  }
  std::vector<bool> skip(instrs.size(), false);
  for (const auto& [b, branch] : rewrite) {
    for (std::size_t k = b + 1; k < b + 1 + site_length[b]; ++k) {
      skip[k] = true;
    }
  }
  Instructions out;
  out.reserve(instrs.size() + insert_label.size());
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    if (const auto it = insert_label.find(i); it != insert_label.end()) {
      out.push_back(ir::Label{.name = it->second});
    }
    if (skip[i]) {
      continue;
    }
    if (auto it = rewrite.find(i); it != rewrite.end()) {
      out.push_back(std::move(it->second));
    } else {
      out.push_back(std::move(instrs[i]));
    }
  }
  instrs = std::move(out);
}

}  // namespace

asm_ast::Program apply_tail_merge(asm_ast::Program prog) {
  LabelSet labels;
  for (const auto& tl : prog.top_level) {
    if (const auto* fn = as<ir::Function>(tl)) {
      for (const auto& ins : fn->instructions) {
        if (const auto* label = as<ir::Label>(ins)) {
          labels.insert(label->name);
        }
      }
    }
  }
  long counter = 0;
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      retarget_function(*fn, counter, labels);
      rewrite_function(*fn, counter, labels);
    }
  }
  return prog;
}

}  // namespace c6502::passes
