#include "fuzz/aligned_automatic.h"

#include <cstddef>
#include <string>
#include <vector>

#include "py_random.h"

namespace c6502::fuzz::aggregates {

namespace {

using Int = asdl::Int;
using Strings = std::vector<std::string>;

// Each draw below is made in a statement of its own, since C++ leaves
// the order of a call's arguments and of an operator's operands
// unspecified, and a seed has to keep naming the same program.

struct Function {
  std::string name;
  std::string ret;
  // The types of the parameters after the first, which is the depth.
  Strings params;
};

// The bytes that the text of a function may take in its unoptimized
// frame by `Generator::weight`, which is an estimate. The frame has room
// for 253, so few functions take more than that.
constexpr int kRoom = 150;

// The part of `kRoom` that the locals after the first leave for the
// function's other statements.
constexpr int kStatementRoom = 70;

int occurrences(const std::string& text, const std::string& token) {
  int n = 0;
  for (std::size_t at = text.find(token); at != std::string::npos; at = text.find(token, at + 1)) {
    ++n;
  }
  return n;
}

// A local or a parameter, with the alignment its address has, or 0 when
// the program doesn't take its address.
struct Object {
  std::string name;
  int align = 0;
};

class Generator {
 public:
  explicit Generator(Int seed) : r_(seed * 15485863 + 11) {}

  AlignedAutomatic program() {
    AlignedAutomatic out;
    out.functions = types();
    const int count = randint(3, 6);
    for (int k = 0; k < count; ++k) {
      out.functions += function(k);
    }
    // A call through a pointer passes its arguments on the soft stack.
    const Function& f = r_.choice(functions_);
    out.functions += "static typeof(" + f.name + ") *volatile through = " + f.name + ";\n";
    // Each call is in a function of its own, so that all of them together
    // don't have to fit in one frame.
    bytes_ = {};
    words_ = {};
    structs_ = {};
    depth_ = "k";
    byte_reads_ = {"k", "qg[k & 1].t"};
    out.calls = "  for (uint8_t k = 0; k < 3; k++) {\n   ";
    for (std::size_t i = 0; i <= functions_.size(); ++i) {
      const bool last = i == functions_.size();
      const Function& each = last ? f : functions_[i];
      const std::string name = "call" + std::to_string(i);
      out.functions += "static void " + name + "(uint8_t k) { " +
                       call(each, last ? "through" : each.name) + " }\n";
      out.calls += " " + name + "(k);";
    }
    out.calls +=
        "\n    mix(qg[0].w); mix(qg[1].w); mix(qg[0].b[k]); mix(qg[1].b[7 - k]); mix(qg[k & 1].t);\n  }\n";
    return out;
  }

 private:
  bool c(double x) { return r_.random() < x; }
  int randint(int a, int b) { return static_cast<int>(r_.randint(a, b)); }
  std::string number(int bound) { return std::to_string(randint(0, bound - 1)); }
  std::string p(const Strings& from) { return r_.choice(from); }
  int alignment() { return static_cast<int>(r_.choice(std::vector<Int>{2, 2, 4, 8, 16, 64, 256, 512})); }
  std::string fresh(const std::string& prefix) { return prefix + std::to_string(++names_); }

  // `struct Q`, whose array of 8 bytes any `uint8_t *` can point to.
  std::string types() {
    const Int k1 = r_.choice(std::vector<Int>{1, 2, 4});
    const Int k2 = r_.choice(std::vector<Int>{2, 2, 4, 8, 16});
    const bool tail = c(.4);
    type_align_ = static_cast<int>(k1 > k2 ? k1 : k2);
    // `w` is at the offset `k1`, after the byte `t`, and `b` at the next
    // multiple of `k2`.
    const auto up = [](Int n, Int to) { return (n + to - 1) / to * to; };
    type_size_ = static_cast<int>(up(up(k1 + 2, k2) + (tail ? 9 : 8), type_align_));
    const std::string low = asdl::int_to_string(k2 - 1);
    std::string o = "struct Q { uint8_t t; alignas(" + asdl::int_to_string(k1) +
                    ") uint16_t w; alignas(" + asdl::int_to_string(k2) + ") uint8_t b[8]; ";
    o += tail ? "uint8_t e; };\n" : "};\n";
    const std::string v1 = number(65536);
    const std::string v2 = number(256);
    o += "static struct Q qg[2] = {{1, " + v1 + ", {" + v2 + ", 2, 3, 4, 5, 6, 7, 8}}, {.b = {9, 8, 7}}};\n";
    // Reads a byte of the `b` of a temporary, and the low bits of its
    // address, before the lifetime of the temporary ends with the full
    // expression.
    o += "static uint16_t peek(const uint8_t *p, uint8_t i) { return (uint16_t)((uintptr_t)p & " + low +
         ") * 256u + p[i]; }\n";
    o += "static void fold(const uint8_t *p) { for (uint8_t i = 0; i < 8; i++) mix(p[i]); }\n";
    return o;
  }

  // Returns an estimate of the bytes that the temporaries and the locals
  // of `text` take in an unoptimized frame, where each has bytes of its
  // own. The weights come from a least-squares fit to the frames of
  // about 400 functions, whose errors had a standard deviation of 20
  // bytes. A struct counts by its size.
  int weight(const std::string& text) const {
    int n = 0;
    for (const char* op : {" + ", " - ", " ^ ", " & ", " | ", " * ", " >> ", " ? "}) {
      n += 6 * occurrences(text, op);
    }
    for (const char* token : {"mix(", "[", "= ", "fold("}) {
      n += 5 * occurrences(text, token);
    }
    n += type_size_ * (occurrences(text, "struct Q r") + occurrences(text, "(struct Q)") +
                       occurrences(text, " ? qg") + occurrences(text, " = qg[") +
                       occurrences(text, ", qg["));
    return n;
  }

  std::string index() {
    if (c(.6)) return number(8);
    const std::string b = p(byte_reads_);
    return "(" + b + " & 7)";
  }

  // An expression of type `uint8_t` with no side effects.
  std::string byte(int depth = 0) {
    const double x = r_.random();
    if (x < .2) return number(256);
    if (x < .5 || depth > 1) {
      if (!bytes_.empty() && c(.7)) {
        const std::string b = p(bytes_);
        const std::string i = index();
        return b + "[" + i + "]";
      }
      return p(byte_reads_);
    }
    if (x < .6 && !words_.empty()) {
      const std::string w = p(words_);
      return c(.5) ? "(uint8_t)" + w : "(uint8_t)(" + w + " >> 8)";
    }
    const std::string a = byte(depth + 1);
    const std::string op = p({"+", "-", "^", "&", "|"});
    const std::string b = byte(depth + 1);
    return "(uint8_t)(" + a + " " + op + " " + b + ")";
  }

  std::string word() {
    if (!words_.empty() && c(.5)) return p(words_);
    if (c(.4)) return number(65536) + "u";
    const std::string b = byte();
    const std::string n = number(1000);
    return "(uint16_t)(" + b + " * 257u + " + n + ")";
  }

  // A value of type `struct Q`.
  std::string structure() {
    const double x = r_.random();
    if (x < .4 && !structs_.empty()) return p(structs_);
    if (x < .6) return "qg[" + byte() + " & 1]";
    if (x < .8) {
      const std::string q = byte();
      const std::string a = structs_.empty() ? "qg[1]" : p(structs_);
      return "(" + q + " & 1 ? qg[0] : " + a + ")";
    }
    const std::string b = byte();
    const std::string w = word();
    return "(struct Q){.w = " + w + ", .b = {" + b + "}}";
  }

  std::string argument(const std::string& type) {
    if (type == "uint8_t") return byte();
    if (type == "uint16_t") return word();
    if (type == "uint32_t") return "(uint32_t)" + word() + " * 65537u";
    if (type == "struct Q") return structure();
    if (type == "struct Q *") {
      return structs_.empty() || c(.3) ? "&qg[" + byte() + " & 1]" : "&" + p(structs_);
    }
    return bytes_.empty() ? "qg[0].b" : p(bytes_);
  }

  // A statement that calls `f` by the expression `name` and folds its
  // result into the checksum.
  std::string call(const Function& f, const std::string& name) {
    std::string args = "(uint8_t)(" + depth_ + " & 1)";
    for (const std::string& t : f.params) {
      args += ", " + argument(t);
    }
    return use(f, name + "(" + args + ")");
  }

  std::string use(const Function& f, const std::string& text) {
    if (f.ret == "void") return text + ";";
    if (f.ret == "uint32_t") {
      const std::string v = fresh("l");
      return "{ uint32_t " + v + " = " + text + "; mix((uint16_t)" + v + "); mix((uint16_t)(" + v +
             " >> 16)); }";
    }
    if (f.ret != "struct Q") return "mix(" + text + ");";
    const std::string q = fresh("r");
    const double x = r_.random();
    if (x < .3) return "mix(" + text + ".w);";
    if (x < .6) {
      const std::string i = index();
      return "mix(peek(" + text + ".b, " + i + "));";
    }
    if (x < .8 && !structs_.empty()) {
      const std::string to = p(structs_);
      return to + " = " + text + "; mix(" + to + ".b[2]);";
    }
    return "{ struct Q " + q + " = " + text + "; mix(" + q + ".w); mix(" + q + ".b[0]); " +
           low_bits("&" + q, type_align_) + " }";
  }

  static std::string low_bits(const std::string& address, int align) {
    return "mix((uint16_t)((uintptr_t)" + address + " & " + std::to_string(align - 1) + "));";
  }

  // Declares a local and returns its declaration.
  std::string local() {
    const double x = r_.random();
    const int align = alignment();
    const std::string spec = "alignas(" + std::to_string(align) + ") ";
    if (x < .28) {
      const std::string n = fresh("a");
      const std::string b1 = byte();
      const std::string b2 = byte();
      const std::string q = c(.12) ? "volatile " : "";
      const std::string init = c(.3) ? "{}" : "{" + b1 + ", " + b2 + "}";
      if (q.empty()) {
        bytes_.push_back(n);
      } else {
        byte_reads_.push_back(n + "[1]");
      }
      objects_.push_back({n, align});
      return q + spec + "uint8_t " + n + "[8] = " + init + ";";
    }
    if (x < .5) {
      const std::string n = fresh("q");
      const bool specified = c(.4);
      const int strict = align > type_align_ ? align : type_align_ * 2;
      std::string init = structure();
      if (c(.2)) init = "{}";
      std::string o = specified ? "alignas(" + std::to_string(strict) + ") " : "";
      o += "struct Q " + n + " = " + init + ";";
      structs_.push_back(n);
      bytes_.push_back(n + ".b");
      words_.push_back(n + ".w");
      byte_reads_.push_back(n + ".t");
      objects_.push_back({"&" + n, specified ? strict : type_align_});
      return o;
    }
    if (x < .65) {
      const std::string n = fresh("w");
      const std::string init = word();
      const bool seen = c(.7);
      const std::string q = c(.2) ? "volatile " : "";
      std::string o = q + spec + "uint16_t " + n + " = " + init + ";";
      words_.push_back(n);
      if (seen) {
        const std::string to = fresh("p");
        o += " " + q + "uint16_t *" + to + " = &" + n + ";";
        words_.push_back("(*" + to + ")");
        objects_.push_back({"&" + n, align});
      }
      return o;
    }
    if (x < .75) {
      // The compound literal of a block lives until the block ends.
      const std::string n = fresh("p");
      const std::string b = byte();
      bytes_.push_back(n);
      objects_.push_back({n, align});
      return "uint8_t *" + n + " = (" + spec + "uint8_t[8]){" + b + ", 7};";
    }
    if (x < .87) {
      const std::string n = fresh("u");
      const std::string length = std::to_string(8 + randint(0, 5));
      const std::string b = byte();
      bytes_.push_back(n);
      return "uint8_t " + n + "[" + length + "] = {" + b + ", 3};";
    }
    const std::string n = fresh("w");
    const std::string init = word();
    words_.push_back(n);
    return "uint16_t " + n + " = " + init + ";";
  }

  std::string statement(int depth, std::size_t callable) {
    const double x = r_.random();
    if (x < .3 && !bytes_.empty()) {
      const std::string b = p(bytes_);
      const std::string i = index();
      const std::string op = p({"=", "+=", "^=", "-="});
      const std::string v = byte();
      return b + "[" + i + "] " + op + " " + v + ";";
    }
    if (x < .42 && !words_.empty()) {
      const std::string w = p(words_);
      if (c(.2)) return w + "++;";
      const std::string op = p({"=", "+=", "^="});
      const std::string v = word();
      return w + " " + op + " " + v + ";";
    }
    if (x < .54 && !structs_.empty()) {
      const std::string to = c(.8) ? p(structs_) : "qg[" + byte() + " & 1]";
      const std::string from = structure();
      return to + " = " + from + ";";
    }
    if (x < .62) {
      const std::string v = byte();
      const std::string a = structs_.empty() ? "qg[0]" : p(structs_);
      const std::string i = index();
      return "mix(peek((" + v + " & 1 ? qg[1] : " + a + ").b, " + i + "));";
    }
    if (x < .74 && depth < 2) {
      const std::string i = fresh("i");
      const std::string n = std::to_string(randint(2, 5));
      byte_reads_.push_back(i);
      // A call in a loop would multiply the program's run time.
      const std::string body = block(depth + 1, 0);
      byte_reads_.pop_back();
      return "for (uint8_t " + i + " = 0; " + i + " < " + n + "; " + i + "++) { " + body + " }";
    }
    if (x < .84 && depth < 2) {
      const std::string v = byte();
      const std::string then = block(depth + 1, callable);
      return "if (" + v + " & " + p({"1", "2", "0x80"}) + ") { " + then + " }";
    }
    if (callable > 0) {
      const auto k = static_cast<std::size_t>(r_.randrange(static_cast<Int>(callable)));
      return call(functions_[k], functions_[k].name);
    }
    const std::string v = byte();
    return "mix(" + v + ");";
  }

  // A few statements, at times with a declaration in front of them that
  // the block's own statements use.
  std::string block(int depth, std::size_t callable) {
    const Strings bytes = bytes_;
    const Strings words = words_;
    const Strings structs = structs_;
    const Strings reads = byte_reads_;
    const std::vector<Object> objects = objects_;
    std::string o;
    if (c(.4)) o += local() + " ";
    const int count = randint(1, 3);
    for (int k = 0; k < count; ++k) {
      o += statement(depth, callable) + " ";
    }
    for (std::size_t k = objects.size(); k < objects_.size(); ++k) {
      o += low_bits(objects_[k].name, objects_[k].align) + " ";
    }
    bytes_ = bytes;
    words_ = words;
    structs_ = structs;
    byte_reads_ = reads;
    objects_ = objects;
    return o;
  }

  std::string result(const std::string& type) {
    if (type == "uint8_t") return "return " + byte() + ";";
    if (type == "uint16_t") return "return " + word() + ";";
    if (type == "uint32_t") return "return " + word() + " * 65539u;";
    if (type == "struct Q") return "return " + structure() + ";";
    return "return;";
  }

  // The statements that every function ends with. They fold what it can
  // reach into the checksum.
  Strings closing() const {
    Strings o;
    for (const std::string& b : bytes_) {
      o.push_back("fold(" + b + ");");
    }
    for (const std::string& w : words_) {
      o.push_back("mix(" + w + ");");
    }
    for (const Object& object : objects_) {
      o.push_back(low_bits(object.name, object.align));
    }
    return o;
  }

  std::string function(int k) {
    Function f;
    f.name = "au" + std::to_string(k);
    f.ret = p({"uint8_t", "uint16_t", "uint32_t", "struct Q", "struct Q", "void"});
    const int count = randint(0, 3);
    std::string params = "uint8_t n";
    bytes_ = {};
    words_ = {};
    structs_ = {};
    objects_ = {};
    byte_reads_ = {"n", "qg[0].b[2]"};
    depth_ = "n";
    Strings o;
    // The bytes that the function's frame takes so far. The offsets of
    // the arguments have the same limit as those of the locals.
    int taken = 0;
    const auto fits = [&](const std::string& text, int room) {
      int n = taken + weight(text);
      for (const std::string& line : closing()) {
        n += weight(line);
      }
      return n <= room;
    };
    // Adds `text` to `to`, unless that takes too many bytes.
    const auto add = [&](const std::string& text, Strings& to) {
      if (fits(text, kRoom)) {
        taken += weight(text);
        to.push_back(text);
      }
    };
    for (int i = 0; i < count; ++i) {
      const std::string t = p({"uint8_t", "uint16_t", "uint32_t", "struct Q", "struct Q", "struct Q *", "uint8_t *"});
      const std::string a = "a" + std::to_string(i) + "_";
      f.params.push_back(t);
      params += ", " + t + " " + a;
      taken += t == "struct Q" ? type_size_ : 2;
      if (t == "uint8_t") byte_reads_.push_back(a);
      if (t == "uint16_t") words_.push_back(a);
      if (t == "uint32_t") byte_reads_.push_back("(uint8_t)(" + a + " >> 9)");
      if (t == "uint8_t *") bytes_.push_back(a);
      if (t == "struct Q *") {
        bytes_.push_back(a + "->b");
        words_.push_back(a + "->w");
        structs_.push_back("(*" + a + ")");
      }
      if (t == "struct Q") {
        structs_.push_back(a);
        words_.push_back(a + ".w");
        // Half of them are never seen, and then stay where the caller
        // put them.
        if (c(.5)) {
          bytes_.push_back(a + ".b");
          objects_.push_back({"&" + a, type_align_});
        }
      }
    }
    const int locals = randint(1, 4);
    for (int i = 0; i < locals && (i == 0 || fits("", kRoom - kStatementRoom)); ++i) {
      o.push_back(local());
      taken += weight(o.back());
    }
    // The call of itself and the early return come after the other
    // statements in the text, and get their room before them.
    Strings last;
    const std::size_t callable = functions_.size();
    functions_.push_back(f);
    if (c(.45)) {
      // The function calls itself, one level less deep each time.
      std::string args = "(uint8_t)(n - 1)";
      for (const std::string& t : f.params) {
        args += ", " + argument(t);
      }
      const std::string text = use(f, f.name + "(" + args + ")");
      add("if (n) { " + text + " }", last);
    }
    if (c(.3)) {
      const std::string v = byte();
      const std::string r = result(f.ret);
      add("if (" + v + " & 4) " + r, last);
    }
    const int statements = randint(3, 6);
    for (int i = 0; i < statements; ++i) {
      add(statement(0, callable), o);
    }
    o.insert(o.end(), last.begin(), last.end());
    for (const std::string& line : closing()) {
      o.push_back(line);
    }
    o.push_back(result(f.ret));
    const std::string linkage = c(.5) ? "static " : "";
    std::string text = linkage + f.ret + " " + f.name + "(" + params + ") {\n";
    for (const std::string& line : o) {
      text += "  " + line + "\n";
    }
    return text + "}\n";
  }

  py_random::Random r_;
  int names_ = 0;
  // The alignment and the size of `struct Q`.
  int type_align_ = 1;
  int type_size_ = 1;
  std::vector<Function> functions_;
  // What the function being written can use: the expressions that point
  // to 8 bytes, the words, the structs, the bytes it only reads, and the
  // objects whose addresses it checks.
  Strings bytes_;
  Strings words_;
  Strings structs_;
  Strings byte_reads_;
  std::vector<Object> objects_;
  std::string depth_;
};

}  // namespace

AlignedAutomatic aligned_automatic(asdl::Int seed) { return Generator(seed).program(); }

}  // namespace c6502::fuzz::aggregates
