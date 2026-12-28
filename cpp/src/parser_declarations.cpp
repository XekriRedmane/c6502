// The declarations part of the parser's descent (parser_descent.h):
// declarations, declarators, specifiers, typedef names, struct, union,
// and enum, attributes, `auto`, `typeof`, and `constexpr`.
//
// Each `parse_*` function takes the tokens of one construct of the C
// grammar and runs the construct's action when it has taken the
// construct's last token, which is when an LALR parser reduces it.
// parser_specifiers.cpp holds the checks of specifiers and attributes
// that the actions share, and parser_declarators.cpp the walks over
// declarator trees.
#include <algorithm>
#include <exception>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <variant>

#include "bit_precise.h"
#include "lexer.h"
#include "parser_declarations.h"
#include "passes/type_checker.h"
#include "passes/type_checking_types.h"
#include "pyrepr.h"

namespace c6502::parser {

namespace ir = c99_ast;
namespace tct = passes::type_checking;

namespace {

using AttrList = std::vector<std::pair<std::string, AttributeArg>>;

std::string repr(std::string_view s) { return pyrepr::string(s); }

// Returns the name of the constructor of the type `t`.
std::string class_name(const Type& t) {
  const std::string r = asdl::py_repr(t);
  return r.substr(0, r.find('('));
}

// What `begin_declarator` and `init_declarator` give `var_decl`: the
// declarator, the initializer, the attributes after the declarator's
// name, the struct/union tags a typedef's type introduces in this scope,
// and the type `auto` inferred. For an object or a function, `applied`
// is the declarator applied to the specifiers' type at the end of the
// declarator, where its array sizes are folded, or `apply_error` is what
// that threw, which `var_decl` throws in its turn. `scope` is the scope
// the name went into.
struct InitDecl {
  Declarator declarator;
  std::optional<Exp> init;
  std::optional<Attributes> postfix;
  std::vector<std::pair<std::string, bool>> forward_tags;
  std::optional<Type> inferred;
  std::optional<Applied> applied;
  std::exception_ptr apply_error;
  ScopePtr scope;
};

// The value of `enumerator_list` so far: the last constant's value, and
// the lowest and highest.
struct EnumValues {
  asdl::Int last = 0;
  asdl::Int lowest = 0;
  asdl::Int highest = 0;
};

// The c6502 attributes, in sorted order for the message that lists
// them.
const std::vector<std::string_view>& c6502_attribute_names() {
  static const std::vector<std::string_view> kNames = {
      "address", "inline_arg", "keep",    "preserves_x", "preserves_y", "return_bool_in_carry",
      "save_hardware_stack", "section", "unroll",      "zeropage",    "zp_abi"};
  return kNames;
}

bool is_c6502_attribute(std::string_view name) {
  const auto& names = c6502_attribute_names();
  return std::find(names.begin(), names.end(), name) != names.end() || name.starts_with("in_");
}

// C23 §6.7.13.2 lets `__name__` spell a standard attribute `name`, and
// implementations do the same for their prefixes and attributes, so
// `[[__c6502__::__zp_abi__]]` is `[[c6502::zp_abi]]`.
std::string normalized_attribute_name(const std::string& name) {
  if (name.size() > 4 && name.starts_with("__") && name.ends_with("__")) {
    return name.substr(2, name.size() - 4);
  }
  return name;
}

// The binding of an object, function, or parameter of type `data_type`
// (none when the parser couldn't work it out), with its value when it's
// a named constant.
Binding object_binding(const std::optional<Type>& data_type,
                       std::optional<std::pair<Type, passes::ValueTree>> constant = std::nullopt) {
  Binding b;
  if (!data_type && !constant) {
    return b;
  }
  b.constant = std::move(constant);
  b.object_type = data_type;
  return b;
}

Spec token_spec(const lark::Token& tok) {
  Spec s;
  s.kind = Spec::Kind::kToken;
  s.type = tok.type;
  s.text = tok.value;
  // `_Bool` is the same type as `bool` (C23 §6.4.1), so it becomes a BOOL
  // token that keeps its spelling for messages.
  if (tok.type == terminals().ALT_BOOL) {
    s.type = terminals().BOOL;
  }
  return s;
}

bool is_simple_type_keyword(const Terminals& t, int k) {
  return k == t.INT || k == t.LONG || k == t.SHORT || k == t.SIGNED || k == t.UNSIGNED ||
         k == t.FLOAT || k == t.DOUBLE || k == t.CHAR || k == t.BOOL || k == t.ALT_BOOL ||
         k == t.VOID;
}

bool is_storage_keyword(const Terminals& t, int k) {
  return k == t.STATIC || k == t.EXTERN || k == t.REGISTER || k == t.TYPEDEF ||
         k == t.CONSTEXPR || k == t.THREAD_LOCAL || k == t.ALT_THREAD_LOCAL || k == t.AUTO ||
         k == t.INLINE;
}

// Records a declaration of the function `name` with the specifiers of
// `split` in `ctx.function_specs`. A definition is always at file scope.
void note_function(ParseContext& ctx, const std::string& name, const SplitSpecs& split,
                   bool definition) {
  ParseContext::FunctionSpecs& f = ctx.function_specs[name];
  f.any_inline = f.any_inline || split.is_inline;
  if (definition || ctx.scopes.size() == 1) {
    f.all_inline = f.all_inline && split.is_inline;
    f.any_extern = f.any_extern || split.storage == Storage::kExtern;
    f.any_static = f.any_static || split.storage == Storage::kStatic;
  }
  f.defined = f.defined || definition;
}

// Returns whether `specs` define a struct or a union.
bool defines_struct(const std::vector<Spec>& specs) {
  return std::any_of(specs.begin(), specs.end(), [](const Spec& s) {
    return s.kind == Spec::Kind::kTag && s.defines;
  });
}

// Pops the specifiers of the declaration whose action runs, which its
// `decl_specs` pushed.
std::vector<Spec> consume_specifiers(ParseContext& ctx) {
  if (ctx.decl_specs.empty()) {
    throw InternalError("parser: the stack of declaration specifiers is empty");
  }
  std::shared_ptr<DeclSpecs> top = ctx.decl_specs.back();
  ctx.decl_specs.pop_back();
  return top->specs;
}

// Declares the enum tag `tag` in the current scope with the type
// `data_type`, which is its fixed underlying type when `fixed`. A tag may
// be declared again in the same scope only with a compatible type, fixed
// in both declarations or in neither (C23 §6.7.3.3, §6.2.7p1). Two
// integer types are compatible only when they're the same type, so the
// types are compared for equality.
void declare_enum_tag(ParseContext& ctx, const std::string& tag, const Type& data_type,
                      bool fixed) {
  Scope& scope = *ctx.scopes.back();
  if (scope.tags.contains(tag)) {
    throw ParserError(repr(tag) +
                      " is a struct or union tag in this scope, so it can't be an enum tag too");
  }
  EnumTag* old = scope.enum_tags.find(tag);
  if (old == nullptr) {
    scope.enum_tags.insert_or_assign(
        tag, EnumTag{.data_type = data_type, .fixed = fixed, .constants = {}});
    return;
  }
  if (fixed && !old->fixed) {
    throw ParserError("enum " + repr(tag) +
                      " was defined without a fixed underlying type, so it can't be declared "
                      "again with one (C23 §6.7.3.3)");
  }
  if (old->fixed && !fixed) {
    const std::string c = tct::c_type(old->data_type);
    throw ParserError("enum " + repr(tag) + " was declared with the fixed underlying type `" + c +
                      "`, so its definition must give that type too, as in `enum " + tag + " : " +
                      c + " { ... }` (C23 §6.7.3.3)");
  }
  if (!(old->data_type == data_type)) {
    throw ParserError("enum " + repr(tag) + " was declared with the underlying type `" +
                      tct::c_type(old->data_type) + "`, and here with `" +
                      tct::c_type(data_type) +
                      "`, which isn't compatible with it (C23 §6.7.3.3)");
  }
}

// Throws the error of a second definition of the enum `tag` in one scope
// that isn't the same as the first. `difference` says how they differ.
[[noreturn]] void fail_enum_definition(const std::string& tag, const std::string& difference) {
  throw ParserError("enum " + repr(tag) + " is defined twice in this scope, which takes the same " +
                    "constants with the same values both times (C23 §6.7.3.4p1), and " +
                    difference);
}

// Returns whether the struct or union bodies `a` and `b`, which define one
// tag in one scope, have the same members, so that they define the same
// type (C23 §6.7.3.4p1, §6.2.7p1). `bodies` holds the body of each
// anonymous member's type. Such a member is compared by its own members,
// since each definition without a tag makes a type of its own.
bool same_members(const ir::Type_struct_decl& a, const ir::Type_struct_decl& b,
                  const std::vector<std::pair<ScopePtr, ir::Type_struct_decl>>& bodies) {
  if (a.is_union != b.is_union || a.members.size() != b.members.size()) {
    return false;
  }
  const auto body_of = [&](const Type& type) -> const ir::Type_struct_decl* {
    const std::string* tag = nullptr;
    if (const auto* s = std::get_if<ir::Structure>(&type)) {
      tag = &s->tag;
    } else if (const auto* u = std::get_if<ir::Union>(&type)) {
      tag = &u->tag;
    }
    const auto it = std::find_if(bodies.begin(), bodies.end(), [&](const auto& entry) {
      return tag != nullptr && entry.second.tag == *tag;
    });
    return it == bodies.end() ? nullptr : &it->second;
  };
  for (std::size_t i = 0; i < a.members.size(); ++i) {
    const ir::Type_member_decl& m = a.members[i];
    const ir::Type_member_decl& n = b.members[i];
    if (m.name != n.name || m.alignment != n.alignment) {
      return false;
    }
    if (m.data_type == n.data_type) {
      continue;
    }
    if (!tct::is_anonymous_member(m.name) ||
        tct::is_const_qualified(m.data_type) != tct::is_const_qualified(n.data_type) ||
        tct::is_volatile_qualified(m.data_type) != tct::is_volatile_qualified(n.data_type)) {
      return false;
    }
    const ir::Type_struct_decl* inner_a = body_of(unqualified(m.data_type));
    const ir::Type_struct_decl* inner_b = body_of(unqualified(n.data_type));
    if (inner_a == nullptr || inner_b == nullptr || !same_members(*inner_a, *inner_b, bodies)) {
      return false;
    }
  }
  return true;
}

// The least and greatest values of the integer type `t`, an enum's
// underlying type. Plain `char` is unsigned in c6502.
std::pair<asdl::Int, asdl::Int> integer_range(const Type& t) {
  if (std::holds_alternative<ir::Bool>(t)) {
    return {0, 1};
  }
  const int bits = tct::int_bits(t);
  if (tct::is_signed(t)) {
    return {-(asdl::Int(1) << (bits - 1)), (asdl::Int(1) << (bits - 1)) - 1};
  }
  return {0, (asdl::Int(1) << bits) - 1};
}

bool is_enum_underlying_type(const Type& t) {
  switch (ir::kind(t)) {
    case ir::Kind_data_type::Bool:
    case ir::Kind_data_type::Char:
    case ir::Kind_data_type::SChar:
    case ir::Kind_data_type::UChar:
    case ir::Kind_data_type::Short:
    case ir::Kind_data_type::UShort:
    case ir::Kind_data_type::Int:
    case ir::Kind_data_type::UInt:
    case ir::Kind_data_type::Long:
    case ir::Kind_data_type::ULong:
    case ir::Kind_data_type::LongLong:
    case ir::Kind_data_type::ULongLong:
      return true;
    default:
      return false;
  }
}

// The type specifiers, the qualifier tokens, and the alignment of a
// specifier-qualifier list, which `type_name` and `struct_declaration`
// split apart.
SplitSpecQuals split_specifier_qualifiers(const std::vector<Spec>& leaves) {
  SplitSpecQuals out;
  for (const Spec& s : leaves) {
    if (s.kind == Spec::Kind::kAlign) {
      if (!out.alignment) {
        out.align_keyword = s.text;
      }
      out.alignment = add_alignment(out.alignment, s);
    } else if (s.kind != Spec::Kind::kToken || is_type_specifier_type(s.type)) {
      out.type_specs.push_back(s);
    } else if (is_type_qualifier_type(s.type)) {
      out.qualifiers.push_back(s.type);
    }
  }
  return out;
}

class Declarations {
 public:
  explicit Declarations(Descent& p) : p_(p), t_(p.t), ctx_(p.ctx()) {}

  DeclList declaration(std::optional<Attributes> prefix);
  DeclList var_decl(std::optional<Attributes> prefix);
  Type type_name(TypeNameAlign* align);

 private:
  // --- Specifiers ---
  // The specifier list of a declaration, a parameter among them, or the
  // specifier-qualifier list of a member or a type name, neither of which
  // takes storage-class specifiers.
  enum class ListOf { kDeclaration, kMember, kTypeName };
  std::vector<Spec> specifier_list(ListOf list, std::optional<Spec> first,
                                   std::optional<lark::Token> first_token);
  std::shared_ptr<DeclSpecs> decl_specs(std::optional<Spec> first,
                                        std::optional<lark::Token> first_token);
  Spec typedef_name();
  Spec typeof_specifier();
  Spec bitint_specifier();
  Spec alignment_specifier();
  Spec struct_or_union_specifier(ListOf list);
  void check_struct_decl(const ir::Type_struct_decl& sd);
  std::optional<Spec> enum_specifier(bool allow_tag_decl);
  Type enum_type_specifier();
  void enumerator_list();
  std::vector<MemberSpec> struct_declaration();
  void static_assert_decl();

  // --- Declarators ---
  enum class Mode { kNamed, kAbstract, kEither };
  Declarator declarator(Mode mode);
  std::vector<std::vector<lark::Token>> pointer();
  Suffix array_suffix();
  FunctionSuffix function_suffix(bool abstract);
  void parameter_type_list(FunctionSuffix& f, std::optional<lark::Token> first);
  Param parameter_declaration(std::optional<lark::Token> first);
  void declarator_action(const Declarator& d);

  // --- Declarations ---
  DeclList after_specifiers(std::optional<Attributes> prefix, bool function_allowed);
  DeclList tag_only_decl(const std::optional<Attributes>& prefix);
  DeclList function_decl(const std::optional<Attributes>& prefix, const Declarator& d,
                         ir::Block block);
  InitDecl begin_declarator(Declarator d);
  void init_declarator(InitDecl& id, std::optional<Exp> init);
  DeclList var_decl_action(std::optional<Attributes> prefix, std::vector<InitDecl>& inits);
  Type inferred_type(const SplitSpecs& marker, const Declarator& d,
                     const std::optional<Exp>& init, bool constexpr_);

  Descent& p_;
  const Terminals& t_;
  ParseContext& ctx_;
};

// --- Specifiers ---

std::vector<Spec> Declarations::specifier_list(ListOf list, std::optional<Spec> first,
                                               std::optional<lark::Token> first_token) {
  std::vector<Spec> specs;
  if (first_token) {
    specs.push_back(token_spec(*first_token));
  }
  if (first) {
    specs.push_back(std::move(*first));
  }
  while (true) {
    const int k = p_.kind();
    if (is_type_qualifier_type(k) || is_simple_type_keyword(t_, k) ||
        (list == ListOf::kDeclaration && is_storage_keyword(t_, k))) {
      specs.push_back(token_spec(p_.take()));
    } else if (k == t_.BITINT) {
      specs.push_back(bitint_specifier());
    } else if (k == t_.ALIGNAS || k == t_.ALT_ALIGNAS) {
      specs.push_back(alignment_specifier());
    } else if (k == t_.STRUCT || k == t_.UNION) {
      specs.push_back(struct_or_union_specifier(list));
    } else if (k == t_.ENUM) {
      specs.push_back(*enum_specifier(false));
    } else if (k == t_.TYPEDEF_NAME) {
      specs.push_back(typedef_name());
    } else if (k == t_.TYPEOF || k == t_.TYPEOF_UNQUAL) {
      specs.push_back(typeof_specifier());
    } else {
      break;
    }
  }
  if (specs.empty()) {
    p_.unexpected("a specifier list");
  }
  return specs;
}

std::shared_ptr<DeclSpecs> Declarations::decl_specs(std::optional<Spec> first,
                                                    std::optional<lark::Token> first_token) {
  auto specs = std::make_shared<DeclSpecs>();
  specs->specs =
      specifier_list(ListOf::kDeclaration, std::move(first), std::move(first_token));
  // The specifiers of a declaration go on the parser's stack, so
  // `init_declarator` sees them, and the declaration that consumes them
  // pops them. `struct foo;` declares the tag foo in this scope, even if
  // an outer scope declares one too (C99 §6.7.2.3p7). The parser reduces
  // `decl_specs` when it sees the `;`.
  if (ctx_.recent.second == t_.SEMICOLON && specs->specs.size() == 1 &&
      specs->specs[0].kind == Spec::Kind::kTag && !specs->specs[0].defines) {
    Spec& s = specs->specs[0];
    s.tag = ctx_.declare_tag(source_tag(s.tag));
    if (ctx_.scopes.back()->parameter_tags.contains(s.tag)) {
      s.parameter_tag = true;
      check_struct_decl(ir::Type_struct_decl{.tag = s.tag, .is_union = s.is_union});
    }
  }
  ctx_.decl_specs.push_back(specs);
  return specs;
}

Spec Declarations::typedef_name() {
  const lark::Token tok = p_.expect(t_.TYPEDEF_NAME);
  return p_.action("typedef_name", [&] {
    // A use of a typedef name as a type specifier. The type goes in its
    // place, copied, so no two declarations share nodes.
    const std::string& name = tok.value;
    const Binding* binding = ctx_.lookup(name);
    if (binding == nullptr || !binding->is_typedef()) {
      throw InternalError("parser: " + name + " isn't a typedef name");
    }
    Spec s;
    s.kind = Spec::Kind::kTypedef;
    s.type = t_.TYPEDEF_NAME;
    s.name = name;
    s.data_type = binding->data_type;
    s.enumerated = binding->enumerated;
    return s;
  });
}

Spec Declarations::typeof_specifier() {
  const lark::Token keyword = p_.take();
  p_.expect(t_.LPAREN);
  std::optional<Type> type_operand;
  std::optional<Exp> exp_operand;
  if (p_.at_type_name()) {
    type_operand = type_name(nullptr);
  } else {
    exp_operand = p_.parse_exp();
  }
  p_.expect(t_.RPAREN);
  return p_.action("typeof_specifier", [&] {
    // The type a typeof specifier names (C23 §6.7.3.6): the operand
    // itself when it's a type, and otherwise the type of the expression,
    // which the type checker works out on a copy that has the types of
    // the names in scope. With `typeof_unqual` the type loses its
    // qualifiers, and an array's elements lose theirs. The operand isn't
    // evaluated, since c6502 has no variably modified types.
    const bool unqual = keyword.type == t_.TYPEOF_UNQUAL;
    Type type = type_operand ? *type_operand : p_.expression_type(*exp_operand, keyword.value);
    if (unqual) {
      type = unqualified_type(type);
    }
    Spec s;
    s.kind = Spec::Kind::kTypeof;
    s.type = t_.TYPEDEF_NAME;
    s.name = "`" + keyword.value + "`";
    s.data_type = std::move(type);
    return s;
  });
}

Spec Declarations::bitint_specifier() {
  p_.expect(t_.BITINT);
  p_.expect(t_.LPAREN);
  const Exp width_exp = p_.parse_constant_exp();
  p_.expect(t_.RPAREN);
  return p_.action("bitint_specifier", [&] {
    // N is an integer constant expression (C23 §6.7.3.1p4), folded here
    // as an array size is, and at most BITINT_MAXWIDTH. The least N
    // depends on `signed` or `unsigned`, which `resolve_data_type`
    // checks.
    asdl::Int width = 0;
    try {
      width = p_.fold_integer_constant(width_exp);
    } catch (const ParserError& e) {
      throw ParserError(
          std::string("the width N of _BitInt(N) must be an integer constant expression (C23 "
                      "§6.7.3.1p4): ") +
          e.what());
    }
    if (width > bit_precise::kBitIntMaxWidth) {
      throw ParserError("the width of _BitInt can be at most BITINT_MAXWIDTH, " +
                        std::to_string(bit_precise::kBitIntMaxWidth) + ", and it's " +
                        pyrepr::integer(width) + " (C23 §6.7.3.1p4)");
    }
    Spec s;
    s.kind = Spec::Kind::kBitInt;
    s.type = t_.BITINT;
    s.width = width;
    return s;
  });
}

Spec Declarations::alignment_specifier() {
  const lark::Token keyword = p_.take();
  p_.expect(t_.LPAREN);
  std::optional<Type> type_operand;
  std::optional<Exp> exp_operand;
  if (p_.at_type_name()) {
    type_operand = type_name(nullptr);
  } else {
    exp_operand = p_.parse_constant_exp();
  }
  p_.expect(t_.RPAREN);
  return p_.action("alignment_specifier", [&] {
    // `alignas(T)` is `alignas(alignof(T))` (C23 §6.7.6p6). The constant
    // form's value is 0, which has no effect, or a power of two (C23
    // §6.2.8p4), and c6502's extended alignments go up to 32768, the
    // largest that more than one 6502 address meets.
    Spec s;
    s.kind = Spec::Kind::kAlign;
    s.type = keyword.type;
    s.text = keyword.value;
    if (type_operand) {
      s.alignment = p_.alignof_type(*type_operand, keyword.value);
      return s;
    }
    asdl::Int value = 0;
    try {
      value = p_.fold_integer_constant(*exp_operand);
    } catch (const ParserError& e) {
      throw ParserError("the operand of `" + keyword.value +
                        "` must be a type name or an integer constant expression (C23 "
                        "§6.7.6p3): " +
                        e.what());
    }
    const std::string given =
        "`" + keyword.value + "(" + pyrepr::integer(value) + ")` gives the alignment " +
        pyrepr::integer(value);
    if (value < 0 || (value & (value - 1)) != 0) {
      throw ParserError(given +
                        ", and an alignment is 0, which has no effect, or a power of two (C23 "
                        "§6.2.8p4, §6.7.6p3)");
    }
    if (value > 32768) {
      throw ParserError(given +
                        ", and c6502 takes alignments up to 32768, the largest that more than "
                        "one address in the 6502's 64K meets (C23 §6.2.8p3 leaves the extended "
                        "alignments to the implementation)");
    }
    s.alignment = value;
    return s;
  });
}

// Checks `sd` with the type checker's rules for a declaration of a
// struct or a union. The type checker checks what's in the AST again
// later, but the parser may fold an expression that uses the type before
// that, and it would then report the fold's error, that the type is
// incomplete, and never the body's.
void Declarations::check_struct_decl(const ir::Type_struct_decl& sd) {
  tct::TypeChecker checker =
      p_.checker_with_named_constants(ir::Constant{.const_ = ir::ConstInt{}});
  ir::Type_struct_decl copy = sd;
  try {
    checker.check_struct_decl(copy);
  } catch (const CompileError& e) {
    throw CompileError(e.python_type(), with_source_tags(e.what()));
  }
}

Spec Declarations::struct_or_union_specifier(ListOf list) {
  const lark::Token kw = p_.take();
  const bool is_union = kw.type == t_.UNION;
  std::optional<Attributes> attrs;
  if (p_.at(t_.ATTR_OPEN)) {
    attrs = p_.parse_attribute_specifier_seq();
  }
  std::optional<lark::Token> tag_token;
  if (p_.at(t_.IDENTIFIER)) {
    tag_token = p_.take();
  }
  const std::string kind = is_union ? "union" : "struct";
  std::string tag;
  std::string ast_tag;
  std::optional<std::vector<std::vector<MemberSpec>>> members;
  if (tag_token) {
    tag = tag_token->value;
  }
  if (p_.at(t_.LBRACE)) {
    // The tag is missing only with a body: `struct { ... }` gets a tag
    // of its own that no source tag can spell, so it's a distinct type.
    if (!tag_token) {
      ctx_.anonymous_tags += 1;
      tag = "__anonymous_" + kind + "_" + std::to_string(ctx_.anonymous_tags);
    }
    // A body declares the tag in this scope, hiding any outer declaration
    // of it, from just after the tag on (C23 §6.2.1p7), so the members
    // can point to the new type.
    ast_tag = ctx_.declare_tag(tag);
    if (std::find(ctx_.open_bodies.begin(), ctx_.open_bodies.end(), ast_tag) !=
        ctx_.open_bodies.end()) {
      throw ParserError(kind + " " + repr(tag) +
                        " is defined inside its own definition (C23 §6.7.3.4p1)");
    }
    ctx_.open_bodies.push_back(ast_tag);
    p_.take();
    members.emplace();
    do {
      members->push_back(struct_declaration());
    } while (!p_.at(t_.RBRACE));
    p_.take();
    ctx_.open_bodies.pop_back();
  } else if (!tag_token) {
    p_.unexpected("a struct or union specifier");
  }
  return p_.action(is_union ? "union_specifier" : "struct_specifier", [&] {
    no_c6502_attributes(attrs, "tag", is_union ? "a union" : "a struct");
    if (!members && ctx_.tag_is_enum(tag).value_or(false)) {
      throw ParserError(repr(tag) + " is an enum tag, not a " + kind + " tag");
    }
    if (members && ctx_.scopes.back()->enum_tags.contains(tag)) {
      throw ParserError(repr(tag) + " is an enum tag in this scope, so it can't be a " + kind +
                        " tag too");
    }
    Spec s;
    s.kind = Spec::Kind::kTag;
    s.type = kw.type;
    s.tag = members ? ast_tag : ctx_.introduce_tag(tag);
    s.is_union = is_union;
    s.untagged = !tag_token;
    if (!members) {
      return s;
    }
    s.defines = true;
    ir::Type_struct_decl body{.tag = ast_tag, .is_union = is_union};
    std::set<std::string> seen;
    int anonymous = 0;
    for (const auto& decl : *members) {
      for (const MemberSpec& m : decl) {
        if (m.name.empty()) {
          body.members.push_back(ir::Type_member_decl{
              .name = tct::anonymous_member_name(++anonymous),
              .data_type = m.type,
              .alignment = m.alignment});
          continue;
        }
        if (seen.contains(m.name)) {
          throw ParserError("duplicate member " + repr(m.name) + " in struct/union " + repr(tag));
        }
        seen.insert(m.name);
        body.members.push_back(ir::Type_member_decl{
            .name = m.name, .data_type = m.type, .alignment = m.alignment});
      }
    }
    if (body.members.empty()) {
      throw ParserError("struct/union " + repr(tag) +
                        " body is empty (C99 §6.7.2.1.7 — at least one member required)");
    }
    // A definition of the same type again adds nothing to the AST. The
    // type checker reports a definition with other members.
    const ScopePtr scope = ctx_.tag_scope(ast_tag);
    if (std::any_of(ctx_.struct_bodies.begin(), ctx_.struct_bodies.end(), [&](const auto& entry) {
          return entry.first == scope && entry.second.tag == ast_tag &&
                 same_members(entry.second, body, ctx_.struct_bodies);
        })) {
      return s;
    }
    // The type is complete from its `}` on (C23 §6.7.3.4p5), so the rest
    // of the specifiers and the declarator can use its size. A body in a
    // member's type or a type name is checked here, before the parser
    // folds an expression that uses it. So is any body whose tag has
    // another name in the AST, because `check_struct_decl` gives the
    // source's name in its messages and the type checker would give the
    // AST's.
    if (list != ListOf::kDeclaration || ast_tag != tag) {
      check_struct_decl(body);
    }
    ctx_.struct_bodies.emplace_back(scope, body);
    ctx_.struct_decls.push_back(ir::StructDecl{.struct_decl = std::move(body)});
    return s;
  });
}

std::vector<MemberSpec> Declarations::struct_declaration() {
  std::optional<Attributes> attrs;
  if (p_.at(t_.ATTR_OPEN)) {
    attrs = p_.parse_attribute_specifier_seq();
  }
  // `attrs` isn't checked, because the recognizer rejects the keyword
  // after attributes.
  if (p_.at_static_assert()) {
    static_assert_decl();
    return {};
  }
  const std::vector<Spec> leaves =
      specifier_list(ListOf::kMember, std::nullopt, std::nullopt);
  std::vector<Declarator> decls;
  if (!p_.at(t_.SEMICOLON)) {
    decls.push_back(declarator(Mode::kNamed));
    while (p_.at(t_.COMMA)) {
      p_.take();
      decls.push_back(declarator(Mode::kNamed));
    }
  }
  p_.expect(t_.SEMICOLON);
  return p_.action("struct_declaration", [&] {
    for (const Declarator& d : decls) {
      no_c6502_attributes(merge_attributes(attrs, declarator_attributes(d)), "member",
                          "member " + repr(declarator_name(d)));
    }
    const auto [type_specs, qualifiers, alignment, align_keyword] =
        split_specifier_qualifiers(leaves);
    const Type base = apply_qualifiers(resolve_data_type(type_specs), qualifiers);
    if (decls.empty()) {
      no_c6502_attributes(attrs, "member", "an anonymous member");
      const auto tagged = std::find_if(type_specs.begin(), type_specs.end(), [](const Spec& s) {
        return s.kind == Spec::Kind::kTag && !s.untagged;
      });
      if (tagged != type_specs.end()) {
        const std::string kw = tagged->is_union ? "union" : "struct";
        throw ParserError("`" + kw + " " + source_tag(tagged->tag) +
                          "` has no member name after it, and only a struct or union without a "
                          "tag, as in `" +
                          kw + " {int x;};`, is an anonymous member. Name the member or remove "
                          "the tag (C23 §6.7.3.2p2)");
      }
      if (type_specs.size() != 1 || !type_specs.front().untagged) {
        throw ParserError("a declaration in a struct or union has no member name. Only an "
                          "anonymous struct or union, as in `union {int x; char c[2];};`, goes "
                          "without one (C23 §6.7.3.2p2)");
      }
      return std::vector<MemberSpec>{
          MemberSpec{.name = "", .type = base, .alignment = alignment.value_or(0)}};
    }
    // A member's type has to be a complete object type (C99
    // §6.7.2.1p2), which the type checker checks.
    std::vector<MemberSpec> out;
    for (const Declarator& d : decls) {
      Applied a = apply_declarator(p_, d, base);
      if (std::holds_alternative<ir::FunType>(a.type)) {
        throw ParserError("struct/union member " + repr(a.name) + " cannot have function type");
      }
      out.push_back(
          MemberSpec{.name = a.name, .type = std::move(a.type), .alignment = alignment.value_or(0)});
    }
    return out;
  });
}

std::optional<Spec> Declarations::enum_specifier(bool allow_tag_decl) {
  p_.expect(t_.ENUM);
  std::optional<Attributes> attrs;
  if (p_.at(t_.ATTR_OPEN)) {
    attrs = p_.parse_attribute_specifier_seq();
  }
  std::optional<std::string> tag;
  if (p_.at(t_.IDENTIFIER)) {
    tag = p_.take().value;
  }
  std::optional<Type> fixed;
  if (p_.at(t_.COLON)) {
    fixed = enum_type_specifier();
  }
  if (p_.at(t_.LBRACE)) {
    // `TagHead` loses track of an enum whose underlying type holds another
    // tag, as in `enum e : typeof((struct s {char c;}){1}.c) {`, and the
    // lexer then takes the `{` for a block's.
    ctx_.brace_opens_no_scope();
    p_.action("enum_head", [&] {
      // Reduced when the parser sees the `{` of the list of constants. The
      // entry pushed here holds the fixed underlying type and the earlier
      // definition that `enumerator_list` checks each constant against. A
      // typed enum's tag is declared here, since C23 §6.7.3.3 makes the
      // type complete from the end of its `: T`. An enum without a fixed
      // type declares its tag at its `}`, once its type is known.
      no_enum_attributes(attrs);
      if (fixed && tag) {
        declare_enum_tag(ctx_, *tag, *fixed, true);
      }
      OpenEnum open{.tag = tag.value_or(""),
                    .scope = ctx_.scopes.back(),
                    .fixed = fixed,
                    .constants = {},
                    .earlier = std::nullopt};
      if (tag) {
        if (std::any_of(ctx_.open_enums.begin(), ctx_.open_enums.end(), [&](const OpenEnum& e) {
              return e.tag == *tag && e.scope == open.scope;
            })) {
          throw ParserError("enum " + repr(*tag) +
                            " is defined inside its own definition (C23 §6.7.3.4p1)");
        }
        const EnumTag* old = open.scope->enum_tags.find(*tag);
        if (old != nullptr && old->defined) {
          open.earlier = old->constants;
        }
      }
      ctx_.open_enums.push_back(std::move(open));
    });
    p_.take();
    enumerator_list();
    if (p_.at(t_.COMMA)) {
      p_.take();
    }
    p_.expect(t_.RBRACE);
    return p_.action("enum_specifier", [&] {
      const OpenEnum open = std::move(ctx_.open_enums.back());
      ctx_.open_enums.pop_back();
      Type data_type = ir::Int{};
      if (fixed) {
        data_type = *fixed;
      } else if (tag) {
        declare_enum_tag(ctx_, *tag, data_type, false);
      }
      if (tag) {
        EnumTag& declared = *open.scope->enum_tags.find(*tag);
        if (open.earlier) {
          for (const auto& [name, value] : *open.earlier) {
            if (!open.constants.contains(name)) {
              fail_enum_definition(*tag, repr(name) + " is only in the first");
            }
          }
        }
        declared.defined = true;
        declared.constants = open.constants;
      }
      Spec s;
      s.kind = Spec::Kind::kEnum;
      s.type = t_.ENUM;
      s.name = tag ? "enum " + repr(*tag) : "enum";
      s.data_type = std::move(data_type);
      s.enumerated = true;
      s.defines = true;
      return std::optional<Spec>(std::move(s));
    });
  }
  if (fixed) {
    if (!allow_tag_decl || !tag || !p_.at(t_.SEMICOLON)) {
      p_.unexpected("an enum's head");
    }
    p_.take();
    // C23's declaration of an enum with a fixed underlying type apart
    // from its list of constants (§6.7.3.3). It declares the tag and
    // leaves nothing in the AST.
    p_.action("enum_tag_decl", [&] {
      no_enum_attributes(attrs);
      declare_enum_tag(ctx_, *tag, *fixed, true);
    });
    return std::nullopt;
  }
  if (!tag) {
    p_.unexpected("an enum specifier");
  }
  return p_.action("enum_specifier", [&] {
    // A use of a tag declared earlier.
    no_enum_attributes(attrs);
    const std::optional<bool> kind = ctx_.tag_is_enum(*tag);
    if (!kind) {
      throw ParserError("enum " + repr(*tag) +
                        " isn't defined. Only an enum with a fixed underlying type can be "
                        "declared before its constants, as in `enum " +
                        *tag + " : int;` (C23 §6.7.3.3)");
    }
    if (!*kind) {
      throw ParserError(repr(*tag) + " is a struct or union tag, not an enum tag");
    }
    Spec s;
    s.kind = Spec::Kind::kEnum;
    s.type = t_.ENUM;
    s.name = "enum " + repr(*tag);
    s.data_type = ctx_.enum_tag_type(*tag);
    s.enumerated = true;
    return std::optional<Spec>(std::move(s));
  });
}

Type Declarations::enum_type_specifier() {
  p_.expect(t_.COLON);
  std::vector<Spec> items;
  while (true) {
    const int k = p_.kind();
    if (is_type_qualifier_type(k) || is_simple_type_keyword(t_, k)) {
      items.push_back(token_spec(p_.take()));
    } else if (k == t_.BITINT) {
      items.push_back(bitint_specifier());
    } else if (k == t_.TYPEDEF_NAME) {
      items.push_back(typedef_name());
    } else if (k == t_.TYPEOF || k == t_.TYPEOF_UNQUAL) {
      items.push_back(typeof_specifier());
    } else if (k == t_.STRUCT || k == t_.UNION || k == t_.ENUM) {
      // `enum_type_tag`, which the grammar takes after an enum's `:` only
      // to report it.
      const lark::Token keyword = p_.take();
      const lark::Token tag = p_.expect(t_.IDENTIFIER);
      p_.action("enum_type_tag", [&] {
        if (keyword.type == t_.ENUM) {
          throw ParserError("the underlying type of an enum can't be an enumerated type such as "
                            "`enum " +
                            tag.value + "`. Give its integer type instead (C23 §6.7.3.3)");
        }
        throw ParserError("the underlying type of an enum must be an integer type, and `" +
                          keyword.value + " " + tag.value + "` isn't one (C23 §6.7.3.3)");
      });
    } else {
      break;
    }
  }
  if (items.empty()) {
    p_.unexpected("an enum's underlying type");
  }
  return p_.action("enum_type_specifier", [&] {
    // The underlying type must be an integer type other than an
    // enumerated type or a bit-precise one (C23 §6.7.3.3). The
    // qualifiers are dropped, since the underlying type is the
    // unqualified one.
    std::vector<Spec> specs;
    for (const Spec& s : items) {
      if (!(s.kind == Spec::Kind::kToken && is_type_qualifier_type(s.type))) {
        specs.push_back(s);
      }
    }
    for (const Spec& s : specs) {
      if (s.is_typedef_like() && s.enumerated) {
        throw ParserError("the underlying type of an enum can't be an enumerated type, and " +
                          repr(s.name) + " is one. Give its integer type instead (C23 §6.7.3.3)");
      }
    }
    Type data_type = unqualified(resolve_data_type(specs));
    if (std::holds_alternative<ir::BitInt>(data_type)) {
      throw ParserError(
          "the underlying type of an enum can't be a bit-precise integer type such as `" +
          tct::c_type(data_type) + "` (C23 §6.7.3.3)");
    }
    if (!is_enum_underlying_type(data_type)) {
      throw ParserError("the underlying type of an enum must be an integer type, and `" +
                        tct::c_type(data_type) + "` isn't one (C23 §6.7.3.3)");
    }
    return data_type;
  });
}

void Declarations::enumerator_list() {
  std::optional<EnumValues> prev;
  while (true) {
    const lark::Token name_token = p_.expect(t_.IDENTIFIER);
    std::optional<Attributes> attrs;
    if (p_.at(t_.ATTR_OPEN)) {
      attrs = p_.parse_attribute_specifier_seq();
    }
    std::optional<Exp> exp;
    if (p_.at(t_.ASSIGN)) {
      p_.take();
      exp = p_.parse_constant_exp();
    }
    const std::string name = name_token.value;
    p_.action("enumerator", [&] {
      no_c6502_attributes(attrs, "enumerator", "enumeration constant " + repr(name));
    });
    prev = p_.action("enumerator_list", [&] {
      // The constant is in scope from here on (C99 §6.2.1p7), and its
      // value is the expression's, or one more than the one before it,
      // or 0 for the first (§6.7.2.2p3). With a fixed underlying type
      // (C23 §6.7.3.3) the value must be representable in that type, and
      // the constant has that type. Without one it must be representable
      // as an `int` (§6.7.2.2p2).
      asdl::Int value = 0;
      if (exp) {
        try {
          value = p_.fold_integer_constant(*exp);
        } catch (const ParserError& e) {
          throw ParserError("the value of enumeration constant " + repr(name) +
                            " must be an integer constant expression: " + e.what());
        }
      } else {
        value = prev ? prev->last + 1 : 0;
      }
      OpenEnum& open = ctx_.open_enums.back();
      const std::optional<Type>& fixed = open.fixed;
      if (!fixed) {
        if (value < -0x8000 || value > 0x7FFF) {
          throw ParserError("enumeration constant " + repr(name) + " is " +
                            pyrepr::integer(value) +
                            ", which doesn't fit in an int (-32768..32767)");
        }
      } else {
        const auto [lowest, highest] = integer_range(*fixed);
        if (value < lowest || value > highest) {
          const std::string what =
              exp ? "is " + pyrepr::integer(value)
                  : "would be " + pyrepr::integer(value) + ", one more than the constant before it";
          throw ParserError("enumeration constant " + repr(name) + " " + what +
                            ", which doesn't fit in the enum's underlying type `" +
                            tct::c_type(*fixed) + "` (" + pyrepr::integer(lowest) + ".." +
                            pyrepr::integer(highest) + ", C23 §6.7.3.3)");
        }
      }
      if (open.earlier && !open.constants.contains(name)) {
        const auto old = open.earlier->find(name);
        if (old == open.earlier->end()) {
          fail_enum_definition(open.tag, repr(name) + " is only in the second");
        }
        if (old->second != value) {
          fail_enum_definition(open.tag, repr(name) + " is " + pyrepr::integer(old->second) +
                                             " in the first and " + pyrepr::integer(value) +
                                             " in the second");
        }
      } else {
        Binding b;
        b.enum_value = value;
        b.enum_type = fixed;
        ctx_.declare(name, std::move(b));
      }
      open.constants.emplace(name, value);
      if (!prev) {
        return EnumValues{value, value, value};
      }
      return EnumValues{value, std::min(prev->lowest, value), std::max(prev->highest, value)};
    });
    if (!p_.at(t_.COMMA)) {
      return;
    }
    p_.take();
    if (p_.at(t_.RBRACE)) {
      return;
    }
  }
}

// --- Declarators ---

std::vector<std::vector<lark::Token>> Declarations::pointer() {
  // `pointer: STAR type_qualifier* pointer?`.
  std::vector<std::vector<lark::Token>> levels;
  while (p_.at(t_.STAR)) {
    p_.take();
    std::vector<lark::Token> quals;
    while (is_type_qualifier_type(p_.kind())) {
      quals.push_back(p_.take());
    }
    levels.push_back(std::move(quals));
  }
  return levels;
}

Suffix Declarations::array_suffix() {
  // `[ array_suffix ]`, at the `[`.
  p_.expect(t_.LBRACKET);
  Suffix s;
  s.is_array = true;
  ArraySuffix& a = s.array;
  if (p_.at(t_.STATIC)) {
    p_.take();
    while (is_type_qualifier_type(p_.kind())) {
      a.qualifiers.push_back(p_.take());
    }
    a.alias = "array_size_static";
    a.size = p_.parse_assignment_exp();
  } else {
    while (is_type_qualifier_type(p_.kind())) {
      a.qualifiers.push_back(p_.take());
    }
    if (!a.qualifiers.empty() && p_.at(t_.STATIC)) {
      p_.take();
      a.alias = "array_size_quals_static";
      a.size = p_.parse_assignment_exp();
    } else if (p_.at(t_.STAR)) {
      // `[*]` is an unspecified size, and `[*p]` a size that starts
      // with a dereference, which the token after the `*` tells apart.
      p_.take();
      if (p_.at(t_.RBRACKET)) {
        a.alias = "array_size_unspec";
      } else {
        a.alias = "array_size_plain";
        // The `*` taken is the unary operator that begins the size, as
        // in `[*p + 1]`, so the dereference of the cast expression after
        // it is handed to the expression parser as its first operand,
        // which continues from there as `assignment_exp` would. The
        // cast expression has taken any postfix operators, so the
        // lookahead can't apply one to the dereference.
        Exp operand = p_.parse_cast_exp();
        p_.pending_primary = ir::Dereference{.exp = std::move(operand)};
        a.size = p_.parse_assignment_exp();
      }
    } else {
      a.alias = "array_size_plain";
      if (!p_.at(t_.RBRACKET)) {
        a.size = p_.parse_assignment_exp();
      }
    }
  }
  p_.expect(t_.RBRACKET);
  return s;
}

FunctionSuffix Declarations::function_suffix(bool abstract) {
  // `( ... )`, at the `(`.
  p_.expect(t_.LPAREN);
  FunctionSuffix f;
  if (p_.at(t_.RPAREN)) {
    f.kind = FunctionSuffix::Kind::kEmpty;
  } else if (p_.at(t_.VOID)) {
    // `(void)` lists no parameters, where `(void *p)` starts a parameter
    // declaration, and Lark's resolution of the conflict at the `)`
    // shifts it.
    lark::Token void_token = p_.take();
    if (p_.at(t_.RPAREN)) {
      f.kind = FunctionSuffix::Kind::kVoid;
    } else {
      f.kind = FunctionSuffix::Kind::kParams;
      parameter_type_list(f, void_token);
    }
  } else if (!abstract && p_.at(t_.IDENTIFIER)) {
    f.kind = FunctionSuffix::Kind::kIdentifierList;
    p_.take();
    while (p_.at(t_.COMMA)) {
      p_.take();
      p_.expect(t_.IDENTIFIER);
    }
  } else {
    f.kind = FunctionSuffix::Kind::kParams;
    parameter_type_list(f, std::nullopt);
  }
  p_.expect(t_.RPAREN);
  return f;
}

void Declarations::parameter_type_list(FunctionSuffix& f, std::optional<lark::Token> first) {
  // A parameter's scope begins at the end of its declarator (C23
  // §6.2.1p7), so a later parameter's array size can name it, as in
  // `int f(int a, int b[sizeof a])`, and the list's scope ends before
  // the `)` is taken, so that the token after it is lexed outside.
  ScopePtr scope = ctx_.push_scope();
  scope->prototype = true;
  std::vector<Param>& params = f.params;
  const auto declare = [&](Param param) {
    if (param.name && scope->names.find(*param.name) == nullptr) {
      ctx_.declare(*param.name, object_binding(param.type), scope);
    }
    params.push_back(std::move(param));
  };
  declare(parameter_declaration(std::move(first)));
  while (p_.at(t_.COMMA)) {
    p_.take();
    if (p_.at(t_.ELLIPSIS)) {
      p_.take();
      p_.action("parameter_or_ellipsis", []() {
        // c6502 has no variadic AST node.
        throw ParserError("variadic functions ('...') aren't supported yet");
      });
    }
    declare(parameter_declaration(std::nullopt));
  }
  ctx_.remove_scope(scope);
  f.scope = std::move(scope);
}

Param Declarations::parameter_declaration(std::optional<lark::Token> first) {
  std::optional<Attributes> attrs;
  if (!first && p_.at(t_.ATTR_OPEN)) {
    attrs = p_.parse_attribute_specifier_seq();
  }
  decl_specs(std::nullopt, std::move(first));
  Declarator d = declarator(Mode::kEither);
  return p_.action("parameter_declaration", [&] {
    // C99 §6.7.5.3p2 permits only one storage class on a parameter,
    // `register`, which routes the argument through a 6502 register. An
    // unnamed parameter, as in `int foo(int *)`, has no name.
    std::vector<Spec> specs = consume_specifiers(ctx_);
    const bool has_declarator = d.pointer || d.direct;
    const bool named = has_declarator && !d.abstract;
    std::optional<Attributes> all = attrs;
    std::string where = "a parameter";
    if (named) {
      all = merge_attributes(attrs, declarator_attributes(d));
      where = "parameter " + repr(declarator_name(d));
    }
    const std::optional<AttrList> param_specs = c6502_attributes(all, "parameter", where);
    if (has_constexpr(specs) || has_auto(specs)) {
      const std::string keyword = has_constexpr(specs) ? "constexpr" : "auto";
      throw ParserError("`" + keyword + "` isn't permitted on " + where +
                        ", where the only storage-class specifier is `register`");
    }
    const SplitSpecs split = split_specifiers(specs);
    if (split.is_inline) {
      throw ParserError("`inline` can't go on " + where +
                        ", since a function specifier goes only on the declaration of a "
                        "function (C23 §6.7.5p2)");
    }
    if (split.alignment) {
      throw ParserError("`" + split.align_keyword + "` can't go on " + where +
                        ", since a parameter declaration isn't a declaration that an alignment "
                        "specifier goes in (C23 §6.7.6p2)");
    }
    const bool is_register = split.storage == Storage::kRegister;
    if (split.storage != Storage::kNone && !is_register) {
      throw ParserError("storage class " + repr(storage_name(split.storage)) +
                        " isn't permitted on a function parameter (C99 §6.7.5.3.2 — only "
                        "register)");
    }
    const std::string marker = register_marker(param_specs, is_register);
    const Type& base = *split.type;
    if (!has_declarator) {
      return Param{std::nullopt, adjust_param_type(base), marker};
    }
    if (named) {
      Applied a = apply_declarator(p_, d, base);
      return Param{a.name, adjust_param_type(a.type), marker};
    }
    return Param{std::nullopt, adjust_param_type(apply_abstract_declarator(p_, d, base)), marker};
  });
}

Declarator Declarations::declarator(Mode mode) {
  Declarator d;
  if (p_.at(t_.STAR)) {
    d.pointer = pointer();
  }
  Direct dd;
  bool abstract = true;
  if (mode != Mode::kAbstract && p_.at(t_.IDENTIFIER)) {
    dd.core = Direct::Core::kName;
    dd.name = p_.take().value;
    if (p_.at(t_.ATTR_OPEN)) {
      dd.attrs = p_.parse_attribute_specifier_seq();
    }
    abstract = false;
  } else if (p_.at(t_.LPAREN) && mode == Mode::kNamed) {
    p_.take();
    dd.core = Direct::Core::kParen;
    dd.inner = std::make_shared<Declarator>(declarator(Mode::kNamed));
    p_.expect(t_.RPAREN);
    abstract = false;
  } else if (p_.at(t_.LPAREN)) {
    // In an abstract declarator, `(` starts a function suffix when a
    // parameter list, `void`, or `)` follows, and a declarator in
    // parentheses otherwise.
    p_.take();
    if (p_.at(t_.RPAREN) || p_.at(t_.ATTR_OPEN) || p_.at_declaration_specifier()) {
      // The `(` is taken, so the suffix is parsed from its contents.
      Suffix s;
      FunctionSuffix& f = s.function;
      if (p_.at(t_.RPAREN)) {
        f.kind = FunctionSuffix::Kind::kEmpty;
      } else if (p_.at(t_.VOID)) {
        lark::Token void_token = p_.take();
        if (p_.at(t_.RPAREN)) {
          f.kind = FunctionSuffix::Kind::kVoid;
        } else {
          f.kind = FunctionSuffix::Kind::kParams;
          parameter_type_list(f, void_token);
        }
      } else {
        f.kind = FunctionSuffix::Kind::kParams;
        parameter_type_list(f, std::nullopt);
      }
      p_.expect(t_.RPAREN);
      dd.suffixes.push_back(std::move(s));
      dd.core = Direct::Core::kNone;
    } else {
      dd.core = Direct::Core::kParen;
      dd.inner = std::make_shared<Declarator>(declarator(mode));
      p_.expect(t_.RPAREN);
      abstract = dd.inner->abstract;
    }
  } else if (mode != Mode::kNamed && p_.at(t_.LBRACKET)) {
    dd.core = Direct::Core::kNone;
    dd.suffixes.push_back(array_suffix());
  } else {
    if (mode == Mode::kNamed) {
      p_.unexpected("a declarator");
    }
    d.abstract = true;
    return d;
  }
  while (p_.at(t_.LBRACKET) || p_.at(t_.LPAREN)) {
    if (p_.at(t_.LBRACKET)) {
      dd.suffixes.push_back(array_suffix());
    } else {
      Suffix s;
      s.function = function_suffix(abstract);
      dd.suffixes.push_back(std::move(s));
    }
  }
  d.abstract = abstract;
  d.direct = std::move(dd);
  if (!abstract) {
    declarator_action(d);
  }
  return d;
}

void Declarations::declarator_action(const Declarator& d) {
  p_.action("declarator", [&] {
    // A function definition's declarator reduces when the parser sees
    // the `{` of its body, after the lexer pushed the body's scope; the
    // parameters belong in that scope, where they hide any typedef names
    // they share.
    ScopePtr scope = ctx_.body_scope;
    if (scope == nullptr) {
      return;
    }
    ctx_.body_scope = nullptr;
    const Applied f = apply_declarator(p_, d, ir::Int{});
    // The tags defined in the parameter list, like the enumeration
    // constants below, are in scope to the end of the body (C23
    // §6.2.1p4).
    if (f.param_scope) {
      scope->tags = f.param_scope->tags;
      for (const auto& [tag, ast_tag] : scope->tags) {
        scope->parameter_tags.insert(ast_tag);
      }
      for (std::size_t i = 0, n = ctx_.struct_bodies.size(); i < n; ++i) {
        if (ctx_.struct_bodies[i].first == f.param_scope) {
          ctx_.struct_bodies.emplace_back(scope, ctx_.struct_bodies[i].second);
        }
      }
    }
    // The function's name is in scope from the end of its declarator
    // (C99 §6.2.1p7), so its body can name it, as in `typeof(f)`. The
    // function definition declares it again when its body ends.
    try {
      if (!ctx_.decl_specs.empty()) {
        const SplitSpecs split = split_specifiers(ctx_.decl_specs.back()->specs);
        if (split.type) {
          Applied own = apply_declarator(p_, d, *split.type);
          if (std::holds_alternative<ir::FunType>(own.type)) {
            ctx_.declare(own.name, object_binding(own.type), ctx_.scopes.front());
          }
        }
      }
    } catch (const CompileError& e) {
      if (e.python_type() != "ParserError" && e.python_type() != "NotImplementedError") {
        throw;
      }
    }
    std::vector<Type> param_types;
    if (const auto* fun = std::get_if<ir::FunType>(&f.type)) {
      param_types = fun->params;
    }
    if (f.params) {
      for (std::size_t i = 0; i < f.params->size(); ++i) {
        const std::optional<std::string>& param = (*f.params)[i];
        if (param) {
          std::optional<Type> type;
          if (i < param_types.size()) {
            type = param_types[i];
          }
          ctx_.declare(*param, object_binding(type), scope);
        }
      }
    }
    // The enumeration constants and enum tags that the parameters' types
    // declare are in scope to the end of the body (C23 §6.2.1p4), as
    // the parameters are. A struct or union tag that a parameter's type
    // introduces is already in the scope around the list
    // (`ParseContext::introduce_tag`).
    if (f.param_scope) {
      for (const auto& [name, binding] : f.param_scope->names) {
        if (binding.is_enumerator()) {
          ctx_.declare(name, binding, scope);
        }
      }
      for (const auto& [tag, e] : f.param_scope->enum_tags) {
        scope->enum_tags.insert_or_assign(tag, e);
      }
    }
  });
}

// --- Declarations ---

// A static assertion (C23 §6.7.11) declares nothing, so its action
// only checks it.
void Declarations::static_assert_decl() {
  const lark::Token keyword = p_.take();
  p_.expect(t_.LPAREN);
  const Exp condition = p_.parse_constant_exp();
  std::optional<std::string> message;
  if (p_.at(t_.COMMA)) {
    p_.take();
    message.emplace();
    do {
      std::string_view text = p_.expect(t_.STRING_LITERAL).value;
      if (text.starts_with('L')) {
        text.remove_prefix(1);
      }
      *message += text.substr(1, text.size() - 2);
    } while (p_.at(t_.STRING_LITERAL));
  }
  p_.expect(t_.RPAREN);
  if (!p_.at(t_.SEMICOLON)) {
    p_.unexpected("a static assertion");
  }
  // The condition is folded before the `;` is taken, since the lexer
  // then reads the next token, and a `}` there ends the scope of the
  // names in the condition.
  p_.action("static_assert_decl", [&] {
    asdl::Int value = 0;
    try {
      value = p_.fold_integer_constant(condition);
    } catch (const ParserError& e) {
      throw ParserError("the condition of `" + keyword.value +
                        "` must be an integer constant expression (C23 §6.7.11p2): " + e.what());
    }
    // The diagnostic has to include the message's text (C23 §6.7.11p2),
    // which is shown as written, escapes and all. The token's line
    // counts the lines of the preprocessor's output, so it isn't shown.
    if (value == 0) {
      throw ParserError("static assertion failed" +
                        (message ? ": \"" + *message + "\"" : std::string()));
    }
  });
  p_.take();
}

DeclList Declarations::declaration(std::optional<Attributes> prefix) {
  // `prefix` isn't checked, because the recognizer rejects the keyword
  // after attributes.
  if (p_.at_static_assert()) {
    static_assert_decl();
    return DeclList{};
  }
  if (prefix && p_.at(t_.SEMICOLON)) {
    p_.take();
    return p_.action("attribute_declaration", [&] {
      // An attribute declaration declares nothing. `[[fallthrough]];` is
      // the only standard one, and belongs in a switch statement.
      no_c6502_attributes(prefix, "attribute declaration", "an attribute declaration");
      if (!prefix->standard.empty() && ctx_.scopes.size() == 1) {
        throw ParserError("`[[fallthrough]];` belongs in a switch statement, not at file scope");
      }
      return DeclList{};
    });
  }
  std::optional<Spec> first;
  if (!prefix && p_.at(t_.ENUM)) {
    first = enum_specifier(true);
    if (!first) {
      return DeclList{};
    }
  }
  decl_specs(std::move(first), std::nullopt);
  return after_specifiers(std::move(prefix), true);
}

DeclList Declarations::var_decl(std::optional<Attributes> prefix) {
  decl_specs(std::nullopt, std::nullopt);
  return after_specifiers(std::move(prefix), false);
}

DeclList Declarations::after_specifiers(std::optional<Attributes> prefix, bool function_allowed) {
  if (p_.at(t_.SEMICOLON)) {
    p_.take();
    return tag_only_decl(prefix);
  }
  Declarator d = declarator(Mode::kNamed);
  if (function_allowed && p_.at(t_.LBRACE)) {
    ir::Block block = p_.parse_block();
    return function_decl(prefix, d, std::move(block));
  }
  std::vector<InitDecl> inits;
  while (true) {
    InitDecl id = begin_declarator(std::move(d));
    std::optional<Exp> init;
    if (p_.at(t_.ASSIGN)) {
      p_.take();
      init = p_.parse_initializer();
    }
    init_declarator(id, std::move(init));
    inits.push_back(std::move(id));
    if (!p_.at(t_.COMMA)) {
      break;
    }
    p_.take();
    d = declarator(Mode::kNamed);
  }
  p_.expect(t_.SEMICOLON);
  return var_decl_action(std::move(prefix), inits);
}

DeclList Declarations::tag_only_decl(const std::optional<Attributes>& prefix) {
  return p_.action("tag_only_decl", [&] {
    // Struct and union forward declarations (`struct foo;`) and
    // definitions with no declarator (`struct foo { int a; };`). Storage
    // classes aren't legal here, and leading attributes need a
    // declarator after them (C23 §6.7.2); a struct's go after `struct`.
    if (prefix) {
      throw ParserError(
          "attributes before a declaration need a declarator to apply to; a struct's, union's, "
          "or enum's go after its keyword, as in `struct [[deprecated]] s { ... };`");
    }
    std::vector<Spec> specs = consume_specifiers(ctx_);
    DeclList out;
    if (std::any_of(specs.begin(), specs.end(), [&](const Spec& s) { return s.type == t_.TYPEDEF; })) {
      throw ParserError("typedef declaration declares no name");
    }
    if (has_constexpr(specs)) {
      throw ParserError("a `constexpr` declaration must declare an object");
    }
    for (const Spec& s : specs) {
      if (s.kind == Spec::Kind::kAlign) {
        throw ParserError("`" + s.text +
                          "` aligns the object or member a declaration declares, and this "
                          "declaration declares neither");
      }
    }
    const auto is_static_extern = [&](const Spec& s) {
      return s.type == t_.STATIC || s.type == t_.EXTERN;
    };
    if (std::any_of(specs.begin(), specs.end(), is_static_extern)) {
      throw ParserError(
          "storage-class specifier isn't permitted on a struct/union declaration without a "
          "declarator");
    }
    std::vector<Spec> non_storage;
    for (const Spec& s : specs) {
      if (!is_static_extern(s)) {
        non_storage.push_back(s);
      }
    }
    if (non_storage.empty()) {
      throw ParserError("empty declaration");
    }
    if (std::any_of(specs.begin(), specs.end(),
                    [](const Spec& s) { return s.kind == Spec::Kind::kEnum && s.defines; })) {
      // `enum e { A, B };` declares its constants, which the parser has
      // already done, and nothing for the AST.
      return out;
    }
    const Type ts = resolve_data_type(non_storage);
    const auto* st = std::get_if<ir::Structure>(&ts);
    const auto* un = std::get_if<ir::Union>(&ts);
    if (st == nullptr && un == nullptr) {
      throw ParserError(
          "declaration does not declare anything (a tag, a member of an enumeration, or an "
          "object/function)");
    }
    const std::string& tag = st != nullptr ? st->tag : un->tag;
    if (defines_struct(specs)) {
      // The body's StructDecl is the declaration.
      return out;
    }
    // A forward declaration, `struct foo;`.
    if (!non_storage.front().parameter_tag) {
      out.decls.push_back(ir::StructDecl{
          .struct_decl = ir::Type_struct_decl{.tag = tag, .is_union = un != nullptr}});
    }
    return out;
  });
}

DeclList Declarations::function_decl(const std::optional<Attributes>& prefix,
                                     const Declarator& d, ir::Block block) {
  return p_.action("function_decl", [&] {
    // A function definition. A declaration without a body is a
    // `var_decl` whose declarator composes to a FunType. The declarator
    // must compose to a FunType here too.
    std::vector<Spec> specs = consume_specifiers(ctx_);
    DeclList out;
    const SplitSpecs split = split_specifiers(specs);
    if (has_auto(specs)) {
      throw ParserError("`auto` can't go on function definition " + repr(declarator_name(d)) +
                        ": c6502 doesn't infer a function's return type (C23 §6.7.1p12 leaves it "
                        "to the implementation), and a function has no automatic storage");
    }
    Applied a = apply_declarator(p_, d, *split.type);
    const std::string where = "function definition " + repr(a.name);
    if (split.alignment) {
      throw ParserError("`" + split.align_keyword + "` can't go on " + where +
                        ", since an alignment specifier doesn't go in the declaration of a "
                        "function (C23 §6.7.6p2)");
    }
    if (has_constexpr(specs)) {
      throw ParserError("`constexpr` declares a named constant, which is an object, and " + where +
                        " declares a function");
    }
    const std::optional<Attributes> def_attrs = merge_attributes(prefix, declarator_attributes(d));
    const std::optional<AttrList> attr_specs = c6502_attributes(def_attrs, "function", where);
    const FunctionAttributes fa = extract_function_attributes(attr_specs, where);
    if (!std::holds_alternative<ir::FunType>(a.type)) {
      throw ParserError(
          "function definition's declarator must compose to a function type; got " +
          class_name(a.type));
    }
    if (split.storage == Storage::kRegister || split.storage == Storage::kTypedef) {
      throw ParserError("storage class " + repr(storage_name(split.storage)) +
                        " isn't permitted on function definition " + repr(a.name));
    }
    if (!a.params) {
      throw ParserError("function definition " + repr(a.name) +
                        " has to list its parameters in its declarator; its type can't come from "
                        "a typedef (C99 §6.9.1.2)");
    }
    ctx_.declare(a.name, object_binding(a.type), ctx_.scopes.front());
    note_function(ctx_, a.name, split, true);
    if (fa.address) {
      throw ParserError("function " + repr(a.name) +
                        " has `[[c6502::address(...)]]`, which names code that's already at that "
                        "address, so it can't have a body");
    }
    ir::Type_function_decl fd;
    fd.name = a.name;
    for (const auto& n : *a.params) {
      fd.params.push_back(n.value_or(""));
    }
    fd.body = ir::Type_block{std::move(block)};
    fd.data_type = a.type;
    fd.storage_class = storage_class(split.storage);
    fd.abi_annotation = fa.abi_annotation;
    fd.param_registers =
        a.registers ? *a.registers : std::vector<std::string>(a.params->size(), "");
    fd.carry_return = fa.carry_return;
    fd.preserves = fa.preserves;
    fd.section = extract_section(attr_specs, where);
    fd.noreturn = is_noreturn(def_attrs);
    out.decls.push_back(ir::FunctionDecl{.function_decl = std::move(fd)});
    return out;
  });
}

Type Declarations::inferred_type(const SplitSpecs& marker, const Declarator& d,
                                 const std::optional<Exp>& init, bool constexpr_) {
  // The type C23's `auto` infers (§6.7.10): the initializer's type after
  // lvalue conversion, which drops its qualifiers, and the conversion of
  // an array or a function to a pointer, with the qualifiers of the
  // declaration specifiers. The declarator must be a plain name with an
  // `= expression` initializer, which can't use the name, since the
  // name's scope starts after it (§6.7.10p5).
  const std::string name = declarator_name(d);
  const Applied shape = apply_declarator(p_, d, ir::Int{});
  if (!(shape.type == Type{ir::Int{}})) {
    throw ParserError("`auto` infers the type of a plain name, and the declarator of `" + name +
                      "` adds to it, which c6502 doesn't take (C23 §6.7.10p2 leaves it to the "
                      "implementation)");
  }
  if (!init) {
    throw ParserError("`auto` object `" + name +
                      "` has no initializer to infer its type from (C23 §6.7.10p2)");
  }
  if (std::holds_alternative<ir::InitList>(*init)) {
    throw ParserError("the initializer of `auto` object `" + name +
                      "` is a list in braces, and `auto` infers a type only from an expression "
                      "(C23 §6.7.10p2)");
  }
  const std::vector<std::string> names = names_in(*init);
  if (std::find(names.begin(), names.end(), name) != names.end()) {
    throw ParserError("the initializer of `auto` object `" + name + "` uses the name `" + name +
                      "`, which isn't in scope until the initializer ends and hides any `" +
                      name + "` outside (C23 §6.7.10p5)");
  }
  Type type = unqualified(
      p_.expression_type(*init, "auto", "the initializer of `auto` object `" + name + "`"));
  if (const auto* arr = std::get_if<ir::Array>(&type)) {
    type = ir::Pointer{.referenced_type = *arr->element_type};
  } else if (std::holds_alternative<ir::FunType>(type)) {
    type = ir::Pointer{.referenced_type = type};
  }
  type = apply_qualifiers(type, qualifier_kinds(marker.qualifiers));
  return constexpr_ ? p_.constexpr_type(type) : type;
}

InitDecl Declarations::begin_declarator(Declarator d) {
  return p_.action("declarator", [&] {
    // A name's scope begins at the end of its declarator (C23 §6.2.1p7),
    // so the name is declared here, before its initializer, and the
    // lexer reads it as an object or a typedef name from the next token
    // on. The declarator's array sizes are folded here too, where the
    // name is still the outer one, as in `int x[x];`. A typedef also
    // lists the tags of its type that live in this scope, which
    // `var_decl_action` makes forward declarations of. A tag that the
    // function's parameter list defines isn't among them, because its
    // `StructDecl` is at file scope (`Scope::parameter_tags`).
    InitDecl out{.declarator = d, .postfix = declarator_attributes(d), .scope = ctx_.scopes.back()};
    if (ctx_.decl_specs.empty()) {
      throw InternalError("parser: a declarator without specifiers");
    }
    const DeclSpecs& specs = *ctx_.decl_specs.back();
    const std::string name = declarator_name(d);
    const SplitSpecs split = split_specifiers(specs.specs);
    if (!specs.is_typedef()) {
      // The object's or function's type, for a `typeof` that names it.
      // A type `auto` infers isn't known until the initializer ends, and
      // until then the name has no type (`init_declarator`).
      if (split.inferred) {
        ctx_.declare(name, object_binding(std::nullopt));
        return out;
      }
      std::optional<Type> composed;
      try {
        out.applied = apply_declarator(p_, d, *split.type);
        composed = out.applied->type;
      } catch (const CompileError& e) {
        if (e.python_type() != "ParserError" && e.python_type() != "NotImplementedError") {
          throw;
        }
        out.apply_error = std::current_exception();
      }
      if (composed && has_constexpr(specs.specs)) {
        composed = p_.constexpr_type(*composed);
      }
      ctx_.declare(name, object_binding(composed));
      return out;
    }
    const Applied a = apply_declarator(p_, d, *split.type);
    Binding b;
    b.data_type = a.type;
    // The typedef names an enumerated type when its type comes from an
    // enum specifier, or another such typedef name, with no pointer,
    // array, or function declarator around it.
    const bool from_enum = std::any_of(specs.specs.begin(), specs.specs.end(), [](const Spec& s) {
      return s.is_typedef_like() && s.enumerated;
    });
    b.enumerated = from_enum && unqualified(a.type) == unqualified(*split.type);
    for (const auto& [tag, is_union] : type_tags(a.type)) {
      const ScopePtr& scope = ctx_.scopes.back();
      if (ctx_.tag_scope(tag) == scope && !scope->parameter_tags.contains(tag)) {
        out.forward_tags.emplace_back(tag, is_union);
      }
    }
    ctx_.declare(a.name, std::move(b));
    return out;
  });
}

void Declarations::init_declarator(InitDecl& id, std::optional<Exp> init) {
  p_.action("init_declarator", [&] {
    // Completes the binding `begin_declarator` made, now that the
    // initializer has ended: the type `auto` infers, which goes back to
    // `var_decl`, the size an array takes from its initializer, as in
    // `int a[] = {1, 2};` (C99 §6.7.8p22), so that `typeof(a)` has it,
    // and a named constant's value (C23 §6.6p7), which the constant
    // expressions the parser folds may use.
    id.init = std::move(init);
    const DeclSpecs& specs = *ctx_.decl_specs.back();
    if (specs.is_typedef()) {
      return;
    }
    const std::string name = declarator_name(id.declarator);
    const SplitSpecs split = split_specifiers(specs.specs);
    const bool constexpr_ = has_constexpr(specs.specs);
    const std::optional<Exp>& value = id.init;
    if (split.inferred) {
      Type inferred = inferred_type(split, id.declarator, value, constexpr_);
      std::optional<std::pair<Type, passes::ValueTree>> constant;
      if (constexpr_) {
        constant = p_.fold_named_constant(inferred, *value);
      }
      ctx_.declare(name, object_binding(inferred, std::move(constant)), id.scope);
      id.inferred = std::move(inferred);
      return;
    }
    if (!id.applied || !value) {
      return;
    }
    std::optional<Type> composed = id.applied->type;
    if (const auto* arr = std::get_if<ir::Array>(&*composed); arr != nullptr && arr->size == 0) {
      try {
        const Exp positional = p_.positional_initializer(*value, *composed);
        composed = tct::size_from_initializer(*composed, &positional, "the array");
      } catch (const tct::TypeCheckError&) {
      }
    }
    std::optional<std::pair<Type, passes::ValueTree>> constant;
    if (constexpr_) {
      composed = p_.constexpr_type(*composed);
      if (!std::holds_alternative<ir::FunType>(*composed)) {
        constant = p_.fold_named_constant(*composed, *value);
      }
    }
    ctx_.declare(name, object_binding(composed, std::move(constant)), id.scope);
  });
}

DeclList Declarations::var_decl_action(std::optional<Attributes> prefix,
                                       std::vector<InitDecl>& inits) {
  return p_.action("var_decl", [&] {
    // The specifiers give the base type, and each init-declarator wraps
    // it with its pointer, array, and function modifiers and names the
    // identifier. A declarator that composes to a FunType is a function
    // declaration without a body (`int foo(int);`), which can't have an
    // initializer.
    std::vector<Spec> specs = consume_specifiers(ctx_);
    DeclList out;
    const SplitSpecs split = split_specifiers(specs);
    const bool is_constexpr = has_constexpr(specs);
    if (has_auto(specs) && !split.inferred && ctx_.scopes.size() == 1) {
      throw ParserError(
          "`auto` at file scope only marks a type to infer, and this declaration has a type "
          "specifier (C23 §6.7.2p4)");
    }
    // `[[c6502::save_hardware_stack]]` before a declaration in a block
    // marks the calls in its initializers.
    const bool hw_stack_save = take_hw_stack_save(prefix);
    if (split.alignment && (split.storage == Storage::kTypedef ||
                            split.storage == Storage::kRegister)) {
      throw ParserError("`" + split.align_keyword + "` can't go with `" +
                        storage_name(split.storage) + "` (C23 §6.7.6p2)");
    }
    if (split.storage == Storage::kTypedef) {
      out.is_typedef = true;
      if (split.is_inline) {
        throw ParserError("`inline` can't go on a typedef declaration, since a function "
                          "specifier goes only on the declaration of a function (C23 §6.7.5p2)");
      }
      if (hw_stack_save) {
        throw ParserError(
            "`[[c6502::save_hardware_stack]]` applies to the calls in a declaration's "
            "initializers, and a typedef declaration has none");
      }
      // A typedef declaration leaves behind only the struct/union tags
      // its types introduced into this scope, such as `foo` in `typedef
      // struct foo *P;` before any other declaration of `struct foo`. A
      // forward declaration stands in for each, so identifier resolution
      // introduces the tag in the same scope.
      std::set<std::string> declared;
      for (const auto& sd : ctx_.struct_decls) {
        declared.insert(std::get<ir::StructDecl>(sd).struct_decl.tag);
      }
      for (const InitDecl& id : inits) {
        const std::string name = declarator_name(id.declarator);
        if (id.init) {
          throw ParserError("typedef " + repr(name) + " can't have an initializer");
        }
        no_c6502_attributes(merge_attributes(prefix, id.postfix), "typedef",
                            "typedef " + repr(name));
        for (const auto& [tag, is_union] : id.forward_tags) {
          if (!declared.contains(tag)) {
            declared.insert(tag);
            out.decls.push_back(ir::StructDecl{
                .struct_decl = ir::Type_struct_decl{.tag = tag, .is_union = is_union}});
          }
        }
      }
      return out;
    }
    if (split.inferred && inits.size() > 1) {
      throw ParserError(
          "an `auto` declaration that infers its type declares one name, and c6502 doesn't take "
          "more (C23 §6.7.1p12 leaves it to the implementation)");
    }
    for (InitDecl& id : inits) {
      std::string name;
      Type composed;
      std::optional<std::vector<std::optional<std::string>>> param_names;
      std::optional<std::vector<std::string>> param_regs;
      if (id.inferred) {
        name = declarator_name(id.declarator);
        composed = *id.inferred;
      } else {
        if (id.apply_error) {
          std::rethrow_exception(id.apply_error);
        }
        Applied a = std::move(*id.applied);
        name = std::move(a.name);
        composed = std::move(a.type);
        param_names = std::move(a.params);
        param_regs = std::move(a.registers);
      }
      if (id.postfix && std::any_of(id.postfix->c6502.begin(), id.postfix->c6502.end(),
                                    [](const auto& x) { return x.first == "save_hardware_stack"; })) {
        throw ParserError("`[[c6502::save_hardware_stack]]` goes at the front of the declaration "
                          "of `" +
                          name +
                          "`, where it applies to the calls in its initializers, and not after "
                          "the name");
      }
      const std::optional<Attributes> attrs = merge_attributes(prefix, id.postfix);
      if (const auto* fun = std::get_if<ir::FunType>(&composed)) {
        if (id.init) {
          throw ParserError("function declaration cannot have an initializer");
        }
        if (hw_stack_save) {
          throw ParserError(
              "`[[c6502::save_hardware_stack]]` applies to the calls in a declaration's "
              "initializers, and `" +
              name + "` declares a function");
        }
        const std::string where = "function declaration " + repr(name);
        const std::optional<AttrList> attr_specs = c6502_attributes(attrs, "function", where);
        const FunctionAttributes fa = extract_function_attributes(attr_specs, where);
        const bool noreturn = is_noreturn(attrs);
        if (has_auto(specs)) {
          throw ParserError("`auto` can't go on " + where +
                            ", since a function has no automatic storage and c6502 doesn't "
                            "infer a function's type");
        }
        if (is_constexpr) {
          throw ParserError(
              "`constexpr` declares a named constant, which is an object, and " + where +
              " declares a function");
        }
        if (split.storage == Storage::kRegister) {
          throw ParserError("storage class 'register' isn't permitted on function declaration " +
                            repr(name));
        }
        if (split.alignment) {
          throw ParserError("`" + split.align_keyword + "` can't go on " + where +
                            ", since an alignment specifier doesn't go in the declaration of a "
                            "function (C23 §6.7.6p2)");
        }
        note_function(ctx_, name, split, false);
        // A function declared through a typedef of a function type
        // (`F f;`) has no parameter names.
        if (!param_names) {
          param_names.emplace(fun->params.size(), std::nullopt);
        }
        ir::Type_function_decl fd;
        fd.name = name;
        for (const auto& n : *param_names) {
          fd.params.push_back(n.value_or(""));
        }
        fd.data_type = composed;
        fd.storage_class = storage_class(split.storage);
        fd.abi_annotation = fa.abi_annotation;
        fd.param_registers = param_regs && !param_regs->empty()
                                 ? *param_regs
                                 : std::vector<std::string>(param_names->size(), "");
        fd.carry_return = fa.carry_return;
        fd.address = fa.address;
        fd.preserves = fa.preserves;
        fd.section = extract_section(attr_specs, where);
        fd.noreturn = noreturn;
        out.decls.push_back(ir::FunctionDecl{.function_decl = std::move(fd)});
      } else {
        if (split.is_inline) {
          throw ParserError("`inline` can't go on object `" + name +
                            "`, since a function specifier goes only on the declaration of a "
                            "function (C23 §6.7.5p2)");
        }
        const std::optional<AttrList> attr_specs =
            c6502_attributes(attrs, "object", "object declaration `" + name + "`");
        if (is_constexpr) {
          if (!id.init) {
            throw ParserError("`constexpr` object `" + name +
                              "` has no initializer, and a constexpr declaration must have one "
                              "(C23 §6.7.2p5)");
          }
          if (!id.inferred) {
            composed = p_.constexpr_type(composed);
          }
        }
        ir::Type_var_decl vd;
        vd.name = name;
        vd.init = id.init;
        vd.data_type = composed;
        vd.storage_class = storage_class(split.storage);
        vd.is_constexpr = is_constexpr;
        vd.alignment = split.alignment.value_or(0);
        vd.placement = extract_object_placement(attr_specs, name);
        vd.section = extract_section(attr_specs, "`" + name + "`");
        out.decls.push_back(ir::VarDecl{.var_decl = std::move(vd)});
      }
    }
    out.hw_stack_save = hw_stack_save;
    return out;
  });
}

Type Declarations::type_name(TypeNameAlign* align) {
  const std::vector<Spec> leaves =
      specifier_list(ListOf::kTypeName, std::nullopt, std::nullopt);
  std::optional<Declarator> adecl;
  if (p_.at(t_.STAR) || p_.at(t_.LPAREN) || p_.at(t_.LBRACKET)) {
    adecl = declarator(Mode::kAbstract);
  }
  return p_.action("type_name", [&] {
    const auto [type_specs, qualifiers, alignment, align_keyword] =
        split_specifier_qualifiers(leaves);
    const TypeNameAlign found{.alignment = alignment, .keyword = align_keyword};
    if (align == nullptr) {
      Descent::no_type_name_alignment(found);
    } else {
      *align = found;
    }
    const Type base = apply_qualifiers(resolve_data_type(type_specs), qualifiers);
    if (!adecl) {
      return base;
    }
    return apply_abstract_declarator(p_, *adecl, base);
  });
}

// --- Attributes ---

std::optional<AttributeArg> attribute_argument(Descent& p, const std::string& spelled,
                                               const std::optional<std::vector<lark::Token>>& args) {
  // None without parentheses, an int for one integer constant, a str for
  // one string literal, the names separated by commas after
  // `c6502::inline_arg`, and an error for anything else, which none of
  // the attributes take.
  if (!args) {
    return AttributeArg{};
  }
  const Terminals& t = p.t;
  const std::vector<lark::Token>& tokens = *args;
  if (tokens.size() == 1 &&
      (tokens[0].type == t.INTEGER_CONSTANT || tokens[0].type == t.UINT_INTEGER ||
       tokens[0].type == t.LONG_INTEGER || tokens[0].type == t.ULONG_INTEGER)) {
    AttributeArg arg;
    arg.kind = AttributeArg::Kind::kInt;
    arg.integer = p.parse_integer_token(tokens[0].value).constant;
    arg.spelling = tokens[0].value;
    return arg;
  }
  if (tokens.size() == 1 && tokens[0].type == t.STRING_LITERAL) {
    std::string lit = tokens[0].value;
    // The `L"..."` wide-char prefix isn't meaningful for an attribute
    // argument, so it's dropped.
    if (lit.starts_with("L")) {
      lit = lit.substr(1);
    }
    AttributeArg arg;
    arg.kind = AttributeArg::Kind::kString;
    arg.string = lit.substr(1, lit.size() - 2);
    return arg;
  }
  if (spelled == "c6502::inline_arg" && !tokens.empty()) {
    AttributeArg arg;
    arg.kind = AttributeArg::Kind::kIdentifier;
    for (std::size_t k = 0; k < tokens.size(); ++k) {
      if (tokens.size() % 2 == 0 || tokens[k].type != (k % 2 == 0 ? t.IDENTIFIER : t.COMMA)) {
        throw ParserError("the arguments of `c6502::inline_arg` are names separated by commas, "
                          "such as `text` or `text, self_contained`");
      }
      if (k % 2 == 0) {
        arg.spelling += (k == 0 ? "" : ",") + tokens[k].value;
      }
    }
    return arg;
  }
  if (!tokens.empty()) {
    throw ParserError("the argument of `" + spelled +
                      "` has to be one integer constant or one string literal");
  }
  throw ParserError("`" + spelled + "()` has empty parentheses; leave them off");
}

}  // namespace

// --- The entry points ---

Attributes Descent::parse_attribute_specifier_seq() {
  std::vector<Attributes> specifiers;
  do {
    // `ATTR_OPEN attribute? (COMMA attribute?)* RBRACKET RBRACKET`. Each
    // attribute is `(kind, name, arg)`, with kind "c6502" or
    // "standard", or none for one c6502 ignores.
    expect(t.ATTR_OPEN);
    struct Item {
      bool standard;
      std::string name;
      AttributeArg arg;
    };
    std::vector<Item> items;
    // C23 §6.4.1p2 reserves the keywords everywhere but in an attribute
    // token, so a keyword that names an attribute or its prefix, as in
    // `[[foo::const]]`, is fed to the recognizer as an identifier.
    const auto keyword_as_identifier = [&] {
      lark::Token& next = stream().peek();
      if (lexer::is_keyword(next.value)) {
        next.type = t.IDENTIFIER;
      }
    };
    while (true) {
      keyword_as_identifier();
      if (at(t.IDENTIFIER)) {
        const lark::Token first = take();
        std::optional<lark::Token> second;
        if (at(t.COLONCOLON)) {
          take();
          keyword_as_identifier();
          second = expect(t.IDENTIFIER);
        }
        std::optional<std::vector<lark::Token>> args;
        if (at(t.LPAREN)) {
          // `LPAREN _balanced_token* RPAREN`: the tokens between.
          take();
          args.emplace();
          int depth = 0;
          while (!(depth == 0 && at(t.RPAREN))) {
            const int k = kind();
            if (k == t.LPAREN || k == t.LBRACKET) {
              ++depth;
            } else if (k == t.ATTR_OPEN) {
              depth += 2;
            } else if (k == t.RPAREN || k == t.RBRACKET) {
              --depth;
            } else if (stream().at_end()) {
              unexpected("an attribute's arguments");
            }
            args->push_back(take());
          }
          take();
          action("attribute_args", [] {});
        }
        if (!second) {
          std::optional<Item> item = action("attribute_plain", [&]() -> std::optional<Item> {
            // A standard attribute, or one C23 reserves, which c6502
            // ignores. A name that's one of c6502's own needs the prefix.
            const std::string name = normalized_attribute_name(first.value);
            static const std::vector<std::pair<std::string_view, bool>> kStandard = {
                {"deprecated", true},   {"maybe_unused", false}, {"nodiscard", true},
                {"noreturn", false},    {"_Noreturn", false},    {"fallthrough", false},
                {"unsequenced", false}, {"reproducible", false},
            };
            for (const auto& [std_name, takes_string] : kStandard) {
              if (std_name != name) {
                continue;
              }
              AttributeArg arg = *attribute_argument(*this, name, args);
              if (!arg.is_none() && !(takes_string && arg.kind == AttributeArg::Kind::kString)) {
                if (takes_string) {
                  throw ParserError("`" + name + "` takes a string literal, such as `[[" + name +
                                    "(\"reason\")]]`, or nothing");
                }
                throw ParserError("`" + name + "` doesn't take an argument");
              }
              return Item{true, name, std::move(arg)};
            }
            if (is_c6502_attribute(name)) {
              throw ParserError("`" + name +
                                "` is a c6502 attribute, so it needs c6502's prefix: `[[c6502::" +
                                name + "]]`");
            }
            return std::nullopt;
          });
          if (item) {
            items.push_back(std::move(*item));
          }
        } else {
          std::optional<Item> item = action("attribute_prefixed", [&]() -> std::optional<Item> {
            // c6502's own with the prefix `c6502`, and any other
            // prefix's, which c6502 ignores.
            const std::string prefix = normalized_attribute_name(first.value);
            const std::string name = normalized_attribute_name(second->value);
            if (prefix != "c6502") {
              return std::nullopt;
            }
            if (name == "packed") {
              throw ParserError(
                  "`[[c6502::packed]]` was removed. C23's fixed underlying type gives an enum its "
                  "size: `enum e : uint8_t { ... }` is one byte (C23 §6.7.3.3)");
            }
            if (name == "inline_string") {
              throw ParserError(
                  "`[[c6502::inline_string]]` is spelled `[[c6502::inline_arg(text)]]`, and "
                  "`inline_string(self_contained)` is `inline_arg(text, self_contained)`; "
                  "`inline_arg` is the one attribute for a parameter whose argument follows "
                  "the JSR");
            }
            if (!is_c6502_attribute(name)) {
              std::string names;
              for (const std::string_view n : c6502_attribute_names()) {
                names += (names.empty() ? "" : ", ") + std::string(n);
              }
              throw ParserError("unknown attribute `c6502::" + name +
                                "`; c6502's attributes are " + names +
                                ", and the parameter registers `in_a`, `in_x`, `in_y`, `in_ay`, "
                                "and so on");
            }
            return Item{false, name, *attribute_argument(*this, "c6502::" + name, args)};
          });
          if (item) {
            items.push_back(std::move(*item));
          }
        }
      }
      if (at(t.COMMA)) {
        take();
        continue;
      }
      break;
    }
    expect(t.RBRACKET);
    expect(t.RBRACKET);
    specifiers.push_back(action("attribute_specifier", [&] {
      // C23 lets a standard attribute appear only once in an attribute
      // list.
      Attributes attrs;
      for (Item& item : items) {
        if (item.standard) {
          for (const auto& [n, a] : attrs.standard) {
            if (n == item.name) {
              throw ParserError("`" + item.name + "` appears twice in one attribute list");
            }
          }
          attrs.standard.emplace_back(item.name, std::move(item.arg));
        } else {
          attrs.c6502.emplace_back(item.name, std::move(item.arg));
        }
      }
      return attrs;
    }));
  } while (at(t.ATTR_OPEN));
  // One `Attributes` for them all.
  Attributes out;
  for (Attributes& a : specifiers) {
    out.c6502.insert(out.c6502.end(), a.c6502.begin(), a.c6502.end());
    out.standard.insert(out.standard.end(), a.standard.begin(), a.standard.end());
  }
  return out;
}

DeclList Descent::parse_declaration(std::optional<Attributes> prefix) {
  return Declarations(*this).declaration(std::move(prefix));
}

DeclList Descent::parse_var_decl(std::optional<Attributes> prefix) {
  return Declarations(*this).var_decl(std::move(prefix));
}

Type Descent::parse_type_name(TypeNameAlign* align) {
  return Declarations(*this).type_name(align);
}

void Descent::no_type_name_alignment(const TypeNameAlign& align) {
  if (align.alignment) {
    throw ParserError("`" + align.keyword +
                      "` goes only in a declaration, a member declaration, or a compound "
                      "literal's type name (C23 §6.7.6p2), and this type name is none of them");
  }
}

}  // namespace c6502::parser
