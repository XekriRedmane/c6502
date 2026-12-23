#include "fuzz/loops.h"

#include <algorithm>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

#include "fuzz/bit_precise_types.h"
#include "fuzz/loops_families.h"
#include "py_random.h"

namespace c6502::fuzz::loops {

namespace {

using Strings = std::vector<std::string>;

// A function the generated functions may call, and its parameter count.
struct Callee {
  std::string name;
  int params = 0;
};

class Generator {
 public:
  Generator(py_random::Random& rng, asdl::Int seed)
      : r_(rng), down_(seed * 7 + 5), with_down_(seed >= kCountdownSeeds) {}

  std::string program();

 private:
  // The kind of the local pointer `p`: none, into the array, or to one
  // byte.
  enum class Ptr { kNone, kArray, kByte };

  std::string pick(const Strings& from) { return r_.choice(from); }
  bool chance(double p) { return r_.random() < p; }

  std::string constant();
  std::string value(int depth = 0);
  std::string condition();
  std::string call();
  std::string return_value();
  std::string ret();
  std::string simple();
  std::string stmt(int depth, bool in_loop);
  std::string block(int n, int depth, bool in_loop);
  std::string loop(int depth);
  std::string function(const std::string& name);

  py_random::Random& r_;
  // The draws of the countdown forms that seeds from `kCountdownSeeds`
  // on make. They come from a stream apart from `r_`'s, so that such a
  // seed's other choices are the ones `r_` alone would make.
  py_random::Random down_;
  bool with_down_;
  // Whether the array is at a fixed address and each function steps the
  // pointers `r` and `q` through its pages.
  bool paged_ = false;
  int uid_ = 0;
  std::vector<Callee> callees_;
  std::vector<std::pair<std::string, int>> defined_;
  std::vector<bool> defined_void_;

  // The state of the function being written.
  Strings globals_;
  Strings vars_;
  Strings indexes_;
  Strings decls_;
  // The counters declared `int8_t`, which the signed countdown forms
  // step.
  std::set<std::string> signed_;
  std::set<std::string> locked_;
  int loops_ = 0;
  bool is_void_ = false;
  Ptr ptr_ = Ptr::kNone;
  bool has_out_ = false;
  bool used_out_ = false;
};

std::string Generator::constant() {
  const Strings fixed = {"0", "0", "0", "1", "2", "3", "5", "9", "0x20", "0x7F", "0x80", "0xFF"};
  if (chance(1.0 / 13)) {
    return decimal(r_.randrange(256));
  }
  return pick(fixed);
}

// Returns an expression of a byte's value.
std::string Generator::value(int depth) {
  const double x = r_.random();
  if (x < 0.25) {
    return constant();
  }
  if (x < 0.45) {
    return pick(globals_);
  }
  if (x < 0.80 || depth > 1) {
    return pick(vars_);
  }
  if (x < 0.86) {
    return "buf[" + pick(vars_) + " & 31]";
  }
  if (x < 0.90 && ptr_ == Ptr::kArray) {
    return "p[" + pick(vars_) + " & 7]";
  }
  if (x < 0.90 && ptr_ == Ptr::kByte) {
    return "*p";
  }
  const std::string op = pick({"+", "-", "^", "&", "|", "+"});
  const std::string a = value(depth + 1);
  return "(uint8_t)(" + a + " " + op + " " + value(depth + 1) + ")";
}

std::string Generator::condition() {
  const std::string op = pick({"==", "!=", "<", ">=", "==", ">"});
  const double x = r_.random();
  if (x < 0.2) {
    return value(1);
  }
  if (x < 0.35) {
    return "!" + value(1);
  }
  Strings both = vars_;
  both.insert(both.end(), globals_.begin(), globals_.end());
  const std::string left = pick(both);
  return left + " " + op + " " + (chance(0.5) ? constant() : value(1));
}

std::string Generator::call() {
  const Callee& c = r_.choice(callees_);
  std::string args;
  for (int i = 0; i < c.params; ++i) {
    args += (i == 0 ? "" : ", ") + value(1);
  }
  return c.name + "(" + args + ")";
}

std::string Generator::return_value() {
  const double x = r_.random();
  if (x < 0.45) {
    return call();
  }
  if (x < 0.55) {
    return "0 >> (" + value(1) + " & 7)";
  }
  if (x < 0.65) {
    return pick({"0", "0", "1"});
  }
  if (x < 0.72) {
    const std::string v = value(1);
    return "(" + v + ") >> (" + value(1) + " & 7)";
  }
  return value();
}

std::string Generator::ret() {
  if (is_void_) {
    return chance(0.6) ? "{ " + call() + "; return; }" : "return;";
  }
  return "return " + return_value() + ";";
}

// Returns a statement with no control flow.
std::string Generator::simple() {
  const double x = r_.random();
  Strings writable;
  for (const std::string& v : vars_) {
    if (!locked_.contains(v)) {
      writable.push_back(v);
    }
  }
  if (x < 0.32) {
    const double y = r_.random();
    const std::string src = y < 0.33 ? constant() : y < 0.66 ? pick(vars_) : value();
    return pick(globals_) + " = " + src + ";";
  }
  if (x < 0.50) {
    if (chance(0.5)) {
      const std::string v = pick(vars_);
      return "buf[" + v + " & 31] = " + value() + ";";
    }
    const std::string i = pick(indexes_);
    return "buf[" + i + "] = " + value(1) + ";";
  }
  if (x < 0.60 && ptr_ == Ptr::kArray) {
    const std::string i = pick(indexes_);
    return "p[" + i + "] = " + value(1) + ";";
  }
  if (x < 0.60 && ptr_ == Ptr::kByte) {
    return "*p = " + value(1) + ";";
  }
  if (x < 0.70 && !writable.empty()) {
    const std::string v = pick(writable);
    return v + " = " + value() + ";";
  }
  if (x < 0.76 && !writable.empty()) {
    const std::string op = pick({"++", "--"});
    return op + pick(writable) + ";";
  }
  // Two loop-carried bytes swap through a byte of the block.
  if (x < 0.81 && writable.size() >= 2) {
    const std::string a = pick(writable);
    std::string b = pick(writable);
    if (b == a) {
      const std::string v = value(1);
      return "s = " + a + "; " + a + " = " + v + "; " + pick(globals_) + " = s;";
    }
    return "s = " + a + "; " + a + " = " + b + "; " + b + " = s;";
  }
  if (x < 0.85) {
    const std::string op = pick({"++", "--"});
    return op + pick(globals_) + ";";
  }
  if (x < 0.91) {
    if (paged_) {
      return "{ q = (uint8_t *)((uint16_t)r ^ 0x0200); *r = t0; *q = g1; }";
    }
    const std::string op = pick({"^", "+", "|"});
    return "w0 = w1 " + op + " " + pick({"0x0200", "0x0100", "0x0400", "3"}) + ";";
  }
  if (x < 0.95) {
    if (paged_) {
      return "if ((uint16_t)r < 0x5700) r += 0x0100;";
    }
    return "w1 += " + pick({"0x0100", "1", pick(vars_)}) + ";";
  }
  const std::string g = pick(globals_);
  return g + " = " + pick(vars_) + ";";
}

std::string Generator::stmt(int depth, bool in_loop) {
  const double x = r_.random();
  if (in_loop && x < 0.10) {
    const std::string c = condition();
    return "if (" + c + ") " + ret();
  }
  if (in_loop && x < 0.15) {
    return "if (" + condition() + ") break;";
  }
  if (in_loop && x < 0.18) {
    return "if (" + condition() + ") continue;";
  }
  if (in_loop && x < 0.22 && has_out_) {
    used_out_ = true;
    return "if (" + condition() + ") goto out;";
  }
  // The depth limit keeps the unoptimized frame of a function within
  // the 253 bytes a frame can hold.
  if (x < 0.34 && depth < 4) {
    const std::string c = condition();
    std::string s = "if (" + c + ") { " + block(static_cast<int>(r_.randint(1, 2)), depth + 1, in_loop) + " }";
    if (chance(0.4)) {
      s += " else { " + block(static_cast<int>(r_.randint(1, 2)), depth + 1, in_loop) + " }";
    }
    return s;
  }
  if (x < 0.37 && depth < 2) {
    const int n = static_cast<int>(r_.randint(4, 7));
    std::string cases;
    for (int i = 0; i < n; ++i) {
      cases += "case " + std::to_string(i) + ": " + block(1, 2, false) + " ";
      const double y = r_.random();
      cases += y < 0.5 ? "break; " : y < 0.75 ? "" : ret() + " ";
    }
    const std::string v = pick(vars_);
    return "switch (" + v + " & 7) { " + cases + "default: " + simple() + " }";
  }
  if (x < (in_loop ? 0.45 : 0.75) && loops_ < 3 && depth < 2) {
    return loop(depth);
  }
  return simple();
}

std::string Generator::block(int n, int depth, bool in_loop) {
  std::string s;
  for (int i = 0; i < n; ++i) {
    s += (i == 0 ? "" : " ") + stmt(depth, in_loop);
  }
  return s;
}

// Returns a loop over a new counter. Only the loop's step writes the
// counter, and every start value reaches the test's limit.
std::string Generator::loop(int depth) {
  ++loops_;
  ++uid_;
  const std::string v = "i" + std::to_string(uid_);
  decls_.push_back(v);
  const int n = static_cast<int>(r_.randint(1, 9));
  // A countdown form replaces half the loops of a seed from
  // `kCountdownSeeds` on. A wide one, drawn only for a function's
  // outermost loops, starts from any byte.
  int down = -1;
  bool wide = false;
  if (with_down_ && down_.random() < 0.5) {
    down = static_cast<int>(down_.randrange(6));
    wide = depth == 0 && down_.random() < 0.3;
  }
  if (down >= 4) {
    signed_.insert(v);
  }
  locked_.insert(v);
  const Strings saved_vars = vars_;
  const Strings saved_indexes = indexes_;
  vars_.insert(vars_.end(), {v, v});
  // The counter is at most 9 in the body, which keeps `p[v]` in the
  // array.
  if (!wide) {
    indexes_.insert(indexes_.end(), {v, v});
  }
  const int k = static_cast<int>(r_.randint(1, 4));
  const int drawn = static_cast<int>(r_.randrange(7));
  const int form = down >= 0 ? 7 : drawn;
  std::string start = std::to_string(n);
  if (chance(1.0 / 3)) {
    start = "(uint8_t)((" + r_.choice(saved_vars) + " & 7) + 1)";
  }
  if (wide) {
    start = down_.random() < 0.5 ? down_.choice(saved_vars)
                                 : down_.choice(Strings{"0", "1", "127", "128", "129", "200", "255"});
  }
  // The `;` of a `for` header is written `;\x01`, which the layout keeps
  // on one line.
  std::string s;
  switch (form) {
    case 0:
      s = v + " = " + start + "; do { " + block(k, depth + 1, true) + " } while (--" + v + ");";
      break;
    case 1:
      s = v + " = " + start + "; do { --" + v + "; " + block(k, depth + 1, true) + " } while (" +
          v + " != 0);";
      break;
    case 2:
      s = "for (" + v + " = 0;\x01" + v + " < " + std::to_string(n) + ";\x01" + v + "++) { " +
          block(k, depth + 1, true) + " }";
      break;
    case 3:
      s = v + " = 0; do { " + block(k, depth + 1, true) + " } while (++" + v + " < " +
          std::to_string(n) + ");";
      break;
    case 4: {
      // The step is at the bottom, so the body takes no `continue`.
      const std::string limit = pick({"0", "1", "1"});
      const std::string exit = chance(0.5) ? std::string("break;") : ret();
      s = v + " = " + start + "; for (;;) { if (" + v + " == " + limit + ") " + exit + " " +
          block(k, depth + 1, false) + " " + v + "--; }";
      break;
    }
    case 5: {
      const std::string label = "mid" + std::to_string(uid_);
      const std::string c = condition();
      const std::string body = block(k, depth + 1, true);
      s = v + " = " + start + "; if (" + c + ") goto " + label + "; do { " + body + " " + label +
          ": " + simple() + " } while (--" + v + ");";
      break;
    }
    case 7: {
      // From a start of 1 to 9, each form runs its body `start` times,
      // with the counter going from `start - 1` down to 0, and leaves
      // the counter at -1, which is 255 in a `uint8_t`. A wide start may
      // run the body any number of times from 0 to 256. A `continue`
      // reaches the step in each form.
      const std::string body = block(k, depth + 1, true);
      const std::string less = start + " - 1";
      switch (down) {
        case 0:
          s = v + " = " + start + "; while (" + v + "--) { " + body + " }";
          break;
        case 1:
          s = "for (" + v + " = " + less + ";\x01" + v + " != 0xFF;\x01" + v + "--) { " + body +
              " }";
          break;
        case 2:
          s = "for (" + v + " = " + start + ";\x01" + v + "-- > 0;) { " + body + " }";
          break;
        case 3:
          s = v + " = " + less + "; do { " + body + " } while (" + v + "-- != 0);";
          break;
        case 4:
          s = v + " = " + less + "; do { " + body + " } while (--" + v + " >= 0);";
          break;
        default:
          s = "for (" + v + " = " + less + ";\x01" + v + " >= 0;\x01" + v + "--) { " + body +
              " }";
          break;
      }
      break;
    }
    default:
      s = v + " = " + start + "; while (" + v + ") { --" + v + "; " + block(k, depth + 1, true) +
          " }";
      break;
  }
  vars_ = saved_vars;
  indexes_ = saved_indexes;
  if (chance(0.6)) {
    vars_.push_back(v);
  }
  // The counter's byte written right after the loop, after which the
  // statements may write it too.
  if (chance(0.25)) {
    s += " " + v + " = " + value() + ";";
    locked_.erase(v);
    vars_.push_back(v);
  }
  return s;
}

std::string Generator::function(const std::string& name) {
  globals_ = {"g0", "g1", "g2", "m0", "m1"};
  const int n = static_cast<int>(r_.randint(0, 3));
  const Strings params = {"a", "b", "c"};
  vars_.assign(params.begin(), params.begin() + n);
  decls_.clear();
  signed_.clear();
  locked_.clear();
  loops_ = 0;
  is_void_ = chance(0.15);
  std::string init = "uint8_t t0 = " + pick({"0", "7", "g1"}) + "; uint8_t s;";
  vars_.push_back("t0");
  if (chance(0.5)) {
    init += " uint8_t t1 = " + constant() + ";";
    vars_.push_back("t1");
  }
  if (paged_) {
    init += " uint8_t *r = buf + 48; uint8_t *q = r;";
  }
  indexes_.clear();
  for (const std::string& v : vars_) {
    indexes_.push_back(v + " & 7");
  }
  ptr_ = Ptr::kNone;
  const double x = r_.random();
  if (x < 0.3) {
    init += " uint8_t *p = buf + " + decimal(r_.randrange(20)) + ";";
    ptr_ = Ptr::kArray;
  } else if (x < 0.45) {
    Strings targets = {"g0", "g1", "m0", "t0", "t0"};
    targets.insert(targets.end(), vars_.begin(), vars_.end());
    init += " uint8_t *p = &" + pick(targets) + ";";
    ptr_ = Ptr::kByte;
  }
  has_out_ = chance(0.5);
  used_out_ = false;
  std::string body = block(static_cast<int>(r_.randint(0, 1)), 1, false);
  body += " " + loop(0);
  body += " " + block(static_cast<int>(r_.randint(0, 2)), 0, false);
  const std::string tail = ret();
  std::string decls;
  for (const std::string& v : decls_) {
    decls += (signed_.contains(v) ? " int8_t " : " uint8_t ") + v + " = 0;";
  }
  const std::string attr = pick({"", "", "", "[[c6502::preserves_y]] ", "[[c6502::preserves_x]] ",
                                 "[[c6502::preserves_x, c6502::preserves_y]] "});
  const std::string storage = pick({"", "", "static "});
  const std::string type =
      is_void_ ? std::string("void") : pick({"uint8_t", "uint8_t", "int8_t", "bool", "char"});
  std::string ps;
  for (int i = 0; i < n; ++i) {
    ps += (i == 0 ? "uint8_t " : ", uint8_t ") + params[static_cast<std::size_t>(i)];
  }
  if (ps.empty()) {
    ps = "void";
  }
  const std::string label = used_out_ ? " out: " : " ";
  if (!is_void_) {
    callees_.push_back({name, n});
  }
  defined_.emplace_back(name, n);
  defined_void_.push_back(is_void_);
  return attr + storage + type + " " + name + "(" + ps + ") { " + init + decls + " " + body +
         label + tail + " }";
}

// Lays the program's text out one statement to a line, indented by its
// depth in braces.
std::string layout(const std::string& text) {
  std::string split;
  for (std::size_t i = 0; i < text.size(); ++i) {
    split += text[i];
    if (i + 1 >= text.size() || text[i + 1] != ' ') {
      continue;
    }
    // A `}` ends its line unless the `while` of a `do` or an `else`
    // follows it.
    const std::string_view rest = std::string_view(text).substr(i + 2);
    const bool closes_line =
        text[i] == '}' && !rest.starts_with("while") && !rest.starts_with("else");
    if (text[i] == ';' || text[i] == '{' || closes_line) {
      split += '\n';
      ++i;
    }
  }
  std::string out;
  int depth = 0;
  std::size_t at = 0;
  while (at < split.size()) {
    std::size_t end = split.find('\n', at);
    if (end == std::string::npos) {
      end = split.size();
    }
    std::string line = split.substr(at, end - at);
    at = end + 1;
    line.erase(0, line.find_first_not_of(' '));
    if (line.empty()) {
      continue;
    }
    for (char& c : line) {
      if (c == '\x01') {
        c = ' ';
      }
    }
    int opens = 0;
    int closes = 0;
    for (char c : line) {
      opens += c == '{' ? 1 : 0;
      closes += c == '}' ? 1 : 0;
    }
    const int here = line.starts_with("}") ? depth - 1 : depth;
    out += std::string(static_cast<std::size_t>(2 * std::max(here, 0)), ' ') + line + "\n";
    depth += opens - closes;
  }
  return out;
}

std::string Generator::program() {
  paged_ = chance(0.5);
  std::string out = "#include <stdint.h>\n#include <stdbool.h>\n";
  out += chance(0.5) ? "[[c6502::zeropage]] uint8_t g0 = 1;\n" : "uint8_t g0 = 1;\n";
  out += "uint8_t g1 = 7, g2;\n";
  out += chance(0.5) ? "[[c6502::zeropage]] static uint8_t m0 = 3;\n" : "static uint8_t m0 = 3;\n";
  out += "static uint8_t m1 = 0;\n";
  if (paged_) {
    // The array is at a fixed address, between the program and the soft
    // stack, and the pointers step through its pages.
    out += "#define buf ((uint8_t *)0x5000)\n";
  } else {
    out += "uint8_t buf[40];\nuint16_t w0, w1 = 0x1234;\n";
  }
  out +=
      "uint8_t h0(uint8_t q) { uint8_t s = 0, i = 4; do { s += g0; s ^= m0; buf[(q + i) & 31] "
      "+= s; } while (--i); return s + g1; }\n";
  out += "uint8_t h1(void) { return g0 ^ g2 ^ m1; }\n";
  callees_ = {{"h0", 1}, {"h1", 0}};
  const int n = static_cast<int>(r_.randint(1, 3));
  for (int i = 0; i < n; ++i) {
    out += function("f" + std::to_string(i)) + "\n";
  }
  std::string calls;
  const std::string mix_globals = paged_ ? "mix(g0); mix(g1); mix(g2); mix(m0); mix(m1);"
                                         : "mix(g0); mix(g1); mix(g2); mix(m0); mix(m1); "
                                           "mix(w0); mix(w0 >> 8); mix(w1);";
  for (int rep = 0; rep < 2; ++rep) {
    for (std::size_t f = 0; f < defined_.size(); ++f) {
      std::string args;
      for (int a = 0; a < defined_[f].second; ++a) {
        args += (a == 0 ? "" : ", ") + constant();
      }
      const std::string c = defined_[f].first + "(" + args + ")";
      calls += defined_void_[f] ? c + "; mix(0); " : "mix(" + c + "); if (" + c + ") mix(1); ";
      calls += mix_globals + " ";
    }
  }
  out += "unsigned acc = 1; void mix(uint8_t v) { acc = acc * 5 + v + (acc >> 9); }\n";
  std::string main = "int main(void) { ";
  if (paged_) {
    main += "for (uint16_t i = 0;\x01i < 0x0A00;\x01i++) buf[i] = 0; ";
  }
  main += calls + "for (uint8_t i = 0;\x01i < 40;\x01i++) mix(buf[i]); ";
  if (paged_) {
    main += "for (uint16_t i = 48;\x01i < 0x0A00;\x01i += 256) mix(buf[i]); ";
  }
  main += "return acc & 0x7FFF; }\n";
  return layout(out + main);
}

}  // namespace

GeneratedProgram make_program(asdl::Int seed) {
  // The family comes from a stream of its own, so that a seed of the
  // loops over bytes writes the program it wrote before the other
  // families were added.
  py_random::Random family(seed * 104729 + 3);
  const double x = family.random();
  if (x < 0.25) {
    return {wide_program(seed), std::nullopt};
  }
  if (x < 0.4) {
    return {goto_program(seed), std::nullopt};
  }
  py_random::Random rng(seed);
  Generator gen(rng, seed);
  return {gen.program(), std::nullopt};
}

}  // namespace c6502::fuzz::loops
