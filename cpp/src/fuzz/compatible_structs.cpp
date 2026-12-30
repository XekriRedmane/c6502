#include "fuzz/compatible_structs.h"

#include <cstddef>
#include <string>
#include <vector>

#include "py_random.h"

namespace c6502::fuzz::compatible_structs {

namespace {

// A scalar in the struct or union being generated. `name` is the path to
// it from an object of that type, such as `in.m3[1]`.
struct Leaf {
  std::string name;
  std::string type;
  bool in_union = false;
};

// Each random draw is made in a statement of its own, since C++ leaves
// the order of an expression's operands open.
//
// Each function is written as a template for its two copies. In a
// template, "the type" is the struct or union being generated. `$D`
// stands for a definition of the type in the first copy and for the
// type's name in the twin, `$S` for the type's name, `$I` for the name of
// the struct defined inside the type, and `$n` for the letter that ends
// the names of the copy's functions and global objects. No statement is
// `$D;` alone, because `struct w0;` in a block would declare another type
// in the twin.
class Generator {
 public:
  explicit Generator(asdl::Int seed) : r_(seed) {}

  std::string program();

 private:
  bool chance(double x) { return r_.random() < x; }
  int randint(int a, int b) { return static_cast<int>(r_.randint(a, b)); }

  std::string scalar(const std::string& prefix, bool in_union);
  void body();
  std::string copy(const std::string& text, bool twin) const;
  void both(const std::string& text) { out_ += copy(text, false) + copy(text, true); }
  std::string value(const std::string& type);
  std::string type_text() { return chance(.6) ? "$D" : "$S"; }
  std::string object() { return r_.choice(objects_); }
  void line(const std::string& text) { text_ += std::string(2 * depth_, ' ') + text + "\n"; }
  void statement();
  void block(int statements);
  void function(int f);
  void type(int k);

  py_random::Random r_;
  std::string out_;
  // The template of the function being written.
  std::string text_;
  std::size_t depth_ = 1;
  int left_ = 0;
  int names_ = 0;
  int checks_ = 0;
  std::string k_;
  bool is_union_ = false;
  // The members of the type, with `$S` and `$I` for the tags inside.
  std::string body_;
  int bytes_ = 0;
  std::vector<Leaf> leaves_;
  // Whether the type has the member `in`, of the type `$I`.
  bool has_inner_ = false;
  // The objects of the type that a statement can name.
  std::vector<std::string> objects_;
  // The number of functions written so far for the type.
  int functions_ = 0;
  std::string main_;
};

// Returns the declaration of a new scalar or array member, and adds its
// scalars to `leaves_` and its size to `bytes_`.
std::string Generator::scalar(const std::string& prefix, bool in_union) {
  static const std::vector<std::string> kTypes = {"uint8_t", "uint8_t", "uint16_t", "int8_t",
                                                  "uint32_t"};
  const std::string type = r_.choice(kTypes);
  const std::string name = "m" + std::to_string(++names_);
  const int size = type == "uint16_t" ? 2 : type == "uint32_t" ? 4 : 1;
  if (size == 1 && chance(.4)) {
    const int count = randint(2, 3);
    for (int i = 0; i < count; ++i) {
      leaves_.push_back({prefix + name + "[" + std::to_string(i) + "]", type, in_union});
    }
    bytes_ += count;
    return type + " " + name + "[" + std::to_string(count) + "]; ";
  }
  leaves_.push_back({prefix + name, type, in_union});
  bytes_ += size;
  return type + " " + name + "; ";
}

// Draws the members of the type, which take at most 10 bytes. A function
// has several objects of the type in its frame, and a frame of the
// unoptimized build holds 253 bytes.
void Generator::body() {
  do {
    names_ = 0;
    bytes_ = 0;
    leaves_.clear();
    body_.clear();
    has_inner_ = false;
    is_union_ = chance(.15);
    const int count = randint(1, 3);
    for (int i = 0; i < count; ++i) {
      const int form = randint(0, 9);
      if (form < 2) {
        const bool inner_union = chance(.6);
        const bool in_union = is_union_ || inner_union;
        body_ += inner_union ? "union { " : "struct { ";
        body_ += scalar("", in_union);
        body_ += scalar("", in_union);
        body_ += "}; ";
      } else if (form == 2 && !has_inner_) {
        has_inner_ = true;
        body_ += "$I { ";
        body_ += scalar("in.", is_union_);
        body_ += "} in; ";
      } else if (form == 3 && !is_union_) {
        const std::string name = "p" + std::to_string(++names_);
        body_ += chance(.5) ? "$S *" + name + "; "
                            : "uint8_t (*" + name + ")($S, const $S *); ";
        bytes_ += 2;
      } else {
        body_ += scalar("", is_union_);
      }
    }
  } while (bytes_ > 10 || leaves_.empty());
}

// Returns the template `text` as the first copy or the twin has it.
std::string Generator::copy(const std::string& text, bool twin) const {
  const std::string keyword = is_union_ ? "union " : "struct ";
  const std::string name = keyword + (twin ? "w" : "s") + k_;
  std::string out;
  for (std::size_t i = 0; i < text.size(); ++i) {
    if (text[i] != '$') {
      out += text[i];
      continue;
    }
    switch (text[++i]) {
      case 'D':
        out += twin ? name : name + " { " + copy(body_, twin) + "}";
        break;
      case 'S':
        out += name;
        break;
      case 'I':
        out += std::string("struct ") + (twin ? "j" : "i") + k_;
        break;
      default:
        out += twin ? 'b' : 'a';
        break;
    }
  }
  return out;
}

std::string Generator::value(const std::string& type) {
  if (type == "int8_t") {
    return std::to_string(randint(-128, 127));
  }
  if (type == "uint8_t") {
    return std::to_string(randint(0, 255));
  }
  return std::to_string(randint(0, 65535)) + (type == "uint16_t" ? "U" : "UL * 40503UL");
}

void Generator::block(int statements) {
  const std::vector<std::string> outer = objects_;
  line("{");
  ++depth_;
  for (int i = 0; i == 0 || (i < statements && left_ > 0); ++i) {
    statement();
  }
  --depth_;
  line("}");
  objects_ = outer;
}

void Generator::statement() {
  --left_;
  const std::string x = object();
  const std::string y = object();
  const std::string z = object();
  const Leaf leaf = r_.choice(leaves_);
  const Leaf other = r_.choice(leaves_);
  const std::string v = value(leaf.type);
  const std::string name = "x" + std::to_string(++names_);
  const std::string test = "(uint8_t)" + y + "." + other.name + " > " +
                           std::to_string(randint(0, 255));
  switch (randint(0, 12)) {
    case 0:
      line(x + "." + leaf.name + " += " + v + ";");
      return;
    case 1:
      line(x + "." + leaf.name + " ^= " + y + "." + other.name + ";");
      return;
    case 2:
      line(x + " = " + y + ";");
      return;
    case 3:
      line(x + " = " + test + " ? " + y + " : " + z + ";");
      return;
    case 4: {
      const std::string t = type_text();
      line(t + " *" + name + " = " + test + " ? &" + x + " : &" + z + ";");
      line(name + "->" + leaf.name + " = " + v + ";");
      line("if (" + name + " == &" + z + ") " + name + "->" + other.name + "++;");
      return;
    }
    case 5: {
      const std::string t = type_text();
      line(t + " " + name + "[2] = {" + y + ", " + z + "};");
      line(name + "[1]." + leaf.name + " -= " + v + ";");
      objects_.push_back(name + "[0]");
      objects_.push_back(name + "[1]");
      return;
    }
    case 6: {
      const std::string t = type_text();
      line("struct { uint8_t c; " + t + " s; } " + name + " = {1, " + y + "};");
      objects_.push_back(name + ".s");
      return;
    }
    case 7: {
      const std::string t = type_text();
      line(x + " = (" + t + "){." + leaf.name + " = " + v + "};");
      return;
    }
    case 8: {
      const std::string t = type_text();
      line("extern " + t + " g" + k_ + "$n[2];");
      line("g" + k_ + "$n[1] = " + y + ";");
      return;
    }
    case 9:
      if (functions_ > 0) {
        const std::string f = "f" + k_ + "_" + std::to_string(randint(0, functions_ - 1)) + "$n";
        line(x + " = " + f + "(&" + y + ", " + z + ");");
        return;
      }
      break;
    case 10:
      if (has_inner_) {
        line("$I *" + name + " = &" + x + ".in;");
        line("*" + name + " = " + y + ".in;");
        return;
      }
      break;
    default:
      if (depth_ < 3 && left_ > 0) {
        const int count = randint(1, 3);
        block(count);
        return;
      }
      break;
  }
  const std::string t = type_text();
  line(t + " " + name + " = " + y + ";");
  line(name + "." + leaf.name + " = " + v + ";");
  objects_.push_back(name);
}

// Writes both copies of the type's function number `f`, and the code in
// `main` that calls them and compares their objects.
void Generator::function(int f) {
  const std::string name = "f" + k_ + "_" + std::to_string(f) + "$n";
  const std::string p = type_text();
  const std::string q = type_text();
  if (chance(.5)) {
    const std::string a = type_text();
    const std::string b = type_text();
    both("$S " + name + "(" + a + " *p, " + b + " v);\n");
  }
  names_ = 100;
  objects_ = {"(*p)", "v"};
  text_ = "$S " + name + "(" + p + " *p, " + q + " v) {\n";
  for (left_ = randint(2, 5); left_ > 0;) {
    statement();
  }
  text_ += "  return " + object() + ";\n}\n";
  both(text_);
  ++functions_;
  // Each call is in a function of its own, so that the frame of `main` in
  // the unoptimized build doesn't hold every result.
  const std::string g = "g" + k_ + "$n";
  both("static void run_" + name + "(void) { " + g + "[1] = " + name + "(&" + g + "[0], " + g +
       "[1]); }\n");
  main_ += "  " + copy("run_" + name, false) + "();\n  " + copy("run_" + name, true) + "();\n";
  main_ += "  if (differ(" + copy(g, false) + ", " + copy(g, true) + ", sizeof " +
           copy(g, false) + ")) return " + std::to_string(++checks_) + ";\n";
}

void Generator::type(int k) {
  k_ = std::to_string(k);
  functions_ = 0;
  body();
  if (chance(.5)) {
    // The first definition of the tag is then in a prototype, whose scope
    // has ended when the file scope defines the tag.
    out_ += copy("uint8_t early" + k_ + "$n($D *);\n", false);
  }
  const std::string twin = is_union_ ? "union w" : "struct w";
  out_ += copy("$D;\n", false) + twin + k_ + " { " + copy(body_, true) + "};\n";
  std::string items;
  for (const Leaf& leaf : leaves_) {
    if (!leaf.in_union) {
      items += "." + leaf.name + " = " + value(leaf.type) + ", ";
    }
  }
  both("$S g" + k_ + "$n[2] = {{" + items + "}};\n");
  const int count = randint(1, 3);
  for (int f = 0; f < count; ++f) {
    function(f);
  }
}

std::string Generator::program() {
  out_ =
      "#include <stdint.h>\n\n"
      "static bool differ(const void *a, const void *b, uint8_t n) {\n"
      "  const uint8_t *p = a, *q = b;\n"
      "  for (uint8_t i = 0; i < n; i++) if (p[i] != q[i]) return true;\n"
      "  return false;\n}\n";
  const int count = randint(2, 3);
  for (int k = 0; k < count; ++k) {
    type(k);
  }
  return out_ + "int main(void) {\n" + main_ + "  return 0;\n}\n";
}

}  // namespace

std::string program(asdl::Int seed) { return Generator(seed).program(); }

}  // namespace c6502::fuzz::compatible_structs
