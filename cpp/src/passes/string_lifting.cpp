#include "passes/string_lifting.h"

#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "passes/designators.h"
#include "passes/type_checking_types.h"
#include "pyrepr.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::c99_ast;

using Exp = ir::Type_exp;
using Type = ir::Type_data_type;

using type_checking::display_name;
using type_checking::strip_quals;

bool is_char_array(const Type* t) {
  if (t == nullptr) {
    return false;
  }
  const auto* a = std::get_if<ir::Array>(t);
  if (a == nullptr) {
    return false;
  }
  return asdl::isa<ir::Char, ir::SChar, ir::UChar>(strip_quals(*a->element_type));
}

class Lifter {
 public:
  ir::Program lift_program(ir::Program prog) {
    for (auto& decl : prog.declaration) {
      declaration(decl);
    }
    std::vector<ir::Type_declaration> out = std::move(lifted_);
    out.reserve(out.size() + prog.declaration.size());
    for (auto& decl : prog.declaration) {
      out.push_back(std::move(decl));
    }
    prog.declaration = std::move(out);
    return prog;
  }

 private:
  void declaration(ir::Type_declaration& decl) {
    switch (ir::kind(decl)) {
      case ir::Kind_declaration::VarDecl:
        var_decl(std::get<ir::VarDecl>(decl).var_decl);
        return;
      case ir::Kind_declaration::FunctionDecl:
        function_decl(*std::get<ir::FunctionDecl>(decl).function_decl);
        return;
      case ir::Kind_declaration::StructDecl: {
        const auto& sd = std::get<ir::StructDecl>(decl).struct_decl;
        if (!sd.members.empty()) {
          StructLayout layout{.tag = sd.tag, .is_union = sd.is_union, .complete = true};
          for (const auto& m : sd.members) {
            layout.members.push_back(
                MemberInfo{.name = m.name, .type = m.data_type, .alignment = m.alignment});
          }
          structs_.insert_or_assign(sd.tag, std::move(layout));
        }
        return;
      }
    }
  }

  void var_decl(ir::Type_var_decl& vd) {
    types_.insert_or_assign(vd.name, vd.data_type);
    if (!vd.init) {
      return;
    }
    normalize(*vd.init, vd.data_type, display_name(vd.name));
    init(*vd.init, &vd.data_type);
  }

  void normalize(Exp& e, const Type& t, const std::optional<std::string>& what) {
    if (!std::holds_alternative<ir::InitList>(e)) {
      return;
    }
    const designators::Lookup lookup{
        .types = structs_, .type_of = [&](const std::string& name) {
          const auto it = types_.find(name);
          return it == types_.end() ? std::nullopt : std::optional(it->second);
        }};
    e = designators::normalize_initializer(std::move(e), t, lookup, what);
  }

  void init(Exp& e, const Type* declared) {
    if (declared != nullptr) {
      declared = &strip_quals(*declared);
    }
    if (std::holds_alternative<ir::String>(e) &&
        (declared == nullptr || is_char_array(declared))) {
      return;
    }
    if (auto* update = std::get_if<ir::StructUpdate>(&e); update != nullptr && declared != nullptr) {
      exp(*update->base);
      for (auto& item : update->updates) {
        auto& u = std::get<ir::Designation>(item);
        const Type t = designators::designated_type(*declared, u.designators, structs_);
        init(*u.init, &t);
      }
      return;
    }
    auto* list = std::get_if<ir::InitList>(&e);
    if (list == nullptr) {
      exp(e);
      return;
    }
    if (is_char_array(declared) && list->items.size() == 1 &&
        std::holds_alternative<ir::String>(list->items[0])) {
      // `char s[] = {"abc"};` is `char s[] = "abc";` (C99 §6.7.8p14).
      Exp only = std::move(list->items[0]);
      e = std::move(only);
      return;
    }
    if (declared != nullptr) {
      if (const auto* a = std::get_if<ir::Array>(declared)) {
        const Type& elem = *a->element_type;
        for (auto& item : list->items) {
          init(item, &elem);
        }
        return;
      }
      if (asdl::isa<ir::Structure, ir::Union>(*declared)) {
        struct_list(*list, *declared);
        return;
      }
      exp(e);
      return;
    }
    for (auto& item : list->items) {
      if (std::holds_alternative<ir::String>(item)) {
        continue;
      }
      if (std::holds_alternative<ir::InitList>(item)) {
        init(item, nullptr);
      } else {
        exp(item);
      }
    }
  }

  void struct_list(ir::InitList& list, const Type& declared) {
    const std::string& tag = std::holds_alternative<ir::Structure>(declared)
                                 ? std::get<ir::Structure>(declared).tag
                                 : std::get<ir::Union>(declared).tag;
    const StructLayout* layout = structs_.find(tag);
    const std::vector<MemberInfo>* members = layout == nullptr ? nullptr : &layout->members;
    std::vector<MemberInfo> chosen;
    if (members != nullptr && std::holds_alternative<ir::Union>(declared)) {
      for (const auto& m : *members) {
        if (list.union_member && m.name == *list.union_member) {
          chosen.push_back(m);
        }
      }
      if (chosen.empty()) {
        chosen.push_back(members->front());
      }
      members = &chosen;
    }
    for (std::size_t i = 0; i < list.items.size(); ++i) {
      const Type* m_type =
          members != nullptr && i < members->size() ? &(*members)[i].type : nullptr;
      init(list.items[i], m_type);
    }
  }

  void function_decl(ir::Type_function_decl& fd) {
    types_.insert_or_assign(fd.name, fd.data_type);
    if (fd.body) {
      const auto& params = std::get<ir::FunType>(fd.data_type).params;
      for (std::size_t i = 0; i < fd.params.size() && i < params.size(); ++i) {
        types_.insert_or_assign(fd.params[i], params[i]);
      }
      block(**fd.body);
    }
  }

  void block(ir::Type_block& b) {
    for (auto& item : std::get<ir::Block>(b).block_item) {
      if (auto* s = std::get_if<ir::S>(&item)) {
        statement(*s->statement);
      } else {
        declaration(*std::get<ir::D>(item).declaration);
      }
    }
  }

  void statement(ir::Type_statement& stmt) {
    switch (ir::kind(stmt)) {
      case ir::Kind_statement::Return: {
        auto& r = std::get<ir::Return>(stmt);
        if (r.exp) {
          exp(*r.exp);
        }
        return;
      }
      case ir::Kind_statement::Expression:
        exp(std::get<ir::Expression>(stmt).exp);
        return;
      case ir::Kind_statement::IfStmt: {
        auto& i = std::get<ir::IfStmt>(stmt);
        exp(i.condition);
        statement(*i.then_clause);
        if (i.else_clause) {
          statement(**i.else_clause);
        }
        return;
      }
      case ir::Kind_statement::Compound:
        block(*std::get<ir::Compound>(stmt).block);
        return;
      case ir::Kind_statement::WhileStmt: {
        auto& w = std::get<ir::WhileStmt>(stmt);
        exp(w.condition);
        statement(*w.body);
        return;
      }
      case ir::Kind_statement::DoWhileStmt: {
        auto& d = std::get<ir::DoWhileStmt>(stmt);
        statement(*d.body);
        exp(d.condition);
        return;
      }
      case ir::Kind_statement::ForStmt: {
        auto& f = std::get<ir::ForStmt>(stmt);
        if (auto* decls = std::get_if<ir::InitDecl>(&f.init)) {
          for (auto& vd : decls->var_decls) {
            var_decl(vd);
          }
        } else {
          auto& ie = std::get<ir::InitExp>(f.init);
          if (ie.exp) {
            exp(*ie.exp);
          }
        }
        if (f.condition) {
          exp(*f.condition);
        }
        if (f.post_clause) {
          exp(*f.post_clause);
        }
        statement(*f.body);
        return;
      }
      case ir::Kind_statement::SwitchStmt: {
        auto& s = std::get<ir::SwitchStmt>(stmt);
        exp(s.control);
        statement(*s.body);
        return;
      }
      case ir::Kind_statement::CaseStmt: {
        auto& c = std::get<ir::CaseStmt>(stmt);
        exp(c.value);
        statement(*c.body);
        return;
      }
      case ir::Kind_statement::DefaultStmt:
        statement(*std::get<ir::DefaultStmt>(stmt).body);
        return;
      case ir::Kind_statement::LabeledStmt:
        statement(*std::get<ir::LabeledStmt>(stmt).statement);
        return;
      case ir::Kind_statement::Goto:
      case ir::Kind_statement::BreakStmt:
      case ir::Kind_statement::ContinueStmt:
      case ir::Kind_statement::Null:
        return;
    }
  }

  void exp(Exp& e) {
    switch (ir::kind(e)) {
      case ir::Kind_exp::String: {
        std::string s = std::move(std::get<ir::String>(e).str);
        e = mint(std::move(s));
        return;
      }
      case ir::Kind_exp::Constant:
      case ir::Kind_exp::Var:
      case ir::Kind_exp::SizeOfType:
        return;
      case ir::Kind_exp::Cast:
        exp(*std::get<ir::Cast>(e).exp);
        return;
      case ir::Kind_exp::Unary:
        exp(*std::get<ir::Unary>(e).exp);
        return;
      case ir::Kind_exp::Binary: {
        auto& b = std::get<ir::Binary>(e);
        exp(*b.left);
        exp(*b.right);
        return;
      }
      case ir::Kind_exp::Assignment: {
        auto& a = std::get<ir::Assignment>(e);
        exp(*a.lval);
        exp(*a.rval);
        return;
      }
      case ir::Kind_exp::CompoundAssignment: {
        auto& a = std::get<ir::CompoundAssignment>(e);
        exp(*a.lval);
        exp(*a.rval);
        return;
      }
      case ir::Kind_exp::Postfix:
        exp(*std::get<ir::Postfix>(e).operand);
        return;
      case ir::Kind_exp::Prefix:
        exp(*std::get<ir::Prefix>(e).operand);
        return;
      case ir::Kind_exp::Conditional: {
        auto& c = std::get<ir::Conditional>(e);
        exp(*c.condition);
        exp(*c.true_clause);
        exp(*c.false_clause);
        return;
      }
      case ir::Kind_exp::Comma: {
        auto& c = std::get<ir::Comma>(e);
        exp(*c.left);
        exp(*c.right);
        return;
      }
      case ir::Kind_exp::FunctionCall:
        for (auto& a : std::get<ir::FunctionCall>(e).args) {
          exp(a);
        }
        return;
      case ir::Kind_exp::IndirectCall: {
        auto& c = std::get<ir::IndirectCall>(e);
        exp(*c.callee);
        for (auto& a : c.args) {
          exp(a);
        }
        return;
      }
      case ir::Kind_exp::Dereference:
        exp(*std::get<ir::Dereference>(e).exp);
        return;
      case ir::Kind_exp::AddressOf:
        exp(*std::get<ir::AddressOf>(e).exp);
        return;
      case ir::Kind_exp::Subscript: {
        auto& s = std::get<ir::Subscript>(e);
        exp(*s.array);
        exp(*s.index);
        return;
      }
      case ir::Kind_exp::InitList:
        for (auto& item : std::get<ir::InitList>(e).items) {
          exp(item);
        }
        return;
      case ir::Kind_exp::Designation:
        exp(*std::get<ir::Designation>(e).init);
        return;
      case ir::Kind_exp::StructUpdate: {
        auto& u = std::get<ir::StructUpdate>(e);
        exp(*u.base);
        for (auto& update : u.updates) {
          exp(update);
        }
        return;
      }
      case ir::Kind_exp::SizeOfExp:
        exp(*std::get<ir::SizeOfExp>(e).exp);
        return;
      case ir::Kind_exp::CompoundLiteral: {
        auto& c = std::get<ir::CompoundLiteral>(e);
        normalize(*c.init, c.target_type, std::nullopt);
        init(*c.init, &c.target_type);
        return;
      }
      case ir::Kind_exp::Dot:
        exp(*std::get<ir::Dot>(e).operand);
        return;
      case ir::Kind_exp::Arrow:
        exp(*std::get<ir::Arrow>(e).operand);
        return;
    }
  }

  Exp mint(std::string s) {
    // The name has no leading `.`, since dasm treats a name that starts
    // with one as a local label of the function emitted before it.
    std::string name = "str@" + std::to_string(counter_++);
    const auto size = static_cast<long long>(pyrepr::code_points(s).size()) + 1;
    lifted_.push_back(ir::VarDecl{.var_decl = ir::Type_var_decl{
                                      .name = name,
                                      .init = Exp(ir::String{.str = std::move(s)}),
                                      .data_type = ir::Array{.element_type = ir::Char{},
                                                             .size = size},
                                      .storage_class = ir::Static{},
                                  }});
    return ir::Var{.name = std::move(name)};
  }

  int counter_ = 0;
  std::vector<ir::Type_declaration> lifted_;
  // The structs and unions with a body seen so far, without their sizes
  // and offsets.
  TypeTable structs_;
  // The declared types of the objects, parameters, and functions seen so
  // far. Identifier resolution has given each a name of its own.
  std::unordered_map<std::string, Type> types_;
};

}  // namespace

c99_ast::Program lift_strings(c99_ast::Program prog) {
  return Lifter().lift_program(std::move(prog));
}

}  // namespace c6502::passes
