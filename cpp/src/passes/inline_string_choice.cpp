#include "passes/inline_string_choice.h"

#include <functional>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "parser_descent.h"
#include "passes/inline_string.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::c99_ast;
using ::c6502::asdl::as;

// The bytes of the two runtime helpers, `inline_str_arg` and
// `inline_str_ret` (rtlib/helpers.cpp), which a program with no other
// inline-string function links in for the chosen ones.
constexpr long kHelperBytes = 16 + 39;
// The bytes a call saves: the two immediate loads of the literal's
// address into A and X, or more when the parameter would be in a slot.
constexpr long kCallSaving = 4;
// The bytes the function spends: the JSR to `inline_str_arg` as it
// starts, and one to `inline_str_ret` before each return.
constexpr long kJsrBytes = 3;

struct Candidate {
  std::size_t param = 0;
  long calls = 0;
  bool ok = true;
};

// Returns how many returns the body `block` has, counting the fall off
// its end when its last statement isn't a `return`.
long returns_of(const ir::Type_block& block) {
  long n = 0;
  std::function<void(const ir::Type_statement&)> stmt;
  std::function<void(const ir::Type_block&)> blk = [&](const ir::Type_block& b) {
    for (const auto& item : std::get<ir::Block>(b).block_item) {
      if (const auto* s = as<ir::S>(item)) {
        stmt(*s->statement);
      }
    }
  };
  stmt = [&](const ir::Type_statement& s) {
    if (as<ir::Return>(s) != nullptr) {
      ++n;
    } else if (const auto* i = as<ir::IfStmt>(s)) {
      stmt(*i->then_clause);
      if (i->else_clause) {
        stmt(**i->else_clause);
      }
    } else if (const auto* c = as<ir::Compound>(s)) {
      blk(*c->block);
    } else if (const auto* w = as<ir::WhileStmt>(s)) {
      stmt(*w->body);
    } else if (const auto* d = as<ir::DoWhileStmt>(s)) {
      stmt(*d->body);
    } else if (const auto* f = as<ir::ForStmt>(s)) {
      stmt(*f->body);
    } else if (const auto* sw = as<ir::SwitchStmt>(s)) {
      stmt(*sw->body);
    } else if (const auto* cs = as<ir::CaseStmt>(s)) {
      stmt(*cs->body);
    } else if (const auto* ds = as<ir::DefaultStmt>(s)) {
      stmt(*ds->body);
    } else if (const auto* l = as<ir::LabeledStmt>(s)) {
      stmt(*l->statement);
    }
  };
  blk(block);
  const auto& items = std::get<ir::Block>(block).block_item;
  const ir::S* last = items.empty() ? nullptr : as<ir::S>(items.back());
  if (last == nullptr || as<ir::Return>(*last->statement) == nullptr) {
    ++n;
  }
  return n;
}

}  // namespace

void choose_inline_strings(ir::Program& prog) {
  std::map<std::string, std::string, std::less<>> literal_text;
  bool helpers_linked = false;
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
      if (inline_string::param_index(fd)) {
        helpers_linked = true;
      }
      const bool is_static = fd.storage_class && as<ir::Static>(*fd.storage_class) != nullptr;
      if (fd.body && is_static && fd.name != "main") {
        defined.emplace(fd.name, &fd);
      }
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
  // The functions whose calls save more than the function spends, and,
  // when no other function of the unit links the helpers in, only if
  // together they save more than the helpers' bytes too.
  std::set<std::string, std::less<>> chosen;
  long total = 0;
  for (const auto& [name, c] : cands) {
    if (!c.ok || c.calls == 0) {
      continue;
    }
    const long gain = kCallSaving * c.calls - kJsrBytes - kJsrBytes * returns_of(**defined.at(name)->body);
    if (gain > 0) {
      chosen.insert(name);
      total += gain;
    }
  }
  if (chosen.empty() || (!helpers_linked && total <= kHelperBytes)) {
    return;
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
