// The types and helpers of the declarations part of the parser's
// descent (parser_descent.h): the leaves of a specifier list, the
// declarator trees, and the functions over them that the files of the
// declarations share.
#pragma once

#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "asdl/runtime.h"
#include "c99_ast.h"
#include "lark_lexer.h"
#include "parser_descent.h"

namespace c6502::parser {

// One member a struct declaration declares: its name, which is empty for
// an anonymous struct or union, its type, and the alignment its
// alignment specifiers give, or 0 for none.
struct MemberSpec {
  std::string name;
  Type type;
  asdl::Int alignment = 0;
};

// One leaf of a specifier list: a keyword token, a tag specifier (a
// struct or union specifier), a typedef name (with a copy of its type),
// a typeof or an enum specifier (whole types of their own, as a typedef
// name is), a `_BitInt(N)`, or an alignment specifier. `type` is the
// terminal of each: the token's own, STRUCT or UNION for a tag,
// TYPEDEF_NAME for a typedef name or a typeof, ENUM for an enum, BITINT
// for `_BitInt(N)`, and the keyword's for an alignment specifier. A
// `_Bool` token is a BOOL token that keeps its spelling, as
// `type_specifier` makes it.
struct Spec {
  enum class Kind { kToken, kTag, kTypedef, kTypeof, kEnum, kBitInt, kAlign };
  Kind kind = Kind::kToken;
  int type = -1;
  // A token's spelling, `str(token)`, and an alignment specifier's
  // keyword.
  std::string text;
  // A tag specifier's tag, by its name in the AST.
  std::string tag;
  bool is_union = false;
  // Whether a tag specifier has no tag in the source, as in `struct {int
  // x;}`.
  bool untagged = false;
  // Whether a tag specifier has its body, or an enum specifier its list
  // of constants.
  bool defines = false;
  // Whether the tag specifier of `struct foo;` names a tag that the
  // function's parameter list defines (`Scope::parameter_tags`).
  bool parameter_tag = false;
  // A typedef name, typeof, or enum specifier: the name messages give
  // it, its type, and whether that type is an enumerated type.
  std::string name;
  std::optional<Type> data_type;
  bool enumerated = false;
  // A `_BitInt(N)` specifier's N.
  asdl::Int width = 0;
  // An alignment specifier's alignment, 0 for `alignas(0)`.
  asdl::Int alignment = 0;

  // Whether the leaf is a typedef name, a typeof, or an enum specifier,
  // each of which gives a whole type.
  bool is_typedef_like() const {
    return kind == Kind::kTypedef || kind == Kind::kTypeof || kind == Kind::kEnum;
  }
};

// The specifiers of one declaration, which the parse context keeps on a
// stack from the end of `decl_specs` to the action of the declaration
// that consumes them.
struct DeclSpecs {
  std::vector<Spec> specs;
  bool is_typedef() const;
};

// The storage-class specifier `split_specifiers` finds: none, one of
// the c99 storage classes, or `typedef`, which never reaches the AST.
enum class Storage { kNone, kStatic, kExtern, kRegister, kTypedef };

// What `split_specifiers` returns: the type, or for `auto` with no type
// specifier, no type and the qualifiers that apply to the type the
// initializer gives, and the storage class.
struct SplitSpecs {
  std::optional<Type> type;
  bool inferred = false;
  std::vector<Spec> qualifiers;
  Storage storage = Storage::kNone;
  // The function specifier `inline` (C23 §6.7.5), which may appear more
  // than once.
  bool is_inline = false;
  // The strictest alignment the alignment specifiers give, which is 0
  // when each is `alignas(0)`, or none when there is no alignment
  // specifier. `align_keyword` is the first one's keyword, for messages.
  std::optional<asdl::Int> alignment;
  std::string align_keyword;
};

// What `split_specifier_qualifiers` returns for a specifier-qualifier
// list: the type specifiers, the qualifier terminals, and the alignment
// as in SplitSpecs.
struct SplitSpecQuals {
  std::vector<Spec> type_specs;
  std::vector<int> qualifiers;
  std::optional<asdl::Int> alignment;
  std::string align_keyword;
};

// Returns the alignment that `spec`, an alignment specifier, adds to
// `alignment`: the stricter of the two (C23 §6.7.6p7), where none and 0
// mean no alignment.
std::optional<asdl::Int> add_alignment(std::optional<asdl::Int> alignment, const Spec& spec);

// One parameter of a function suffix, as `parameter_declaration`
// returns it: its name, or none for an unnamed one, its adjusted type,
// and its `param_registers` marker.
struct Param {
  std::optional<std::string> name;
  Type type;
  std::string marker;
};

// An `array_suffix` between brackets: the alias of its alternative
// (`array_size_plain`, `array_size_static`, `array_size_quals_static`,
// or `array_size_unspec`), and for the plain form, its qualifier tokens
// and its size expression.
struct ArraySuffix {
  std::string alias;
  std::vector<lark::Token> qualifiers;
  std::optional<Exp> size;
};

// A function suffix's parentheses: empty, `(void)`, a parameter list, or
// a K&R identifier list.
struct FunctionSuffix {
  enum class Kind { kEmpty, kVoid, kParams, kIdentifierList };
  Kind kind = Kind::kEmpty;
  std::vector<Param> params;
  // The scope of a `kParams` list, which has ended, or null for the
  // other kinds. It holds the enumeration constants and enum tags that
  // the parameters' types declare, which are in scope in a function
  // definition's body too (C23 §6.2.1p4).
  ScopePtr scope;
};

struct Suffix {
  bool is_array = false;
  ArraySuffix array;
  FunctionSuffix function;
};

struct Declarator;

// A `direct_declarator` or `direct_abstract_declarator`: its core, the
// declared name with the attributes after it, a declarator in
// parentheses, or nothing for an abstract one that starts with a
// suffix, and then its suffixes in source order. Lark nests a suffix's
// direct declarator inside it, so the walk applies the last suffix
// first.
struct Direct {
  enum class Core { kName, kParen, kNone };
  Core core = Core::kNone;
  std::string name;
  std::optional<Attributes> attrs;
  std::shared_ptr<const Declarator> inner;
  std::vector<Suffix> suffixes;
};

// A `declarator` or an `abstract_declarator`: its pointer, as the
// qualifier tokens of each `*` from the first one written, and its
// direct declarator, which an abstract declarator of pointers alone
// doesn't have.
struct Declarator {
  bool abstract = false;
  std::optional<std::vector<std::vector<lark::Token>>> pointer;
  std::optional<Direct> direct;
};

// What `_apply_declarator` returns: the name, the composed type, and the
// names and register markers of the parameters of the function suffix
// closest to the name, which are none when the declarator has no
// function suffix.
struct Applied {
  std::string name;
  Type type;
  std::optional<std::vector<std::optional<std::string>>> params;
  std::optional<std::vector<std::string>> registers;
  // The `scope` of that function suffix.
  ScopePtr param_scope;
};

// --- Specifiers and qualifiers (parser_specifiers.cpp) ---

// Returns the type that the type specifiers `type_specs` give.
Type resolve_data_type(const std::vector<Spec>& type_specs);
// Splits a declaration's specifiers into the type, the qualifiers, and
// the storage class.
SplitSpecs split_specifiers(const std::vector<Spec>& specs);
// Returns `data_type` with the `const` and `volatile` of `qualifiers`.
// Qualifying an array qualifies its elements (C99 §6.7.3.8).
Type apply_qualifiers(const Type& data_type, const std::vector<int>& qualifiers);
// Returns the qualifier terminals of `specs`' tokens.
std::vector<int> qualifier_kinds(const std::vector<Spec>& specs);
std::vector<int> qualifier_kinds(const std::vector<lark::Token>& tokens);
// Returns whether the specifiers include `auto`, and `constexpr`.
bool has_auto(const std::vector<Spec>& specs);
bool has_constexpr(const std::vector<Spec>& specs);
// Returns the keyword of a storage class, for messages.
std::string storage_name(Storage storage);
// Returns the c99 storage class of `storage`, which isn't `typedef`.
std::optional<c99_ast::Type_storage_class> storage_class(Storage storage);
// Returns whether `t` is one of the terminals of
// `_TYPE_SPECIFIER_TOKEN_TYPES` or of `_TYPE_QUALIFIER_TOKEN_TYPES`.
bool is_type_specifier_type(int t);
bool is_type_qualifier_type(int t);
// Returns `(tag, is_union)` for each struct and union type in `t`,
// outermost first.
std::vector<std::pair<std::string, bool>> type_tags(const Type& t);
// Returns `t` without its qualifiers, at the top and on an array's
// elements at any depth.
Type unqualified_type(const Type& t);

// --- Attributes (parser_specifiers.cpp) ---

std::optional<Attributes> merge_attributes(const std::optional<Attributes>& a,
                                           const std::optional<Attributes>& b);
// Returns the c6502 attributes of `attrs` after checking each standard
// one against `kind`, or none.
std::optional<std::vector<std::pair<std::string, AttributeArg>>> c6502_attributes(
    const std::optional<Attributes>& attrs, std::string_view kind, std::string_view where);
void no_c6502_attributes(const std::optional<Attributes>& attrs, std::string_view kind,
                         std::string_view where);
void no_enum_attributes(const std::optional<Attributes>& attrs);
bool is_noreturn(const std::optional<Attributes>& attrs);
// Removes `save_hardware_stack` from a declaration's leading attributes
// and returns whether it was there.
bool take_hw_stack_save(std::optional<Attributes>& attrs);
// Returns the `param_registers` marker of a parameter.
std::string register_marker(
    const std::optional<std::vector<std::pair<std::string, AttributeArg>>>& specs,
    bool is_register);

struct FunctionAttributes {
  std::optional<std::string> abi_annotation;
  bool carry_return = false;
  std::optional<asdl::Int> address;
  std::vector<std::string> preserves;
};
FunctionAttributes extract_function_attributes(
    const std::optional<std::vector<std::pair<std::string, AttributeArg>>>& specs,
    std::string_view where);
std::optional<c99_ast::Type_placement> extract_object_placement(
    const std::optional<std::vector<std::pair<std::string, AttributeArg>>>& specs,
    std::string_view name);
std::optional<std::string> extract_section(
    const std::optional<std::vector<std::pair<std::string, AttributeArg>>>& specs,
    std::string_view where);

// --- Declarators (parser_declarators.cpp) ---

std::string declarator_name(const Declarator& d);
const std::optional<Attributes>& declarator_attributes(const Declarator& d);
Applied apply_declarator(Descent& p, const Declarator& d, Type base);
Type apply_abstract_declarator(Descent& p, const Declarator& d, Type base);
// Returns the parameter type `t` after C99's adjustments of an array and
// a function to a pointer (§6.7.5.3p7-8).
Type adjust_param_type(const Type& t);

}  // namespace c6502::parser
