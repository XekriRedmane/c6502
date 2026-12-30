#include "fuzz/initializer_braces.h"

#include <algorithm>
#include <cstddef>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "py_random.h"

namespace c6502::fuzz::initializer_braces {

namespace {

struct Type {
  enum class Kind { kScalar, kChars, kArray, kStruct, kUnion };
  Kind kind = Kind::kScalar;
  std::string name;     // the scalar type, or the struct or union type
  int size = 1;         // in bytes
  int count = 0;        // the elements of `kChars` and `kArray`
  int element = -1;     // the index of an array's element type
  struct Member {
    std::string name;
    int type = 0;
  };
  std::vector<Member> members;
};

// The most bytes an object takes. The limit keeps the frames of most
// programs within the 253 bytes that the unoptimized build can address,
// and the fuzzer counts the other programs as rejected.
constexpr int kMostBytes = 12;

// Each random draw is made in a statement of its own, since C++ leaves
// the order of evaluation of an expression's operands unspecified.
class Generator {
 public:
  Generator(asdl::Int seed, Overrides overrides)
      : r_(seed), updates_(overrides == Overrides::kAny) {}

  std::string program();

 private:
  using Kind = Type::Kind;

  // What the items written so far give one object. A scalar with no value
  // here is zero, unless it's in one of the `switched` unions.
  struct Object {
    std::map<std::string, int> values;
    // The index of the member that each union holds, by the union's path.
    std::map<std::string, int> chosen;
    // The objects that an expression of struct or union type initialized.
    std::set<std::string> copied;
    // The unions, among the `copied` objects and their subobjects, that a
    // later item gave another member. The bytes of the new member that the
    // item doesn't store keep the values that the expression gave them,
    // and the generator doesn't work those values out.
    std::set<std::string> switched;
    // The number of elements of the outermost array that items reach.
    int reached = 0;
  };

  bool chance(double x) { return r_.random() < x; }
  int randint(int a, int b) { return static_cast<int>(r_.randint(a, b)); }

  int add(Type t) {
    types_.push_back(std::move(t));
    return static_cast<int>(types_.size()) - 1;
  }
  int scalar();
  int inner_type(int depth);
  void aggregate(int depth);
  std::string declare(int type, const std::string& name) const;
  int subobjects(const Type& t) const;
  int sub_type(const Type& t, int k) const;
  std::string step(const Type& t, int k) const;
  static bool holds(const std::string& outer, const std::string& path);
  static bool any_holds(const std::set<std::string>& outers, const std::string& path);
  void forget(const std::string& path);
  std::string constant(int type, const std::string& path, std::map<std::string, int>& values);
  void copy_whole(int type, const std::string& path);
  int held(const std::string& path) const;
  void enter(const Type& t, const std::string& path, int k);
  void put_value(const std::string& path);
  std::string number(int value) const;
  bool item(int type, const std::string& path, bool braces);
  bool items_from(int type, const std::string& path, int first);
  void braced(int type, const std::string& path);
  bool designated(int type, const std::string& path);
  void list(int type, const std::string& path);
  void check(int type, const std::string& path);
  void object(int k);

  py_random::Random r_;
  const bool updates_;
  // The values of the scalars in the constant of each struct or union
  // type, by the type's index and the scalar's path from the constant.
  std::map<int, std::map<std::string, int>> constants_;
  std::vector<Type> types_;
  std::vector<int> aggregates_;
  std::string structs_;
  std::string list_;
  Object now_;
  // Whether one expression in the list being written may initialize a
  // whole struct, as the `constexpr` object of its type does, or a whole
  // character array, as a string does. When `updates_` is false, a list
  // that can go back to an earlier subobject has no such expression, since
  // a later item could override part of what the expression initializes.
  bool whole_ = false;
  // Whether the object is automatic, so its items needn't be constants.
  bool automatic_ = false;
  std::string checks_;
  int count_ = 0;
};

int Generator::scalar() {
  static const std::vector<std::string> kNames = {"uint8_t", "uint8_t", "int16_t", "char"};
  Type t;
  t.name = r_.choice(kNames);
  t.size = t.name == "int16_t" ? 2 : 1;
  return add(t);
}

int Generator::inner_type(int depth) {
  if (chance(.15)) {
    Type t;
    t.kind = Kind::kChars;
    t.count = randint(2, 4);
    t.size = t.count;
    t.element = add(Type{.kind = Kind::kScalar, .name = "char"});
    return add(t);
  }
  if (depth > 0 && !aggregates_.empty() && chance(.45)) {
    return r_.choice(aggregates_);
  }
  if (depth > 0 && chance(.4)) {
    Type t;
    t.kind = Kind::kArray;
    t.element = inner_type(depth - 1);
    t.count = randint(1, 3);
    t.size = t.count * types_[static_cast<std::size_t>(t.element)].size;
    return add(t);
  }
  return scalar();
}

void Generator::aggregate(int depth) {
  Type t;
  do {
    t = Type{};
    t.kind = chance(.25) ? Kind::kUnion : Kind::kStruct;
    t.size = 0;
    const int members = randint(1, 3);
    for (int k = 0; k < members; ++k) {
      Type::Member m;
      m.name = "m" + std::to_string(k);
      m.type = inner_type(depth);
      const int size = types_[static_cast<std::size_t>(m.type)].size;
      t.size = t.kind == Kind::kUnion ? std::max(t.size, size) : t.size + size;
      t.members.push_back(m);
    }
  } while (t.size > kMostBytes / 2);
  t.name = (t.kind == Kind::kUnion ? "union t" : "struct t") + std::to_string(aggregates_.size());
  structs_ += t.name + " {";
  for (const Type::Member& m : t.members) {
    structs_ += " " + declare(m.type, m.name) + ";";
  }
  structs_ += " };\n";
  aggregates_.push_back(add(t));
}

std::string Generator::declare(int type, const std::string& name) const {
  const Type& t = types_[static_cast<std::size_t>(type)];
  if (t.kind == Kind::kChars || t.kind == Kind::kArray) {
    return declare(t.element, name + "[" + std::to_string(t.count) + "]");
  }
  return t.name + " " + name;
}

int Generator::subobjects(const Type& t) const {
  return t.kind == Kind::kChars || t.kind == Kind::kArray ? t.count
                                                          : static_cast<int>(t.members.size());
}

int Generator::sub_type(const Type& t, int k) const {
  return t.kind == Kind::kChars || t.kind == Kind::kArray
             ? t.element
             : t.members[static_cast<std::size_t>(k)].type;
}

// Returns the designator of subobject `k`, which is also what follows the
// object in an expression that names the subobject.
std::string Generator::step(const Type& t, int k) const {
  return t.kind == Kind::kChars || t.kind == Kind::kArray
             ? "[" + std::to_string(k) + "]"
             : "." + t.members[static_cast<std::size_t>(k)].name;
}

// Returns whether the object at `path` is the one at `outer` or a part of
// it.
bool Generator::holds(const std::string& outer, const std::string& path) {
  return path.starts_with(outer) && (path.size() == outer.size() || path[outer.size()] == '.' ||
                                     path[outer.size()] == '[');
}

bool Generator::any_holds(const std::set<std::string>& outers, const std::string& path) {
  return std::ranges::any_of(outers, [&](const std::string& o) { return holds(o, path); });
}

// Drops the values that earlier items gave the object at `path` and its
// subobjects.
void Generator::forget(const std::string& path) {
  std::erase_if(now_.copied, [&](const std::string& p) { return holds(path, p); });
  std::erase_if(now_.switched, [&](const std::string& p) { return holds(path, p); });
  const auto drop = [&](auto& map) {
    for (auto it = map.lower_bound(path); it != map.end() && it->first.starts_with(path);) {
      const char next = it->first.size() == path.size() ? '.' : it->first[path.size()];
      it = next == '.' || next == '[' ? map.erase(it) : std::next(it);
    }
  };
  drop(now_.values);
  drop(now_.chosen);
}

// Returns the index of the member that the union at `path` holds, or -1
// when nothing has initialized the union. The objects that `copy_whole`
// names in its expressions hold the first member of each union.
int Generator::held(const std::string& path) const {
  const auto it = now_.chosen.find(path);
  if (it != now_.chosen.end()) {
    return it->second;
  }
  return any_holds(now_.copied, path) ? 0 : -1;
}

// Records that the next item initializes subobject `k` of the object at
// `path`, or something inside that subobject.
void Generator::enter(const Type& t, const std::string& path, int k) {
  if (t.kind == Kind::kUnion) {
    if (held(path) != k) {
      const bool copied = any_holds(now_.copied, path);
      forget(path);
      if (copied) {
        now_.copied.insert(path);
        now_.switched.insert(path);
      }
    }
    now_.chosen[path] = k;
  }
  if (path == "x") {
    now_.reached = std::max(now_.reached, k + 1);
  }
}

std::string Generator::number(int value) const {
  return automatic_ && value % 3 == 0 ? "zero + " + std::to_string(value) : std::to_string(value);
}

void Generator::put_value(const std::string& path) {
  const int v = randint(1, 99);
  now_.values[path] = v;
  list_ += number(v);
}

// Appends to `list_` an expression of the struct or union type `type`,
// which initializes the whole object at `path`.
void Generator::copy_whole(int type, const std::string& path) {
  const std::string& name = types_[static_cast<std::size_t>(type)].name;
  const std::string suffix = name.substr(name.find(' ') + 1);
  forget(path);
  if (!updates_) {
    // The constant of each type is initialized by `{7}`, which gives
    // its first scalar the value 7 and leaves the others zero.
    std::string first = path;
    int at = type;
    while (types_[static_cast<std::size_t>(at)].kind != Kind::kScalar) {
      const Type& u = types_[static_cast<std::size_t>(at)];
      first += step(u, 0);
      at = sub_type(u, 0);
    }
    now_.values[first] = 7;
    list_ += "k" + suffix;
    return;
  }
  for (const auto& [scalar, value] : constants_.at(type)) {
    now_.values[path + scalar] = value;
  }
  now_.copied.insert(path);
  // None of the expressions is a call, because a call has side effects, and
  // c6502 rejects an initializer with side effects when a later item
  // overrides all of it.
  const int form = randint(0, 2);
  if (!automatic_ || form == 0) {
    list_ += "k" + suffix;
  } else if (form == 1) {
    list_ += "v" + suffix;
  } else {
    list_ += "*(zero ? 0 : &v" + suffix + ")";
  }
}

// Appends to `list_` what initializes the object of `type` at `path`.
// `braces` says that the text may start with a brace. The first item in
// an object without braces can't start with one, since the brace would be
// the object's. The list may end partway through such an object, and then
// the function returns false.
bool Generator::item(int type, const std::string& path, bool braces) {
  const Type t = types_[static_cast<std::size_t>(type)];
  if (t.kind == Kind::kScalar) {
    now_.values.erase(path);
    const bool own = braces && chance(.05);
    list_ += own ? "{" : "";
    put_value(path);
    list_ += own ? "}" : "";
    return true;
  }
  const int form = randint(0, 9);
  if (t.kind == Kind::kChars && form < 4 && whole_) {
    forget(path);
    std::string s;
    const int length = randint(1, t.count);
    for (int k = 0; k < length; ++k) {
      const int c = randint('a', 'z');
      s += static_cast<char>(c);
      now_.values[path + "[" + std::to_string(k) + "]"] = c;
    }
    list_ += "\"" + s + "\"";
    return true;
  }
  if (form < 3 && braces) {
    forget(path);
    braced(type, path);
    return true;
  }
  if (form < 5 && whole_ && (t.kind == Kind::kStruct || t.kind == Kind::kUnion)) {
    copy_whole(type, path);
    return true;
  }
  const int count = t.kind == Kind::kUnion ? 1 : subobjects(t);
  for (int k = 0; k < count; ++k) {
    if (k > 0) {
      if (chance(.04)) {
        return false;
      }
      list_ += ", ";
    }
    enter(t, path, k);
    if (!item(sub_type(t, k), path + step(t, k), k > 0)) {
      return false;
    }
  }
  return true;
}

// Writes items for the subobjects of the object at `path` from number
// `first` on, each after a comma. Returns false when the list ends early.
bool Generator::items_from(int type, const std::string& path, int first) {
  const Type t = types_[static_cast<std::size_t>(type)];
  if (t.kind == Kind::kUnion) {
    return true;
  }
  for (int k = first; k < subobjects(t); ++k) {
    if (chance(.06)) {
      return false;
    }
    list_ += ", ";
    enter(t, path, k);
    if (!item(sub_type(t, k), path + step(t, k), true)) {
      return false;
    }
  }
  return true;
}

// Writes the items of the object at `path` in braces.
void Generator::braced(int type, const std::string& path) {
  const Type t = types_[static_cast<std::size_t>(type)];
  list_ += "{";
  enter(t, path, 0);
  if (item(sub_type(t, 0), path + step(t, 0), true)) {
    items_from(type, path, 1);
  }
  list_ += "}";
}

// Writes the designators of a random subobject of the object at `path`,
// an item for that subobject, and items for the subobjects after it.
// Returns false when the list ends early.
bool Generator::designated(int type, const std::string& path) {
  const Type t = types_[static_cast<std::size_t>(type)];
  int k = randint(0, subobjects(t) - 1);
  if (!automatic_ && t.kind == Kind::kUnion && any_holds(now_.copied, path)) {
    // When a constant initialized a union in a static object, c6502
    // rejects a later item that sets part of a member other than the one
    // the union holds.
    k = held(path);
  }
  const int sub = sub_type(t, k);
  const std::string sub_path = path + step(t, k);
  list_ += step(t, k);
  enter(t, path, k);
  const bool deeper = types_[static_cast<std::size_t>(sub)].kind != Kind::kScalar && chance(.6);
  bool more = false;
  if (deeper) {
    more = designated(sub, sub_path);
  } else {
    list_ += " = ";
    more = item(sub, sub_path, true);
  }
  return more && items_from(type, path, k + 1);
}

// Writes the whole braced list of the object at `path`.
void Generator::list(int type, const std::string& path) {
  list_.clear();
  now_ = Object{};
  const int jumps = randint(0, 3) + (updates_ ? 2 : 0);
  whole_ = updates_ || jumps < 2;
  if (jumps == 0) {
    braced(type, path);
    return;
  }
  list_ = "{";
  for (int k = 0; k < jumps; ++k) {
    list_ += k > 0 ? ", " : "";
    designated(type, path);
  }
  list_ += "}";
}

// Adds a comparison of each scalar of the object at `path` with its value,
// and leaves out the scalars whose values the generator doesn't work out
// (`Object::switched`).
void Generator::check(int type, const std::string& path) {
  const Type& t = types_[static_cast<std::size_t>(type)];
  if (t.kind == Kind::kScalar) {
    const auto it = now_.values.find(path);
    if (it == now_.values.end() && any_holds(now_.switched, path)) {
      return;
    }
    checks_ += "  if (" + path + " != " + std::to_string(it == now_.values.end() ? 0 : it->second) +
               ") return " + std::to_string(++count_) + ";\n";
    return;
  }
  if (t.kind == Kind::kUnion) {
    const auto it = now_.chosen.find(path);
    const int k = it == now_.chosen.end() ? 0 : it->second;
    check(sub_type(t, k), path + step(t, k));
    return;
  }
  for (int k = 0; k < subobjects(t); ++k) {
    check(sub_type(t, k), path + step(t, k));
  }
}

void Generator::object(int k) {
  int type = r_.choice(aggregates_);
  const bool unsized = chance(.4);
  if (unsized || chance(.2)) {
    Type t;
    t.kind = Kind::kArray;
    t.element = type;
    t.count = std::min(4, std::max(1, kMostBytes / types_[static_cast<std::size_t>(type)].size));
    type = add(t);
  }
  automatic_ = chance(.5);
  list(type, "x");
  std::string declared = declare(type, "x");
  if (unsized) {
    types_[static_cast<std::size_t>(type)].count = now_.reached;
    declared = types_[static_cast<std::size_t>(types_[static_cast<std::size_t>(type)].element)].name +
               " x[]";
  }
  checks_ += "static int object" + std::to_string(k) + "(int zero) {\n  " +
             (automatic_ ? "" : "static ") + declared + " = " + list_ + ";\n";
  if (unsized) {
    checks_ += "  static_assert(sizeof x == " + std::to_string(now_.reached) + " * sizeof x[0]);\n";
  }
  check(type, "x");
  checks_ += "  return zero;\n}\n";
}

// Returns a braced initializer for the part of a constant at `path`, which
// has the type `type`. An empty `path` stands for the whole constant. The
// initializer leaves out no braces, and it gives a random value to every
// scalar except those in the members of a union after the first. The
// values also go in `values`, by the scalar's path.
std::string Generator::constant(int type, const std::string& path,
                                std::map<std::string, int>& values) {
  const Type& t = types_[static_cast<std::size_t>(type)];
  if (t.kind == Kind::kScalar) {
    return std::to_string(values[path] = randint(1, 99));
  }
  std::string items;
  const int count = t.kind == Kind::kUnion ? 1 : subobjects(t);
  for (int k = 0; k < count; ++k) {
    items += (k > 0 ? ", " : "") + constant(sub_type(t, k), path + step(t, k), values);
  }
  return "{" + items + "}";
}

std::string Generator::program() {
  const int count = randint(2, 4);
  for (int k = 0; k < count; ++k) {
    aggregate(k > 0 ? 2 : 1);
  }
  std::string constants;
  for (const int k : aggregates_) {
    const std::string& name = types_[static_cast<std::size_t>(k)].name;
    const std::string suffix = name.substr(name.find(' ') + 1);
    if (!updates_) {
      constants += "constexpr " + name + " k" + suffix + " = {7};\n";
      continue;
    }
    const std::string init = constant(k, "", constants_[k]);
    constants += "constexpr " + name + " k" + suffix + " = " + init + ";\n" + name + " v" +
                 suffix + " = " + init + ";\n";
  }
  std::string calls;
  const int objects = randint(3, 6);
  for (int k = 0; k < objects; ++k) {
    object(k);
    calls += "  if ((r = object" + std::to_string(k) + "(0))) return r;\n";
  }
  return "#include <stdint.h>\n\n" + structs_ + constants + checks_ +
         "int main(void) {\n  int r;\n" + calls + "  return 0;\n}\n";
}

}  // namespace

std::string program(asdl::Int seed, Overrides overrides) {
  return Generator(seed, overrides).program();
}

}  // namespace c6502::fuzz::initializer_braces
