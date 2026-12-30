// The type checker. It stamps the program it is given in place. A method
// that replaces fields of an expression takes a reference to the
// expression's slot, and a function that wraps its argument in a new
// expression, such as `convert_to` and `decay_if_array`, takes the
// expression by value and returns the result, so a caller writes `e =
// convert_to(std::move(e), t)`.
//
// The parser's folds make a checker of their own, fill `symbols`,
// `types` (through `check_struct_decl`), and `constexpr_values`, install
// `named_constant` as the resolver of constant_expression.h, and call
// `check_exp` or `check_block_var`, so those members are public.
#pragma once

#include <map>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

#include "asdl/runtime.h"
#include "c99_ast.h"
#include "errors.h"
#include "passes/constant_expression.h"
#include "passes/designators.h"
#include "passes/type_checking.h"
#include "passes/type_checking_types.h"

namespace c6502::passes::type_checking {

using Exp = c99_ast::Type_exp;
using Int = asdl::Int;
using constant_expression::NamedConstant;

class TypeCheckError : public CompileError {
 public:
  explicit TypeCheckError(const std::string& message)
      : CompileError("TypeCheckError", message) {}
};

// The error for an array, struct, or union of more than SIZE_MAX bytes.
// The parser's folds skip a struct body that fails their type check,
// which leaves the struct incomplete, so they throw this one instead of
// skipping it, and a fold of `sizeof` reports the size and not an
// incomplete type.
class TooLargeError : public TypeCheckError {
 public:
  using TypeCheckError::TypeCheckError;
};

std::string repr_or_none(const std::optional<Type>& t);
std::string c_type_or_none(const std::optional<Type>& t);

// Returns the `data_type` field of `exp`, or none for a `String`, a
// `Designation`, or a `StructUpdate`, which have no such field.
const std::optional<Type>& data_type_of(const Exp& exp);
// Returns the `data_type` field of `exp` to stamp, or null for a
// `String`, a `Designation`, or a `StructUpdate`.
std::optional<Type>* data_type_slot(Exp& exp);

// Returns whether the unqualified `t` is a type the type-generic
// <stdbit.h> functions take (C23 §7.18.3p2): a standard unsigned integer
// type other than `bool`, or `unsigned _BitInt(N)` for N of 8, 16, 32,
// or 64.
bool is_stdbit_generic_type(const Type& t);
// Returns the parameter type of the <stdbit.h> function with the suffix
// `suffix` ("uc", "us", "ui", "ul", or "ull").
Type stdbit_parameter_type(std::string_view suffix);

// Returns whether `a` and `b` are the same type, or differ only in three
// ways. Where one has an array of unknown size, the other can have an
// array of any size (C23 §6.7.7.3p6). The parameters of two function
// types can differ in their own qualifiers (C23 §6.7.7.4p14), as in
// `void (const int)` and `void (int)`. A qualifier of the type a
// parameter points to counts, so `void (const int *)` and `void (int *)`
// aren't compatible. Where one type names a struct or union, the other
// can name a compatible one from another scope. Two structs or two
// unions are compatible once both are complete, if they have the same
// tag, and the same members with compatible types (C23 §6.2.7p1).
// `types` gives the members. The overload without `types` takes the
// members from the innermost `NamedConstants` (constant_expression.h).
// When that gives no layouts, the overload returns true only for
// identical types.
bool types_equal(const Type& a, const Type& b, const TypeTable& types);
bool types_equal(const Type& a, const Type& b);

// Returns the composite type of `a` and `b`, which are compatible (C23
// §6.2.7p3). It's `a`, with the size from `b` for each array whose size
// only `b` gives. A struct or union in `a` is returned unchanged, so an
// array size that only the members in `b` give is left out, although the
// standard forms the composite types of the members too.
Type composite_type(const Type& a, const Type& b);

std::string value_str(const ValueTree& value);

// Returns the initial value of a file-scope object `name` after another
// declaration: an `Initial` over a `Tentative` over a `NoInitializer`.
// Two `Initial`s are a redefinition, which throws.
InitialValue merge_initial_value(const std::string& name, const InitialValue& old,
                                 const InitialValue& next);

// Returns whether `t` is a scalar value type that can be an operand
// without decay: the arithmetic types, pointers, and `nullptr_t` (C99
// §6.2.5, C23 §6.2.5p26). An array, a function, a struct, and a union
// aren't, since an array decays before every operand site checks this.
bool is_scalar_type(const Type& t);
// Returns `is_scalar_type`, or whether `t` is an array, a struct, or a
// union, the types a declaration may give an object.
bool is_declarable_object_type(const Type& t);
bool is_arithmetic_type(const Type& t);

// Returns whether `op` always gives 0 or 1: a comparison, `&&`, or `||`.
bool is_truth_op(const c99_ast::Type_binary_operator& op);
std::string_view binary_op_spelling(const c99_ast::Type_binary_operator& op);
// Returns whether `exp`, not yet type-checked, always gives 0 or 1: a
// comparison, `&&`, `||`, `!`, or the constant 0 or 1, which a
// `return_bool_in_carry` function returns as it is.
bool is_truth_valued(const Exp& exp);

// Throws for a definition of an object with `[[c6502::address(...)]]`,
// which names memory the program doesn't own.
void check_unowned_object(const std::string& name, const InitialValue& initial,
                          const std::optional<Int>& address);
// Throws for `preserves_x` on a function whose result may come back
// with a byte in X, and for `preserves_y` on one whose result comes
// back with a byte in Y. `types` may be null.
void check_preserves(const std::string& name, const Type& ftype, const NameSet& preserves,
                     const TypeTable* types);
// Returns the size of the value member, 1 or 2, when `ret` is a struct
// that a `return_bool_in_carry` function may return (exactly two
// members, an integer of 1 or 2 bytes and then a `bool`), or none.
// `types` may be null.
std::optional<int> carry_struct_value_bytes(const Type& ret, const TypeTable* types);
// Returns the size, 1 to 3, of a struct or union `ret` that a function
// returns by value in A, X, and Y with no hidden sret pointer, or 0 for
// any other type, including a larger struct or union. A
// `return_bool_in_carry` function's struct takes its own convention,
// which its callers check first. `types` may be null, and then the
// result is 0.
int register_aggregate_bytes(const Type& ret, const TypeTable* types);
// Returns the number of bytes of a return of type `ret` that come back
// in A, X, and Y: 1 for a 1-byte integer, 2 for `int`, `unsigned int`,
// and a pointer, `register_aggregate_bytes` for a struct or union, and 0
// for anything else, which comes back in HARGS. `types` may be null.
int register_return_bytes(const Type& ret, const TypeTable* types);
// Returns whether a function of type `fun_type` returns a struct or
// union through a hidden sret pointer, its first TAC parameter. A
// function without `return_bool_in_carry` (`carry_return`) returns that
// way every struct or union for which `register_aggregate_bytes` gives
// 0. Anything that isn't a `FunType` gives false.
bool returns_through_sret(const Type& fun_type, bool carry_return, const TypeTable* types);
// Returns the section of `name` after another declaration, which has to
// agree with the earlier one when both give one.
std::optional<std::string> merge_section(const std::string& name,
                                         const std::optional<std::string>& prior,
                                         const std::optional<std::string>& next);
// Throws when a section goes with `address` or `zeropage`.
void check_section(const std::string& name, const std::optional<std::string>& section,
                   const std::optional<Int>& address,
                   const std::optional<c99_ast::Type_placement>& placement);
// Throws for `return_bool_in_carry` on a function whose return type
// isn't `bool` or a struct of a value and a `bool`. `types` may be null.
void check_carry_return_type(const std::string& name, const Type& ret, const TypeTable* types);

// Returns `t` with every `Const` and `Volatile` removed at any depth,
// for comparing types modulo qualifiers.
Type strip_quals_recursive(const Type& t);
// Returns whether `t` has a top-level `Const`, under a `Volatile` or
// not.
bool is_const_qualified(const Type& t);
// Returns whether `t` has a top-level `Volatile`, under a `Const` or
// not.
bool is_volatile_qualified(const Type& t);
// Returns the type of a member of type `member_t` reached through a
// container of type `container_t`, with the container's qualifiers
// (C99 §6.5.2.3p3). Qualifying an array qualifies its elements.
Type propagate_quals(const Type& member_t, const Type& container_t);
// Returns the type two pointer operands meet at, or none when their
// pointees aren't compatible (C99 §6.5.8p2, §6.5.9p2, §6.5.15p6).
std::optional<Type> composite_pointer(const Type& tl, const Type& tr);

// Returns the bytes a value of type `t` occupies. A struct or union
// needs a complete layout in `types`, which may be null. Throws for
// `void`, a function type, and an incomplete struct or union.
Int sizeof_type(const Type& t, const TypeTable* types = nullptr);
// Returns the alignment of the complete object type `t` (C23 §6.2.8),
// which is 1 for every type but a struct or union with a member of a
// stricter alignment, or an array of one. Throws as `sizeof_type` does.
Int alignof_type(const Type& t, const TypeTable* types);

// Throws unless a `register` object of type `t` fits in at most
// `max_bytes` registers. `where` begins the message.
void check_register_object(const Type& t, int max_bytes, std::string_view where);
// Throws unless a parameter of type `t` with an `in_*` attribute naming
// the registers `regs` ("Y", "YA", ...) is an integer or a pointer with
// one byte for each register.
void check_named_register_param(const Type& t, std::string_view regs, std::string_view where);

class TypeChecker;

// Throws if the declared or named type `t` isn't well formed (C99
// §6.7.5.2p1): an array of `void`, of functions, or of an incomplete
// type, an incomplete array where `require_complete` is set, or a
// struct or union tag that is undeclared, out of scope, of the other
// kind, or incomplete where `require_complete` is set. `types` null
// skips the checks of tags. With `checker` set, a tag not in scope is
// rejected, and a tag never declared is declared incomplete in the
// checker's innermost tag scope.
void check_well_formed_type(const Type& t, std::string_view where, const TypeTable* types,
                            bool require_complete = false, TypeChecker* checker = nullptr);

// Throws when `t` is a function type, which can't be the target of
// `what` (an assignment, a compound assignment, `++`, or `--`).
void require_not_function(const Type& t, std::string_view what);

// Returns `exp` converted from an array to a pointer to its first
// element, or from a function to a pointer to it (C99 §6.3.2.1p3-4), as
// an `AddressOf` stamped with the pointer type, or `exp` unchanged.
Exp decay_if_array(Exp exp);

// Returns whether the unqualified `t` is a pointer to a function.
bool is_pointer_to_function(const Type& t);
// Returns the name of the function or function pointer that the callee
// `exp` calls through `*` and `&` that don't change which function it
// is, or none.
std::optional<std::string> callee_name(const Exp& exp, const SymbolTable& symbols);

// Returns whether `exp` is a null pointer constant as the pointer
// conversions read one: an integer constant 0 under any casts,
// `nullptr`, or a named constant of integer type and value 0.
bool is_null_pointer_constant(const Exp& exp);
// Returns whether the type-checked `exp` is a null pointer constant as
// C23 §6.3.2.3p3 defines one, the test for converting to `nullptr_t`.
bool is_c23_null_pointer_constant(const Exp& exp);

// Returns the integer constant of `t`'s variant holding `value`, which
// `coerce_int_to_type` reduced, as a nonnegative bit pattern.
c99_ast::Type_const const_for_value(Int value, const Type& t);

// Returns `exp` converted to `target` as by assignment (C99 §6.5.16.1):
// unchanged when its type is compatible with `target` (`types_equal`)
// once the qualifiers of both are removed at every depth, and otherwise
// in an implicit `Cast` stamped with `target`. Throws for a conversion
// that only an explicit cast may make, or none may.
Exp convert_to(Exp exp, const Type& target);

// Returns the IEEE 754 bits or the integer that the constant `c`
// initializes an object of type `target_type` with.
Int coerce_init_const_value(const c99_ast::Type_const& c, const Type& target_type);
// Returns `value`, of type `source_type`, converted to `target_type` as
// a static initializer's value: an integer, or the IEEE 754 bits of a
// floating type.
Int coerce_init_value(Int value, const Type& source_type, const Type& target_type);
// Returns the type of the constant `c`. A `ConstChar` is a `signed
// char`, as the constant evaluator and `c99_to_tac` take it.
Type constant_type(const c99_ast::Type_const& c);
// Returns the address constant `exp` initializes a static pointer with.
// `symbols` and `types` may be null.
AddressInit address_constant(const Exp& exp, const std::string& name, const SymbolTable* symbols,
                             const TypeTable* types);
// Returns the offset of an address computed from a null pointer, as in
// `&((struct s *)0)->m`, or none.
std::optional<Int> null_based_offset(const Exp& exp, const TypeTable* types);
// Returns the value tree of the scalar initializer `exp` of the static
// object `name` of type `target_type`: an integer, the bits of a
// floating value, or an `AddressInit`.
ValueTree const_init_value(const Exp& exp, const Type& target_type, const std::string& name,
                           const SymbolTable* symbols = nullptr, const TypeTable* types = nullptr);
// Returns the value tree of an object of type `t` with every byte zero.
ValueTree zero_aggregate(const Type& t, const TypeTable* types = nullptr);
bool is_char_element(const Type& t);
// Returns `FunAttr.param_zeropage` from a function_decl's
// `param_registers`, where a `zeropage(addr)` parameter is "@addr".
std::vector<std::optional<Int>> param_zeropage(const std::vector<std::string>& markers);
// Returns `t` completed by its initializer when it is an array of
// unknown size (C99 §6.7.8p22). `init` may be null.
Type size_from_initializer(const Type& t, const Exp* init, std::string_view what);
// Returns the constant that `{}` gives a scalar of type `t`.
Exp empty_init_zero(const Type& t);
// Returns the expression that initializes a scalar of type `t` from its
// initializer `init` (C23 §6.7.11p12).
Exp unbrace_scalar_init(Exp init, const Type& t, std::string_view what);
// Returns the value tree of a string literal that initializes an array
// of `n` characters.
ValueTree string_to_value_tuple(const std::string& s, Int n);
// Returns the value tree of the initializer `init` of the static object
// `name` of type `var_type`.
ValueTree const_init_aggregate(const Exp& init, const Type& var_type, const std::string& name,
                               const SymbolTable* symbols = nullptr,
                               const TypeTable* types = nullptr);
// Returns the index in `layout` of the member a union's braced list
// initializes.
int union_member_index(const StructLayout& layout, const c99_ast::InitList& init);

// Walks one program and fills `symbols` and `types`, which accumulate
// over its declarations. Tag visibility is per block: `tag_scopes` is a
// stack of sets, pushed for each block scope (compound statements,
// `for` headers, and function bodies) and popped at its end, with the
// file scope at the bottom. A `Structure(tag)` is valid only while its
// tag is in a live scope. The layouts are flat in `types`, so a block
// can't shadow a tag.
class TypeChecker {
 public:
  SymbolTable symbols;
  TypeTable types;
  // The type the enclosing function returns, while a body is checked.
  std::optional<Type> return_type;
  // Whether the body being checked is a `return_bool_in_carry`
  // function's, whose `return e;` returns `e != 0`.
  bool carry_return = false;
  // The innermost `switch` whose body is being checked: its `cases`, and
  // the values of the labels checked so far.
  struct OpenSwitch {
    c99_ast::SwitchStmt& stmt;
    std::set<Int> seen_values;
  };
  OpenSwitch* open_switch = nullptr;
  std::vector<std::set<std::string, std::less<>>> tag_scopes{1};
  // Each `constexpr` object checked so far, by name, with its type and
  // its value tree in the form of `Initial.value`, which
  // `named_constant` gives the evaluator.
  std::map<std::string, NamedConstant, std::less<>> constexpr_values;
  // The index of each function's `[[c6502::inline_arg(text)]]` parameter,
  // or none, from its first declaration, which every later one has to
  // agree with (type_checker_inline.cpp).
  std::map<std::string, std::optional<std::size_t>, std::less<>> inline_params;
  // The text of each string literal, by the `str@N` name string lifting
  // gave it, as the code points of its `String`.
  std::map<std::string, std::string, std::less<>> literal_text;
  // The name of the inline-string parameter of the function whose body
  // is checked, or none.
  std::optional<std::string> inline_param_name;
  // The `__c6502_reset_stack()` that starts the body being checked, the
  // one place the builtin may be called, or null.
  const c99_ast::FunctionCall* reset_call = nullptr;
  // What the declarations of each object with static storage so far say
  // of its alignment specifiers, which C23 §6.7.6p8 makes agree: the
  // alignment the first declaration with one gives, or 0, and whether a
  // declaration with an initializer had none.
  struct DeclaredAlignment {
    Int specified = 0;
    bool unaligned_definition = false;
  };
  std::map<std::string, DeclaredAlignment, std::less<>> declared_alignments;

  // Throws when the alignment specifier of `vd` is weaker than its
  // type's alignment. For a static object, whose symbol is in the table,
  // it also records the alignment, and throws for one that disagrees
  // with another declaration's or that its fixed address isn't a
  // multiple of. c99_to_tac reads an automatic object's alignment from
  // its declaration and its type.
  void check_object_alignment(const c99_ast::Type_var_decl& vd);
  // Throws when the static object `name`, whose attributes are `attr`,
  // has a fixed address that isn't a multiple of its alignment, or goes
  // in zero page with an alignment above 1 and no address.
  void check_placed_alignment(const std::string& name, const StaticAttr& attr) const;
  // Gives each static object the alignment of its type, for an object
  // whose struct or union type the unit completes after every
  // declaration of the object, as in `extern struct z zz; struct z
  // {...};`. An `extern` object's alignment goes in the link metadata,
  // and the linker checks the definition against it.
  void align_completed_objects();

  void push_tag_scope();
  void pop_tag_scope();
  bool tag_visible(std::string_view tag) const;
  void record_tag_visible(const std::string& tag);
  // Declares the tag of the struct or union `t` as incomplete in the
  // innermost scope, the rule that a `struct foo` in any declaration
  // introduces the tag. Only called for a tag never seen.
  void auto_introduce_tag(const Type& t);
  // Throws unless the controlling expression `exp` of an `if`, a loop,
  // or `?:` has scalar type or is an array, which decays (C99
  // §6.8.4.1p1). `where` begins the message.
  void require_scalar_controlling(const Exp& exp, std::string_view where) const;
  // Throws when `exp` has an incomplete struct or union type, at sites
  // that read or write its value (C99 §6.7.2.1p8).
  void require_complete_value(const Exp& exp, std::string_view where) const;
  // Throws when the pointer type `ptr` points to `void`, a function, an
  // incomplete struct or union, or an array of unknown size, at sites
  // that do arithmetic on the pointer (C23 §6.5.7p2, p3) or subscript it
  // (C23 §6.5.3.2p1). `where` begins the message.
  void require_complete_pointee(const Type& ptr, std::string_view where) const;
  void check_well_formed(const Type& t, std::string_view where, bool require_complete = false);

  void check_block(c99_ast::Type_block& block);
  void check_block_item(c99_ast::Type_block_item& item);
  void check_block_declaration(c99_ast::Type_declaration& decl);
  // Returns the initializer `init` of the object `name` (none for a
  // compound literal) of type `t` in positional form (designators.h).
  Exp normalize_init(Exp init, const Type& t, const std::optional<std::string>& name);
  void check_block_var(c99_ast::Type_var_decl& vd);
  void check_block_var_body(c99_ast::Type_var_decl& vd);
  // Adds the automatic object `vd` declares to the scope with the type
  // `t`, and checks the rules that every automatic object follows, in a
  // block and in the first clause of a `for` alike.
  void declare_automatic(const c99_ast::Type_var_decl& vd, const Type& t);
  // Returns the type and value of the named constant `exp`, a
  // `constexpr` object, a compound literal constant, or a `.` member of
  // one, or none. Throws ConstantExpressionError for a member of a union
  // constant other than the one its initializer sets.
  std::optional<NamedConstant> named_constant(const Exp& exp);
  std::optional<ValueTree> structure_constant_init(c99_ast::Type_var_decl& vd);
  void begin_constexpr(c99_ast::Type_var_decl& vd);
  void end_constexpr(c99_ast::Type_var_decl& vd);
  // Returns whether the initializer of `vd` names `vd` itself, which C99
  // §6.2.1p7 allows, since the object's scope starts at the end of its
  // declarator, as in `void *q = &q;`. With `evaluated_only`, a name in
  // the operand of `sizeof`, which isn't evaluated, doesn't count, as in
  // `constexpr int x = sizeof x;`.
  static bool init_names_itself(const c99_ast::Type_var_decl& vd, bool evaluated_only = false);
  static bool has_address(const ValueTree& value);
  std::optional<std::string> volatile_part(const Type& t, std::set<std::string>* seen = nullptr);
  void check_constexpr_init(const Exp& init, const Type& t, const std::string& name);
  void check_constexpr_string(const c99_ast::String& s, const Type& element,
                              const std::string& name);
  Type check_compound_literal(c99_ast::CompoundLiteral& exp);
  void check_string_array_init(c99_ast::String& init, const c99_ast::Array& arr_type,
                               const std::string& name);
  // Checks `item`, which initializes a subobject of the struct or union
  // type `t` and has to be a braced list, a `StructUpdate`, or an
  // expression whose type is `t` or compatible with it. `what` names the
  // subobject in messages.
  void check_struct_item(Exp& item, const Type& t, const std::string& what);
  // How messages name an item of a braced list or an update of a
  // `StructUpdate`.
  struct ItemNames {
    // The object that the list or the `StructUpdate` initializes, and the
    // subobject of that object that the item or update initializes, as in
    // `v` and `v.m`.
    std::string object;
    std::string subobject;
    // `member` and the member's name in quotation marks, or `element` and
    // the element's index. An update has `member` and the path of its
    // subobject in quotation marks, as in `'a[1].x'`.
    std::string kind;
    std::string which;
  };
  // Checks `item`, which initializes a subobject of type `t`, and converts
  // it to `t` when `t` is a scalar type.
  void check_init_item(Exp& item, const Type& t, const ItemNames& names);
  void check_struct_init_list(c99_ast::InitList& init, const Type& struct_type,
                              const std::string& var_name);
  void check_array_init_list(c99_ast::InitList& init, const c99_ast::Array& arr_type,
                             const std::string& var_name);

  void check_program(c99_ast::Program& prog);
  void check_file_scope_declaration(c99_ast::Type_declaration& decl);
  void check_struct_decl(c99_ast::Type_struct_decl& sd);
  StructLayout compute_layout(const c99_ast::Type_struct_decl& sd);
  bool contains_self_struct(const Type& t, const std::string& tag) const;
  MemberInfo lookup_member(const Type& t, const std::string& member, std::string_view where) const;
  // Returns `operand`, which has the type `t`, with a `Dot` around it
  // for each anonymous struct or union through which `t` has the member
  // `member`, and sets `t` to the type of the result.
  Exp through_anonymous(Exp operand, Type& t, const std::string& member) const;
  void check_file_scope_var_well_formed(c99_ast::Type_var_decl& vd);
  void check_file_scope_var(c99_ast::Type_var_decl& vd);
  void check_file_scope_var_body(c99_ast::Type_var_decl& vd);
  void check_function_decl(c99_ast::Type_function_decl& fd);
  // Checks the `[[c6502::inline_arg(text)]]` marker of a declaration: one
  // parameter at most, of a pointer to a const character type, not on
  // `main`, and the same parameter as every other declaration.
  void check_inline_string_decl(const c99_ast::Type_function_decl& fd,
                                const c99_ast::FunType& ftype);
  // Throws when `name` is a function with an inline-string parameter,
  // whose address a use of the name as a value takes.
  void check_inline_string_address(const std::string& name) const;
  // Throws unless the argument of a call of `callee` at its
  // inline-string parameter is a string literal without a NUL before
  // its end, or the calling function's own inline-string parameter.
  void check_inline_string_call(const std::string& callee, std::vector<Exp>& args);
  // Throws when the definition `fd` passes its inline-string parameter
  // on other than as its last action, or changes it while passing it on.
  void check_inline_string_forwards(c99_ast::Type_function_decl& fd);
  void add_or_merge_static_object(const std::string& name, const Type& type,
                                  const InitialValue& initial, bool is_global,
                                  const std::optional<c99_ast::Type_placement>& placement = {},
                                  const std::optional<std::string>& section = {});
  // Checks and converts the arguments `args` of a call against
  // `fn_type`, stamps the call's type in `call_type`, and returns it.
  // `label` names the callee in messages.
  Type check_call_args(std::optional<Type>& call_type, std::string_view label,
                       const c99_ast::FunType& fn_type, std::vector<Exp>& args);
  Type check_builtin_call(c99_ast::FunctionCall& exp);
  Type check_stdbit_call(c99_ast::FunctionCall& exp);
  Type check_bin_to_bcd_call(c99_ast::FunctionCall& exp);
  Type check_bcd_call(c99_ast::FunctionCall& exp);
  Type check_bcd_ckd_call(c99_ast::FunctionCall& exp);
  Type check_ckd_call(c99_ast::FunctionCall& exp);
  // Checks the packed BCD operands `exp.args[first:]` and converts them
  // to the result type, which is `target` when given and otherwise the
  // widest operand type. Returns the result type.
  Type check_bcd_operands(c99_ast::FunctionCall& exp, std::size_t first,
                          const std::optional<Type>& target);
  c99_ast::FunType check_callee(c99_ast::IndirectCall& exp);
  bool is_bool_var(const Exp& exp) const;
  bool is_carry_call(const Exp& exp) const;
  void add_or_merge_function(const std::string& name, const c99_ast::FunType& ftype, bool defined,
                             bool is_global, bool carry_return = false,
                             const std::optional<Int>& address = {},
                             const NameSet& preserves = {},
                             const std::optional<std::string>& section = {},
                             const std::vector<std::optional<Int>>& param_zeropage = {},
                             bool noreturn = false);
  void check_statement(c99_ast::Type_statement& stmt);
  void check_switch(c99_ast::SwitchStmt& stmt);
  void check_case_value(c99_ast::CaseStmt& stmt);
  void check_for_init(c99_ast::Type_for_init& init);

  Type pointer_equality_common_type(Exp& lhs, Exp& rhs, const Type& tl, const Type& tr);
  std::optional<Type> check_nullptr_binary(c99_ast::Binary& exp, const Type& tl, const Type& tr);
  // Type-checks `exp` in place: stamps its type and its operands',
  // wraps operands in the implicit conversions, and returns its type.
  Type check_exp(Exp& exp);
};

// The result of `check_program`: the program stamped in place, with the
// symbol table and the type table.
struct CheckedProgram {
  SymbolTable symbols;
  TypeTable types;
};

// Type-checks the program `prog` in place and returns its tables, or
// throws TypeCheckError (or ConstantExpressionError) for an error in it.
CheckedProgram check_program(c99_ast::Program& prog);

}  // namespace c6502::passes::type_checking
