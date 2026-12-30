// Rewrites a braced initializer (C23 §6.7.11) into the positional form,
// which has one item per subobject in order, up to the last subobject
// that is initialized. An array, struct, or union that no single
// expression initializes has a list as its item, and a subobject that
// nothing initializes has `{}`. A union's list has one item, and
// `InitList.union_member` names the member. That is, the rewrite follows
// the designators (`[2] = v`, `.x = v`, `.a[2].b = v`), and it adds the
// braces that the program left out, as in `int a[2][2] = {1, 2, 3, 4};`.
// When an item initializes part of a struct or union that an expression
// initialized before it, as in `{.t = s, .t.x = 1}`, the item for the
// struct or union is a `StructUpdate`.
#pragma once

#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "c99_ast.h"
#include "passes/type_checking.h"

namespace c6502::passes::designators {

// Returns the declared type of the object or function `name`, or none
// when there is no declaration of it.
using TypeOf = std::function<std::optional<c99_ast::Type_data_type>(const std::string& name)>;

// The declarations that an initializer can depend on. Whether `s` in
// `{s, 1}` initializes a struct or the struct's first member depends on
// the type of `s`.
struct Lookup {
  // The structs and unions declared so far. The functions here don't read
  // the sizes and offsets, which string_lifting.cpp leaves at 0.
  const TypeTable& types;
  TypeOf type_of;
};

// Returns the names in the AST of the anonymous members through which
// the struct or union type `t` has the member `member`, the outermost
// first. The members of an anonymous struct or union are members of the
// type that holds it (C23 §6.7.3.2). The path is empty when `member` is
// one of `t`'s own members, and when `t` has no such member.
std::vector<std::string> anonymous_path(const c99_ast::Type_data_type& t, std::string_view member,
                                        const TypeTable& types);

// Returns the type of the subobject of an object of type `t` that
// `designators` name. They come from an update in a `StructUpdate`, so
// they name every anonymous member they go through.
c99_ast::Type_data_type designated_type(const c99_ast::Type_data_type& t,
                                        const std::vector<c99_ast::Type_designator>& designators,
                                        const TypeTable& types);

// Returns whether the braced list `init`, or a list nested in it, has a
// designation.
bool has_designation(const c99_ast::Type_exp& init);

// Returns the initializer `init` of an object of type `t` in positional
// form. A list that has no designation and leaves out no braces comes
// back unchanged, as does an initializer that isn't a list. `what` names
// the object in messages as the program spells it, and is none for a
// compound literal, which the messages call `(T){...}`. Throws
// TypeCheckError for a designator that doesn't fit the type it applies
// to, an array index past the end, an item with no subobject left to
// initialize, a string that's longer than its array when a later item
// initializes an element of the array, and an overridden initializer with
// side effects.
c99_ast::Type_exp normalize_initializer(c99_ast::Type_exp init, const c99_ast::Type_data_type& t,
                                        const Lookup& lookup,
                                        const std::optional<std::string>& what);

}  // namespace c6502::passes::designators
