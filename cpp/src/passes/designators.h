// Rewrites a braced initializer (C23 §6.7.11) into the positional form,
// which has one item per subobject in order, up to the last subobject
// that is initialized. An array, struct, or union that no single
// expression initializes has a list as its item, and a subobject that
// nothing initializes has `{}`. A union's list has one item, and
// `InitList.union_member` names the member. That is, the rewrite follows
// the designators (`[2] = v`, `.x = v`, `.a[2].b = v`), and it adds the
// braces that the program left out, as in `int a[2][2] = {1, 2, 3, 4};`.
#pragma once

#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "c99_ast.h"

namespace c6502::passes::designators {

// The members of a struct or union as `(name, type)` pairs, in
// declaration order.
using Members = std::vector<std::pair<std::string, c99_ast::Type_data_type>>;

// Returns the members of the struct or union `tag`, or none when the tag
// has no body.
using LayoutOf = std::function<std::optional<Members>(std::string_view tag)>;

// Returns the declared type of the object or function `name`, or none
// when there is no declaration of it.
using TypeOf = std::function<std::optional<c99_ast::Type_data_type>(const std::string& name)>;

// The declarations that an initializer can depend on. Whether `s` in
// `{s, 1}` initializes a struct or the struct's first member depends on
// the type of `s`.
struct Lookup {
  LayoutOf layout_of;
  TypeOf type_of;
};

// Returns the names in the AST of the anonymous members through which
// the struct or union type `t` has the member `member`, the outermost
// first. The members of an anonymous struct or union are members of the
// type that holds it (C23 §6.7.3.2). The path is empty when `member` is
// one of `t`'s own members, and when `t` has no such member.
std::vector<std::string> anonymous_path(const c99_ast::Type_data_type& t, std::string_view member,
                                        const LayoutOf& layout_of);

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
// initialize, an overridden initializer with side effects, and a
// designator or item that overrides part of what a string or another
// single expression initializes.
c99_ast::Type_exp normalize_initializer(c99_ast::Type_exp init, const c99_ast::Type_data_type& t,
                                        const Lookup& lookup,
                                        const std::optional<std::string>& what);

}  // namespace c6502::passes::designators
