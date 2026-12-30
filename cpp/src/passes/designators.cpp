#include "passes/designators.h"

#include <algorithm>
#include <memory>

#include "errors.h"
#include "passes/type_checker.h"
#include "pyrepr.h"

namespace c6502::passes::designators {

namespace {

namespace ir = ::c6502::c99_ast;
using Type = ir::Type_data_type;
using Exp = ir::Type_exp;
using Int = asdl::Int;
using type_checking::c_type;
using type_checking::is_anonymous_member;
using type_checking::member_name;
using type_checking::is_struct_or_union;
using type_checking::strip_quals;

[[noreturn]] void error(const std::string& message) {
  throw type_checking::TypeCheckError(message);
}

bool is_aggregate(const Type& t) {
  return asdl::isa<ir::Array, ir::Structure, ir::Union>(strip_quals(t));
}

const std::string& tag_of(const Type& t) {
  if (const auto* s = std::get_if<ir::Structure>(&t)) {
    return s->tag;
  }
  return std::get<ir::Union>(t).tag;
}

std::string plural(Int n) { return n != Int(1) ? "s" : ""; }

std::string spell(const std::vector<ir::Type_designator>& designators) {
  std::string out;
  for (const ir::Type_designator& d : designators) {
    if (const auto* index = std::get_if<ir::IndexDesignator>(&d)) {
      out += "[" + asdl::int_to_string(index->index) + "]";
    } else {
      out += "." + std::get<ir::MemberDesignator>(d).member;
    }
  }
  return out;
}

// The members of a struct or union as `(name, type)` pairs, in
// declaration order.
using Members = std::vector<std::pair<std::string, Type>>;

// Returns the members of the struct or union `tag`, or none when it has
// no body.
std::optional<Members> members_in(const TypeTable& types, const std::string& tag) {
  const StructLayout* layout = types.find(tag);
  if (layout == nullptr || !layout->complete) {
    return std::nullopt;
  }
  Members members;
  for (const MemberInfo& m : layout->members) {
    members.emplace_back(m.name, m.type);
  }
  return members;
}

bool find_member(const Type& t, std::string_view member, const TypeTable& types,
                 std::vector<std::string>& path) {
  const auto members = members_in(types, tag_of(strip_quals(t)));
  if (!members) {
    return false;
  }
  for (const auto& [name, type] : *members) {
    if (name == member) {
      return true;
    }
  }
  for (const auto& [name, type] : *members) {
    if (is_anonymous_member(name)) {
      path.push_back(name);
      if (find_member(type, member, types, path)) {
        return true;
      }
      path.pop_back();
    }
  }
  return false;
}

// Returns the type of the subobject that `d` names in an object of type
// `t`, or none when `t` has no such subobject.
std::optional<Type> type_at(const Type& t, const ir::Type_designator& d,
                            const TypeTable& types) {
  const Type& t_unq = strip_quals(t);
  const auto* named = std::get_if<ir::MemberDesignator>(&d);
  if (named == nullptr) {
    const Int index = std::get<ir::IndexDesignator>(d).index;
    const auto* a = std::get_if<ir::Array>(&t_unq);
    if (a == nullptr || (a->size != Int(0) && index >= a->size)) {
      return std::nullopt;
    }
    return *a->element_type;
  }
  if (!is_struct_or_union(t_unq)) {
    return std::nullopt;
  }
  if (const auto members = members_in(types, tag_of(t_unq))) {
    for (const auto& [name, type] : *members) {
      if (name == named->member) {
        return type;
      }
    }
  }
  return std::nullopt;
}

// Returns the type of `e` when `e` is a struct or a union. For any other
// valid expression, the result isn't a struct or union type, but it may
// be none or differ from the type of `e`, as `a + 1` gets the type of the
// array `a`. The type checker hasn't seen `e` yet, and it reports the
// error later when an invalid expression gets a type here.
std::optional<Type> derived_type(const Exp& e, const Lookup& lookup) {
  const auto pointed_to = [](const std::optional<Type>& t) -> std::optional<Type> {
    if (!t) {
      return std::nullopt;
    }
    const Type& u = strip_quals(*t);
    if (const auto* p = std::get_if<ir::Pointer>(&u)) {
      return *p->referenced_type;
    }
    if (const auto* a = std::get_if<ir::Array>(&u)) {
      return *a->element_type;
    }
    return std::nullopt;
  };
  const auto returned = [&](std::optional<Type> t) -> std::optional<Type> {
    if (t && !asdl::isa<ir::FunType>(strip_quals(*t))) {
      t = pointed_to(t);
    }
    const auto* f = t ? std::get_if<ir::FunType>(&strip_quals(*t)) : nullptr;
    return f == nullptr ? std::nullopt : std::optional<Type>(*f->ret);
  };
  const auto either = [&](const Exp& a, const Exp& b) {
    auto t = derived_type(a, lookup);
    return pointed_to(t) ? t : derived_type(b, lookup);
  };
  const auto member = [&](std::optional<Type> t, const std::string& name) -> std::optional<Type> {
    if (!t || !is_struct_or_union(*t)) {
      return std::nullopt;
    }
    std::vector<std::string> path = anonymous_path(*t, name, lookup.types);
    path.push_back(name);
    for (const std::string& step : path) {
      const auto members = members_in(lookup.types, tag_of(strip_quals(*t)));
      if (!members) {
        return std::nullopt;
      }
      const auto it = std::find_if(members->begin(), members->end(),
                                   [&](const auto& m) { return m.first == step; });
      if (it == members->end()) {
        return std::nullopt;
      }
      t = it->second;
    }
    return t;
  };
  using E = ir::Kind_exp;
  switch (ir::kind(e)) {
    case E::Var:
      return lookup.type_of(std::get<ir::Var>(e).name);
    case E::FunctionCall:
      return returned(lookup.type_of(std::get<ir::FunctionCall>(e).name));
    case E::IndirectCall:
      return returned(derived_type(*std::get<ir::IndirectCall>(e).callee, lookup));
    case E::Dot: {
      const auto& d = std::get<ir::Dot>(e);
      return member(derived_type(*d.operand, lookup), d.member);
    }
    case E::Arrow: {
      const auto& a = std::get<ir::Arrow>(e);
      return member(pointed_to(derived_type(*a.operand, lookup)), a.member);
    }
    case E::Dereference: {
      const auto t = derived_type(*std::get<ir::Dereference>(e).exp, lookup);
      return t && asdl::isa<ir::FunType>(strip_quals(*t)) ? t : pointed_to(t);
    }
    case E::Subscript: {
      const auto& s = std::get<ir::Subscript>(e);
      return pointed_to(either(*s.array, *s.index));
    }
    case E::AddressOf: {
      const auto t = derived_type(*std::get<ir::AddressOf>(e).exp, lookup);
      return t ? std::optional<Type>(ir::Pointer{.referenced_type = *t}) : std::nullopt;
    }
    case E::Cast:
      return std::get<ir::Cast>(e).target_type;
    case E::CompoundLiteral:
      return std::get<ir::CompoundLiteral>(e).target_type;
    case E::Binary: {
      const auto& b = std::get<ir::Binary>(e);
      return asdl::isa<ir::Add, ir::Subtract>(b.op) ? either(*b.left, *b.right) : std::nullopt;
    }
    case E::Conditional: {
      const auto& c = std::get<ir::Conditional>(e);
      const auto t = derived_type(*c.true_clause, lookup);
      return t && is_struct_or_union(*t) ? t : either(*c.true_clause, *c.false_clause);
    }
    case E::Comma:
      return derived_type(*std::get<ir::Comma>(e).right, lookup);
    case E::StructUpdate:
      return derived_type(*std::get<ir::StructUpdate>(e).base, lookup);
    case E::Assignment:
      return derived_type(*std::get<ir::Assignment>(e).lval, lookup);
    case E::CompoundAssignment:
      return derived_type(*std::get<ir::CompoundAssignment>(e).lval, lookup);
    case E::Prefix:
      return derived_type(*std::get<ir::Prefix>(e).operand, lookup);
    case E::Postfix:
      return derived_type(*std::get<ir::Postfix>(e).operand, lookup);
    default:
      return std::nullopt;
  }
}

// Returns whether `item`, in a braced list, initializes the whole
// subobject of the array, struct, or union type `t`. An item that doesn't
// initializes the first subobject in it (C23 §6.7.11p21).
bool initializes_whole(const Exp& item, const Type& t, const Lookup& lookup) {
  if (asdl::isa<ir::InitList>(item)) {
    return true;
  }
  const Type& u = strip_quals(t);
  if (const auto* a = std::get_if<ir::Array>(&u)) {
    return asdl::isa<ir::String>(item) &&
           asdl::isa<ir::Char, ir::SChar, ir::UChar>(strip_quals(*a->element_type));
  }
  const auto item_type = derived_type(item, lookup);
  return item_type && type_checking::types_equal(strip_quals(*item_type), u, lookup.types);
}

// Returns whether the braced list `init` of an object of type `t`, or a
// list nested in it, leaves out the braces of an array, struct, or union.
bool leaves_out_braces(const ir::InitList& init, const Type& t, const Lookup& lookup) {
  const auto in_item = [&](const Exp& item, const Type& item_t) {
    if (!is_aggregate(item_t)) {
      return false;
    }
    const auto* list = std::get_if<ir::InitList>(&item);
    return list != nullptr ? leaves_out_braces(*list, item_t, lookup)
                           : !initializes_whole(item, item_t, lookup);
  };
  const Type& u = strip_quals(t);
  if (const auto* a = std::get_if<ir::Array>(&u)) {
    return std::any_of(init.items.begin(), init.items.end(),
                       [&](const Exp& item) { return in_item(item, *a->element_type); });
  }
  if (!is_struct_or_union(u) || init.items.empty()) {
    return false;
  }
  const auto members = members_in(lookup.types, tag_of(u));
  if (!members) {
    return false;
  }
  if (asdl::isa<ir::Union>(u)) {
    for (const auto& [name, type] : *members) {
      if (!init.union_member || name == *init.union_member) {
        return in_item(init.items.front(), type);
      }
    }
    return false;
  }
  for (std::size_t i = 0; i < init.items.size() && i < members->size(); ++i) {
    if (in_item(init.items[i], (*members)[i].second)) {
      return true;
    }
  }
  return false;
}

struct Partial;

struct Slot {
  Int key = 0;
  std::optional<Exp> exp;
  std::unique_ptr<Partial> partial;
};

// The initializers given so far to the subobjects of an array, struct, or
// union of type `t`.
struct Partial {
  Type t;
  std::string path;
  std::vector<Slot> slots;
  // The struct or union expression that initialized the whole object, when
  // later items initialize parts of the object.
  std::optional<Exp> base;
  // Whether this object is part of one that has a `base`, and nothing
  // later than `base` initialized this object as a whole. A subobject
  // with no slot then keeps the value that `base` gives it, because the
  // default initialization of a subobject doesn't override an explicit
  // initializer (C23 §6.7.11p20 and example 12 in p37).
  bool in_base = false;

  Slot* find(Int key) {
    for (Slot& s : slots) {
      if (s.key == key) {
        return &s;
      }
    }
    return nullptr;
  }
};

bool has_side_effects(const Exp& node);

bool has_side_effects(const Partial& node) {
  if (node.base && has_side_effects(*node.base)) {
    return true;
  }
  for (const Slot& s : node.slots) {
    if (s.partial ? has_side_effects(*s.partial) : has_side_effects(*s.exp)) {
      return true;
    }
  }
  return false;
}

// The operand of `sizeof` isn't evaluated (C99 §6.5.3.4p2).
bool has_side_effects(const Exp& node) {
  using E = ir::Kind_exp;
  switch (ir::kind(node)) {
    case E::Assignment:
    case E::CompoundAssignment:
    case E::Prefix:
    case E::Postfix:
    case E::FunctionCall:
    case E::IndirectCall:
      return true;
    case E::SizeOfExp:
    case E::SizeOfType:
    case E::Constant:
    case E::String:
    case E::Var:
      return false;
    case E::Cast:
      return has_side_effects(*std::get<ir::Cast>(node).exp);
    case E::Unary:
      return has_side_effects(*std::get<ir::Unary>(node).exp);
    case E::Binary: {
      const auto& b = std::get<ir::Binary>(node);
      return has_side_effects(*b.left) || has_side_effects(*b.right);
    }
    case E::Conditional: {
      const auto& c = std::get<ir::Conditional>(node);
      return has_side_effects(*c.condition) || has_side_effects(*c.true_clause) ||
             has_side_effects(*c.false_clause);
    }
    case E::Dereference:
      return has_side_effects(*std::get<ir::Dereference>(node).exp);
    case E::AddressOf:
      return has_side_effects(*std::get<ir::AddressOf>(node).exp);
    case E::Subscript: {
      const auto& s = std::get<ir::Subscript>(node);
      return has_side_effects(*s.array) || has_side_effects(*s.index);
    }
    case E::InitList:
      for (const Exp& item : std::get<ir::InitList>(node).items) {
        if (has_side_effects(item)) {
          return true;
        }
      }
      return false;
    case E::Designation:
      return has_side_effects(*std::get<ir::Designation>(node).init);
    case E::Dot:
      return has_side_effects(*std::get<ir::Dot>(node).operand);
    case E::Arrow:
      return has_side_effects(*std::get<ir::Arrow>(node).operand);
    case E::Comma: {
      const auto& c = std::get<ir::Comma>(node);
      return has_side_effects(*c.left) || has_side_effects(*c.right);
    }
    case E::CompoundLiteral:
      return has_side_effects(*std::get<ir::CompoundLiteral>(node).init);
    case E::StructUpdate: {
      const auto& u = std::get<ir::StructUpdate>(node);
      return has_side_effects(*u.base) ||
             std::ranges::any_of(u.updates, [](const Exp& e) { return has_side_effects(e); });
    }
  }
  return false;
}

class Normalizer {
 public:
  explicit Normalizer(const Lookup& lookup) : lookup_(lookup) {}

  Exp list(const ir::InitList& init, const Type& t, const std::string& path) {
    const Type& t_unq = strip_quals(t);
    if (!is_aggregate(t_unq)) {
      for (const Exp& item : init.items) {
        if (const auto* d = std::get_if<ir::Designation>(&item)) {
          error("`" + path + "` is a scalar of type `" + c_type(t) +
                "`, so its initializer can't have the designator `" + spell(d->designators) +
                "`, which names an element of an array or a member of a struct or union (C23 "
                "§6.7.11p6-7)");
        }
      }
      return init;
    }
    Partial partial{.t = t_unq, .path = path};
    fill(partial, init);
    return emit(partial);
  }

 private:
  // The items of one braced list that aren't used yet, from number `next`
  // on. `designated` points to the initializer after the next item's
  // designators once `fill` has read them, and is null otherwise.
  struct Cursor {
    const std::vector<Exp>& items;
    std::size_t next = 0;
    const Exp* designated = nullptr;

    const ir::Designation* designation() const {
      return next < items.size() && designated == nullptr
                 ? std::get_if<ir::Designation>(&items[next])
                 : nullptr;
    }
    const Exp& item() const { return designated != nullptr ? *designated : items[next]; }
    void advance() {
      designated = nullptr;
      ++next;
    }
  };

  // Puts the items of the braced list `init` into the object that the
  // list initializes.
  void fill(Partial& partial, const ir::InitList& init) {
    Cursor cursor{.items = init.items};
    Int pos = 0;
    while (cursor.next < init.items.size()) {
      if (const ir::Designation* d = cursor.designation()) {
        cursor.designated = &*d->init;
        pos = place(partial, through_anonymous(partial.t, d->designators), 0, cursor) + Int(1);
        continue;
      }
      if (asdl::isa<ir::Union>(partial.t) && pos > Int(0)) {
        error("too many initializers for union `" + partial.path +
              "`: a union's list initializes one member, and an item without a designator "
              "can't follow another item (C23 §6.7.11p17)");
      }
      check_in_range(partial, pos);
      put(partial, pos, cursor);
      pos += Int(1);
    }
  }

  // Puts items into the subobjects of `partial` from number `pos` on.
  // `partial` has no braces of its own, so it takes only as many items as
  // it has subobjects, and the rest go to the subobjects after `partial`
  // (C23 §6.7.11p21). It also stops at an item with designators, since
  // those apply to the object that has the braces.
  void fill_without_braces(Partial& partial, Int pos, Cursor& cursor) {
    const Int count = subobjects(partial);
    while (pos < count && cursor.next < cursor.items.size() && cursor.designation() == nullptr) {
      put(partial, pos, cursor);
      pos += Int(1);
    }
  }

  // Returns the largest number of subobjects that a list without
  // designators can initialize, which is one for a union.
  Int subobjects(const Partial& partial) {
    if (const auto* a = std::get_if<ir::Array>(&partial.t)) {
      return a->size;
    }
    const auto n = static_cast<long long>(members(partial).size());
    return asdl::isa<ir::Union>(partial.t) ? Int(std::min(n, 1LL)) : Int(n);
  }

  // Initializes subobject `k` of `partial` with the cursor's item. When
  // the subobject is an array, struct, or union that the item can't
  // initialize as a whole, the item and those after it go to the
  // subobjects in it.
  void put(Partial& partial, Int k, Cursor& cursor) {
    const Type t = subobject_type(partial, k);
    if (!is_aggregate(t) || initializes_whole(cursor.item(), t, lookup_)) {
      set(partial, k, cursor.item());
      cursor.advance();
      return;
    }
    Slot& slot = opened(partial, k, t, sub_path(partial, k));
    fill_without_braces(*slot.partial, 0, cursor);
  }

  Type subobject_type(const Partial& partial, Int k) {
    if (const auto* a = std::get_if<ir::Array>(&partial.t)) {
      return *a->element_type;
    }
    return members(partial).at(static_cast<std::size_t>(k)).second;
  }

  // Returns the slot of subobject `k`, of type `t`, with a `Partial` in
  // it that holds what already initializes the subobject.
  Slot& opened(Partial& partial, Int k, const Type& t, const std::string& path) {
    if (asdl::isa<ir::Union>(partial.t)) {
      drop_other_members(partial, k);
    }
    Slot* slot = partial.find(k);
    if (slot == nullptr) {
      partial.slots.push_back(Slot{.key = k, .exp = std::nullopt, .partial = nullptr});
      slot = &partial.slots.back();
    }
    if (!slot->partial) {
      slot->partial = as_partial(slot->exp ? &*slot->exp : nullptr, t, path);
      slot->partial->in_base = !slot->exp && (partial.base || partial.in_base);
      slot->exp.reset();
    }
    return *slot;
  }

  // Returns `designators`, which apply to an object of type `t`, with a
  // designator added for each anonymous struct or union that they go
  // through. The first one that names no subobject and those after it are
  // copied unchanged, and `step` reports the error.
  std::vector<ir::Type_designator> through_anonymous(
      Type t, const std::vector<ir::Type_designator>& designators) {
    std::vector<ir::Type_designator> out;
    std::optional<Type> at = std::move(t);
    for (const ir::Type_designator& d : designators) {
      if (!out.empty() && at) {
        at = type_at(*at, out.back(), lookup_.types);
      }
      const auto* named = std::get_if<ir::MemberDesignator>(&d);
      if (at && named != nullptr && is_struct_or_union(*at)) {
        for (const std::string& name : anonymous_path(*at, named->member, lookup_.types)) {
          out.push_back(ir::MemberDesignator{.member = name});
          at = type_at(*at, out.back(), lookup_.types);
        }
      }
      out.push_back(d);
    }
    return out;
  }

  void check_in_range(const Partial& partial, Int k) {
    if (const auto* a = std::get_if<ir::Array>(&partial.t)) {
      if (a->size != Int(0) && k >= a->size) {
        error("too many initializers for array `" + partial.path + "`: the item for index " +
              asdl::int_to_string(k) + " is past the end of an array of " +
              asdl::int_to_string(a->size) + " element" + plural(a->size));
      }
      return;
    }
    const Members members = this->members(partial);
    const Int n = Int(static_cast<long long>(members.size()));
    if (k >= n) {
      error("too many initializers for struct `" + partial.path + "`: the struct has " +
            asdl::int_to_string(n) + " member" + plural(n) +
            ", and the item after the last one has no member to initialize");
    }
  }

  Members members(const Partial& partial) { return members_of(partial.t, partial.path); }

  Members members_of(const Type& t, const std::string& path) {
    auto members = members_in(lookup_.types, tag_of(t));
    if (!members) {
      const std::string kw = asdl::isa<ir::Union>(t) ? "union" : "struct";
      error("`" + path + "` has the incomplete type `" + kw + " " + tag_of(t) +
            "`, so it can't be initialized");
    }
    return std::move(*members);
  }

  struct Step {
    Int index = 0;
    Type type;
    std::string path;
  };

  Step step(const Type& t, const ir::Type_designator& d, const std::string& path) {
    const Type& t_unq = strip_quals(t);
    if (const auto* index = std::get_if<ir::IndexDesignator>(&d)) {
      const std::string spelled = "[" + asdl::int_to_string(index->index) + "]";
      const auto* a = std::get_if<ir::Array>(&t_unq);
      if (a == nullptr) {
        error("the designator `" + spelled + "` names an element of an array, and `" + path +
              "` has type `" + c_type(t) + "` (C23 §6.7.11p6)");
      }
      if (a->size != Int(0) && index->index >= a->size) {
        error("the designator `" + spelled + "` is past the end of `" + path + "`, an array of " +
              asdl::int_to_string(a->size) + " element" + plural(a->size) + " (C23 §6.7.11p6)");
      }
      return {index->index, *a->element_type, path + spelled};
    }
    const std::string& member = std::get<ir::MemberDesignator>(d).member;
    if (!asdl::isa<ir::Structure, ir::Union>(t_unq)) {
      error("the designator `." + member +
            "` names a member of a struct or union, and `" + path + "` has type `" + c_type(t) +
            "` (C23 §6.7.11p7)");
    }
    const Members members = members_of(t_unq, path);
    for (std::size_t k = 0; k < members.size(); ++k) {
      if (members[k].first == member) {
        return {Int(static_cast<long long>(k)), members[k].second, path + "." + member_name(member)};
      }
    }
    error("the designator `." + member + "` names no member of `" + path +
          "`, which has type `" + c_type(t) + "` (C23 §6.7.11p7)");
  }

  // Initializes the subobject of `partial` that `designators` name, from
  // number `first` on, with the cursor's item. The items after that one go
  // to the subobjects that follow, in each object inside `partial` that
  // the designators go into. Returns the number of the subobject of
  // `partial` that `designators[first]` names, and `fill` or the enclosing
  // `place` continues after that subobject.
  Int place(Partial& partial, const std::vector<ir::Type_designator>& designators,
            std::size_t first, Cursor& cursor) {
    const Step s = step(partial.t, designators[first], partial.path);
    if (designators.size() - first == 1) {
      put(partial, s.index, cursor);
      return s.index;
    }
    step(s.type, designators[first + 1], s.path);
    Partial& sub = *opened(partial, s.index, s.type, s.path).partial;
    const Int k = place(sub, designators, first + 1, cursor);
    fill_without_braces(sub, k + Int(1), cursor);
    return s.index;
  }

  void set(Partial& partial, Int k, const Exp& init) {
    if (asdl::isa<ir::Union>(partial.t)) {
      drop_other_members(partial, k);
    }
    if (Slot* old = partial.find(k)) {
      discard(*old, sub_path(partial, k));
      old->partial.reset();
      old->exp = init;
      return;
    }
    partial.slots.push_back(Slot{.key = k, .exp = init, .partial = nullptr});
  }

  void drop_other_members(Partial& partial, Int k) {
    std::vector<Int> others;
    for (const Slot& s : partial.slots) {
      if (s.key != k) {
        others.push_back(s.key);
      }
    }
    for (const Int j : others) {
      for (auto it = partial.slots.begin(); it != partial.slots.end(); ++it) {
        if (it->key == j) {
          Slot popped = std::move(*it);
          partial.slots.erase(it);
          discard(popped, sub_path(partial, j));
          break;
        }
      }
    }
  }

  std::string sub_path(const Partial& partial, Int k) {
    if (asdl::isa<ir::Array>(partial.t)) {
      return partial.path + "[" + asdl::int_to_string(k) + "]";
    }
    const Members members = this->members(partial);
    return partial.path + "." + member_name(members.at(static_cast<std::size_t>(k)).first);
  }

  // Returns a `Partial` for the object of type `t` at `path`, which holds
  // what the object's earlier initializer `old` gives it. A null `old`
  // means that no earlier item initialized the object as a whole.
  std::unique_ptr<Partial> as_partial(const Exp* old, const Type& t, const std::string& path) {
    auto partial = std::make_unique<Partial>(Partial{.t = strip_quals(t), .path = path});
    if (old == nullptr) {
      return partial;
    }
    const auto* list = std::get_if<ir::InitList>(old);
    // Braces can go around the string that initializes an array (C23
    // §6.7.11p15).
    const Exp* only = list != nullptr && list->items.size() == 1 ? &list->items.front() : old;
    if (const auto* s = std::get_if<ir::String>(only);
        s != nullptr && initializes_whole(*s, partial->t, lookup_)) {
      fill_from_string(*partial, *s);
    } else if (list != nullptr) {
      fill(*partial, *list);
    } else {
      partial->base = *old;
    }
    return partial;
  }

  // Initializes the elements of the character array `partial` with the
  // characters of `s`. The elements after the last character get no slot,
  // so they're zero, as C23 §6.7.11p22 requires.
  void fill_from_string(Partial& partial, const ir::String& s) {
    const std::vector<std::uint32_t> characters = pyrepr::code_points(s.str);
    const Int size = std::get<ir::Array>(partial.t).size;
    const auto n = Int(static_cast<long long>(characters.size()));
    if (n > size) {
      error("the string that initializes `" + partial.path + "` has " + asdl::int_to_string(n) +
            " character" + plural(n) + ", and the array has " + asdl::int_to_string(size) +
            " element" + plural(size) + " (C23 §6.7.11p3)");
    }
    for (const std::uint32_t c : characters) {
      const auto k = Int(static_cast<long long>(partial.slots.size()));
      set(partial, k, ir::Constant{.const_ = ir::ConstInt{.value = c & 0xFF}});
    }
  }

  void discard(const Slot& old, const std::string& path) {
    const bool effects = old.partial ? has_side_effects(*old.partial) : has_side_effects(*old.exp);
    if (effects) {
      error("a later designator overrides the initializer of `" + path +
            "`, which has side effects. C leaves it unspecified whether they happen (C23 "
            "§6.7.11p19), and c6502 doesn't evaluate an overridden initializer, so it rejects "
            "one with side effects");
    }
  }

  // Appends to `updates` a `Designation` for each initializer in
  // `partial`. `designators` lead from the object that has the `base` to
  // `partial`, and each `Designation` starts with them.
  void collect_updates(Partial& partial, const std::vector<ir::Type_designator>& designators,
                       std::vector<Exp>& updates) {
    std::ranges::sort(partial.slots, {}, &Slot::key);
    for (Slot& slot : partial.slots) {
      std::vector<ir::Type_designator> path = designators;
      if (asdl::isa<ir::Array>(partial.t)) {
        path.push_back(ir::IndexDesignator{.index = slot.key});
      } else {
        path.push_back(ir::MemberDesignator{
            .member = members(partial).at(static_cast<std::size_t>(slot.key)).first});
      }
      if (slot.partial && slot.partial->in_base) {
        collect_updates(*slot.partial, path, updates);
        continue;
      }
      Exp init = emit_item(&slot, subobject_type(partial, slot.key), sub_path(partial, slot.key));
      updates.push_back(ir::Designation{.designators = std::move(path), .init = std::move(init)});
    }
  }

  Exp emit(Partial& partial) {
    if (partial.base) {
      ir::StructUpdate out{.base = std::move(*partial.base)};
      collect_updates(partial, {}, out.updates);
      return out;
    }
    const Type& t = partial.t;
    if (const auto* a = std::get_if<ir::Array>(&t)) {
      const Type elem = *a->element_type;
      Int n = 0;
      for (const Slot& s : partial.slots) {
        if (s.key + Int(1) > n) {
          n = s.key + Int(1);
        }
      }
      ir::InitList out;
      for (Int k = 0; k < n; k += Int(1)) {
        out.items.push_back(emit_item(partial.find(k), elem, sub_path(partial, k)));
      }
      return out;
    }
    const Members members = this->members(partial);
    if (asdl::isa<ir::Union>(t)) {
      if (partial.slots.size() != 1) {
        throw InternalError("a union's initializer has no member or several");
      }
      Slot& slot = partial.slots.front();
      const auto& [name, m_type] = members.at(static_cast<std::size_t>(slot.key));
      ir::InitList out;
      out.items.push_back(emit_item(&slot, m_type, partial.path + "." + member_name(name)));
      out.union_member = name;
      return out;
    }
    Int n = 0;
    for (const Slot& s : partial.slots) {
      if (s.key + Int(1) > n) {
        n = s.key + Int(1);
      }
    }
    ir::InitList out;
    for (Int k = 0; k < n; k += Int(1)) {
      out.items.push_back(emit_item(partial.find(k), members.at(static_cast<std::size_t>(k)).second,
                                    sub_path(partial, k)));
    }
    return out;
  }

  Exp emit_item(Slot* item, const Type& t, const std::string& path) {
    if (item == nullptr) {
      return ir::InitList{};
    }
    if (item->partial) {
      return emit(*item->partial);
    }
    if (const auto* list = std::get_if<ir::InitList>(&*item->exp)) {
      if (has_designation(*item->exp) || leaves_out_braces(*list, t, lookup_)) {
        return this->list(*list, t, path);
      }
    }
    return *item->exp;
  }

  const Lookup& lookup_;
};

}  // namespace

Type designated_type(const Type& t, const std::vector<ir::Type_designator>& designators,
                     const TypeTable& types) {
  Type at = t;
  for (const ir::Type_designator& d : designators) {
    std::optional<Type> next = type_at(at, d, types);
    if (!next) {
      throw InternalError("an update of `" + c_type(t) + "` has no subobject `" +
                          spell(designators) + "`");
    }
    at = std::move(*next);
  }
  return at;
}

std::vector<std::string> anonymous_path(const Type& t, std::string_view member,
                                        const TypeTable& types) {
  std::vector<std::string> path;
  find_member(t, member, types, path);
  return path;
}

bool has_designation(const Exp& init) {
  if (asdl::isa<ir::Designation>(init)) {
    return true;
  }
  if (const auto* list = std::get_if<ir::InitList>(&init)) {
    for (const Exp& item : list->items) {
      if (has_designation(item)) {
        return true;
      }
    }
  }
  return false;
}

Exp normalize_initializer(Exp init, const Type& t, const Lookup& lookup,
                          const std::optional<std::string>& what) {
  const auto* list = std::get_if<ir::InitList>(&init);
  if (list == nullptr || (!has_designation(init) && !leaves_out_braces(*list, t, lookup))) {
    return init;
  }
  const std::string path = what ? *what : "(" + c_type(t) + "){...}";
  return Normalizer(lookup).list(*list, t, path);
}

}  // namespace c6502::passes::designators
