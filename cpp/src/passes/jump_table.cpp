#include "passes/jump_table.h"

#include <algorithm>
#include <cstddef>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "passes/asm_liveness.h"
#include "passes/asm_operands.h"
#include "passes/label_numbers.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

using Instructions = std::vector<ir::Type_instruction>;

constexpr std::size_t kMinCases = 4;
// The largest index of a table, since the dispatch doubles it with
// `ASL` into a byte offset in the table.
constexpr long kMaxCaseValue = 127;
// The largest case value of a chain, which a table takes when its
// values share enough factors of 2 to bring the index down to
// `kMaxCaseValue`.
constexpr long kMaxChainValue = 255;
// The bytes of `CMP #base; BCC default`, which a table whose first
// entry isn't for 0 needs.
constexpr long kLowerBoundCheck = 4;
// `RTS` pulls the address the two `PHA`s pushed and adds one.
constexpr long kDispatch = 11;
// The bytes of `LSR A; BCS default`, which halve a value whose case
// values are all even and send an odd one to the default.
constexpr long kHalve = 3;

bool is_a(const ir::Type_operand& op) {
  const auto* reg = as<ir::Reg>(op);
  return reg != nullptr && isa<ir::A>(reg->reg);
}

bool loads_a(const ir::Type_instruction& ins) {
  const auto* mov = as<ir::Mov>(ins);
  return mov != nullptr && is_a(mov->dst) && !isa<ir::Reg>(mov->src);
}

// `ORA #$00` sets Z from A and leaves A as it was.
bool tests_a(const ir::Type_instruction& ins) {
  const auto* ora = as<ir::Or>(ins);
  return ora != nullptr && is_a(ora->dst) &&
         ora->src == ir::Type_operand{ir::Imm{.value = 0}};
}

struct Case {
  asdl::Int key;
  std::string target;
};

std::vector<Case> chain_at(const Instructions& instrs, std::size_t i,
                           std::size_t& length) {
  const std::size_t start = i;
  std::vector<Case> pairs;
  if (0 < i && i < instrs.size()) {
    const auto* br = as<ir::Branch>(instrs[i]);
    if (br != nullptr && isa<ir::EQ>(br->cond) &&
        (loads_a(instrs[i - 1]) || tests_a(instrs[i - 1]))) {
      pairs.push_back(Case{.key = 0, .target = br->target});
      i += 1;
    }
  }
  while (i + 1 < instrs.size()) {
    const auto* cmp = as<ir::Compare>(instrs[i]);
    const auto* br = as<ir::Branch>(instrs[i + 1]);
    const ir::Imm* imm = cmp != nullptr ? as<ir::Imm>(cmp->right) : nullptr;
    if (!(cmp != nullptr && is_a(cmp->left) && imm != nullptr &&
          0 <= imm->value && imm->value <= kMaxChainValue && br != nullptr &&
          isa<ir::EQ>(br->cond))) {
      break;
    }
    pairs.push_back(Case{.key = imm->value, .target = br->target});
    i += 2;
  }
  length = i - start;
  return pairs;
}

// The bytes a case's `JSR f; JMP end` takes, which is the most that
// pointing its entry at `f` saves.
constexpr long kStubBytes = 6;

// Returns the instructions with the chain from `i` to `end` replaced by
// a table, when the table is shorter than the chain, or longer by less
// than `kStubBytes` for each case, which `resume_through_table` may make
// up for. Sets `excess` to the table's bytes less the chain's.
std::optional<Instructions> table_for(const Instructions& instrs, std::size_t i,
                                      std::size_t end,
                                      const std::vector<Case>& pairs,
                                      asdl::Int& counter, asdl::Int& excess) {
  std::set<asdl::Int> distinct;
  for (const auto& c : pairs) {
    distinct.insert(c.key);
  }
  if (distinct.size() != pairs.size()) {
    return std::nullopt;
  }
  const LabelMap labels(instrs);
  const ir::Jump* after =
      end < instrs.size() ? as<ir::Jump>(instrs[end]) : nullptr;
  const bool jump_default =
      after != nullptr && labels.contains(after->target) && after->reg_args.empty();
  std::optional<std::string> default_label;
  std::size_t default_at = 0;
  std::size_t rest = 0;
  if (jump_default) {
    default_label = after->target;
    default_at = static_cast<std::size_t>(labels.find(after->target));
    rest = end + 1;
  } else {
    default_at = end;
    rest = end;
  }
  const asdl::Int hi = *distinct.rbegin();
  // The table is indexed by the value shifted right by `shift`, when
  // every case value is a multiple of 2 to that power, and each halving
  // takes an `LSR A; BCS default` in front of the dispatch.
  std::optional<long> table_bytes;
  int shift = 0;
  long base = 0;
  const auto lo = static_cast<long>(*distinct.begin());
  for (int s = 0;; ++s) {
    if (!std::all_of(distinct.begin(), distinct.end(), [&](const asdl::Int& k) {
          return (static_cast<long>(k) & ((1L << s) - 1)) == 0;
        })) {
      break;
    }
    const long hi_s = static_cast<long>(hi) >> s;
    if (hi_s > kMaxCaseValue) {
      continue;
    }
    const long lo_s = lo >> s;
    const long base_s = 2 * lo_s <= kLowerBoundCheck ? 0 : lo_s;
    const long bytes = (base_s != 0 ? kLowerBoundCheck : 0) + 4 + kDispatch +
                       2 * (hi_s - base_s + 1) + kHalve * s;
    if (!table_bytes || bytes < *table_bytes) {
      table_bytes = bytes;
      shift = s;
      base = base_s;
    }
  }
  if (!table_bytes) {
    return std::nullopt;
  }
  const asdl::Int chain_bytes =
      2 * static_cast<long>(end - i) + (jump_default ? 3 : 0);
  excess = asdl::Int(*table_bytes) - chain_bytes;
  if (excess >= asdl::Int(kStubBytes * static_cast<long>(pairs.size()))) {
    return std::nullopt;
  }
  std::vector<std::size_t> places;
  for (const auto& c : pairs) {
    const long at = labels.find(c.target);
    if (at < 0) {
      return std::nullopt;
    }
    places.push_back(static_cast<std::size_t>(at));
  }
  places.push_back(default_at);
  for (const std::size_t p : places) {
    if (!(a_dead_at(instrs, labels, p) && flags_dead_at(instrs, labels, p) &&
          c_dead_at(instrs, labels, p))) {
      return std::nullopt;
    }
  }
  std::string index;
  if (std::all_of(places.begin(), places.end(), [&](std::size_t p) {
        return y_dead_at(instrs, labels, p);
      })) {
    index = "Y";
  } else if (std::all_of(places.begin(), places.end(), [&](std::size_t p) {
               return x_dead_at(instrs, labels, p);
             })) {
    index = "X";
  } else {
    return std::nullopt;
  }
  std::optional<ir::Label> new_label;
  if (!default_label) {
    default_label = ".jtdef@" + asdl::int_to_string(counter);
    counter += 1;
    new_label = ir::Label{.name = *default_label};
  }
  const std::string table = ".jtab@" + asdl::int_to_string(counter);
  counter += 1;
  std::vector<std::string> targets;
  for (long v = base; v <= (static_cast<long>(hi) >> shift); v += 1) {
    std::string target = *default_label;
    for (const auto& c : pairs) {
      if (c.key == asdl::Int(v << shift)) {
        target = c.target;
        break;
      }
    }
    targets.push_back(std::move(target));
  }
  Instructions code;
  const ir::Type_operand reg_a = ir::Reg{.reg = ir::A{}};
  if (base != 0) {
    code.push_back(ir::Compare{.left = reg_a, .right = ir::Imm{.value = base << shift}});
    code.push_back(ir::Branch{.cond = ir::CC{}, .target = *default_label});
  }
  code.push_back(ir::Compare{.left = reg_a, .right = ir::Imm{.value = hi + 1}});
  code.push_back(ir::Branch{.cond = ir::CS{}, .target = *default_label});
  for (int s = 0; s < shift; ++s) {
    code.push_back(ir::LogicalShiftRight{.dst = reg_a});
    code.push_back(ir::Branch{.cond = ir::CS{}, .target = *default_label});
  }
  code.push_back(ir::JumpTable{
      .table = table, .index = index, .base = base, .targets = targets});
  if (new_label) {
    code.push_back(*new_label);
  }
  bool has_zero = false;
  for (const auto& c : pairs) {
    has_zero = has_zero || c.key == 0;
  }
  if (i > 0 && has_zero && tests_a(instrs[i - 1])) {
    i -= 1;
  }
  Instructions out(instrs.begin(), instrs.begin() + static_cast<long>(i));
  out.insert(out.end(), code.begin(), code.end());
  out.insert(out.end(), instrs.begin() + static_cast<long>(rest), instrs.end());
  return out;
}

bool falls_through(const ir::Type_instruction& ins) {
  return !isa<ir::Jump, ir::Return, ir::Ret, ir::JumpTable>(ins);
}

// Counts how many instructions other than the one at `skip` name each
// label, as a branch, jump, or table target, or in an operand.
std::map<std::string, int> references(const Instructions& instrs, std::size_t skip) {
  std::map<std::string, int> out;
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (k == skip) {
      continue;
    }
    const auto& ins = instrs[k];
    if (const auto* jump = as<ir::Jump>(ins)) {
      out[jump->target] += 1;
    } else if (const auto* branch = as<ir::Branch>(ins)) {
      out[branch->target] += 1;
    } else if (const auto* table = as<ir::JumpTable>(ins)) {
      for (const auto& t : table_labels(*table)) {
        out[t] += 1;
      }
    }
    for_each_operand<true>(ins, [&](const ir::Type_operand& op) {
      std::visit(
          [&](const auto& o) {
            if constexpr (requires { o.name; }) {
              out[o.name] += 1;
            }
          },
          op);
    });
  }
  return out;
}

// Where a table's target begins, given as the first of the labels in
// front of it and the first instruction after those labels.
struct Place {
  std::size_t first_label = 0;
  std::size_t code = 0;
};

Place place_of(const Instructions& instrs, std::size_t at) {
  Place p{.first_label = at, .code = at};
  while (p.first_label > 0 && isa<ir::Label>(instrs[p.first_label - 1])) {
    p.first_label -= 1;
  }
  while (p.code < instrs.size() && isa<ir::Label>(instrs[p.code])) {
    p.code += 1;
  }
  return p;
}

// Returns whether only the table names the labels at `p` and no
// instruction falls into them, so that code put after them runs only
// from the table.
bool entered_only_from_table(const Instructions& instrs, const Place& p,
                             const std::map<std::string, int>& refs) {
  if (p.first_label == 0 || falls_through(instrs[p.first_label - 1])) {
    return false;
  }
  for (std::size_t k = p.first_label; k < p.code; ++k) {
    const auto it = refs.find(as<ir::Label>(instrs[k])->name);
    if (it != refs.end() && it->second > 0) {
      return false;
    }
  }
  return true;
}

// A case that does nothing but call `callee` and then go on at
// `resume`: `JSR callee; JMP resume`, or a `JSR` followed by the label
// `resume` it falls into.
struct CallCase {
  std::string callee;
  std::string resume;
  // One past the stub's last instruction, which is the `JMP`, or the
  // `JSR` when it falls into `resume`.
  std::size_t end = 0;
  // The stub's bytes, which go when only the table enters it.
  long bytes = 0;
};

std::optional<CallCase> call_case(const Instructions& instrs, const Place& p) {
  if (p.code + 1 >= instrs.size()) {
    return std::nullopt;
  }
  // A call that takes a register argument stays a stub, and so does a
  // jump that passes one, since the register walks at the dispatch
  // would see neither read once the table names the function. A call
  // with an inline string stays one too, since the callee finds the
  // string through the return address of the `JSR`.
  const auto* call = as<ir::Call>(instrs[p.code]);
  if (call == nullptr || !call->reg_args.empty() || call->inline_string) {
    return std::nullopt;
  }
  if (const auto* jump = as<ir::Jump>(instrs[p.code + 1]); jump != nullptr && jump->reg_args.empty()) {
    return CallCase{
        .callee = call->name, .resume = jump->target, .end = p.code + 2, .bytes = 6};
  }
  if (const auto* label = as<ir::Label>(instrs[p.code + 1])) {
    return CallCase{
        .callee = call->name, .resume = label->name, .end = p.code + 1, .bytes = 3};
  }
  return std::nullopt;
}

// The bytes of the push of `return_to` in the dispatch.
constexpr long kPush = 6;
// `PLA; PLA` at the start of a case only the table enters.
constexpr long kPopInPlace = 2;
// `PLA; PLA; JMP case` for a case that other code enters too.
constexpr long kPopStub = 5;
// The `JMP f` of a case that only jumps to a function.
constexpr long kTailCallStub = 3;

// Points each entry of the table at `t` that named `JSR callee; JMP
// resume` at `callee`, and makes the dispatch push `resume`, so that
// the callee's `RTS` returns there. Every other case pops the pushed
// address first, with `PLA; PLA` at its start when only the table
// enters it, or through a stub of `PLA; PLA; JMP case` after the
// dispatch. Returns the rewritten instructions, and sets `saving_out`
// to the bytes they save, only when the stubs removed outweigh the
// push and the pops. The callee starts with the X, Y, memory, and
// stack depth that the stub's `JSR` gave it (A and the flags are dead
// at every case), and returns to the same place in the same state.
std::optional<Instructions> resume_through_table(const Instructions& instrs, std::size_t t,
                                                 asdl::Int& counter, long& saving_out) {
  const auto& table = std::get<ir::JumpTable>(instrs[t]);
  const LabelMap labels(instrs);
  const auto refs = references(instrs, t);
  // The place of each distinct target, in table order.
  std::vector<Place> places;
  std::map<std::string, std::size_t> place_index;
  for (const auto& target : table.targets) {
    const long at = labels.find(target);
    if (at < 0) {
      return std::nullopt;
    }
    const Place p = place_of(instrs, static_cast<std::size_t>(at));
    std::size_t k = 0;
    while (k < places.size() && places[k].code != p.code) {
      k += 1;
    }
    if (k == places.size()) {
      places.push_back(p);
    }
    place_index[target] = k;
  }
  std::vector<std::optional<CallCase>> calls;
  std::vector<bool> only_table;
  std::set<std::string> resumes;
  for (const auto& p : places) {
    calls.push_back(call_case(instrs, p));
    only_table.push_back(entered_only_from_table(instrs, p, refs));
    if (auto& call = calls.back()) {
      // A `JMP .brk` and a `JSR` that falls into `.case@8: .brk:` go on
      // at one place under two names, so each is named by the first
      // label there.
      if (const long at = labels.find(call->resume); at >= 0) {
        const Place resume = place_of(instrs, static_cast<std::size_t>(at));
        call->resume = as<ir::Label>(instrs[resume.first_label])->name;
      }
      resumes.insert(call->resume);
    }
  }
  // The resume point that saves the most, and what it saves.
  std::optional<std::string> best;
  long best_saving = 0;
  for (const auto& resume : resumes) {
    const long at = labels.find(resume);
    const std::optional<std::size_t> resume_code =
        at >= 0 ? std::optional(place_of(instrs, static_cast<std::size_t>(at)).code)
                : std::nullopt;
    long saving = -kPush;
    for (std::size_t k = 0; k < places.size(); ++k) {
      if (calls[k] && calls[k]->resume == resume) {
        saving += only_table[k] ? calls[k]->bytes : 0;
        continue;
      }
      if (only_table[k] && places[k].code != resume_code) {
        saving -= kPopInPlace;
      } else {
        saving -= kPopStub;
      }
      // Short jumps would point the entry of a case that only jumps
      // to a function at the function and drop the case's `JMP`, which
      // the pops rule out.
      const auto* jump =
          places[k].code < instrs.size() ? as<ir::Jump>(instrs[places[k].code]) : nullptr;
      if (jump != nullptr && labels.find(jump->target) < 0) {
        saving -= kTailCallStub;
      }
    }
    if (saving > best_saving) {
      best = resume;
      best_saving = saving;
    }
  }
  if (!best) {
    return std::nullopt;
  }
  saving_out = best_saving;
  const long resume_at = labels.find(*best);
  const std::optional<std::size_t> resume_code =
      resume_at >= 0 ? std::optional(place_of(instrs, static_cast<std::size_t>(resume_at)).code)
                     : std::nullopt;
  const ir::Type_instruction pop = ir::Pop{.dst = ir::Reg{.reg = ir::A{}}};
  std::vector<std::string> entry(places.size());
  std::vector<std::pair<std::size_t, std::size_t>> drop;
  std::set<std::size_t> pop_at;
  Instructions pop_stubs;
  for (std::size_t k = 0; k < places.size(); ++k) {
    const Place& p = places[k];
    const auto& name = as<ir::Label>(instrs[p.first_label])->name;
    if (calls[k] && calls[k]->resume == *best) {
      entry[k] = calls[k]->callee;
      if (only_table[k]) {
        drop.emplace_back(p.first_label, calls[k]->end);
      }
    } else if (only_table[k] && p.code != resume_code) {
      entry[k] = name;
      pop_at.insert(p.code);
    } else {
      entry[k] = ".jtpop@" + asdl::int_to_string(counter);
      counter += 1;
      pop_stubs.push_back(ir::Label{.name = entry[k]});
      pop_stubs.push_back(pop);
      pop_stubs.push_back(pop);
      pop_stubs.push_back(ir::Jump{.target = name});
    }
  }
  ir::JumpTable rewritten = table;
  rewritten.return_to = *best;
  for (auto& target : rewritten.targets) {
    target = entry[place_index[target]];
  }
  Instructions out;
  out.reserve(instrs.size() + pop_stubs.size() + 2 * pop_at.size());
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    bool dropped = false;
    for (const auto& [from, to] : drop) {
      dropped = dropped || (from <= k && k < to);
    }
    if (dropped) {
      continue;
    }
    if (pop_at.contains(k)) {
      out.push_back(pop);
      out.push_back(pop);
    }
    if (k == t) {
      out.push_back(rewritten);
      out.insert(out.end(), pop_stubs.begin(), pop_stubs.end());
      continue;
    }
    out.push_back(instrs[k]);
  }
  return out;
}

void rewrite_function(ir::Function& fn, asdl::Int& counter) {
  Instructions instrs = fn.instructions;
  bool changed = false;
  std::size_t i = 0;
  while (i < instrs.size()) {
    std::size_t length = 0;
    const auto pairs = chain_at(instrs, i, length);
    if (pairs.size() < kMinCases) {
      i += 1;
      continue;
    }
    const asdl::Int counter_before = counter;
    asdl::Int excess = 0;
    auto replaced = table_for(instrs, i, i + length, pairs, counter, excess);
    if (!replaced) {
      i += length;
      continue;
    }
    // The table starts where the chain did, or one earlier when the
    // `ORA #$00` before the chain went.
    std::size_t t = i > 0 ? i - 1 : 0;
    while (!isa<ir::JumpTable>((*replaced)[t])) {
      t += 1;
    }
    long saving = 0;
    auto resumed = resume_through_table(*replaced, t, counter, saving);
    if (excess >= 0 && !(resumed && asdl::Int(saving) > excess)) {
      counter = counter_before;
      i += length;
      continue;
    }
    instrs = resumed ? std::move(*resumed) : std::move(*replaced);
    changed = true;
    i += 1;
  }
  if (changed) {
    fn.instructions = std::move(instrs);
  }
}

}  // namespace

asm_ast::Program apply_jump_tables(asm_ast::Program prog) {
  asdl::Int counter = next_label_number(prog, {".jtab@", ".jtdef@", ".jtpop@"});
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      rewrite_function(*fn, counter);
    }
  }
  return prog;
}

}  // namespace c6502::passes
