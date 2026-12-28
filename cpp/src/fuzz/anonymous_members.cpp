#include "fuzz/anonymous_members.h"

#include <cstddef>
#include <string>
#include <vector>

#include "py_random.h"

namespace c6502::fuzz::anonymous_members {

namespace {

// A member of a type: a scalar, an array of bytes, or an inner struct or
// union, whose `name` only the twin has.
struct Member {
  std::string name;
  std::string type;
  int count = 0;  // the elements of an array, or 0
  bool is_union = false;
  std::vector<Member> members;

  bool inner() const { return !members.empty(); }
};

// A scalar inside a type, by its name in each twin.
struct Leaf {
  std::string plain;
  std::string twin;
  std::string type;
};

// The text of a part of the program as each twin has it.
struct Pair {
  std::string plain;
  std::string twin;

  void add(const std::string& text) {
    plain += text;
    twin += text;
  }
  void add(const Pair& p) {
    plain += p.plain;
    twin += p.twin;
  }
};

// The most bytes the scalars of a type may take, counting every member
// of a union. The limit keeps the frames of most programs within the 253
// bytes that the unoptimized build can address, and the fuzzer counts
// the other programs as rejected.
constexpr int kMostBytes = 14;

// Each random draw is made in a statement of its own, since C++ leaves
// the order of an expression's operands open.
class Generator {
 public:
  explicit Generator(asdl::Int seed) : r_(seed) {}

  std::string program();

 private:
  bool chance(double x) { return r_.random() < x; }
  int randint(int a, int b) { return static_cast<int>(r_.randint(a, b)); }

  Member scalar();
  Member inner(int depth);
  std::vector<Member> members(int depth, int least);
  Pair declaration(const Member& m, int indent) const;
  void leaves(const Member& m, const std::string& twin,
              std::vector<Leaf>& out) const;
  std::string value(const std::string& type);
  Pair positional(const Member& m, const std::string& twin,
                  std::vector<Leaf>& set);
  void designated(const Member& m, const std::string& twin,
                  std::vector<Pair>& items, std::vector<Leaf>& set);
  Pair initializer(const Member& type, std::vector<Leaf>& set);
  void check(const std::string& condition) {
    out_ += "  if (" + condition + ") return " + std::to_string(++checks_) + ";\n";
  }
  void operation(const std::string& object, const std::string& access,
                 const std::vector<Leaf>& all);
  void type(int k);

  py_random::Random r_;
  std::string out_;
  int names_ = 0;
  int bytes_ = 0;
  int checks_ = 0;
};

Member Generator::scalar() {
  static const std::vector<std::string> kTypes = {"uint8_t",  "uint8_t",  "int8_t",
                                                  "uint16_t", "uint16_t", "uint32_t"};
  Member m;
  m.name = "m" + std::to_string(++names_);
  m.type = r_.choice(kTypes);
  int size = m.type == "uint16_t" ? 2 : m.type == "uint32_t" ? 4 : 1;
  if (size == 1 && chance(.3)) {
    m.count = randint(2, 3);
    size *= m.count;
  }
  bytes_ += size;
  return m;
}

Member Generator::inner(int depth) {
  Member m;
  m.name = "u" + std::to_string(++names_);
  m.is_union = chance(.5);
  m.members = members(depth, m.is_union ? 2 : 1);
  return m;
}

std::vector<Member> Generator::members(int depth, int least) {
  std::vector<Member> out;
  const int count = randint(least, 3);
  for (int k = 0; k < count; ++k) {
    if (depth < 3 && bytes_ < kMostBytes / 2 && chance(depth == 0 ? .6 : .35)) {
      out.push_back(inner(depth + 1));
    } else {
      out.push_back(scalar());
    }
  }
  return out;
}

Pair Generator::declaration(const Member& m, int indent) const {
  const std::string pad(static_cast<std::size_t>(indent), ' ');
  Pair out;
  if (!m.inner()) {
    out.add(pad + m.type + " " + m.name +
            (m.count > 0 ? "[" + std::to_string(m.count) + "]" : "") + ";\n");
    return out;
  }
  out.add(pad + (m.is_union ? "union {\n" : "struct {\n"));
  for (const Member& each : m.members) {
    out.add(declaration(each, indent + 2));
  }
  out.plain += pad + "};\n";
  out.twin += pad + "} " + m.name + ";\n";
  return out;
}

// Adds the scalars inside `m` to `out`. `twin` names the inner struct or
// union that holds `m` in the twin, as in `u1.u2.`, or is empty.
void Generator::leaves(const Member& m, const std::string& twin,
                       std::vector<Leaf>& out) const {
  if (m.inner()) {
    for (const Member& each : m.members) {
      leaves(each, twin + m.name + ".", out);
    }
    return;
  }
  if (m.count == 0) {
    out.push_back({m.name, twin + m.name, m.type});
    return;
  }
  for (int k = 0; k < m.count; ++k) {
    const std::string element = m.name + "[" + std::to_string(k) + "]";
    out.push_back({element, twin + element, m.type});
  }
}

std::string Generator::value(const std::string& type) {
  if (type == "int8_t") {
    return std::to_string(randint(-128, 127));
  }
  if (type == "uint8_t") {
    return std::to_string(randint(0, 255));
  }
  const int low = randint(0, 65535);
  if (type == "uint16_t") {
    return std::to_string(low) + "U";
  }
  const int high = randint(0, 65535);
  return "(" + std::to_string(high) + "UL << 16 | " + std::to_string(low) + "UL)";
}

// Returns the initializer of `m` without designators, and adds the
// scalars it sets to `set`.
Pair Generator::positional(const Member& m, const std::string& twin,
                           std::vector<Leaf>& set) {
  Pair out;
  if (!m.inner()) {
    std::vector<Leaf> own;
    leaves(m, twin, own);
    for (std::size_t k = 0; k < own.size(); ++k) {
      out.add((k > 0 ? ", " : "") + value(m.type));
      set.push_back(own[k]);
    }
    if (m.count > 0) {
      out = {"{" + out.plain + "}", "{" + out.twin + "}"};
    }
    return out;
  }
  out.add("{");
  const std::size_t count = m.is_union ? 1 : m.members.size();
  for (std::size_t k = 0; k < count; ++k) {
    out.add(k > 0 ? ", " : "");
    out.add(positional(m.members[k], twin + m.name + ".", set));
  }
  out.add("}");
  return out;
}

// Adds the designated items that initialize `m` to `items`, and the
// scalars they set to `set`.
void Generator::designated(const Member& m, const std::string& twin,
                           std::vector<Pair>& items, std::vector<Leaf>& set) {
  if (m.inner() && m.is_union) {
    const Member& chosen = r_.choice(m.members);
    designated(chosen, twin + m.name + ".", items, set);
    return;
  }
  if (m.inner()) {
    for (const Member& each : m.members) {
      designated(each, twin + m.name + ".", items, set);
    }
    return;
  }
  if (m.count > 0 && chance(.5)) {
    std::vector<Leaf> own;
    leaves(m, twin, own);
    for (const Leaf& leaf : own) {
      const std::string v = value(m.type);
      items.push_back({"." + leaf.plain + " = " + v, "." + leaf.twin + " = " + v});
      set.push_back(leaf);
    }
    return;
  }
  const Pair v = positional(m, twin, set);
  items.push_back({"." + m.name + " = " + v.plain, "." + twin + m.name + " = " + v.twin});
}

Pair Generator::initializer(const Member& type, std::vector<Leaf>& set) {
  std::vector<Pair> items;
  if (chance(.35)) {
    for (const Member& m : type.members) {
      items.push_back(positional(m, "", set));
    }
  } else {
    for (const Member& m : type.members) {
      designated(m, "", items, set);
    }
    r_.shuffle(items);
  }
  Pair out;
  out.add("{");
  for (std::size_t k = 0; k < items.size(); ++k) {
    out.add(k > 0 ? ", " : "");
    out.add(items[k]);
  }
  out.add("}");
  return out;
}

// Writes one statement for each twin. `object` is the name of a pair of
// objects or pointers without the last letter, `a` or `b`.
void Generator::operation(const std::string& object, const std::string& access,
                          const std::vector<Leaf>& all) {
  const Leaf to = r_.choice(all);
  const Leaf from = r_.choice(all);
  const int form = randint(0, 6);
  const std::string v = value(to.type);
  const auto line = [&](const std::string& a, const std::string& b) {
    out_ += "  " + a + ";\n  " + b + ";\n";
  };
  const std::string x = object + "a" + access + to.plain;
  const std::string y = object + "b" + access + to.twin;
  const std::string p = object + "a" + access + from.plain;
  const std::string q = object + "b" + access + from.twin;
  switch (form) {
    case 0:
      line(x + "++", y + "++");
      return;
    case 1:
      line("--" + x, "--" + y);
      return;
    case 2:
      line(x + " += " + v, y + " += " + v);
      return;
    case 3:
      line(x + " = " + p + " + " + v, y + " = " + q + " + " + v);
      return;
    case 4:
      line("*&" + x + " = " + v, "*&" + y + " = " + v);
      return;
    case 5:
      line(x + " ^= " + p + " >> 1", y + " ^= " + q + " >> 1");
      return;
    default:
      line(x + " = " + v, y + " = " + v);
      return;
  }
}

void Generator::type(int k) {
  Member t;
  do {
    names_ = 0;
    bytes_ = 0;
    t = Member{.name = "", .type = "", .count = 0, .is_union = chance(.25), .members = {}};
    t.members = members(0, 2);
  } while (bytes_ > kMostBytes);
  std::vector<Leaf> all;
  for (const Member& m : t.members) {
    leaves(m, "", all);
  }
  const std::string n = std::to_string(k);
  const std::string kw = t.is_union ? "union " : "struct ";
  const std::string a = kw + "A" + n;
  const std::string b = kw + "B" + n;
  Pair body;
  for (const Member& m : t.members) {
    body.add(declaration(m, 2));
  }
  out_ += a + " {\n" + body.plain + "};\n" + b + " {\n" + body.twin + "};\n";
  out_ += "static_assert(sizeof(" + a + ") == sizeof(" + b + "));\n";
  for (const Leaf& leaf : all) {
    out_ += "static_assert(sizeof((" + a + " *)0)->" + leaf.plain + " == sizeof(" + leaf.type +
            "));\n";
  }
  // `initializer` sets every member of a type, and a union's list can
  // set only one.
  const auto initialized = [&](std::vector<Leaf>& set) {
    if (!t.is_union) {
      return initializer(t, set);
    }
    std::vector<Pair> items;
    designated(r_.choice(t.members), "", items, set);
    Pair out;
    out.add("{");
    for (std::size_t i = 0; i < items.size(); ++i) {
      out.add(i > 0 ? ", " : "");
      out.add(items[i]);
    }
    out.add("}");
    return out;
  };
  std::vector<Leaf> set;
  const Pair file = initialized(set);
  out_ += "static " + a + " g" + n + "a = " + file.plain + ";\n";
  out_ += "static " + b + " g" + n + "b = " + file.twin + ";\n";
  out_ += "static const uint16_t at" + n + "a[] = {";
  for (const Leaf& leaf : all) {
    out_ += "offsetof(" + a + ", " + leaf.plain + "), ";
  }
  out_ += "};\nstatic const uint16_t at" + n + "b[] = {";
  for (const Leaf& leaf : all) {
    out_ += "offsetof(" + b + ", " + leaf.twin + "), ";
  }
  out_ += "};\n";
  const Leaf changed = r_.choice(all);
  out_ += "static " + a + " change" + n + "a(" + a + " x) { x." + changed.plain +
          " += 3; return x; }\n";
  out_ += "static " + b + " change" + n + "b(" + b + " x) { x." + changed.twin +
          " += 3; return x; }\n";
  const std::string ga = "g" + n + "a";
  const std::string gb = "g" + n + "b";

  out_ += "static int statics" + n + "(" + a + " *pa, " + b + " *pb) {\n";
  check("differ(at" + n + "a, at" + n + "b, sizeof at" + n + "a)");
  check("differ(&" + ga + ", &" + gb + ", sizeof " + ga + ")");
  for (int i = randint(2, 4); i > 0; --i) {
    const bool pointer = chance(.5);
    operation(pointer ? "p" : "g" + n, pointer ? "->" : ".", all);
  }
  check("differ(pa, pb, sizeof *pa)");
  out_ += "  return 0;\n}\n";

  out_ += "static int locals" + n + "(void) {\n";
  std::vector<Leaf> local_set;
  const Pair local = initialized(local_set);
  out_ += "  " + a + " xa = " + local.plain + ";\n  " + b + " xb = " + local.twin + ";\n";
  // The rest of a union's bytes are unspecified, so only what the
  // initializer set is compared.
  for (const Leaf& leaf : local_set) {
    check("xa." + leaf.plain + " != xb." + leaf.twin);
  }
  out_ += "  return 0;\n}\n";

  out_ += "static int copies" + n + "(void) {\n";
  out_ += "  " + a + " xa = " + ga + ";\n  " + b + " xb = " + gb + ";\n";
  for (int i = randint(1, 3); i > 0; --i) {
    operation("x", ".", all);
  }
  out_ += "  " + ga + " = change" + n + "a(xa);\n  " + gb + " = change" + n + "b(xb);\n";
  check("differ(&" + ga + ", &" + gb + ", sizeof xa)");
  check("change" + n + "a(xa)." + changed.plain + " != " + gb + "." + changed.twin);
  out_ += "  return 0;\n}\n";
}

std::string Generator::program() {
  out_ =
      "#include <stddef.h>\n#include <stdint.h>\n\n"
      "static bool differ(const void *a, const void *b, uint8_t n) {\n"
      "  const uint8_t *p = a, *q = b;\n"
      "  for (uint8_t i = 0; i < n; i++) if (p[i] != q[i]) return true;\n"
      "  return false;\n}\n";
  std::string calls;
  const int count = randint(3, 5);
  for (int k = 0; k < count; ++k) {
    type(k);
    const std::string n = std::to_string(k);
    calls += "  if ((r = statics" + n + "(&g" + n + "a, &g" + n + "b))) return r;\n";
    calls += "  if ((r = locals" + n + "())) return r;\n";
    calls += "  if ((r = copies" + n + "())) return r;\n";
  }
  return out_ + "int main(void) {\n  int r;\n" + calls + "  return 0;\n}\n";
}

}  // namespace

std::string program(asdl::Int seed) { return Generator(seed).program(); }

}  // namespace c6502::fuzz::anonymous_members
