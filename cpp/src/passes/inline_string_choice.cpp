#include "passes/inline_string_choice.h"

#include <functional>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "parser_descent.h"
#include "passes/inline_string.h"
#include "passes/inline_string_form.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::c99_ast;
using ::c6502::asdl::as;

// The bytes a call saves: the two immediate loads of the literal's
// address into A and X, or more when the parameter would be in a slot.
constexpr long kCallSaving = 4;

struct Candidate {
  std::size_t param = 0;
  long calls = 0;
  bool ok = true;
};

}  // namespace

void choose_inline_strings(ir::Program& prog) {
  std::map<std::string, std::string, std::less<>> literal_text;
  std::map<std::string, ir::Type_function_decl*, std::less<>> defined;
  for (auto& d : prog.declaration) {
    if (const auto* v = as<ir::VarDecl>(d)) {
      const ir::Type_var_decl& vd = v->var_decl;
      if (inline_string::is_lifted_literal(vd.name) && vd.init) {
        if (const auto* s = as<ir::String>(*vd.init)) {
          literal_text.emplace(vd.name, s->str);
        }
      }
    } else if (auto* f = std::get_if<ir::FunctionDecl>(&d)) {
      ir::Type_function_decl& fd = *f->function_decl;
      const bool is_static = fd.storage_class && as<ir::Static>(*fd.storage_class) != nullptr;
      if (fd.body && is_static && fd.name != "main") {
        defined.emplace(fd.name, &fd);
      }
    }
  }
  // The bytes that the functions the unit defines with the attribute add
  // in their forms (passes/inline_string_form.h), apart from those whose
  // form `self_contained` fixes. A call of a function with the
  // attribute, whether the unit defines it or only declares it, or of a
  // routine at a fixed address with the attribute, adds nothing.
  const OrderedMap<std::string, std::size_t> inline_params = inline_string::param_indexes(prog);
  const NameSet noreturn = inline_string::noreturn_functions(prog);
  const NameSet required = inline_string::required_functions(prog);
  std::vector<inline_string::FormBytes> marked;
  for (const auto& d : prog.declaration) {
    const auto* f = std::get_if<ir::FunctionDecl>(&d);
    if (f == nullptr || !f->function_decl->body || required.contains(f->function_decl->name)) {
      continue;
    }
    const ir::Type_function_decl& fd = *f->function_decl;
    if (const auto i = inline_string::param_index(fd); i && inline_string::has_form(fd, *i, inline_params)) {
      marked.push_back(inline_string::form_bytes(fd, *i, inline_params, noreturn));
    }
  }
  // The first parameter of each defined `static` function that has the
  // type, with no marker of its own.
  std::map<std::string, Candidate, std::less<>> cands;
  for (const auto& [name, fd] : defined) {
    if (inline_string::param_index(*fd)) {
      continue;
    }
    const auto* ft = as<ir::FunType>(fd->data_type);
    if (ft == nullptr) {
      continue;
    }
    for (std::size_t i = 0; i < ft->params.size(); ++i) {
      const bool unmarked = i >= fd->param_registers.size() || fd->param_registers[i].empty();
      if (unmarked && inline_string::is_parameter_type(ft->params[i])) {
        cands.emplace(name, Candidate{.param = i});
        break;
      }
    }
  }
  if (cands.empty()) {
    return;
  }
  // Every call has to pass a literal, and no other use of the name may
  // take the function's address.
  auto visit = [&](const ir::Type_exp& e) {
    if (const auto* call = as<ir::FunctionCall>(e)) {
      const auto it = cands.find(call->name);
      if (it == cands.end()) {
        return;
      }
      Candidate& c = it->second;
      ++c.calls;
      const auto lit =
          c.param < call->args.size() ? inline_string::literal_argument(call->args[c.param])
                                      : std::nullopt;
      const auto text = lit ? literal_text.find(*lit) : literal_text.end();
      if (text == literal_text.end() || text->second.find('\0') != std::string::npos) {
        c.ok = false;
      }
    } else if (const auto* v = as<ir::Var>(e)) {
      if (const auto it = cands.find(v->name); it != cands.end()) {
        it->second.ok = false;
      }
    }
  };
  for (auto& d : prog.declaration) {
    parser::walk_detail::walk_declaration_exps(d, visit);
  }
  // The bytes each candidate's calls save, and what its body adds in
  // each form.
  struct Choice {
    long saving = 0;
    bool has_form = false;
    inline_string::FormBytes bytes;
  };
  std::map<std::string, Choice, std::less<>> choices;
  for (const auto& [name, c] : cands) {
    if (!c.ok || c.calls == 0) {
      continue;
    }
    const ir::Type_function_decl& fd = *defined.at(name);
    Choice ch{.saving = kCallSaving * c.calls,
              .has_form = inline_string::has_form(fd, c.param, inline_params)};
    if (ch.has_form) {
      ch.bytes = inline_string::form_bytes(fd, c.param, inline_params, noreturn);
    }
    choices.emplace(name, ch);
  }
  // The bytes the unit spends with the candidates in `set` chosen, less
  // what their calls save.
  const auto cost = [&](const std::set<std::string, std::less<>>& set) {
    std::vector<inline_string::FormBytes> forms = marked;
    long saved = 0;
    for (const auto& name : set) {
      const Choice& ch = choices.at(name);
      saved += ch.saving;
      if (ch.has_form) {
        forms.push_back(ch.bytes);
      }
    }
    return inline_string::unit_form_bytes(forms) - saved;
  };
  // Two choices are tried against choosing none: the candidates whose
  // calls save more than the helper form adds to them, and those that
  // meet the self-contained form's rule and save more than that form
  // adds. The one that makes the unit smallest wins.
  std::set<std::string, std::less<>> with_helpers;
  std::set<std::string, std::less<>> self_contained;
  for (const auto& [name, ch] : choices) {
    if (!ch.has_form || ch.saving > ch.bytes.helper) {
      with_helpers.insert(name);
    }
    if (!ch.has_form || (ch.bytes.meets_rule && ch.saving > ch.bytes.self)) {
      self_contained.insert(name);
    }
  }
  const long none = cost({});
  std::set<std::string, std::less<>> chosen;
  long best = none;
  for (const auto* set : {&with_helpers, &self_contained}) {
    if (!set->empty() && cost(*set) < best) {
      best = cost(*set);
      chosen = *set;
    }
  }
  for (auto& d : prog.declaration) {
    auto* f = std::get_if<ir::FunctionDecl>(&d);
    if (f == nullptr || !chosen.contains(f->function_decl->name)) {
      continue;
    }
    ir::Type_function_decl& fd = *f->function_decl;
    const std::size_t i = cands.at(fd.name).param;
    const auto* ft = as<ir::FunType>(fd.data_type);
    const std::size_t n = ft != nullptr ? ft->params.size() : i + 1;
    if (fd.param_registers.size() < n) {
      fd.param_registers.resize(n);
    }
    fd.param_registers[i] = std::string(inline_string::kInferredMarker);
  }
}

}  // namespace c6502::passes
