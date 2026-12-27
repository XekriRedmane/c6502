#include "passes/optimization/inline_functions.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "builtin_functions.h"
#include "c99_to_tac.h"
#include "errors.h"
#include "passes/abi_selection.h"
#include "passes/inline_string.h"
#include "passes/keep_loops.h"
#include "passes/optimization/cfg.h"
#include "passes/optimization/optimizer.h"
#include "passes/optimization/var_visit.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using Instrs = std::vector<ir::Type_instruction>;

constexpr int kBytesPerCost = 3;
constexpr int kCallBytes = 3;
constexpr int kArgumentByteCost = 2;
constexpr int kResultByteCost = 4;
constexpr int kEarlyReturnBytes = 4;

// Everywhere but in a loop, a call is inlined only when that makes the
// code no larger. In a loop, the 12 cycles of the `JSR` and `RTS` of a
// call of a very small function are a large share of its time, and
// they're spent on every pass, so there `-O` spends a few bytes to
// inline it. A function is very small when its body, optimized, costs at
// most `kTinyBodyCost` in the units of `inline_cost`. The other three
// limits are in the model's bytes, `kBytesPerCost` to a unit. A copy in
// a loop may make the code up to `kLoopSiteBytes` larger than the call
// it replaces, and such copies add at most `kLoopCallerBytes` to a
// caller and `kLoopUnitBytes` to a unit.
//
// The first two limits just admit a function that reads a 2-byte address
// from two byte tables, as a drawing loop does for each row of the
// screen. That function costs 10, and a copy of it adds 17 bytes. The
// budgets hold two such copies in a caller and five in a unit.
constexpr int kTinyBodyCost = 10;
constexpr int kLoopSiteBytes = 18;
constexpr int kLoopCallerBytes = 48;
constexpr int kLoopUnitBytes = 96;

struct Shape {
  int width = 0;
  bool floating = false;
  bool operator==(const Shape&) const = default;
};

// What a call's argument is known to be, which is a constant or the
// address of the object that `address_of` names.
struct Known {
  std::optional<ir::Type_const> constant;
  std::optional<std::string> address_of;
  bool operator==(const Known&) const = default;
};

const c99::Type_data_type& unqualified(const c99::Type_data_type& type) {
  const c99::Type_data_type* t = &type;
  while (true) {
    if (const auto* c = std::get_if<c99::Const>(t)) {
      t = &*c->referenced_type;
    } else if (const auto* v = std::get_if<c99::Volatile>(t)) {
      t = &*v->referenced_type;
    } else {
      return *t;
    }
  }
}

bool is_scalar(const c99::Type_data_type& type) {
  using K = c99::Kind_data_type;
  switch (c99::kind(unqualified(type))) {
    case K::Char:
    case K::SChar:
    case K::UChar:
    case K::Bool:
    case K::Int:
    case K::UInt:
    case K::Long:
    case K::ULong:
    case K::LongLong:
    case K::ULongLong:
    case K::BitInt:
    case K::Float:
    case K::Double:
    case K::Pointer:
      return true;
    default:
      return false;
  }
}

std::optional<Shape> shape_of(const c99::Type_data_type& type) {
  const c99::Type_data_type& t = unqualified(type);
  if (!is_scalar(t)) {
    return std::nullopt;
  }
  return Shape{.width = c99_to_tac::byte_width_of(t),
               .floating = std::holds_alternative<c99::Float>(t) ||
                           std::holds_alternative<c99::Double>(t)};
}

Shape const_shape(const ir::Type_const& c) {
  using K = ir::Kind_const;
  switch (ir::kind(c)) {
    case K::ConstChar:
    case K::ConstUChar:
      return {1, false};
    case K::ConstInt:
    case K::ConstUInt:
      return {2, false};
    case K::ConstInt24:
    case K::ConstUInt24:
      return {3, false};
    case K::ConstLong:
    case K::ConstULong:
      return {4, false};
    case K::ConstInt40:
    case K::ConstUInt40:
      return {5, false};
    case K::ConstInt48:
    case K::ConstUInt48:
      return {6, false};
    case K::ConstInt56:
    case K::ConstUInt56:
      return {7, false};
    case K::ConstLongLong:
    case K::ConstULongLong:
      return {8, false};
    case K::ConstFloat:
      return {4, true};
    case K::ConstDouble:
      return {8, true};
  }
  throw InternalError("inline_functions: a constant of no known width");
}

std::optional<Shape> val_shape(const ir::Type_val& v, const SymbolTable& symbols) {
  if (const auto* c = std::get_if<ir::Constant>(&v)) {
    return const_shape(c->const_);
  }
  const Symbol* sym = symbols.find(std::get<ir::Var>(v).name);
  return sym == nullptr ? std::nullopt : shape_of(sym->type);
}

std::vector<std::string> calls_of(const ir::Function& fn) {
  std::vector<std::string> out;
  for (const auto& ins : fn.instructions) {
    if (const auto* call = std::get_if<ir::FunctionCall>(&ins)) {
      out.push_back(call->name);
    }
  }
  return out;
}

bool is_digit(char c) { return c >= '0' && c <= '9'; }

std::optional<std::pair<long long, std::string_view>> at_name(std::string_view name) {
  if (name.size() < 3 || name[0] != '@') {
    return std::nullopt;
  }
  std::size_t k = 1;
  while (k < name.size() && is_digit(name[k])) {
    ++k;
  }
  if (k == 1 || k >= name.size() || name[k] != '.') {
    return std::nullopt;
  }
  return std::make_pair(std::stoll(std::string(name.substr(1, k - 1))), name.substr(k + 1));
}

std::optional<long long> temp_name(std::string_view name) {
  if (name.size() < 2 || name[0] != '%') {
    return std::nullopt;
  }
  for (std::size_t k = 1; k < name.size(); ++k) {
    if (!is_digit(name[k])) {
      return std::nullopt;
    }
  }
  return std::stoll(std::string(name.substr(1)));
}

bool returns_result(const ir::FunctionCall& call, const ir::Type_instruction* nxt) {
  const auto* ret = nxt == nullptr ? nullptr : std::get_if<ir::Ret>(nxt);
  if (ret == nullptr) {
    return false;
  }
  if (!ret->val) {
    return true;
  }
  const auto* v = std::get_if<ir::Var>(&*ret->val);
  const auto* d = call.dst ? std::get_if<ir::Var>(&*call.dst) : nullptr;
  return d != nullptr && v != nullptr && d->name == v->name;
}

const std::string* named_object(const ir::Type_instruction& ins) {
  if (const auto* l = std::get_if<ir::IndexedLoad>(&ins)) {
    return &l->name;
  }
  if (const auto* s = std::get_if<ir::IndexedSymbolStore>(&ins)) {
    return &s->name;
  }
  return nullptr;
}

using Renames = std::map<std::string, std::string, std::less<>>;

const std::string& renamed(const Renames& names, const std::string& name) {
  const auto it = names.find(name);
  return it == names.end() ? name : it->second;
}

ir::Type_instruction rename(const ir::Type_instruction& ins, const Renames& locals,
                            const Renames& labels) {
  ir::Type_instruction out = ins;
  for (const ir::Type_val* v : vals_in(out)) {
    if (const auto* var = std::get_if<ir::Var>(v)) {
      auto* mutable_var = const_cast<ir::Var*>(var);
      mutable_var->name = renamed(locals, mutable_var->name);
    }
  }
  using K = ir::Kind_instruction;
  switch (ir::kind(out)) {
    case K::Label: {
      auto& x = std::get<ir::Label>(out);
      x.name = renamed(labels, x.name);
      break;
    }
    case K::Jump: {
      auto& x = std::get<ir::Jump>(out);
      x.target = renamed(labels, x.target);
      break;
    }
    case K::JumpIfTrue: {
      auto& x = std::get<ir::JumpIfTrue>(out);
      x.target = renamed(labels, x.target);
      break;
    }
    case K::JumpIfFalse: {
      auto& x = std::get<ir::JumpIfFalse>(out);
      x.target = renamed(labels, x.target);
      break;
    }
    case K::JumpIfCmp: {
      auto& x = std::get<ir::JumpIfCmp>(out);
      x.target = renamed(labels, x.target);
      break;
    }
    case K::JumpIfMasked: {
      auto& x = std::get<ir::JumpIfMasked>(out);
      x.target = renamed(labels, x.target);
      break;
    }
    case K::IndexedLoad: {
      auto& x = std::get<ir::IndexedLoad>(out);
      x.name = renamed(locals, x.name);
      break;
    }
    case K::IndexedSymbolStore: {
      auto& x = std::get<ir::IndexedSymbolStore>(out);
      x.name = renamed(locals, x.name);
      break;
    }
    default:
      break;
  }
  return out;
}

ir::Type_val rename_val(const ir::Type_val& v, const Renames& locals) {
  if (const auto* var = std::get_if<ir::Var>(&v)) {
    return ir::Var{.name = renamed(locals, var->name)};
  }
  return v;
}

// Returns, for each instruction of `fn`, whether it lies in a loop whose
// passes are worth bytes to a call of `callee` there. The loops are the
// natural loops of the flow graph. A block that leaves a loop for good,
// such as the code before a `break` or a `return`, isn't part of that
// loop, since it runs at most once each time the loop runs. A call on a
// rare path that goes on round the loop counts the same as one on every
// pass, since the compiler has no estimate of how often a path is taken.
//
// The innermost loop around the call makes no call of another
// function, other than a status builtin, which is one instruction. A
// pass of a loop that does spends the time of that callee's body as
// well, and the 12 cycles of a `JSR` and `RTS` saved are a small share
// of it. A loop that holds a `[[c6502::keep]]` loop, or is one, is left
// out, with every loop inside it. The `keep` attribute marks such a
// loop's time as its purpose, as a delay or a sound's period, so making
// its passes faster buys nothing worth a byte.
std::vector<bool> in_loops(const ir::Function& fn, std::string_view callee) {
  std::vector<bool> out(fn.instructions.size(), false);
  const tac_cfg::Cfg cfg = tac_cfg::build_cfg(fn);
  const auto loops = tac_cfg::natural_loops(cfg);
  if (loops.empty()) {
    return out;
  }
  const auto block_has = [&](std::int64_t b, const auto& test) {
    const auto& instrs = cfg.blocks.at(static_cast<int>(b)).instructions;
    return std::any_of(instrs.begin(), instrs.end(), test);
  };
  const auto keep_label = [](const ir::Type_instruction& i) {
    const auto* label = std::get_if<ir::Label>(&i);
    return label != nullptr && keep_loops::anchor_loop(label->name).has_value();
  };
  const auto other_call = [&](const ir::Type_instruction& i) {
    const auto* call = std::get_if<ir::FunctionCall>(&i);
    return std::holds_alternative<ir::IndirectCall>(i) ||
           (call != nullptr && call->name != callee && !builtin_functions::is_status_builtin(call->name));
  };
  PyIntSet timed;
  std::vector<bool> calls(loops.size(), false);
  for (std::size_t k = 0; k < loops.size(); ++k) {
    const auto& blocks = loops[k].second.sorted();
    if (std::any_of(blocks.begin(), blocks.end(), [&](std::int64_t b) { return block_has(b, keep_label); })) {
      for (const std::int64_t b : blocks) {
        timed.add(b);
      }
    }
    calls[k] = std::any_of(blocks.begin(), blocks.end(), [&](std::int64_t b) { return block_has(b, other_call); });
  }
  std::size_t idx = 0;
  for (const int bid : cfg.block_order) {
    std::optional<std::size_t> innermost;
    for (std::size_t k = 0; k < loops.size(); ++k) {
      const PyIntSet& body = loops[k].second;
      if (body.contains(bid) && (!innermost || body.size() < loops[*innermost].second.size())) {
        innermost = k;
      }
    }
    const bool counts = innermost && !calls[*innermost] && !timed.contains(bid);
    for (std::size_t n = cfg.blocks.at(bid).instructions.size(); n > 0; --n) {
      out[idx++] = counts;
    }
  }
  return out;
}

// A call in a loop (`in_loops`), by its place among a callee's calls and
// the function it's in.
struct LoopSite {
  std::size_t site = 0;
  std::string caller;
};

class Inliner {
 public:
  Inliner(const ir::Program& tac, SymbolTable& symbols, const c99::Program& prog)
      : tac_(tac), symbols_(symbols), decls_(abi_selection::function_decls_by_name(prog)) {
    for (const auto& tl : tac.top_level) {
      if (const auto* fn = std::get_if<ir::Function>(&tl)) {
        functions_.insert_or_assign(fn->name, *fn);
      }
    }
    for (const auto& [name, _] : symbols) {
      if (const auto m = at_name(name)) {
        next_at_ = std::max(next_at_, m->first + 1);
      }
      if (const auto m = temp_name(name)) {
        next_temp_ = std::max(next_temp_, *m + 1);
      }
    }
    for (const auto& [_, fn] : functions_) {
      for (const auto& ins : fn.instructions) {
        if (const auto* label = std::get_if<ir::Label>(&ins)) {
          labels_.insert(label->name);
        }
      }
    }
  }

  ir::Program run() {
    NameSet declared;
    for (const auto& [name, _] : decls_) {
      declared.insert(name);
    }
    const NameSet taken = abi_selection::address_taken(tac_, declared);
    const NameSet recursive = find_recursive();
    NameSet candidates;
    for (const auto& [name, fn] : functions_) {
      if (candidate(fn, taken, recursive)) {
        candidates.insert(name);
      }
    }
    if (candidates.empty()) {
      return tac_;
    }
    NameSet dropped;
    NameSet done;
    while (true) {
      std::vector<std::string> ready;
      for (const auto& c : candidates) {
        if (done.contains(c)) {
          continue;
        }
        bool calls_pending = false;
        for (const auto& callee : calls_of(functions_.at(c))) {
          if (candidates.contains(callee) && !done.contains(callee)) {
            calls_pending = true;
            break;
          }
        }
        if (!calls_pending) {
          ready.push_back(c);
        }
      }
      if (ready.empty()) {
        break;
      }
      for (const auto& name : ready) {
        done.insert(name);
        if (inline_all(name)) {
          dropped.insert(name);
        }
      }
    }
    if (dropped.empty() && !changed_) {
      return tac_;
    }
    ir::Program out;
    for (const auto& tl : tac_.top_level) {
      if (const auto* fn = std::get_if<ir::Function>(&tl)) {
        if (!dropped.contains(fn->name)) {
          out.top_level.push_back(functions_.at(fn->name));
        }
      } else {
        out.top_level.push_back(tl);
      }
    }
    return out;
  }

 private:
  NameSet find_recursive() const {
    std::map<std::string, NameSet, std::less<>> graph;
    for (const auto& [name, fn] : functions_) {
      NameSet callees;
      for (const auto& c : calls_of(fn)) {
        if (functions_.contains(c)) {
          callees.insert(c);
        }
      }
      graph[name] = std::move(callees);
    }
    NameSet out;
    for (const auto& [start, callees] : graph) {
      NameSet seen;
      std::vector<std::string> stack(callees.begin(), callees.end());
      while (!stack.empty()) {
        std::string n = std::move(stack.back());
        stack.pop_back();
        if (n == start) {
          out.insert(start);
          break;
        }
        if (seen.contains(n)) {
          continue;
        }
        seen.insert(n);
        const auto it = graph.find(n);
        if (it != graph.end()) {
          stack.insert(stack.end(), it->second.begin(), it->second.end());
        }
      }
    }
    return out;
  }

  const c99::Type_function_decl* decl_of(const std::string& name) const {
    const auto* d = decls_.find(name);
    return d == nullptr ? nullptr : *d;
  }

  bool candidate(const ir::Function& fn, const NameSet& taken, const NameSet& recursive) const {
    if (fn.is_global || taken.contains(fn.name) || recursive.contains(fn.name)) {
      return false;
    }
    const Symbol* sym = symbols_.find(fn.name);
    if (sym == nullptr) {
      return false;
    }
    const auto* a = std::get_if<FunAttr>(&sym->attrs);
    if (a == nullptr) {
      return false;
    }
    if (a->carry_return || a->address || a->noreturn ||
        std::any_of(a->param_zeropage.begin(), a->param_zeropage.end(),
                    [](const auto& z) { return z.has_value(); })) {
      return false;
    }
    const c99::Type_function_decl* decl = decl_of(fn.name);
    if (decl == nullptr || decl->abi_annotation) {
      return false;
    }
    // A function that takes an inline string has calls whose argument is
    // the literal's array (passes/inline_string.h), which the body can't
    // take in place of the parameter.
    if (decl->noreturn || abi_selection::has_register_request(*decl) ||
        inline_string::param_index(*decl)) {
      return false;
    }
    const auto* ftype = std::get_if<c99::FunType>(&sym->type);
    if (ftype == nullptr) {
      return false;
    }
    if (!(std::holds_alternative<c99::Void>(unqualified(*ftype->ret)) || is_scalar(*ftype->ret))) {
      return false;
    }
    if (!std::all_of(ftype->params.begin(), ftype->params.end(),
                     [](const auto& p) { return is_scalar(p); })) {
      return false;
    }
    if (ftype->params.size() != fn.params.size()) {
      return false;
    }
    for (const auto& p : fn.params) {
      const Symbol* psym = symbols_.find(p);
      if (psym == nullptr) {
        return false;
      }
      const auto* local = std::get_if<LocalAttr>(&psym->attrs);
      if (local == nullptr || local->register_) {
        return false;
      }
    }
    for (const auto& ins : fn.instructions) {
      if (std::holds_alternative<ir::IndirectCall>(ins)) {
        return false;
      }
      // A copy of the allocation in a loop would lower SSP on every pass.
      if (std::holds_alternative<ir::AllocateAligned>(ins)) {
        return false;
      }
      if (const auto* call = std::get_if<ir::FunctionCall>(&ins); call != nullptr && call->hw_stack_save) {
        return false;
      }
      if (const auto* g = std::get_if<ir::GetAddress>(&ins)) {
        if (const auto* o = std::get_if<ir::Var>(&g->operand)) {
          const Symbol* osym = symbols_.find(o->name);
          if (osym == nullptr || std::holds_alternative<LocalAttr>(osym->attrs)) {
            return false;
          }
        }
      }
      for (const ir::Type_val* v : vals_in(ins)) {
        const auto* var = std::get_if<ir::Var>(v);
        if (var == nullptr) {
          continue;
        }
        const Symbol* vsym = symbols_.find(var->name);
        if (vsym == nullptr) {
          return false;
        }
        if (std::holds_alternative<StaticAttr>(vsym->attrs) && var->name.starts_with('@')) {
          return false;
        }
        if (const auto* local = std::get_if<LocalAttr>(&vsym->attrs); local != nullptr && local->register_) {
          return false;
        }
      }
      if (const std::string* name = named_object(ins)) {
        const Symbol* nsym = symbols_.find(*name);
        if (nsym == nullptr || std::holds_alternative<LocalAttr>(nsym->attrs)) {
          return false;
        }
        if (std::holds_alternative<StaticAttr>(nsym->attrs) && name->starts_with('@')) {
          return false;
        }
      }
    }
    return true;
  }

  bool site_ok(const ir::FunctionCall& call, const ir::Function& callee) const {
    if (call.hw_stack_save || call.args.size() != callee.params.size()) {
      return false;
    }
    for (std::size_t i = 0; i < call.args.size(); ++i) {
      const auto want = shape_of(symbols_.at(callee.params[i]).type);
      const auto got = val_shape(call.args[i], symbols_);
      if (!want || got != want) {
        return false;
      }
    }
    if (call.dst) {
      const auto& ret = *std::get<c99::FunType>(symbols_.at(callee.name).type).ret;
      const auto want = shape_of(ret);
      if (!want || val_shape(*call.dst, symbols_) != want) {
        return false;
      }
    }
    return true;
  }

  std::optional<std::string> section_of(const std::string& name) const {
    const Symbol* sym = symbols_.find(name);
    const auto* a = sym != nullptr ? std::get_if<FunAttr>(&sym->attrs) : nullptr;
    return a != nullptr ? a->section : std::nullopt;
  }

  // Returns whether a copy of `callee` may go into `caller`. A function
  // placed in a section is inlined only into callers in the same
  // section, so that its code stays where the section puts it.
  bool same_section(const ir::Function& caller, const ir::Function& callee) const {
    const std::optional<std::string> section = section_of(callee.name);
    return !section || section_of(caller.name) == section;
  }

  bool caller_ok(const ir::Function& caller) const {
    const c99::Type_function_decl* decl = decl_of(caller.name);
    return decl == nullptr || !abi_selection::has_register_local(*decl);
  }

  // Inlines every call of `name` when that pays, or else the calls that
  // `loop_sites` chooses. Returns whether no call is left, so that the
  // caller can drop the function.
  bool inline_all(const std::string& name) {
    const ir::Function callee = functions_.at(name);
    std::vector<std::vector<Known>> sites;
    std::vector<LoopSite> looped;
    int tails = 0;
    bool ok = true;
    for (const auto& [cname, caller] : functions_) {
      if (cname == name) {
        continue;
      }
      const Instrs& body = caller.instructions;
      const std::map<std::string, std::string, std::less<>> addresses = address_values(caller);
      std::vector<bool> loops;
      for (std::size_t idx = 0; idx < body.size(); ++idx) {
        const auto* call = std::get_if<ir::FunctionCall>(&body[idx]);
        if (call == nullptr || call->name != name) {
          continue;
        }
        std::vector<Known> known;
        for (const auto& a : call->args) {
          Known k;
          if (const auto* c = std::get_if<ir::Constant>(&a)) {
            k.constant = c->const_;
          } else if (const auto it = addresses.find(std::get<ir::Var>(a).name);
                     it != addresses.end()) {
            k.address_of = it->second;
          }
          known.push_back(std::move(k));
        }
        if (loops.empty()) {
          loops = in_loops(caller, name);
        }
        if (loops[idx]) {
          looped.push_back(LoopSite{.site = sites.size(), .caller = cname});
        }
        sites.push_back(std::move(known));
        const ir::Type_instruction* nxt = idx + 1 < body.size() ? &body[idx + 1] : nullptr;
        if (returns_result(*call, nxt)) {
          ++tails;
        }
        if (!(caller_ok(caller) && same_section(caller, callee) && site_ok(*call, callee))) {
          ok = false;
        }
      }
    }
    if (sites.empty() || !ok) {
      return false;
    }
    std::vector<bool> chosen(sites.size(), true);
    if (!pays(callee, sites, tails)) {
      chosen = loop_sites(callee, sites, looped);
      if (std::none_of(chosen.begin(), chosen.end(), [](bool c) { return c; })) {
        return false;
      }
    }
    std::size_t site = 0;
    for (auto& [cname, caller] : functions_) {
      if (cname == name) {
        continue;
      }
      const bool calls = std::any_of(caller.instructions.begin(), caller.instructions.end(),
                                     [&](const auto& i) {
                                       const auto* c = std::get_if<ir::FunctionCall>(&i);
                                       return c != nullptr && c->name == name;
                                     });
      if (!calls) {
        continue;
      }
      Instrs out;
      const Instrs& body = caller.instructions;
      std::size_t idx = 0;
      while (idx < body.size()) {
        const auto& ins = body[idx];
        ++idx;
        const auto* call = std::get_if<ir::FunctionCall>(&ins);
        if (call == nullptr || call->name != name || !chosen[site++]) {
          out.push_back(ins);
          continue;
        }
        const ir::Type_instruction* nxt = idx < body.size() ? &body[idx] : nullptr;
        Instrs copied;
        if (returns_result(*call, nxt)) {
          copied = copy(callee, *call, &std::get<ir::Ret>(*nxt));
          ++idx;
        } else {
          copied = copy(callee, *call, nullptr);
        }
        for (auto& c : copied) {
          out.push_back(std::move(c));
        }
      }
      caller.instructions = std::move(out);
      changed_ = true;
    }
    return std::all_of(chosen.begin(), chosen.end(), [](bool c) { return c; });
  }

  // Returns each name in `fn` defined once, by a `GetAddress` of an
  // object, with the object's name.
  std::map<std::string, std::string, std::less<>> address_values(const ir::Function& fn) const {
    std::map<std::string, int, std::less<>> defs;
    std::map<std::string, std::string, std::less<>> out;
    for (const auto& ins : fn.instructions) {
      for (const std::string_view d : defs_in(ins)) {
        ++defs[std::string(d)];
      }
      const auto* g = std::get_if<ir::GetAddress>(&ins);
      const auto* obj = g != nullptr ? std::get_if<ir::Var>(&g->operand) : nullptr;
      const Symbol* sym = obj != nullptr ? symbols_.find(obj->name) : nullptr;
      if (sym != nullptr && !std::holds_alternative<FunAttr>(sym->attrs)) {
        out.insert_or_assign(std::get<ir::Var>(g->dst).name, obj->name);
      }
    }
    std::erase_if(out, [&](const auto& e) { return defs.at(e.first) != 1; });
    return out;
  }

  // Returns the model's bytes of a call of `callee`, the `JSR` and the
  // moves of its arguments and result.
  long long call_bytes(const ir::Function& callee) const {
    const auto& ftype = std::get<c99::FunType>(symbols_.at(callee.name).type);
    long long arg_bytes = 0;
    for (const auto& t : ftype.params) {
      arg_bytes += shape_of(t)->width;
    }
    const auto ret = shape_of(*ftype.ret);
    return kCallBytes + kArgumentByteCost * arg_bytes + kResultByteCost * (ret ? ret->width : 0);
  }

  // Returns the number of `Ret`s in `callee` before its last instruction.
  // A copy that doesn't replace a tail call turns each into a jump to its
  // end.
  static long long early_returns(const ir::Function& callee) {
    long long early = 0;
    for (std::size_t idx = 0; idx < callee.instructions.size(); ++idx) {
      if (std::holds_alternative<ir::Ret>(callee.instructions[idx]) &&
          idx != callee.instructions.size() - 1) {
        ++early;
      }
    }
    return early;
  }

  bool pays(const ir::Function& callee, const std::vector<std::vector<Known>>& calls, int tails) {
    const long long sites = static_cast<long long>(calls.size());
    const long long call = call_bytes(callee);
    const long long early = early_returns(callee);
    long long added = static_cast<long long>(kEarlyReturnBytes) * early * (sites - tails);
    if (sites > 1) {
      // Inlining puts a copy of the body at every call and drops the
      // callee's own body. A copy is costed with its call's constant
      // arguments, since the caller's optimization folds them into the
      // copy. `swap(0x69, 0xC9)` on two bytes of an array is then costed
      // as the four absolute loads and stores it becomes. An argument
      // that is an object's address is costed the same way, since the
      // copy's accesses through it become accesses of the object.
      const int body = optimized_cost(callee, {});
      std::vector<std::pair<std::vector<Known>, int>> costs;
      long long copies = 0;
      for (const auto& known : calls) {
        const auto seen = std::find_if(costs.begin(), costs.end(),
                                       [&](const auto& e) { return e.first == known; });
        if (seen != costs.end()) {
          copies += seen->second;
        } else if (std::all_of(known.begin(), known.end(), [](const Known& k) { return !k.constant && !k.address_of; })) {
          copies += body;
        } else {
          const int cost = optimized_cost(callee, known);
          costs.emplace_back(known, cost);
          copies += cost;
        }
      }
      added += kBytesPerCost * (copies - body);
    }
    return added <= sites * call + 1;
  }

  // Returns whether `fn` calls nothing and has no loop, so that a call
  // of it runs each of its instructions at most once, and the 12 cycles
  // of the `JSR` and `RTS` are a large share of its time. A function
  // that calls another, or loops, as a delay does, takes many times
  // that, and its call costs little of its time.
  static bool straight_leaf(const ir::Function& fn) {
    const bool calls = std::any_of(fn.instructions.begin(), fn.instructions.end(), [](const auto& i) {
      return std::holds_alternative<ir::FunctionCall>(i) || std::holds_alternative<ir::IndirectCall>(i);
    });
    if (calls) {
      return false;
    }
    // Look for an edge that goes back in the reverse postorder, which
    // every cycle has. `natural_loops` leaves out a loop that a `goto`
    // enters in the middle.
    const tac_cfg::Cfg cfg = tac_cfg::build_cfg(fn);
    std::set<int> seen;
    for (const int b : tac_cfg::reverse_postorder(cfg)) {
      seen.insert(b);
      const std::vector<int>& next = cfg.blocks.at(b).successors;
      if (std::any_of(next.begin(), next.end(), [&](int s) { return seen.contains(s); })) {
        return false;
      }
    }
    return true;
  }

  // Returns which of `calls` to inline when inlining them all doesn't
  // pay: the calls in `looped` of a very small `callee`, each of whose
  // copies costs at most `kLoopSiteBytes` more than its call, as many as
  // the budgets of their callers and of the unit allow, in the order of
  // `looped`. When every call is chosen the callee's body goes, and its
  // bytes are taken off what the copies spent. A call in a loop is
  // never a tail call, since the block of its `Ret` leaves the loop.
  //
  // The callee takes at least one parameter. A copy reads each argument
  // where the caller holds it, so it also saves the moves into the
  // callee's slots and out of them, and it can be specialized to a
  // known argument. A copy of a function with no parameters saves little
  // more than the `JSR` and `RTS`, which isn't worth the bytes it adds.
  std::vector<bool> loop_sites(const ir::Function& callee, const std::vector<std::vector<Known>>& calls,
                               const std::vector<LoopSite>& looped) {
    std::vector<bool> chosen(calls.size(), false);
    if (looped.empty() || callee.params.empty() || !straight_leaf(callee)) {
      return chosen;
    }
    const int body = optimized_cost(callee, {});
    if (body > kTinyBodyCost) {
      return chosen;
    }
    const long long call = call_bytes(callee);
    const long long early = kEarlyReturnBytes * early_returns(callee);
    std::vector<std::pair<std::vector<Known>, int>> costs;
    long long total = 0;
    for (const LoopSite& s : looped) {
      const std::vector<Known>& known = calls[s.site];
      int cost = body;
      if (std::any_of(known.begin(), known.end(), [](const Known& k) { return k.constant || k.address_of; })) {
        const auto seen = std::find_if(costs.begin(), costs.end(),
                                       [&](const auto& e) { return e.first == known; });
        cost = seen != costs.end() ? seen->second : optimized_cost(callee, known);
        if (seen == costs.end()) {
          costs.emplace_back(known, cost);
        }
      }
      const long long grow = kBytesPerCost * cost + early - call;
      if (grow > kLoopSiteBytes) {
        continue;
      }
      long long& spent = loop_bytes_by_caller_[s.caller];
      if (spent + grow > kLoopCallerBytes || total + grow > loop_bytes_left_) {
        continue;
      }
      spent += grow;
      total += grow;
      chosen[s.site] = true;
    }
    if (std::all_of(chosen.begin(), chosen.end(), [](bool c) { return c; })) {
      total -= kBytesPerCost * body;
    }
    loop_bytes_left_ -= std::max(total, 0LL);
    return chosen;
  }

  // Returns the cost of the callee's body once optimized, with each
  // parameter that `known` gives a constant set to it at the entry, and
  // each one that `known` gives an object's address set to the address
  // of a static of the object's type. A static's accesses cost what the
  // accesses of a local in the caller do, which are absolute too.
  int optimized_cost(const ir::Function& callee, const std::vector<Known>& known) const {
    SymbolTable table = symbols_;
    ir::Function fn = callee;
    Instrs entry;
    for (std::size_t i = 0; i < known.size() && i < fn.params.size(); ++i) {
      if (known[i].constant) {
        entry.push_back(ir::Copy{.src = ir::Constant{.const_ = *known[i].constant},
                                 .dst = ir::Var{.name = fn.params[i]}});
      } else if (known[i].address_of) {
        std::string obj = "__c6502_inline_cost_object" + std::to_string(i);
        table.insert_or_assign(obj, Symbol{.type = symbols_.at(*known[i].address_of).type, .attrs = StaticAttr{}});
        entry.push_back(ir::GetAddress{.operand = ir::Var{.name = std::move(obj)},
                                       .dst = ir::Var{.name = fn.params[i]}});
      }
    }
    fn.instructions.insert(fn.instructions.begin(), entry.begin(), entry.end());
    const ir::Function opt = optimize_function(std::move(fn), &table);
    return inline_cost(opt, table);
  }

  std::string fresh_local(const std::string& name) {
    // The names are appended piece by piece, since GCC 12 reports a
    // false -Wrestrict for `"@" + std::to_string(n)`.
    std::string fresh;
    if (const auto m = at_name(name)) {
      fresh = '@';
      fresh += std::to_string(next_at_);
      fresh += '.';
      fresh += m->second;
      ++next_at_;
    } else {
      fresh = '%';
      fresh += std::to_string(next_temp_);
      ++next_temp_;
    }
    if (symbols_.contains(fresh)) {
      throw InternalError(fresh);
    }
    const Symbol old = symbols_.at(name);
    symbols_.insert_or_assign(fresh, old);
    return fresh;
  }

  Instrs copy(const ir::Function& callee, const ir::FunctionCall& call, const ir::Ret* tail) {
    const int k = copies_++;
    const std::string prefix = ".i" + std::to_string(k) + "_";
    const std::string end = ".i" + std::to_string(k) + "@end";
    if (labels_.contains(end)) {
      throw InternalError(end);
    }
    Renames locals;
    const auto local = [&](const std::string& name) {
      if (!locals.contains(name)) {
        std::string fresh = fresh_local(name);
        locals.emplace(name, std::move(fresh));
      }
    };
    for (const auto& p : callee.params) {
      local(p);
    }
    for (const auto& ins : callee.instructions) {
      for (const ir::Type_val* v : vals_in(ins)) {
        const auto* var = std::get_if<ir::Var>(v);
        if (var == nullptr) {
          continue;
        }
        const Symbol* sym = symbols_.find(var->name);
        if (sym != nullptr && std::holds_alternative<LocalAttr>(sym->attrs)) {
          local(var->name);
        }
      }
    }
    Renames labels;
    for (const auto& ins : callee.instructions) {
      if (const auto* label = std::get_if<ir::Label>(&ins)) {
        std::string_view stripped = label->name;
        while (!stripped.empty() && stripped.front() == '.') {
          stripped.remove_prefix(1);
        }
        std::string fresh = prefix + std::string(stripped);
        if (labels_.contains(fresh)) {
          throw InternalError(fresh);
        }
        labels_.insert(fresh);
        labels.insert_or_assign(label->name, std::move(fresh));
      }
    }
    labels_.insert(end);

    Instrs out;
    for (std::size_t i = 0; i < call.args.size() && i < callee.params.size(); ++i) {
      out.push_back(ir::Copy{.src = call.args[i], .dst = ir::Var{.name = locals.at(callee.params[i])}});
    }
    bool jumped = false;
    const Instrs& body = callee.instructions;
    for (std::size_t idx = 0; idx < body.size(); ++idx) {
      const auto& ins = body[idx];
      if (const auto* ret = std::get_if<ir::Ret>(&ins)) {
        if (tail != nullptr) {
          ir::Ret r;
          if (tail->val && ret->val) {
            r.val = rename_val(*ret->val, locals);
          }
          out.push_back(std::move(r));
          continue;
        }
        if (call.dst && ret->val) {
          out.push_back(ir::Copy{.src = rename_val(*ret->val, locals), .dst = *call.dst});
        }
        if (idx != body.size() - 1) {
          out.push_back(ir::Jump{.target = end});
          jumped = true;
        }
        continue;
      }
      out.push_back(rename(ins, locals, labels));
    }
    if (jumped) {
      out.push_back(ir::Label{.name = end});
    }
    return out;
  }

  const ir::Program& tac_;
  SymbolTable& symbols_;
  OrderedMap<std::string, const c99::Type_function_decl*> decls_;
  OrderedMap<std::string, ir::Function> functions_;
  std::set<std::string, std::less<>> labels_;
  int copies_ = 0;
  // The bytes that copies in loops may still add to the unit, and that
  // they have added to each caller (`loop_sites`).
  long long loop_bytes_left_ = kLoopUnitBytes;
  std::map<std::string, long long, std::less<>> loop_bytes_by_caller_;
  long long next_at_ = 0;
  long long next_temp_ = 0;
  bool changed_ = false;
};

const std::string* var_name(const ir::Type_val& v) {
  const auto* var = std::get_if<ir::Var>(&v);
  return var == nullptr ? nullptr : &var->name;
}

// Returns the names in `fn` that hold the address of a static object
// plus constants, each defined once and read only as the pointer of a
// `Load` or `Store` or by an add that makes another such name. An access
// through one is written with an absolute operand (`LDA tiles+300`), so
// neither the address nor its adds cost a byte.
NameSet absolute_addresses(const ir::Function& fn, const SymbolTable& symbols) {
  OrderedMap<std::string, int> defs;
  for (const auto& ins : fn.instructions) {
    for (const auto name : defs_in(ins)) {
      ++defs[std::string(name)];
    }
  }
  const auto once = [&](const ir::Type_val& v) {
    const ir::Var* var = std::get_if<ir::Var>(&v);
    const int* n = var == nullptr ? nullptr : defs.find(var->name);
    return n != nullptr && *n == 1;
  };
  NameSet out;
  for (const auto& ins : fn.instructions) {
    if (const auto* g = std::get_if<ir::GetAddress>(&ins); g != nullptr && once(g->dst)) {
      const std::string* obj = var_name(g->operand);
      const Symbol* sym = obj == nullptr ? nullptr : symbols.find(*obj);
      if (sym != nullptr && std::holds_alternative<StaticAttr>(sym->attrs)) {
        out.insert(std::get<ir::Var>(g->dst).name);
      }
    } else if (const auto* b = std::get_if<ir::Binary>(&ins);
               b != nullptr && std::holds_alternative<ir::Add>(b->op) && once(b->dst)) {
      const std::string* s1 = var_name(b->src1);
      const std::string* s2 = var_name(b->src2);
      if ((s1 != nullptr && out.contains(*s1) && std::holds_alternative<ir::Constant>(b->src2)) ||
          (s2 != nullptr && out.contains(*s2) && std::holds_alternative<ir::Constant>(b->src1))) {
        out.insert(std::get<ir::Var>(b->dst).name);
      }
    }
  }
  bool changed = true;
  while (changed) {
    changed = false;
    for (const auto& ins : fn.instructions) {
      std::vector<std::string_view> uses = uses_in(ins);
      std::vector<const std::string*> pointers;
      if (const auto* l = std::get_if<ir::Load>(&ins)) {
        pointers.push_back(var_name(l->src_ptr));
      } else if (const auto* s = std::get_if<ir::Store>(&ins)) {
        pointers.push_back(var_name(s->dst_ptr));
      } else if (const auto* b = std::get_if<ir::Binary>(&ins);
                 b != nullptr && var_name(b->dst) != nullptr && out.contains(*var_name(b->dst))) {
        pointers.push_back(var_name(b->src1));
        pointers.push_back(var_name(b->src2));
      }
      for (const std::string* p : pointers) {
        const auto it = p == nullptr ? uses.end() : std::find(uses.begin(), uses.end(), *p);
        if (it != uses.end()) {
          uses.erase(it);
        }
      }
      for (const auto name : uses) {
        if (const auto it = out.find(name); it != out.end()) {
          out.erase(it);
          changed = true;
        }
      }
      if (const auto name = defs_in(ins); !name.empty() && std::holds_alternative<ir::Binary>(ins)) {
        const auto& b = std::get<ir::Binary>(ins);
        const std::string* s1 = var_name(b.src1);
        const std::string* s2 = var_name(b.src2);
        const bool from_address = (s1 != nullptr && out.contains(*s1)) || (s2 != nullptr && out.contains(*s2));
        if (const auto it = out.find(name.front()); it != out.end() && !from_address) {
          out.erase(it);
          changed = true;
        }
      }
    }
  }
  return out;
}

}  // namespace

int inline_cost(const ir::Function& fn, const SymbolTable& symbols) {
  const NameSet absolute = absolute_addresses(fn, symbols);
  int total = 0;
  const Instrs& body = fn.instructions;
  for (std::size_t idx = 0; idx < body.size(); ++idx) {
    const auto& ins = body[idx];
    if (std::holds_alternative<ir::Label>(ins)) {
      continue;
    }
    if (std::holds_alternative<ir::Ret>(ins) && idx == body.size() - 1) {
      continue;
    }
    if (std::holds_alternative<ir::FunctionCall>(ins) || std::holds_alternative<ir::IndirectCall>(ins)) {
      total += 3;
      continue;
    }
    if (const auto d = defs_in(ins); !d.empty() && absolute.contains(d.front())) {
      continue;
    }
    // A constant index of a named array, and a pointer that holds an
    // absolute address, go into the access's operand (`LDA tiles+105`),
    // so only the bytes moved count.
    const auto constant = [](const ir::Type_val& v) { return std::holds_alternative<ir::Constant>(v); };
    const auto fixed = [&](const ir::Type_val& v) {
      const std::string* p = var_name(v);
      return constant(v) || (p != nullptr && absolute.contains(*p));
    };
    const ir::Type_val* folded = nullptr;
    if (const auto* l = std::get_if<ir::IndexedLoad>(&ins); l != nullptr && constant(l->index)) {
      folded = &l->index;
    } else if (const auto* s = std::get_if<ir::IndexedSymbolStore>(&ins); s != nullptr && constant(s->index)) {
      folded = &s->index;
    } else if (const auto* load = std::get_if<ir::Load>(&ins); load != nullptr && fixed(load->src_ptr)) {
      folded = &load->src_ptr;
    } else if (const auto* store = std::get_if<ir::Store>(&ins); store != nullptr && fixed(store->dst_ptr)) {
      folded = &store->dst_ptr;
    }
    int widest = 0;
    for (const ir::Type_val* v : vals_in(ins)) {
      if (v == folded) {
        continue;
      }
      if (const auto s = val_shape(*v, symbols); s && s->width > widest) {
        widest = s->width;
      }
    }
    total += widest != 0 ? widest : 1;
  }
  return total;
}

ir::Program inline_functions(ir::Program tac, SymbolTable& symbols, const c99::Program& prog) {
  return Inliner(tac, symbols, prog).run();
}

}  // namespace c6502::passes
