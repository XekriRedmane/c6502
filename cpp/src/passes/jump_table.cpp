#include "passes/jump_table.h"

#include <algorithm>
#include <cstddef>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "builtin_functions.h"
#include "passes/asm_liveness.h"
#include "passes/asm_operands.h"
#include "passes/known_state.h"
#include "passes/label_numbers.h"
#include "rtlib/helpers.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

using Instructions = std::vector<ir::Type_instruction>;

constexpr std::size_t kMinCases = 4;
// The largest index of a table, since the dispatch doubles it with
// `ASL` into a byte offset in the table.
constexpr long kMaxIndex = 127;
// The largest case value of a chain, which a table takes when its
// values share enough factors of 2 to bring the index down to
// `kMaxIndex`.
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
  // Picks the shortest code among the shifts `s` for which every case
  // value is a multiple of 2^s. The table is then indexed by the value
  // shifted right by `shift`.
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
    if (hi_s > kMaxIndex) {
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
  // A case that reads A, which holds the case's value on every way into
  // it, gets an `LDA #value` after its labels, since the table enters it
  // with A holding the index. A holds the value there without a load
  // because earlier passes drop a load of it after the chain's
  // `CMP #value; BEQ`, which shows A's value.
  std::optional<KnownStateAnalysis> known;
  std::map<std::size_t, asdl::Int> loads;
  for (std::size_t k = 0; k < places.size(); ++k) {
    const std::size_t p = places[k];
    if (!(flags_dead_at(instrs, labels, p) && c_dead_at(instrs, labels, p))) {
      return std::nullopt;
    }
    if (a_dead_at(instrs, labels, p)) {
      continue;
    }
    if (k == pairs.size()) {
      return std::nullopt;
    }
    if (!known) {
      known.emplace(instrs);
    }
    const std::size_t code_at = place_of(instrs, p).code;
    if (code_at >= instrs.size() ||
        known->constant(known->before(code_at), kLocA) != std::optional<int>(static_cast<int>(pairs[k].key))) {
      return std::nullopt;
    }
    loads[code_at] = pairs[k].key;
  }
  excess += asdl::Int(2 * static_cast<long>(loads.size()));
  if (excess >= asdl::Int(kStubBytes * static_cast<long>(pairs.size()))) {
    return std::nullopt;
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
  Instructions out;
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (k == i) {
      out.insert(out.end(), code.begin(), code.end());
      k = rest - 1;
      continue;
    }
    if (const auto it = loads.find(k); it != loads.end()) {
      out.push_back(ir::Mov{.src = ir::Imm{.value = it->second}, .dst = reg_a});
    }
    out.push_back(instrs[k]);
  }
  return out;
}

bool falls_through(const ir::Type_instruction& ins) {
  return !isa<ir::Jump, ir::Return, ir::Ret, ir::JumpTable>(ins);
}

// Calls `f` with each name `ins` gives as a branch, jump, or table
// target, or in an operand.
template <typename F>
void for_each_name(const ir::Type_instruction& ins, F&& f) {
  if (const auto* jump = as<ir::Jump>(ins)) {
    f(jump->target);
  } else if (const auto* branch = as<ir::Branch>(ins)) {
    f(branch->target);
  } else if (const auto* table = as<ir::JumpTable>(ins)) {
    for (const auto& t : table_labels(*table)) {
      f(t);
    }
  }
  for_each_operand<true>(ins, [&](const ir::Type_operand& op) {
    std::visit(
        [&](const auto& o) {
          if constexpr (requires { o.name; }) {
            f(o.name);
          }
        },
        op);
  });
}

// Counts how many instructions other than the one at `skip` name each
// label, as a branch, jump, or table target, or in an operand.
std::map<std::string, int> references(const Instructions& instrs, std::size_t skip) {
  std::map<std::string, int> out;
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (k != skip) {
      for_each_name(instrs[k], [&](const std::string& name) { out[name] += 1; });
    }
  }
  return out;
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
  // with inline arguments stays one too, since the callee finds them
  // through the return address of the `JSR`.
  const auto* call = as<ir::Call>(instrs[p.code]);
  if (call == nullptr || !call->reg_args.empty() || call->inline_args) {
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

// The bytes that keeping the pushed address saves on each rewrite. The
// rewrites drop the `PLA; PLA` of a case, make a `JMP return_to` into
// `RTS` and a `JSR f; JMP return_to` into `JMP f`, drop a stub left with
// only a `JMP` to a case, which the table names in its place, and put an
// `RTS` where a case falls into `return_to`, which costs a byte.
constexpr long kKeptPops = 2;
constexpr long kJumpToReturn = 2;
constexpr long kCallToJump = 3;
constexpr long kStubJump = 3;
constexpr long kFallInReturn = -1;
// In a function whose returns set N and Z from A (nz_return.h),
// `apply_nz_returns` may put a `TAX` before a new `RTS`, and may make a
// new `JMP f` into `JSR f; TAX; RTS` again. The saving counts each of
// them as if it does.
constexpr long kPromisedTax = 1;
constexpr long kPromisedCall = 2;

bool pops_a(const ir::Type_instruction& ins) {
  const auto* pop = as<ir::Pop>(ins);
  return pop != nullptr && is_a(pop->dst);
}

// Returns the call at `k` when a `JMP` to its function can take its
// place at the end of a case that keeps the pushed address, so that the
// function returns to `return_to`. A callee that finds an inline string
// through its return address, or reads its caller's return address, is
// left to its `JSR`.
const ir::Call* tail_call_at(const Instructions& instrs, std::size_t k) {
  const auto* call = as<ir::Call>(instrs[k]);
  return call != nullptr && !call->inline_args && !rtlib::reads_return_address(call->name) &&
                 !builtin_functions::is_status_builtin(call->name)
             ? call
             : nullptr;
}

// The code that a case runs with the pushed address still on the
// stack, from its first instruction up to where it goes on at the
// table's `return_to`.
struct KeptCase {
  std::set<std::size_t> runs;
  // The `JMP`s to `return_to`.
  std::set<std::size_t> exits;
  // The first label of `return_to` when the case falls into it.
  std::set<std::size_t> fall_ins;
};

// Walks the code from `start`, and returns that code when every path
// through it goes on at `resume`, through a `JMP` that names `resume`
// or by falling into its labels, and no path touches the stack, returns
// from the function, branches to `resume`, or jumps to another
// function. A call on the way pulls what its `JSR` pushed, so it leaves
// the pushed address where `RTS` finds it, apart from a call of a helper
// that reads its caller's return address, which would find `resume`'s.
std::optional<KeptCase> kept_case(const Instructions& instrs, const LabelMap& labels,
                                  std::size_t start, const std::string& resume,
                                  const std::optional<Place>& resume_place) {
  const auto at_resume = [&](std::size_t k) {
    return resume_place && resume_place->first_label <= k && k < resume_place->code;
  };
  KeptCase out;
  std::vector<std::size_t> stack;
  const auto next = [&](std::size_t k) {
    if (at_resume(k)) {
      out.fall_ins.insert(k);
    } else {
      stack.push_back(k);
    }
  };
  next(start);
  while (!stack.empty()) {
    const std::size_t k = stack.back();
    stack.pop_back();
    if (k >= instrs.size()) {
      return std::nullopt;
    }
    if (!out.runs.insert(k).second) {
      continue;
    }
    const auto& ins = instrs[k];
    if (const auto* jump = as<ir::Jump>(ins)) {
      const long at = labels.find(jump->target);
      const bool to_resume =
          at >= 0 ? at_resume(static_cast<std::size_t>(at)) : jump->target == resume;
      if (to_resume && jump->reg_args.empty()) {
        out.exits.insert(k);
      } else if (at >= 0 && !to_resume) {
        stack.push_back(static_cast<std::size_t>(at));
      } else {
        return std::nullopt;
      }
    } else if (const auto* branch = as<ir::Branch>(ins)) {
      const long at = labels.find(branch->target);
      if (at < 0 || at_resume(static_cast<std::size_t>(at))) {
        return std::nullopt;
      }
      stack.push_back(static_cast<std::size_t>(at));
      next(k + 1);
    } else if (isa<ir::Ret, ir::Return, ir::JumpTable, ir::Push, ir::Pop, ir::StackPointerToX,
                   ir::FunctionPrologue, ir::AllocateStack, ir::Phi>(ins)) {
      return std::nullopt;
    } else if (const auto* call = as<ir::Call>(ins);
               call != nullptr && (rtlib::reads_return_address(call->name) ||
                                   builtin_functions::status_stack_change(call->name) != 0)) {
      // A `PLP` here would pull a byte of the pushed address, and a
      // `PHP` would bury it.
      return std::nullopt;
    } else {
      next(k + 1);
    }
  }
  return out;
}

struct KeptTable {
  Instructions instrs;
  long saving = 0;
};

// Lets each case of the table at `t` that only the table enters, and
// that starts with the `PLA; PLA` of the pushed address, keep the
// address instead, when `kept_case` accepts its code and only cases that
// keep the address enter that code. Such a case loses its `PLA`s and
// goes on at `return_to` through `RTS`, or through `JMP f` in place of a
// last `JSR f`, since `f` then returns there. In a `promised` function,
// `apply_nz_returns` may put a `TAX` before each new `RTS`, so a case
// keeps the address only when X and the flags are dead at `return_to`.
// Returns the rewritten instructions and the bytes they save, or none
// when no case keeps the address or the rewrite saves no byte.
std::optional<KeptTable> keep_pushed_address(const Instructions& instrs, std::size_t t,
                                             bool promised) {
  const auto& table = std::get<ir::JumpTable>(instrs[t]);
  if (!table.return_to) {
    return std::nullopt;
  }
  const LabelMap labels(instrs);
  const auto refs = references(instrs, t);
  std::optional<Place> resume_place;
  if (const long at = labels.find(*table.return_to); at >= 0) {
    resume_place = place_of(instrs, static_cast<std::size_t>(at));
    if (promised && !(x_dead_at(instrs, labels, resume_place->code) &&
                      all_flags_dead_at(instrs, labels, resume_place->code))) {
      return std::nullopt;
    }
  }
  std::vector<Place> places;
  std::vector<KeptCase> cases;
  std::set<std::size_t> codes;
  for (const auto& target : table.targets) {
    const long at = labels.find(target);
    if (at < 0) {
      continue;
    }
    const Place p = place_of(instrs, static_cast<std::size_t>(at));
    if (!codes.insert(p.code).second || !entered_only_from_table(instrs, p, refs) ||
        p.code + 1 >= instrs.size() || !pops_a(instrs[p.code]) || !pops_a(instrs[p.code + 1])) {
      continue;
    }
    if (auto kc = kept_case(instrs, labels, p.code + 2, *table.return_to, resume_place)) {
      places.push_back(p);
      cases.push_back(std::move(*kc));
    }
  }
  // Drop each case whose code is named or fallen into by code outside
  // the cases that keep the address, the table included, until no case
  // is left to drop.
  std::vector<bool> keep(places.size(), true);
  std::vector<bool> kept_code(instrs.size(), false);
  for (bool dropped = true; dropped;) {
    dropped = false;
    std::fill(kept_code.begin(), kept_code.end(), false);
    for (std::size_t c = 0; c < places.size(); ++c) {
      if (keep[c]) {
        for (const std::size_t k : cases[c].runs) {
          kept_code[k] = true;
        }
      }
    }
    std::set<std::string> outside;
    for (std::size_t k = 0; k < instrs.size(); ++k) {
      if (!kept_code[k]) {
        for_each_name(instrs[k], [&](const std::string& name) { outside.insert(name); });
      }
    }
    for (std::size_t c = 0; c < places.size(); ++c) {
      if (!keep[c]) {
        continue;
      }
      for (const std::size_t k : cases[c].runs) {
        const auto* label = as<ir::Label>(instrs[k]);
        if ((label != nullptr && outside.contains(label->name)) ||
            (k != places[c].code + 2 && k > 0 && !kept_code[k - 1] &&
             falls_through(instrs[k - 1]))) {
          keep[c] = false;
          dropped = true;
          break;
        }
      }
    }
  }
  if (std::none_of(keep.begin(), keep.end(), [](bool b) { return b; })) {
    return std::nullopt;
  }
  long saving = 0;
  std::vector<bool> drop(instrs.size(), false);
  std::map<std::size_t, ir::Type_instruction> replace;
  std::set<std::size_t> exits;
  std::set<std::size_t> fall_ins;
  std::map<std::string, std::string> retarget;
  for (std::size_t c = 0; c < places.size(); ++c) {
    if (!keep[c]) {
      continue;
    }
    const Place& p = places[c];
    drop[p.code] = true;
    drop[p.code + 1] = true;
    saving += kKeptPops;
    exits.insert(cases[c].exits.begin(), cases[c].exits.end());
    fall_ins.insert(cases[c].fall_ins.begin(), cases[c].fall_ins.end());
    // A stub that only jumps to a case, such as the `.jtpop@N` of a case
    // that another case enters too, is dropped, and the table names the
    // case in the stub's place.
    const auto* jump = as<ir::Jump>(instrs[p.code + 2]);
    if (jump != nullptr && !cases[c].exits.contains(p.code + 2)) {
      for (std::size_t k = p.first_label; k < p.code; ++k) {
        retarget[as<ir::Label>(instrs[k])->name] = jump->target;
        drop[k] = true;
      }
      drop[p.code + 2] = true;
      saving += kStubJump;
    }
  }
  for (const std::size_t e : exits) {
    if (kept_code[e - 1] && !drop[e - 1]) {
      if (const ir::Call* call = tail_call_at(instrs, e - 1)) {
        replace.insert_or_assign(e - 1,
                                 ir::Jump{.target = call->name, .reg_args = call->reg_args});
        drop[e] = true;
        saving += kCallToJump - (promised ? kPromisedCall : 0);
        continue;
      }
    }
    replace.insert_or_assign(e, ir::Return{});
    saving += kJumpToReturn - (promised ? kPromisedTax : 0);
  }
  std::set<std::size_t> rts_before;
  for (const std::size_t f : fall_ins) {
    if (const ir::Call* call = tail_call_at(instrs, f - 1)) {
      replace.insert_or_assign(f - 1,
                               ir::Jump{.target = call->name, .reg_args = call->reg_args});
      saving -= promised ? kPromisedCall : 0;
    } else {
      rts_before.insert(f);
      saving += kFallInReturn - (promised ? kPromisedTax : 0);
    }
  }
  if (saving <= 0) {
    return std::nullopt;
  }
  ir::JumpTable rewritten = table;
  for (auto& target : rewritten.targets) {
    if (const auto it = retarget.find(target); it != retarget.end()) {
      target = it->second;
    }
  }
  KeptTable out{.saving = saving};
  out.instrs.reserve(instrs.size() + rts_before.size());
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (rts_before.contains(k)) {
      out.instrs.push_back(ir::Return{});
    }
    if (drop[k]) {
      continue;
    }
    if (k == t) {
      out.instrs.push_back(rewritten);
    } else if (const auto it = replace.find(k); it != replace.end()) {
      out.instrs.push_back(it->second);
    } else {
      out.instrs.push_back(instrs[k]);
    }
  }
  return out;
}

// Returns the first label of the place where the code at `p` goes on
// when it runs straight to a `JMP` or into a label, or the function
// that the `JMP` names.
std::optional<std::string> straight_exit(const Instructions& instrs, const LabelMap& labels,
                                         const Place& p) {
  for (std::size_t k = p.code; k < instrs.size(); ++k) {
    std::string name;
    if (const auto* label = as<ir::Label>(instrs[k])) {
      name = label->name;
    } else if (const auto* jump = as<ir::Jump>(instrs[k])) {
      if (!jump->reg_args.empty()) {
        return std::nullopt;
      }
      name = jump->target;
    } else if (isa<ir::Branch, ir::Return, ir::Ret, ir::JumpTable>(instrs[k])) {
      return std::nullopt;
    } else {
      continue;
    }
    const long at = labels.find(name);
    if (at < 0) {
      return name;
    }
    return as<ir::Label>(instrs[place_of(instrs, static_cast<std::size_t>(at)).first_label])->name;
  }
  return std::nullopt;
}

// The table at `t` rewritten to push one resume point.
struct Resumed {
  Instructions instrs;
  std::size_t table_at = 0;
  // The bytes saved, counting those that `keep_pushed_address` will save.
  long saving = 0;
  asdl::Int counter = 0;
};

// Points each entry of the table at `t` that named `JSR callee; JMP
// resume` at `callee`, and makes the dispatch push `resume`, so that
// the callee's `RTS` returns there. Every other case pops the pushed
// address first, with `PLA; PLA` at its start when only the table
// enters it, or through a stub of `PLA; PLA; JMP case` after the
// dispatch. `apply_jump_table_returns` later takes the pops out of the
// cases that can keep the address. Tries each resume point that a
// call-only case, or the straight run of any case, goes on at. Returns
// the rewritten instructions for the resume point that saves the most
// bytes, counting the bytes that keeping the address will save, and
// sets `saving_out` to that saving. Returns none when no resume point
// saves a byte. `promised` says whether the function's returns set N
// and Z from A, which changes what keeping the address saves. The
// callee starts with the X, Y, memory, and stack depth that the stub's
// `JSR` gave it (A and the flags are dead at every case), and returns
// to the same place in the same state.
std::optional<Instructions> resume_through_table(const Instructions& instrs, std::size_t t,
                                                 bool promised, bool keeps, asdl::Int& counter,
                                                 long& saving_out) {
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
    } else if (auto exit = straight_exit(instrs, labels, p)) {
      resumes.insert(std::move(*exit));
    }
  }
  const ir::Type_instruction pop = ir::Pop{.dst = ir::Reg{.reg = ir::A{}}};
  std::optional<Resumed> best;
  for (const auto& resume : resumes) {
    const long resume_at = labels.find(resume);
    const std::optional<std::size_t> resume_code =
        resume_at >= 0
            ? std::optional(place_of(instrs, static_cast<std::size_t>(resume_at)).code)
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
    Resumed r{.saving = saving, .counter = counter};
    std::vector<std::string> entry(places.size());
    std::vector<std::pair<std::size_t, std::size_t>> drop;
    std::set<std::size_t> pop_at;
    Instructions pop_stubs;
    for (std::size_t k = 0; k < places.size(); ++k) {
      const Place& p = places[k];
      const auto& name = as<ir::Label>(instrs[p.first_label])->name;
      if (calls[k] && calls[k]->resume == resume) {
        entry[k] = calls[k]->callee;
        if (only_table[k]) {
          drop.emplace_back(p.first_label, calls[k]->end);
        }
      } else if (only_table[k] && p.code != resume_code) {
        entry[k] = name;
        pop_at.insert(p.code);
      } else {
        entry[k] = ".jtpop@" + asdl::int_to_string(r.counter);
        r.counter += 1;
        pop_stubs.push_back(ir::Label{.name = entry[k]});
        pop_stubs.push_back(pop);
        pop_stubs.push_back(pop);
        pop_stubs.push_back(ir::Jump{.target = name});
      }
    }
    ir::JumpTable rewritten = table;
    rewritten.return_to = resume;
    for (auto& target : rewritten.targets) {
      target = entry[place_index[target]];
    }
    r.instrs.reserve(instrs.size() + pop_stubs.size() + 2 * pop_at.size());
    for (std::size_t k = 0; k < instrs.size(); ++k) {
      bool dropped = false;
      for (const auto& [from, to] : drop) {
        dropped = dropped || (from <= k && k < to);
      }
      if (dropped) {
        continue;
      }
      if (pop_at.contains(k)) {
        r.instrs.push_back(pop);
        r.instrs.push_back(pop);
      }
      if (k == t) {
        r.table_at = r.instrs.size();
        r.instrs.push_back(rewritten);
        r.instrs.insert(r.instrs.end(), pop_stubs.begin(), pop_stubs.end());
        continue;
      }
      r.instrs.push_back(instrs[k]);
    }
    if (const auto kept = keeps ? std::optional<KeptTable>{}
                                : keep_pushed_address(r.instrs, r.table_at, promised)) {
      r.saving += kept->saving;
    }
    if (r.saving > (best ? best->saving : 0)) {
      best = std::move(r);
    }
  }
  if (!best) {
    return std::nullopt;
  }
  saving_out = best->saving;
  counter = best->counter;
  return std::move(best->instrs);
}

void rewrite_function(ir::Function& fn, bool promised, bool keeps, asdl::Int& counter) {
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
    auto resumed = resume_through_table(*replaced, t, promised, keeps, counter, saving);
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

asm_ast::Program apply_jump_tables(asm_ast::Program prog, const NameSet& promised,
                                   const NameSet& keeps) {
  asdl::Int counter = next_label_number(prog, {".jtab@", ".jtdef@", ".jtpop@"});
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      rewrite_function(*fn, promised.contains(fn->name), keeps.contains(fn->name), counter);
    }
  }
  return prog;
}

asm_ast::Program apply_jump_table_returns(asm_ast::Program prog, const NameSet& promised,
                                          const NameSet& keeps) {
  for (auto& tl : prog.top_level) {
    auto* fn = as<ir::Function>(tl);
    if (fn == nullptr || keeps.contains(fn->name)) {
      continue;
    }
    for (std::size_t t = 0; t < fn->instructions.size(); ++t) {
      const auto* table = as<ir::JumpTable>(fn->instructions[t]);
      if (table == nullptr) {
        continue;
      }
      const std::string name = table->table;
      auto kept = keep_pushed_address(fn->instructions, t, promised.contains(fn->name));
      if (!kept) {
        continue;
      }
      fn->instructions = std::move(kept->instrs);
      t = 0;
      while (!(isa<ir::JumpTable>(fn->instructions[t]) &&
               std::get<ir::JumpTable>(fn->instructions[t]).table == name)) {
        t += 1;
      }
    }
  }
  return prog;
}

}  // namespace c6502::passes
