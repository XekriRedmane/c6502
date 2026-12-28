#include "fuzz/struct_tags.h"

#include <map>
#include <string>
#include <vector>

#include "py_random.h"

namespace c6502::fuzz::struct_tags {

namespace {

// A type name or an expression, with the type's size or the
// expression's value.
struct Sized {
  std::string text;
  int value = 0;
  bool untagged = false;
};

// Each random draw is made in a statement of its own, as in
// aggregates.cpp, and in the order of the source's text, since a
// definition changes what the tags after it mean.
class Generator {
 public:
  Generator(asdl::Int seed, Places places)
      : r_(seed),
        nested_(places >= Places::kMembers),
        all_forms_(places >= Places::kAllForms) {}

  std::string program();

 private:
  struct Tag {
    // 0 inside the tag's own definition, where its type isn't complete yet.
    int size = 0;
    // The text of the tag's definition, or nothing when the same text later
    // in the scope might define another type.
    std::string repeatable;
  };
  using Scope = std::map<std::string, Tag>;

  bool chance(double x) { return r_.random() < x; }
  int randint(int a, int b) { return static_cast<int>(r_.randint(a, b)); }

  std::vector<Sized> complete_tags(int limit) const;
  Sized use(const std::vector<Sized>& tags);
  Sized members();
  Sized definition();
  Sized type_name();
  Sized size();
  Sized sum();
  void line(const std::string& text) { out_ += std::string(2 * depth_, ' ') + text + "\n"; }
  void check_sum();
  void check_case(const std::string& expression, int value);
  void declaration();
  void block(int statements);
  void secondary_block();
  void statement();
  std::string function(int k);

  py_random::Random r_;
  bool nested_;
  bool all_forms_;
  std::vector<Scope> scopes_{1};
  std::string out_;
  std::size_t depth_ = 0;
  // The statements the function being written may still get.
  int left_ = 0;
  int names_ = 0;
  // The number of places in the text so far whose meaning might differ in
  // a copy later in the scope. One kind is a use of a tag of an outer
  // scope, which this scope may have hidden by then. The other is a member
  // of an untagged type, since each untagged definition makes a new type.
  int unrepeatable_ = 0;
};

// The visible tags whose types are complete and at most `limit` bytes.
std::vector<Sized> Generator::complete_tags(int limit) const {
  Scope visible;
  for (const Scope& scope : scopes_) {
    for (const auto& [tag, declared] : scope) {
      visible[tag] = declared;
    }
  }
  std::vector<Sized> out;
  for (const auto& [tag, declared] : visible) {
    if (declared.size > 0 && declared.size <= limit) {
      out.push_back({"struct " + tag, declared.size});
    }
  }
  return out;
}

// Draws one of `tags`, which `complete_tags` returned, and counts a tag
// of an outer scope in `unrepeatable_`.
Sized Generator::use(const std::vector<Sized>& tags) {
  Sized out = r_.choice(tags);
  if (!scopes_.back().contains(out.text.substr(std::string("struct ").size()))) {
    ++unrepeatable_;
  }
  return out;
}

Sized Generator::members() {
  const int bytes = randint(1, 9);
  Sized out{"uint8_t a[" + std::to_string(bytes) + "];", bytes};
  const std::vector<Sized> tags = complete_tags(40);
  if (!tags.empty() && chance(.4)) {
    const Sized t = use(tags);
    out.text += " " + t.text + " b[2];";
    out.value += 2 * t.value;
  }
  if (nested_ && chance(.4)) {
    const Sized t = definition();
    unrepeatable_ += t.untagged;
    // A member that holds a large type would make the sizes grow with each
    // level, until the program's objects reach the soft stack.
    if (t.value > 40) {
      out.text += " " + t.text + " *e;";
      out.value += 2;
    } else {
      const int count = randint(1, 2);
      out.text += " " + t.text + " e[" + std::to_string(count) + "];";
      out.value += count * t.value;
    }
  }
  // This is rare because the size can define another type, whose members
  // can hold a size in turn.
  if (chance(.2)) {
    const Sized n = size();
    out.text += " uint8_t c[" + n.text + "];";
    out.value += n.value;
  }
  // The types that the earlier members defined are visible here.
  if (const std::vector<Sized> now = complete_tags(40); !now.empty() && chance(.3)) {
    const Sized t = use(now);
    out.text += " " + t.text + " d;";
    out.value += t.value;
  }
  return out;
}

Sized Generator::definition() {
  if (all_forms_ && chance(.25)) {
    std::vector<Sized> again;
    for (const auto& [tag, declared] : scopes_.back()) {
      if (!declared.repeatable.empty()) {
        again.push_back({declared.repeatable, declared.size});
      }
    }
    if (!again.empty()) {
      return r_.choice(again);
    }
  }
  std::vector<std::string> free;
  for (const char* tag : {"r", "s", "t"}) {
    if (!scopes_.back().contains(tag)) {
      free.push_back(tag);
    }
  }
  if (free.empty() || chance(.1)) {
    const Sized body = members();
    return {"struct { " + body.text + " }", body.value, true};
  }
  const std::string tag = r_.choice(free);
  scopes_.back()[tag] = {};
  const int before = unrepeatable_;
  const Sized body = members();
  const std::string text = "struct " + tag + " { " + body.text + " }";
  scopes_.back()[tag] = {body.value, unrepeatable_ == before ? text : ""};
  return {text, body.value};
}

Sized Generator::type_name() {
  const std::vector<Sized> tags = complete_tags(1000);
  if (!tags.empty() && chance(.55)) {
    return use(tags);
  }
  return definition();
}

Sized Generator::size() {
  const int form = randint(0, 9);
  const Sized t = type_name();
  switch (form) {
    case 0:
      return {"sizeof(" + t.text + "[2])", 2 * t.value};
    case 1:
      return {"sizeof(*(" + t.text + " *)0)", t.value};
    case 2:
      return {"sizeof(typeof(" + t.text + "))", t.value};
    case 3:
      return {"sizeof((" + t.text + "){})", t.value};
    case 4:
      return {"sizeof(" + t.text + " *)", 2};
    case 5:
      return {"alignof(" + t.text + ")", 1};
    default:
      return {"sizeof(" + t.text + ")", t.value};
  }
}

Sized Generator::sum() {
  Sized out = size();
  for (int n = randint(0, 2); n > 0; --n) {
    const Sized next = size();
    out.text += " + " + next.text;
    out.value += next.value;
  }
  return out;
}

void Generator::check_case(const std::string& expression, int value) {
  line("switch (0) { case 0: case " + expression + " == " + std::to_string(value) +
       " ? 1 : 0:; }");
}

void Generator::check_sum() {
  const int form = randint(0, 3);
  if (form == 0) {
    // The definitions in the label belong to the braces' scope.
    scopes_.emplace_back();
    const Sized n = sum();
    scopes_.pop_back();
    check_case(n.text, n.value);
    return;
  }
  const Sized n = sum();
  const std::string value = std::to_string(n.value);
  if (form == 1) {
    line("static_assert(" + n.text + " == " + value + ");");
  } else if (form == 2) {
    const std::string name = "E" + std::to_string(++names_);
    line("enum { " + name + " = " + n.text + " };");
    line("static_assert(" + name + " == " + value + ");");
  } else {
    line("n += " + n.text + ";");
  }
}

void Generator::declaration() {
  const std::string name = "x" + std::to_string(++names_);
  const Sized t = chance(.6) ? definition() : type_name();
  if (chance(.3)) {
    line("typedef " + t.text + " T" + name + ";");
    line("static T" + name + " " + name + ";");
  } else if (chance(.3)) {
    line("static typeof(" + t.text + ") " + name + ";");
  } else {
    line("static " + t.text + " " + name + ";");
  }
  line("static_assert(sizeof " + name + " == " + std::to_string(t.value) + ");");
  check_case("sizeof " + name, t.value);
  line("n += (uint16_t)sizeof " + name + " + " + name + ".a[0];");
}

void Generator::block(int statements) {
  scopes_.emplace_back();
  line("{");
  ++depth_;
  for (int k = 0; k == 0 || (k < statements && left_ > 0); ++k) {
    statement();
  }
  --depth_;
  line("}");
  scopes_.pop_back();
}

void Generator::secondary_block() {
  if (depth_ < 4 && chance(.5)) {
    block(randint(1, 2));
    return;
  }
  scopes_.emplace_back();
  const Sized n = sum();
  scopes_.pop_back();
  line("  n += " + n.text + ";");
}

void Generator::statement() {
  --left_;
  const int form = depth_ < 4 && left_ > 0 ? randint(0, 11) : randint(0, 5);
  if (form < 3) {
    check_sum();
    return;
  }
  if (form < 6) {
    declaration();
    return;
  }
  if (form == 6) {
    block(randint(1, 3));
    return;
  }
  const std::string k = "k" + std::to_string(++names_);
  // Whether the statement is a `for` whose first clause defines a type. The
  // clause then declares a pointer to the type, or only the type's tag, so
  // the counter is declared before the loop.
  const bool defines = form == 11 && all_forms_ && chance(.6);
  if (form == 9 || form == 10 || defines) {
    line("uint16_t " + k + " = 0;");
  }
  if (form == 10) {
    line("do {");
    ++depth_;
    scopes_.emplace_back();
    statement();
    line(k + " += 50;");
    scopes_.pop_back();
    --depth_;
    scopes_.emplace_back();
    const Sized n = sum();
    scopes_.pop_back();
    line("} while (" + k + " < " + n.text + ");");
    return;
  }
  // The condition's scope holds the scopes of the statements under it.
  scopes_.emplace_back();
  if (form == 7 || form == 8) {
    const Sized n = sum();
    const int than = randint(1, 60);
    line("if (" + n.text + " > " + std::to_string(than) + ")");
    secondary_block();
    if (chance(.6)) {
      line("else");
      secondary_block();
    }
  } else if (form == 9) {
    const Sized n = sum();
    line("while ((" + k + " += 50) < " + n.text + ")");
    secondary_block();
  } else if (defines) {
    const Sized t = definition();
    const bool pointer = t.untagged || chance(.7);
    const Sized to = sum();
    const Sized step = sum();
    line("for (" + t.text + (pointer ? " *p" + k + " = 0; " : "; ") + k + " < " + to.text + "; " +
         k + " += 40 + " + step.text + (pointer ? " + sizeof *p" + k : "") + ")");
    secondary_block();
  } else {
    const Sized from = sum();
    const Sized to = sum();
    const Sized step = sum();
    line("for (uint16_t " + k + " = " + from.text + "; " + k + " < " + to.text + "; " + k +
         " += 40 + " + step.text + ")");
    secondary_block();
  }
  scopes_.pop_back();
}

// Appends the function `tags<k>` to the program, and returns a call of it.
std::string Generator::function(int k) {
  // The body's scope is the parameter list's too.
  scopes_.emplace_back();
  std::string own;
  int own_size = 0;
  if (all_forms_ && chance(.6)) {
    const Sized t = definition();
    own = t.text + " *o, ";
    own_size = t.value;
  }
  const Sized p = sum();
  const Sized q = sum();
  const std::string name = "tags" + std::to_string(k);
  line("static uint16_t " + name + "(" + own + "uint8_t (*p)[" + p.text + "], uint8_t q[" + q.text +
       "]) {");
  ++depth_;
  line("uint16_t n = q == 0;");
  line("static_assert(sizeof *p == " + std::to_string(p.value) + ");");
  check_case("sizeof *p", p.value);
  if (own_size > 0) {
    line("static_assert(sizeof *o == " + std::to_string(own_size) + ");");
    check_case("sizeof *o", own_size);
  }
  for (left_ = randint(3, 8); left_ > 0;) {
    statement();
  }
  line("return n;");
  --depth_;
  line("}");
  scopes_.pop_back();
  return name + (own_size > 0 ? "(0, 0, 0)" : "(0, 0)");
}

std::string Generator::program() {
  out_ =
      "#include <stdint.h>\n\nuint16_t h;\n"
      "static void mix(uint16_t v) { h = (uint16_t)((h << 5 | h >> 11) ^ v) + 1; }\n";
  std::string calls;
  const int count = randint(3, 6);
  for (int k = 0; k < count; ++k) {
    if (chance(.6)) {
      const Sized n = sum();
      line("static_assert(" + n.text + " == " + std::to_string(n.value) + ");");
    }
    calls += "  mix(" + function(k) + ");\n";
  }
  return out_ + "int main(void) {\n" + calls + "  return h & 0x7FFF;\n}\n";
}

}  // namespace

std::string program(asdl::Int seed, Places places) { return Generator(seed, places).program(); }

}  // namespace c6502::fuzz::struct_tags
