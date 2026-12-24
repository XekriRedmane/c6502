#include "passes/zp_link_metadata.h"

#include <algorithm>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "errors.h"
#include "passes/call_edges.h"
#include "passes/recursion_saves.h"
#include "passes/slot_prefix.h"
#include "pyrepr.h"

namespace c6502::passes {

namespace {

std::string join(const std::vector<std::string>& items) {
  std::string out;
  for (std::size_t i = 0; i < items.size(); ++i) {
    if (i != 0) {
      out += ',';
    }
    out += items[i];
  }
  return out;
}

bool any_set(const std::vector<std::string>& items) {
  for (const auto& s : items) {
    if (!s.empty()) {
      return true;
    }
  }
  return false;
}

bool any_pinned(const std::vector<std::optional<asdl::Int>>& pinned) {
  for (const auto& a : pinned) {
    if (a) {
      return true;
    }
  }
  return false;
}

std::string format_pinned(const std::vector<std::optional<asdl::Int>>& pinned) {
  std::string out;
  for (std::size_t i = 0; i < pinned.size(); ++i) {
    if (i != 0) {
      out += ',';
    }
    if (pinned[i]) {
      out += '$';
      out += pyrepr::hex(*pinned[i], 2);
    }
  }
  return out;
}

const char* boolean(bool b) { return b ? "true" : "false"; }

}  // namespace

std::vector<std::string> format_metadata(const LinkMetadata& meta) {
  std::vector<std::string> lines{"; @zp-link-meta-begin"};
  for (const auto& d : meta.defs) {
    std::string line = "; def " + d.name + " params=" + join(d.params) +
                       " locals=" + join(d.locals) + " indirect=" + boolean(d.indirect) +
                       " in_cycle=" + boolean(d.in_cycle);
    if (!d.param_regs.empty() && any_set(d.param_regs)) {
      line += " param_regs=" + join(d.param_regs);
    }
    if (any_pinned(d.pinned)) {
      line += " pinned=" + format_pinned(d.pinned);
    }
    if (!d.changes.empty()) {
      line += " changes=" + join(d.changes);
    }
    if (d.carry) {
      line += " carry=true";
    }
    if (d.nz) {
      line += " nz=true";
    }
    if (!d.preserves.empty()) {
      line += " preserves=" + join(d.preserves);
    }
    lines.push_back(std::move(line));
  }
  for (const auto& e : meta.externs) {
    std::string line = "; ext " + e.name + " params=" + join(e.params);
    if (!e.param_regs.empty() && any_set(e.param_regs)) {
      line += " param_regs=" + join(e.param_regs);
    }
    if (any_pinned(e.pinned)) {
      line += " pinned=" + format_pinned(e.pinned);
    }
    if (e.carry) {
      line += " carry=true";
    }
    if (e.nz) {
      line += " nz=true";
    }
    if (!e.preserves.empty()) {
      line += " preserves=" + join(e.preserves);
    }
    lines.push_back(std::move(line));
  }
  const std::set<std::pair<std::string, std::string>> saved(meta.saved_calls.begin(),
                                                             meta.saved_calls.end());
  for (const auto& call : meta.calls) {
    lines.push_back("; call " + call.first + " -> " + call.second +
                    (saved.contains(call) ? " saved" : ""));
  }
  for (const auto& share : meta.shares) {
    std::vector<std::string> tokens;
    for (const auto& [f, syms] : share.members) {
      tokens.push_back("member=" + f + ":" + join(syms));
    }
    for (const auto& h : share.holders) {
      tokens.push_back("holder=" + h);
    }
    for (const auto& [f, callees] : share.live) {
      tokens.push_back("live=" + f + ":" + join(callees));
    }
    for (const auto& [a, b] : share.forwards) {
      tokens.push_back("forward=" + a + ">" + b);
    }
    for (const auto& w : share.writers) {
      tokens.push_back("writer=" + w);
    }
    std::string line = "; share ";
    for (std::size_t i = 0; i < tokens.size(); ++i) {
      if (i != 0) {
        line += ' ';
      }
      line += tokens[i];
    }
    lines.push_back(std::move(line));
  }
  for (const auto& it : meta.items) {
    lines.push_back("; item " + it.name + " section=" + it.section + " local=" +
                    boolean(it.local) + " zero=" + boolean(it.zero) +
                    (it.merge ? " merge=true" : "") + (it.into ? " into=" + *it.into : "") +
                    (it.align > 1 ? " align=" + pyrepr::integer(it.align) : ""));
  }
  for (const auto& e : meta.extern_aligns) {
    lines.push_back("; extern_align " + e.name + " align=" + pyrepr::integer(e.align));
  }
  for (const auto& s : meta.splits) {
    lines.push_back("; split " + s.name + " table=" + s.table +
                    " width=" + pyrepr::integer(s.width) + " count=" + pyrepr::integer(s.count));
  }
  for (const auto& k : meta.keeps) {
    lines.push_back("; keep " + k.function + " lo=" + k.lo + " hi=" + k.hi +
                    " nth=" + pyrepr::integer(k.nth) + " label=" + k.label);
  }
  for (const auto& b : meta.branches) {
    std::vector<std::string> weights;
    for (const auto& [k, w] : b.weights) {
      weights.push_back(pyrepr::integer(k) + ":" + pyrepr::integer(w));
    }
    lines.push_back("; branches " + b.function + " count=" + pyrepr::integer(b.count) +
                    " weights=" + join(weights));
  }
  for (const auto& z : meta.zp_objects) {
    std::string at = "auto";
    if (z.at) {
      at = "$";
      at += pyrepr::hex(*z.at, 2);
    }
    lines.push_back("; zp " + z.name + " size=" + pyrepr::integer(z.size) + " at=" + at +
                    " def=" + boolean(z.defined) + " init=" + join(z.init) +
                    (z.weight ? " weight=" + pyrepr::integer(*z.weight) : "") +
                    (z.local ? " local=true" : ""));
  }
  if (meta.hargs_size) {
    lines.push_back("; runtime hargs_size=" + pyrepr::integer(*meta.hargs_size) +
                    (meta.hargs_need ? " hargs_need=" + pyrepr::integer(*meta.hargs_need) : ""));
  }
  if (meta.soft_stack) {
    lines.emplace_back("; soft_stack");
  }
  for (const auto& name : meta.hardware_resets) {
    lines.push_back("; hardware_reset " + name);
  }
  if (meta.unoptimized) {
    lines.emplace_back("; unoptimized");
  }
  lines.emplace_back("; @zp-link-meta-end");
  return lines;
}


LinkMetadata build_metadata(const tac_ast::Program& prog, const Abi& abi,
                            const OrderedMap<std::string, std::vector<asdl::Int>>& local_pools,
                            const OrderedMap<std::string, std::vector<std::string>>* slot_names_by_fn,
                            const OrderedMap<std::string, std::vector<std::string>>* changes,
                            const NameSet* carry) {
  namespace tac = ::c6502::tac_ast;
  CallGraph callgraph;
  NameSet indirect;
  std::map<std::pair<std::string, std::string>, bool> saved;
  for (const auto& tl : prog.top_level) {
    if (const auto* fn = std::get_if<tac::Function>(&tl)) {
      callgraph[fn->name];
    }
  }
  for (const auto& tl : prog.top_level) {
    const auto* fn = std::get_if<tac::Function>(&tl);
    if (fn == nullptr) {
      continue;
    }
    for (const auto& instr : fn->instructions) {
      if (asdl::isa<tac::IndirectCall>(instr)) {
        indirect.insert(fn->name);
      } else if (const auto* call = graph_call(instr)) {
        callgraph[fn->name].insert(call->name);
        const auto [it, fresh] = saved.try_emplace({fn->name, call->name}, true);
        it->second = it->second && call->hw_stack_save;
      }
    }
  }
  const Cycles in_cycle = cycles(callgraph);

  LinkMetadata out;
  const auto regs_of = [](const ZpLayout& layout) {
    std::vector<std::string> regs;
    for (const auto& r : layout.param_registers) {
      regs.push_back(r.value_or(""));
    }
    return regs;
  };
  for (const auto& [name, callees] : callgraph) {
    FunctionMeta meta;
    meta.name = name;
    const std::vector<std::string>* names =
        slot_names_by_fn == nullptr ? nullptr : slot_names_by_fn->find(name);
    if (names != nullptr) {
      meta.locals = *names;
    } else if (const auto* pool = local_pools.find(name)) {
      for (std::size_t k = 0; k < pool->size(); ++k) {
        meta.locals.push_back(local_slot_prefix(name) + std::to_string(k));
      }
    }
    const ParamLayout* layout = abi.find(name);
    if (const ZpLayout* zp = layout == nullptr ? nullptr : std::get_if<ZpLayout>(layout)) {
      meta.params = zp->slot_symbols;
      meta.param_regs = regs_of(*zp);
      meta.pinned = zp->pinned;
    }
    meta.indirect = indirect.contains(name);
    meta.in_cycle = in_cycle.contains(name);
    if (changes != nullptr) {
      if (const auto* c = changes->find(name)) {
        meta.changes = *c;
      }
    }
    meta.carry = carry != nullptr && carry->contains(name);
    out.defs.push_back(std::move(meta));
  }
  std::vector<std::string> declared;
  for (const auto& [name, layout] : abi) {
    if (!callgraph.contains(name) && std::holds_alternative<ZpLayout>(layout)) {
      declared.push_back(name);
    }
  }
  std::sort(declared.begin(), declared.end());
  for (const auto& name : declared) {
    const auto& zp = std::get<ZpLayout>(abi.at(name));
    out.externs.push_back(ExternMeta{.name = name,
                                     .params = zp.slot_symbols,
                                     .param_regs = regs_of(zp),
                                     .pinned = zp.pinned,
                                     .carry = carry != nullptr && carry->contains(name)});
  }
  for (const auto& [caller, callees] : callgraph) {
    for (const auto& callee : callees) {
      out.calls.emplace_back(caller, callee);
      const auto it = saved.find({caller, callee});
      if (it != saved.end() && it->second) {
        out.saved_calls.emplace_back(caller, callee);
      }
    }
  }
  return out;
}

namespace {

constexpr std::string_view kBegin = "; @zp-link-meta-begin";
constexpr std::string_view kEnd = "; @zp-link-meta-end";

constexpr std::string_view kSpaces = " \t\r\n\v\f";

[[noreturn]] void value_error(const std::string& message) {
  throw CompileError("ValueError", message);
}

std::string quoted(std::string_view s) { return "'" + std::string(s) + "'"; }

std::string_view trim(std::string_view s) {
  const std::size_t first = s.find_first_not_of(kSpaces);
  if (first == std::string_view::npos) {
    return {};
  }
  return s.substr(first, s.find_last_not_of(kSpaces) - first + 1);
}

std::vector<std::string> split_spaces(std::string_view s) {
  std::vector<std::string> out;
  std::size_t at = s.find_first_not_of(kSpaces);
  while (at != std::string_view::npos) {
    const std::size_t end = s.find_first_of(kSpaces, at);
    out.emplace_back(s.substr(at, end == std::string_view::npos ? end : end - at));
    at = s.find_first_not_of(kSpaces, end);
  }
  return out;
}

// A record being read: its words and its text for the messages.
class Record {
 public:
  explicit Record(std::string_view text) : parts_(split_spaces(text)), shown_(quoted(text)) {}

  const std::vector<std::string>& parts() const { return parts_; }
  const std::string& kind() const { return parts_[0]; }

  [[noreturn]] void malformed() const {
    value_error("malformed " + kind() + " record: " + shown_);
  }
  [[noreturn]] void unknown_kind() const {
    value_error("unknown record kind " + quoted(kind()) + ": " + shown_);
  }

  // Reads the `key=value` words from `parts()[first]` on.
  void read_fields(std::size_t first) {
    for (std::size_t i = first; i < parts_.size(); ++i) {
      auto [k, v] = split_kv(parts_[i]);
      fields_[k] = v;
    }
  }

  static std::pair<std::string, std::string> split_kv(const std::string& word) {
    const std::size_t eq = word.find('=');
    if (eq == std::string::npos) {
      value_error("expected key=value, got " + quoted(word));
    }
    return {word.substr(0, eq), word.substr(eq + 1)};
  }

  // Returns the value of a field the record must have.
  const std::string& at(const std::string& key) const {
    const auto it = fields_.find(key);
    if (it == fields_.end()) {
      value_error("missing " + key + " in " + kind() + " record: " + shown_);
    }
    return it->second;
  }

  // Returns the value of a field that may be left out, "" when it is.
  std::string get(const std::string& key) const {
    const auto it = fields_.find(key);
    return it == fields_.end() ? std::string() : it->second;
  }
  bool has(const std::string& key) const { return fields_.contains(key); }
  bool is_true(const std::string& key) const { return get(key) == "true"; }

  // Returns `text` read as a number in `base`, digits only. Fifteen
  // digits hold every size and address the writer gives.
  asdl::Int number(std::string_view text, int base) const {
    if (text.empty() || text.size() > 15) {
      bad_number(text);
    }
    asdl::Int value = 0;
    for (const char c : text) {
      int digit = 0;
      if (c >= '0' && c <= '9') {
        digit = c - '0';
      } else if (base == 16 && c >= 'A' && c <= 'F') {
        digit = c - 'A' + 10;
      } else if (base == 16 && c >= 'a' && c <= 'f') {
        digit = c - 'a' + 10;
      } else {
        bad_number(text);
      }
      value = value * base + digit;
    }
    return value;
  }

  // Returns an address written `$<hex>`.
  asdl::Int address(std::string_view text) const {
    if (text.empty() || text[0] != '$') {
      bad_number(text);
    }
    return number(text.substr(1), 16);
  }

 private:
  [[noreturn]] void bad_number(std::string_view text) const {
    value_error("bad number " + quoted(text) + " in " + kind() + " record: " + shown_);
  }

  std::vector<std::string> parts_;
  std::string shown_;
  std::map<std::string, std::string> fields_;
};

std::vector<std::string> split_csv(const std::string& value) {
  std::vector<std::string> out;
  if (value.empty()) return out;
  std::size_t start = 0;
  while (true) {
    const std::size_t comma = value.find(',', start);
    if (comma == std::string::npos) {
      out.push_back(value.substr(start));
      return out;
    }
    out.push_back(value.substr(start, comma - start));
    start = comma + 1;
  }
}

std::vector<std::optional<asdl::Int>> parse_pinned(const Record& r, const std::string& value) {
  std::vector<std::optional<asdl::Int>> out;
  if (value.empty()) return out;
  for (const auto& v : split_csv(value)) {
    if (v.empty()) {
      out.emplace_back(std::nullopt);
    } else {
      out.emplace_back(r.address(v));
    }
  }
  return out;
}

std::pair<std::string, std::string> partition(const std::string& value, char sep) {
  const std::size_t at = value.find(sep);
  if (at == std::string::npos) return {value, ""};
  return {value.substr(0, at), value.substr(at + 1)};
}

void parse_record(std::string_view text, LinkMetadata& out) {
  Record r(text);
  const std::vector<std::string>& parts = r.parts();
  if (parts.empty()) return;
  const std::string& kind = r.kind();
  if (kind == "def") {
    if (parts.size() < 6) r.malformed();
    r.read_fields(2);
    FunctionMeta d;
    d.name = parts[1];
    d.params = split_csv(r.at("params"));
    d.locals = split_csv(r.at("locals"));
    d.indirect = r.at("indirect") == "true";
    d.in_cycle = r.at("in_cycle") == "true";
    d.param_regs = split_csv(r.get("param_regs"));
    d.pinned = parse_pinned(r, r.get("pinned"));
    d.changes = split_csv(r.get("changes"));
    d.carry = r.is_true("carry");
    d.nz = r.is_true("nz");
    d.preserves = split_csv(r.get("preserves"));
    out.defs.push_back(std::move(d));
  } else if (kind == "ext") {
    if (parts.size() < 3) r.malformed();
    r.read_fields(2);
    ExternMeta e;
    e.name = parts[1];
    e.params = split_csv(r.at("params"));
    e.param_regs = split_csv(r.get("param_regs"));
    e.pinned = parse_pinned(r, r.get("pinned"));
    e.carry = r.is_true("carry");
    e.nz = r.is_true("nz");
    e.preserves = split_csv(r.get("preserves"));
    out.externs.push_back(std::move(e));
  } else if (kind == "share") {
    SlotShare share;
    for (std::size_t i = 1; i < parts.size(); ++i) {
      const auto [key, value] = Record::split_kv(parts[i]);
      if (key == "member") {
        auto [fn, syms] = partition(value, ':');
        share.members.emplace_back(fn, split_csv(syms));
      } else if (key == "holder") {
        share.holders.push_back(value);
      } else if (key == "live") {
        auto [fn, callees] = partition(value, ':');
        share.live.emplace_back(fn, split_csv(callees));
      } else if (key == "forward") {
        share.forwards.push_back(partition(value, '>'));
      } else if (key == "writer") {
        share.writers.push_back(value);
      } else {
        r.malformed();
      }
    }
    if (share.members.empty()) r.malformed();
    out.shares.push_back(std::move(share));
  } else if (kind == "zp") {
    if (parts.size() < 3) r.malformed();
    r.read_fields(2);
    const std::string& at = r.at("at");
    ZpObjectMeta z;
    z.name = parts[1];
    z.size = r.number(r.at("size"), 10);
    if (at != "auto") z.at = r.address(at);
    z.defined = r.at("def") == "true";
    z.init = split_csv(r.get("init"));
    if (r.has("weight")) z.weight = r.number(r.get("weight"), 10);
    z.local = r.is_true("local");
    out.zp_objects.push_back(std::move(z));
  } else if (kind == "item") {
    if (parts.size() < 3) r.malformed();
    r.read_fields(2);
    out.items.push_back(ItemMeta{.name = parts[1],
                                 .section = r.at("section"),
                                 .local = r.is_true("local"),
                                 .zero = r.is_true("zero"),
                                 .merge = r.is_true("merge"),
                                 .into = r.has("into") ? std::optional(r.get("into"))
                                                       : std::nullopt,
                                 .align = r.has("align") ? r.number(r.get("align"), 10)
                                                         : asdl::Int(1)});
  } else if (kind == "extern_align") {
    if (parts.size() != 3) r.malformed();
    r.read_fields(2);
    out.extern_aligns.push_back(
        ExternAlignMeta{.name = parts[1], .align = r.number(r.at("align"), 10)});
  } else if (kind == "split") {
    if (parts.size() != 5) r.malformed();
    r.read_fields(2);
    out.splits.push_back(SplitMeta{.name = parts[1],
                                   .table = r.at("table"),
                                   .width = r.number(r.at("width"), 10),
                                   .count = r.number(r.at("count"), 10)});
  } else if (kind == "keep") {
    if (parts.size() != 6) r.malformed();
    r.read_fields(2);
    out.keeps.push_back(KeepMeta{.function = parts[1],
                                 .lo = r.at("lo"),
                                 .hi = r.at("hi"),
                                 .nth = r.number(r.at("nth"), 10),
                                 .label = r.at("label")});
  } else if (kind == "branches") {
    if (parts.size() != 4) r.malformed();
    r.read_fields(2);
    BranchMeta b{.function = parts[1], .count = r.number(r.at("count"), 10)};
    for (const std::string& pair : split_csv(r.at("weights"))) {
      const auto [k, w] = partition(pair, ':');
      b.weights.emplace_back(r.number(k, 10), r.number(w, 10));
    }
    out.branches.push_back(std::move(b));
  } else if (kind == "runtime") {
    r.read_fields(1);
    out.hargs_size = r.number(r.at("hargs_size"), 10);
    if (r.has("hargs_need")) out.hargs_need = r.number(r.get("hargs_need"), 10);
  } else if (kind == "call") {
    if ((parts.size() != 4 && parts.size() != 5) || parts[2] != "->" ||
        (parts.size() == 5 && parts[4] != "saved")) {
      r.malformed();
    }
    out.calls.emplace_back(parts[1], parts[3]);
    if (parts.size() == 5) out.saved_calls.emplace_back(parts[1], parts[3]);
  } else if (kind == "soft_stack") {
    if (parts.size() != 1) r.malformed();
    out.soft_stack = true;
  } else if (kind == "hardware_reset") {
    if (parts.size() != 2) r.malformed();
    out.hardware_resets.push_back(parts[1]);
  } else if (kind == "unoptimized") {
    if (parts.size() != 1) r.malformed();
    out.unoptimized = true;
  } else {
    r.unknown_kind();
  }
}

}  // namespace

LinkMetadata parse_metadata(std::string_view asm_text) {
  LinkMetadata out;
  bool in_block = false;
  std::size_t start = 0;
  while (start < asm_text.size()) {
    std::size_t end = asm_text.find('\n', start);
    if (end == std::string_view::npos) {
      end = asm_text.size();
    }
    const std::string_view line = trim(asm_text.substr(start, end - start));
    start = end + 1;
    if (line == kBegin) {
      if (in_block) {
        value_error("nested @zp-link-meta-begin without preceding @zp-link-meta-end");
      }
      in_block = true;
      continue;
    }
    if (line == kEnd) {
      if (!in_block) value_error("@zp-link-meta-end without preceding @zp-link-meta-begin");
      in_block = false;
      continue;
    }
    if (!in_block) continue;
    if (!line.starts_with("; ")) {
      value_error("unexpected line inside zp-link-meta block: " + quoted(line));
    }
    parse_record(trim(line.substr(2)), out);
  }
  if (in_block) value_error("@zp-link-meta-begin without matching @zp-link-meta-end");
  return out;
}

}  // namespace c6502::passes
