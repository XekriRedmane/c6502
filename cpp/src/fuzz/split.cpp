#include "fuzz/split.h"

#include <set>
#include <string>
#include <utility>
#include <vector>

#include "py_random.h"

namespace c6502::fuzz::split {

namespace {

using Strings = std::vector<std::string>;

// Each draw below is made in a statement of its own, since C++ leaves the
// order of a call's arguments and of an operator's operands unspecified,
// and a seed has to keep naming the same program.

constexpr const char* kPointer = "uint8_t *";

const Strings kScalars = {"uint8_t", "uint8_t", "uint16_t", "uint32_t", "int8_t", "int16_t"};
const Strings kReturns = {"void", "uint8_t", "uint8_t", "uint16_t", "uint32_t", "int8_t", "int16_t"};

bool is_byte(const std::string& t) { return t == "uint8_t" || t == "int8_t"; }
bool is_long(const std::string& t) { return t == "uint32_t"; }

// The unsigned type that arithmetic of type `t` is done in, wide enough
// that no operand is promoted to a signed `int`.
std::string work_type(const std::string& t) { return is_long(t) ? "uint32_t" : "uint16_t"; }

struct Param {
  std::string type;
  std::string name;
  // The register the parameter arrives in ("in_a" or "in_x"), or "".
  std::string reg;
  // Whether the body never assigns the parameter.
  bool fixed = false;
  // Whether the definition declares it `const`.
  bool const_def = false;
};

struct Fn {
  std::string name;
  int unit = 0;
  std::string ret;
  std::vector<Param> params;
  std::string promise;
  bool is_static = false;
  std::string body;
  // The units with a function that calls this one, `main` included.
  std::set<int> called_from;
};

struct Var {
  std::string type;
  std::string name;
  bool assignable = true;
};

class Gen {
 public:
  explicit Gen(asdl::Int seed) : rng_(seed) {}

  GeneratedProgram program();

 private:
  bool chance(double p) { return rng_.random() < p; }
  // `randint(a, b)`, which is small enough for an `int`.
  int between(int a, int b) { return static_cast<int>(rng_.randint(a, b)); }

  std::string constant(const std::string& t);
  std::string leaf(const std::string& t);
  std::string expr(const std::string& t, int depth);
  std::string cond(int depth);
  std::string pointer_arg();
  std::string arg_for(const Param& p, std::size_t index);
  std::string call_stmt();
  std::string stmt(int depth);
  void signature(Fn& f);
  void body(std::size_t i);
  std::string declaration(const Fn& f, bool definition);
  std::string unit_text(int u);

  py_random::Random rng_;
  int units_ = 2;
  std::vector<Fn> fns_;
  // The function whose body is being written, and what it can name.
  std::size_t cur_ = 0;
  std::vector<Var> vars_;
  int calls_left_ = 0;
  int next_local_ = 0;
};

std::string Gen::constant(const std::string& t) {
  static const Strings kBytes = {"0", "1", "2", "7", "127", "128", "200", "255"};
  static const Strings kWords = {"0", "1", "255", "256", "1000", "32767", "32768", "65535"};
  static const Strings kLongs = {"0UL", "1UL", "65535UL", "65536UL", "0x12345678UL", "0xFFFFFFFFUL"};
  if (is_byte(t)) {
    return "(" + t + ")" + rng_.choice(kBytes);
  }
  if (is_long(t)) {
    return rng_.choice(kLongs);
  }
  return "(" + t + ")" + rng_.choice(kWords) + "u";
}

std::string Gen::leaf(const std::string& t) {
  const double k = rng_.random();
  if (k < 0.5 && !vars_.empty()) {
    const Var& v = vars_[rng_.choice_index(vars_.size())];
    if (v.type == kPointer) {
      const int at = between(0, 3);
      return "(" + t + ")" + v.name + "[" + std::to_string(at) + "]";
    }
    return "(" + t + ")" + v.name;
  }
  if (k < 0.75) {
    static const Strings kGlobals = {"g8", "g16", "g32", "z8", "vv", "arr[3]", "arr[g8 & 7]"};
    return "(" + t + ")" + rng_.choice(kGlobals);
  }
  return constant(t);
}

std::string Gen::expr(const std::string& t, int depth) {
  const double k = rng_.random();
  if (depth > 2 || k < 0.35) {
    return leaf(t);
  }
  const std::string w = work_type(t);
  const std::string a = expr(t, depth + 1);
  const std::string b = expr(t, depth + 1);
  if (k < 0.7) {
    static const Strings kOps = {"+", "-", "^", "&", "|"};
    const std::string& op = rng_.choice(kOps);
    return "(" + t + ")((" + w + ")" + a + " " + op + " (" + w + ")" + b + ")";
  }
  if (k < 0.78) {
    return "(" + t + ")((" + w + ")" + a + " * (" + w + ")" + b + ")";
  }
  if (k < 0.85) {
    return "(" + t + ")((" + w + ")" + a + " / ((" + w + ")" + b + " | 1u))";
  }
  if (k < 0.93) {
    const std::string op = chance(0.5) ? "<<" : ">>";
    const std::string mask = is_long(t) ? "31" : "15";
    return "(" + t + ")((" + w + ")" + a + " " + op + " ((" + w + ")" + b + " & " + mask + "u))";
  }
  const std::string c = cond(depth + 1);
  return "(" + c + " ? " + a + " : " + b + ")";
}

std::string Gen::cond(int depth) {
  static const Strings kTypes = {"uint8_t", "uint16_t", "int8_t", "int16_t", "uint32_t"};
  const std::string& t = rng_.choice(kTypes);
  static const Strings kCmps = {"<", "==", "!=", ">="};
  const std::string& op = rng_.choice(kCmps);
  const std::string a = expr(t, depth + 1);
  const std::string b = expr(t, depth + 1);
  return "(" + a + " " + op + " " + b + ")";
}

std::string Gen::pointer_arg() {
  std::vector<const Var*> ptrs;
  for (const Var& v : vars_) {
    if (v.type == kPointer) {
      ptrs.push_back(&v);
    }
  }
  if (!ptrs.empty() && chance(0.5)) {
    return ptrs[rng_.choice_index(ptrs.size())]->name;
  }
  const int at = between(0, 4);
  return "&arr[" + std::to_string(at) + "]";
}

// Returns the argument for the callee's parameter `p` at `index`: often
// the caller's own parameter in the same position, so that the
// parameter shares the callee's bytes.
std::string Gen::arg_for(const Param& p, std::size_t index) {
  const Fn& me = fns_[cur_];
  if (index < me.params.size() && me.params[index].type == p.type && chance(0.6)) {
    return me.params[index].name;
  }
  if (p.type == kPointer) {
    return pointer_arg();
  }
  std::vector<const Var*> same;
  for (const Var& v : vars_) {
    if (v.type == p.type) {
      same.push_back(&v);
    }
  }
  if (!same.empty() && chance(0.4)) {
    return same[rng_.choice_index(same.size())]->name;
  }
  return expr(p.type, 1);
}

std::string Gen::call_stmt() {
  if (cur_ == 0 || calls_left_ <= 0) {
    return "";
  }
  --calls_left_;
  const int j = between(0, static_cast<int>(cur_) - 1);
  Fn& callee = fns_[static_cast<std::size_t>(j)];
  callee.called_from.insert(fns_[cur_].unit);
  std::string args;
  for (std::size_t k = 0; k < callee.params.size(); ++k) {
    const std::string a = arg_for(callee.params[k], k);
    args += (k == 0 ? "" : ", ") + a;
  }
  const std::string call = callee.name + "(" + args + ")";
  if (callee.ret == "void") {
    return call + ";";
  }
  std::vector<const Var*> targets;
  for (const Var& v : vars_) {
    if (v.assignable && v.type != kPointer) {
      targets.push_back(&v);
    }
  }
  if (!targets.empty() && chance(0.7)) {
    const Var& v = *targets[rng_.choice_index(targets.size())];
    const std::string w = work_type(v.type);
    static const Strings kOps = {"+", "^", "-"};
    const std::string& op = rng_.choice(kOps);
    return v.name + " = (" + v.type + ")((" + w + ")" + v.name + " " + op + " (" + w + ")" + call +
           ");";
  }
  static const Strings kGlobals = {"g8", "g16", "g32"};
  const std::string& g = rng_.choice(kGlobals);
  return g + " ^= (" + std::string(g == "g32" ? "uint32_t" : g == "g16" ? "uint16_t" : "uint8_t") +
         ")" + call + ";";
}

std::string Gen::stmt(int depth) {
  const double k = rng_.random();
  if (k < 0.35) {
    const std::string s = call_stmt();
    if (!s.empty()) {
      return s;
    }
  }
  if (k < 0.5) {
    static const Strings kGlobals = {"g8", "g16", "g32", "z8", "vv"};
    static const Strings kTypes = {"uint8_t", "uint16_t", "uint32_t", "uint8_t", "uint8_t"};
    const std::size_t g = rng_.choice_index(kGlobals.size());
    const std::string e = expr(kTypes[g], 1);
    return kGlobals[g] + " = " + e + ";";
  }
  if (k < 0.62 && depth < 2) {
    const std::string c = cond(1);
    const std::string a = stmt(depth + 1);
    const std::string b = stmt(depth + 1);
    return "if " + c + " { " + a + " } else { " + b + " }";
  }
  if (k < 0.7 && depth < 1) {
    const std::string i = "i" + std::to_string(next_local_++);
    const int n = between(2, 3);
    vars_.push_back(Var{"uint8_t", i, false});
    // A call in the loop runs up to three times, so it takes two of the
    // function's three calls, which bounds the calls a run makes.
    const int saved = calls_left_;
    calls_left_ = saved >= 2 ? 1 : 0;
    const std::string a = stmt(depth + 1);
    calls_left_ = calls_left_ == 0 && saved >= 2 ? saved - 2 : saved;
    vars_.pop_back();
    return "for (uint8_t " + i + " = 0; " + i + " < " + std::to_string(n) + "; " + i + "++) { " +
           a + " }";
  }
  if (k < 0.78) {
    std::vector<const Var*> ptrs;
    for (const Var& v : vars_) {
      if (v.type == kPointer) {
        ptrs.push_back(&v);
      }
    }
    if (!ptrs.empty()) {
      const Var& p = *ptrs[rng_.choice_index(ptrs.size())];
      const int at = between(0, 3);
      const std::string e = expr("uint8_t", 1);
      return p.name + "[" + std::to_string(at) + "] = " + e + ";";
    }
  }
  std::vector<const Var*> targets;
  for (const Var& v : vars_) {
    if (v.assignable && v.type != kPointer) {
      targets.push_back(&v);
    }
  }
  if (targets.empty()) {
    return "vv = (uint8_t)" + leaf("uint8_t") + ";";
  }
  const Var& v = *targets[rng_.choice_index(targets.size())];
  const std::string e = expr(v.type, 1);
  return v.name + " = " + e + ";";
}

void Gen::signature(Fn& f) {
  f.unit = between(0, units_ - 1);
  f.ret = rng_.choice(kReturns);
  static const std::vector<int> kCounts = {0, 1, 2, 2, 3, 3, 4};
  const int n = rng_.choice(kCounts);
  for (int k = 0; k < n; ++k) {
    Param p;
    p.type = chance(0.15) ? kPointer : rng_.choice(kScalars);
    p.name = "p" + std::to_string(k);
    p.fixed = chance(0.6);
    p.const_def = p.fixed && chance(0.3);
    f.params.push_back(std::move(p));
  }
  if ((f.ret == "void" || is_byte(f.ret)) && chance(0.25)) {
    static const Strings kPromises = {"c6502::preserves_x", "c6502::preserves_y",
                                      "c6502::preserves_x, c6502::preserves_y"};
    f.promise = rng_.choice(kPromises);
  }
  if (!f.params.empty() && chance(0.4)) {
    const std::size_t k = rng_.choice_index(f.params.size());
    const bool x_ok = f.promise.find("preserves_x") == std::string::npos;
    const std::string reg = x_ok && chance(0.5) ? "in_x" : "in_a";
    if (is_byte(f.params[k].type)) {
      f.params[k].reg = reg;
    }
  }
}

void Gen::body(std::size_t i) {
  cur_ = i;
  Fn& f = fns_[i];
  vars_.clear();
  next_local_ = 0;
  calls_left_ = 3;
  for (const Param& p : f.params) {
    vars_.push_back(Var{p.type, p.name, !p.fixed});
  }
  std::string text;
  const int locals = between(1, 3);
  for (int k = 0; k < locals; ++k) {
    const std::string t = chance(0.15) ? kPointer : rng_.choice(kScalars);
    const std::string name = "l" + std::to_string(k);
    const std::string init = t == kPointer ? pointer_arg() : expr(t, 1);
    text += "    " + t + (t == kPointer ? "" : " ") + name + " = " + init + ";\n";
    vars_.push_back(Var{t, name, true});
  }
  const int stmts = between(2, 5);
  for (int k = 0; k < stmts; ++k) {
    text += "    " + stmt(0) + "\n";
  }
  if (f.ret != "void") {
    // The result reads every parameter and local, so that each is live
    // across the calls above.
    const std::string w = work_type(f.ret);
    std::string sum = "(" + w + ")0";
    for (const Var& v : vars_) {
      const std::string term = v.type == kPointer ? v.name + "[1]" : v.name;
      sum += " + (" + w + ")" + term;
    }
    text += "    return (" + f.ret + ")(" + sum + ");\n";
  } else {
    std::string sum = "(uint16_t)0";
    for (const Var& v : vars_) {
      const std::string term = v.type == kPointer ? v.name + "[0]" : v.name;
      sum += " ^ (uint16_t)" + term;
    }
    text += "    g16 += " + sum + ";\n";
  }
  f.body = text;
}

// Returns `f`'s declaration, or the head of its definition. A parameter
// the definition never assigns is `const` in another unit's declaration
// half of the time, which lets that unit keep a value in its bytes.
std::string Gen::declaration(const Fn& f, bool definition) {
  std::string head;
  if (!f.promise.empty()) {
    head += "[[" + f.promise + "]] ";
  }
  if (definition && f.is_static) {
    head += "static ";
  }
  head += f.ret + " " + f.name + "(";
  if (f.params.empty()) {
    head += "void";
  }
  for (std::size_t k = 0; k < f.params.size(); ++k) {
    const Param& p = f.params[k];
    const bool is_const = definition ? p.const_def : p.fixed && chance(0.5);
    head += k == 0 ? "" : ", ";
    if (p.type == kPointer) {
      head += std::string("uint8_t *") + (is_const ? "const " : "") + p.name;
    } else {
      head += (is_const ? "const " : "") + p.type + " " + p.name;
    }
    if (!p.reg.empty()) {
      head += " [[c6502::" + p.reg + "]]";
    }
  }
  return head + ")";
}

std::string Gen::unit_text(int u) {
  std::string text = "// c6502-unit\n#include <stdint.h>\n";
  if (u == 0) {
    text +=
        "uint8_t g8 = 3;\nuint16_t g16 = 700;\nuint32_t g32 = 0x89ABCDEFUL;\n"
        "[[c6502::zeropage]] uint8_t z8 = 200;\nvolatile uint8_t vv = 9;\n"
        "uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};\n";
  } else {
    text +=
        "extern uint8_t g8;\nextern uint16_t g16;\nextern uint32_t g32;\n"
        "[[c6502::zeropage]] extern uint8_t z8;\nextern volatile uint8_t vv;\n"
        "extern uint8_t arr[8];\n";
  }
  for (const Fn& f : fns_) {
    if (f.unit != u && f.called_from.contains(u)) {
      text += declaration(f, false) + ";\n";
    }
  }
  for (const Fn& f : fns_) {
    if (f.unit == u) {
      text += declaration(f, true) + " {\n" + f.body + "}\n";
    }
  }
  return text;
}

GeneratedProgram Gen::program() {
  units_ = between(2, 3);
  const int n = between(4, 7);
  for (int i = 0; i < n; ++i) {
    Fn f;
    f.name = "f" + std::to_string(i);
    signature(f);
    fns_.push_back(std::move(f));
  }
  for (std::size_t i = 0; i < fns_.size(); ++i) {
    body(i);
  }
  // `main` calls the last two functions twice each, with arguments made
  // from constants and the globals.
  cur_ = fns_.size();
  vars_.clear();
  std::string calls;
  for (std::size_t i = fns_.size() - 2; i < fns_.size(); ++i) {
    Fn& f = fns_[i];
    f.called_from.insert(0);
    for (int round = 0; round < 2; ++round) {
      std::string args;
      for (std::size_t k = 0; k < f.params.size(); ++k) {
        const std::string a =
            f.params[k].type == kPointer ? pointer_arg() : expr(f.params[k].type, 1);
        args += (k == 0 ? "" : ", ") + a;
      }
      const std::string call = f.name + "(" + args + ")";
      calls += f.ret == "void" ? "    " + call + ";\n"
               : is_long(f.ret)
                   ? "    { uint32_t t = " + call + "; mix((uint16_t)t); mix((uint16_t)(t >> 16)); }\n"
                   : "    mix((uint16_t)" + call + ");\n";
    }
  }
  for (Fn& f : fns_) {
    bool other = false;
    for (const int u : f.called_from) {
      other = other || u != f.unit;
    }
    f.is_static = !other && chance(0.5);
  }
  std::string source;
  for (int u = 0; u < units_; ++u) {
    std::string text = unit_text(u);
    if (u == 0) {
      text +=
          "static uint16_t h;\n"
          "static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }\n"
          "int main(void) {\n" +
          calls +
          "    mix(g8); mix(g16); mix((uint16_t)g32); mix((uint16_t)(g32 >> 16)); mix(z8);\n"
          "    for (uint8_t k = 0; k < 8; k++) mix(arr[k]);\n"
          "    return h & 0x7FFF;\n"
          "}\n";
    }
    source += text;
  }
  return GeneratedProgram{std::move(source), std::nullopt};
}

}  // namespace

GeneratedProgram make_program(asdl::Int seed) { return Gen(seed).program(); }

}  // namespace c6502::fuzz::split
