#include "fuzz/mixed.h"

#include <algorithm>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

#include "fuzz/bit_precise_types.h"
#include "py_random.h"

namespace c6502::fuzz::mixed {

namespace {

using Strings = std::vector<std::string>;

// Each draw below is made in a statement of its own, since C++ leaves the
// order of a call's arguments and of an operator's operands unspecified,
// and a seed has to keep naming the same program.

namespace values {

// The width of each unsigned type.
int width(const std::string& t) {
  static const std::map<std::string, int, std::less<>> kWidths = {
      {"uint8_t", 8}, {"uint16_t", 16}, {"uint32_t", 32}, {"uint64_t", 64},
      {"B12", 12},    {"B24", 24},      {"B40", 40}};
  return kWidths.at(t);
}

bool is_unsigned(const std::string& t) {
  return t == "uint8_t" || t == "uint16_t" || t == "uint32_t" || t == "uint64_t" || t == "B12" ||
         t == "B24" || t == "B40";
}

// The unsigned type that a signed type's values are made in.
std::optional<std::string> unsigned_of(const std::string& t) {
  static const std::map<std::string, std::string, std::less<>> kSigned = {
      {"int8_t", "uint8_t"}, {"int16_t", "uint16_t"}, {"int32_t", "uint32_t"}, {"I20", "B40"}};
  const auto it = kSigned.find(t);
  return it == kSigned.end() ? std::nullopt : std::optional(it->second);
}

using Members = std::vector<std::pair<std::string, std::string>>;

const std::vector<std::pair<std::string, Members>>& structs() {
  static const std::vector<std::pair<std::string, Members>> kStructs = {
      {"P1", {{"a", "uint8_t"}}},
      {"P2", {{"a", "uint8_t"}, {"b", "uint8_t"}}},
      {"P3", {{"a", "uint8_t"}, {"w", "uint16_t"}}},
      {"P4", {{"w", "uint16_t"}, {"v", "uint16_t"}}},
      {"P6", {{"l", "uint32_t"}, {"w", "uint16_t"}}},
      {"P9", {{"a", "uint8_t"}, {"l", "uint32_t"}, {"n", "int8_t"}, {"w", "uint16_t"}, {"b", "uint8_t"}}},
  };
  return kStructs;
}

const Members* members(const std::string& t) {
  for (const auto& [name, m] : structs()) {
    if (name == t) {
      return &m;
    }
  }
  return nullptr;
}

Strings struct_names() {
  Strings out;
  for (const auto& [name, _] : structs()) {
    out.push_back(name);
  }
  return out;
}

std::string tag(const std::string& t) { return members(t) != nullptr ? "struct " + t : t; }

const Strings kWeightedTypes = {
    "uint8_t", "uint8_t",  "uint8_t",  "uint8_t",  "uint8_t",  "uint8_t", "uint8_t", "uint16_t",
    "uint16_t", "uint16_t", "uint16_t", "uint16_t", "uint32_t", "uint32_t", "uint32_t", "uint64_t",
    "B12",     "B24",      "B24",      "B40",      "int8_t",   "int8_t",  "int16_t", "int16_t",
    "int32_t"};

// A function the generated code may call: its name, return type,
// parameter types, and kind, which is "plain", "rec", "soft", or
// "table".
struct Fn {
  std::string name;
  std::string ret;
  Strings params;
  std::string kind;
};

struct Var {
  std::string name;
  std::string type;
};

struct Arr {
  std::string name;
  std::string type;
  int length = 0;
};

class Generator {
 public:
  explicit Generator(asdl::Int seed)
      : r_(seed),
        fields_(seed + 7919),
        with_fields_(seed >= kFieldSeeds),
        packs_(seed + 104729),
        with_packs_(seed >= kPackSeeds) {
    theme_ = pick({"mix", "byte", "byte", "word", "wide", "struct"});
  }

  std::string program();

 private:
  std::string pick(const Strings& from) { return r_.choice(from); }
  bool chance(double p) { return r_.random() < p; }
  std::string draw(asdl::Int stop) { return decimal(r_.randrange(stop)); }
  int randint(int a, int b) { return static_cast<int>(r_.randint(a, b)); }

  std::string type();
  std::string constant(const std::string& t);
  Strings atoms(const std::string& t, bool write = false);
  std::string index(int n);
  std::string expr(const std::string& t, int d = 0);
  std::string field(const std::string& t, const std::string& left, const std::string& masked);
  std::string pack_term(const std::string& b);
  std::string pack(const std::string& t, const std::string& left);
  std::string condition(int d = 0);
  std::vector<Fn> callees() const { return nocall_ ? std::vector<Fn>{} : fns_; }
  std::string value(const std::string& t, int d = 1, bool returned = false);
  std::string call(const Fn& f, int d = 1);
  std::string simple();
  std::string ret();
  std::string stmt(int d, int inl);
  std::string switch_stmt(int d);
  std::string block(int d, int inl);
  std::string loop(int d);
  void scope();
  std::tuple<Fn, std::string> function(int i, const std::string& force = "");

  py_random::Random r_;
  // The draws of `field` and of the choice to call it, which only the
  // seeds from `kFieldSeeds` on make. They're apart from `r_`'s, so
  // that a field added to a shift changes nothing else in the seed's
  // program.
  py_random::Random fields_;
  bool with_fields_;
  // The draws of `pack` and of the choice to call it, which only the
  // seeds from `kPackSeeds` on make, apart from the others for the same
  // reason.
  py_random::Random packs_;
  bool with_packs_;
  std::string theme_;
  int uid_ = 0;
  std::vector<Fn> fns_;
  bool nocall_ = true;
  std::vector<Var> gv_;
  std::vector<Arr> ga_;
  std::set<std::string> glob_;
  std::pair<std::string, Strings> tab_;

  // The state of the function being written.
  std::vector<Var> vars_;
  std::vector<Arr> arrs_;
  std::vector<Var> ptrs_;
  std::set<std::string> locked_;
  Strings decl_;
  int loops_ = 0;
  std::string rt_;
  bool go_ = false;
};

std::string Generator::type() {
  if (theme_ == "byte" && chance(.75)) {
    return pick({"uint8_t", "uint8_t", "uint8_t", "int8_t"});
  }
  if (theme_ == "word" && chance(.7)) {
    return pick({"uint16_t", "uint16_t", "int16_t"});
  }
  if (theme_ == "wide" && chance(.6)) {
    return pick({"uint32_t", "uint32_t", "uint64_t", "B24", "int32_t"});
  }
  return pick(kWeightedTypes);
}

std::string Generator::constant(const std::string& t0) {
  const std::string t = unsigned_of(t0).value_or(t0);
  static const std::vector<asdl::Int> kBytes = {0, 1, 2, 3, 7, 16, 127, 128, 254, 255};
  static const std::vector<asdl::Int> kWords = {0, 1, 2, 255, 256, 257, 0x7FFF, 0x8000, 0xFFFF, 1000};
  static const std::vector<asdl::Int> kWide = {0,          1,          255,       256,
                                               0xFFFF,     0x10000,    0x12345678, 0x80000000,
                                               0xFFFFFFFF, 0x1234567,  0xFFFFFF};
  if (t == "uint8_t" || t == "uint16_t") {
    const asdl::Int c = chance(.7) ? r_.choice(t == "uint8_t" ? kBytes : kWords)
                                   : r_.randrange(asdl::Int(1) << width(t));
    return t == "uint16_t" ? decimal(c) + "u" : decimal(c);
  }
  const asdl::Int c =
      chance(.7) ? r_.choice(kWide) : r_.randrange(asdl::Int(1) << std::min(width(t), 32));
  return "(" + t + ")" + decimal(c) + "UL";
}

Strings Generator::atoms(const std::string& t, bool write) {
  Strings out;
  for (const auto& v : vars_) {
    if (v.type == t && !(write && locked_.contains(v.name))) {
      out.push_back(v.name);
    }
    if (const Members* m = members(v.type)) {
      for (const auto& [f, ft] : *m) {
        if (ft == t) {
          out.push_back(v.name + "." + f);
        }
      }
    }
  }
  for (const auto& a : arrs_) {
    const std::string i = index(a.length);
    if (a.type == t) {
      out.push_back(a.name + "[" + i + "]");
    } else if (const Members* m = members(a.type)) {
      for (const auto& [f, ft] : *m) {
        if (ft == t) {
          out.push_back(a.name + "[" + i + "]." + f);
        }
      }
    }
  }
  for (const auto& p : ptrs_) {
    if (p.type == t) {
      out.push_back("(*" + p.name + ")");
    } else if (const Members* m = members(p.type)) {
      for (const auto& [f, ft] : *m) {
        if (ft == t) {
          out.push_back(p.name + "->" + f);
        }
      }
    }
  }
  if (write) {
    std::erase_if(out, [&](const std::string& o) { return locked_.contains(o); });
  }
  return out;
}

std::string Generator::index(int n) {
  Strings bytes;
  Strings words;
  for (const auto& v : vars_) {
    if (v.type == "uint8_t") {
      bytes.push_back(v.name);
    } else if (v.type == "uint16_t") {
      words.push_back(v.name);
    }
  }
  if (chance(.15) || bytes.empty()) {
    return draw(n);
  }
  if (!words.empty() && chance(.15)) {
    return pick(words) + " & " + std::to_string(n - 1);
  }
  return pick(bytes) + " & " + std::to_string(n - 1);
}

// Returns a few bits of a wider value at a variable shift, `(x >> k *
// n) & M` or `(uint8_t)(x >> k * n)`, converted to `t`. The source is a
// variable of the wider type or `left` converted to it, and `masked`, a
// byte from 0 to 7, gives n, which is cut down so that the shift stays
// inside the source. Some masks span two bytes of the source at some
// shifts.
std::string Generator::field(const std::string& t, const std::string& left,
                             const std::string& masked) {
  static const Strings kWide = {"uint16_t", "uint32_t", "uint64_t", "B24", "B40", "int32_t"};
  const std::string& w = kWide[fields_.choice_index(kWide.size())];
  const int bits = w == "int32_t" ? 32 : width(w);
  Strings named;
  for (const auto& v : vars_) {
    if (v.type == w) {
      named.push_back(v.name);
    }
  }
  std::string src = "(" + w + ")" + left;
  if (!named.empty() && fields_.random() < .6) {
    src = named[fields_.choice_index(named.size())];
  }
  static const int kScales[] = {1, 2, 4, 8};
  const int k = kScales[fields_.choice_index(std::size(kScales))];
  int n = 7;
  while (k * n >= bits) {
    n >>= 1;
  }
  const std::string count =
      std::to_string(k) + " * (uint8_t)(" + masked + " & " + std::to_string(n) + ")";
  static const asdl::Int kMasks[] = {1, 3, 0x0F, 0x1F, 0x70, 0xFF, 0x1F8};
  const asdl::Int m = kMasks[fields_.choice_index(std::size(kMasks))];
  if (fields_.random() < .25) {
    return "(" + t + ")(uint8_t)(" + src + " >> " + count + ")";
  }
  return "(" + t + ")((" + src + " >> " + count + ") & " + decimal(m) + "u)";
}

// Returns one bit field of the byte `b` as an `unsigned`: a masked and
// shifted field, a product of a shifted byte, or a byte shifted one way
// and then the other.
std::string Generator::pack_term(const std::string& b) {
  static const asdl::Int kMasks[] = {1, 3, 7, 0x0F, 0x1F, 0x18, 0xC0, 0xE0};
  static const asdl::Int kMuls[] = {3, 5, 24, 0x28, 0x80, 0x400};
  const asdl::Int m = kMasks[packs_.choice_index(std::size(kMasks))];
  const std::string k = decimal(packs_.randrange(1, 8));
  const std::string s = decimal(packs_.randrange(0, 9));
  const std::string a = decimal(packs_.randrange(1, 8));
  switch (static_cast<int>(packs_.randrange(5))) {
    case 0:
      return "((unsigned)(" + b + " & " + decimal(m) + "u) << " + s + ")";
    case 1:
      return "((unsigned)(" + b + " >> " + k + " & " + decimal(m) + "u) << " + s + ")";
    case 2:
      return "((unsigned)(" + b + " >> " + k + ") * " +
             decimal(kMuls[packs_.choice_index(std::size(kMuls))]) + "u)";
    case 3:
      return "(unsigned)(uint8_t)((uint8_t)(" + b + " >> " + k + ") << " + a + ")";
    default:
      return "(unsigned)(uint8_t)((uint8_t)(" + b + " << " + k + ") >> " + a + ")";
  }
}

// Returns a sum or OR of two to four bit fields of a byte, converted to
// `t`, as the address of a hi-res screen line is computed. In some
// programs the fields share no bit, and in others they overlap and
// carry. With a chance of 0.3 the sum is instead the offset of a byte
// read from one of three tables at fixed addresses (`pk`, `po`, and
// `pp`), which main fills first. The byte is a variable or `left`
// converted to a byte.
std::string Generator::pack(const std::string& t, const std::string& left) {
  Strings named;
  for (const auto& v : vars_) {
    if (v.type == "uint8_t") {
      named.push_back(v.name);
    }
  }
  std::string b = "(uint8_t)(" + left + ")";
  if (!named.empty() && packs_.random() < .7) {
    b = named[packs_.choice_index(named.size())];
  }
  if (packs_.random() < .3) {
    // Each field is at most 7 << 7, and the offsets' bounds add up to at
    // most 0x3FF, inside the tables.
    static const Strings kTables = {"pk", "po", "pp"};
    std::string e = kTables[packs_.choice_index(kTables.size())];
    asdl::Int bound = 0;
    const int n = static_cast<int>(packs_.randint(2, 4));
    for (int k = 0; k < n; ++k) {
      const asdl::Int m = packs_.choice_index(2) == 0 ? 3 : 7;
      const asdl::Int s = packs_.randrange(0, 8);
      const asdl::Int sh = packs_.randrange(0, 6);
      if (bound + (m << s) > 0x3FF) {
        continue;
      }
      bound += m << s;
      e += " + ((unsigned)(" + b + " >> " + decimal(sh) + " & " + decimal(m) + "u) << " +
           decimal(s) + ")";
    }
    if (bound + 8 <= 0x3FF && packs_.random() < .4) {
      e += " + 4u";
    }
    return "(" + t + ")*(" + e + ")";
  }
  std::string e = pack_term(b);
  const int n = static_cast<int>(packs_.randint(2, 4));
  for (int k = 1; k < n; ++k) {
    e = "(" + e + (packs_.random() < .6 ? " + " : " | ") + pack_term(b) + ")";
  }
  if (packs_.random() < .3) {
    static const asdl::Int kOffsets[] = {4, 0x80, 0x400, 0x2000};
    e = "(" + e + " + " + decimal(kOffsets[packs_.choice_index(std::size(kOffsets))]) + "u)";
  }
  return "(" + t + ")(" + e + ")";
}

std::string Generator::expr(const std::string& t, int d) {
  const double x = r_.random();
  if (const std::optional<std::string> u = unsigned_of(t)) {
    const Strings a = atoms(t);
    if (!a.empty() && x < .6) {
      return pick(a);
    }
    return "(" + t + ")" + expr(*u, d + 1);
  }
  if (t == "bool") {
    return "(" + condition(d + 1) + ")";
  }
  const Strings a = atoms(t);
  if (x < .16) {
    return constant(t);
  }
  if ((x < .45 || d > 2) && !a.empty()) {
    return pick(a);
  }
  if (d > 3) {
    return constant(t);
  }
  if (x < .55) {
    const std::string other = type();
    return "(" + t + ")" + expr(other, d + 1);
  }
  if (x < .85) {
    const std::string op = pick({"+", "+", "-", "-", "^", "&", "|"});
    const std::string left = expr(t, d + 1);
    const std::string right = expr(t, d + 1);
    return "(" + t + ")(" + left + " " + op + " " + right + ")";
  }
  if (x < .90) {
    const std::string left = expr(t, d + 1);
    const std::string op = width(t) != 8 ? pick({"<<", ">>"}) : ">>";
    const std::string fixed = decimal(r_.randrange(1, std::min(width(t), 9)));
    const std::string masked = "(" + expr("uint8_t", d + 2) + " & 7)";
    const std::string count = pick({fixed, masked});
    const std::string shifted = "(" + t + ")(" + left + " " + op + " " + count + ")";
    if (with_fields_ && op == ">>" && fields_.random() < .4) {
      return "(" + t + ")(" + shifted + " ^ " + field(t, left, masked) + ")";
    }
    if (with_packs_ && packs_.random() < .4) {
      return "(" + t + ")(" + shifted + " ^ " + pack(t, left) + ")";
    }
    return shifted;
  }
  if (x < .92) {
    const std::string m = t == "uint8_t" ? "uint16_t" : t;
    const std::string left = expr(t, d + 1);
    const std::string c = constant(t);
    const std::string e = expr(t, d + 1);
    const std::string right = pick({c, e});
    return "(" + t + ")((" + m + ")" + left + " * (" + m + ")" + right + ")";
  }
  if (x < .93) {
    const std::string left = expr(t, d + 1);
    const std::string op = pick({"/", "%"});
    const std::string divisor = constant(t);
    return "(" + t + ")(" + left + " " + op + " (" + divisor + " | 1))";
  }
  if (x < .96) {
    const std::string c = condition(d + 1);
    const std::string a1 = expr(t, d + 1);
    const std::string a2 = expr(t, d + 1);
    return "(" + t + ")(" + c + " ? " + a1 + " : " + a2 + ")";
  }
  std::vector<Fn> c;
  for (const Fn& f : callees()) {
    if (f.ret == t) {
      c.push_back(f);
    }
  }
  if (!c.empty() && d < 2) {
    const Fn& f = c[r_.choice_index(c.size())];
    return call(f, d + 1);
  }
  return "(" + t + ")~" + expr(t, d + 1);
}

std::string Generator::condition(int d) {
  const double x = r_.random();
  const std::string t = type();
  if (x < .1) {
    return expr(t, d + 1);
  }
  if (x < .2) {
    return "!" + expr(t, d + 1);
  }
  if (x < .28 && d < 2) {
    const std::string a = condition(d + 1);
    const std::string op = pick({"&&", "||"});
    const std::string b = condition(d + 1);
    return "(" + a + ") " + op + " (" + b + ")";
  }
  if (x < .34) {
    std::vector<Fn> c;
    for (const Fn& f : callees()) {
      if (f.ret == "bool") {
        c.push_back(f);
      }
    }
    if (!c.empty() && d < 2) {
      const std::string neg = pick({"", "!"});
      const Fn& f = c[r_.choice_index(c.size())];
      return neg + call(f, d + 1);
    }
  }
  if (x < .42) {
    const std::string e = expr("uint8_t", d + 1);
    return e + " & " + pick({"1", "0x80", "0x40", "4"});
  }
  const std::string left = expr(t, d + 1);
  const std::string op = pick({"==", "!=", "<", ">=", ">", "<="});
  const bool vs_expr = chance(.4) || unsigned_of(t).has_value();
  const std::string right = vs_expr ? expr(t, d + 1) : constant(t);
  return left + " " + op + " " + right;
}

std::string Generator::value(const std::string& t, int d, bool returned) {
  if (const Members* m = members(t)) {
    Strings c;
    for (const auto& v : vars_) {
      if (v.type == t) {
        c.push_back(v.name);
      }
    }
    for (const auto& a : arrs_) {
      if (a.type == t) {
        // A returned element is read as `a[i]` and every other one as
        // `(*(a + (i)))`, so that both forms of the read are compiled.
        const std::string i = index(a.length);
        c.push_back(returned ? a.name + "[" + i + "]" : "(*(" + a.name + " + (" + i + ")))");
      }
    }
    for (const auto& p : ptrs_) {
      if (p.type == t) {
        c.push_back("*" + p.name);
      }
    }
    std::vector<Fn> cs;
    for (const Fn& f : callees()) {
      if (f.ret == t) {
        cs.push_back(f);
      }
    }
    if (!cs.empty() && d < 2 && chance(.3)) {
      const Fn& f = cs[r_.choice_index(cs.size())];
      return call(f, d + 1);
    }
    if (!c.empty() && chance(.8)) {
      return pick(c);
    }
    std::string out = "(struct " + t + "){";
    for (std::size_t k = 0; k < m->size(); ++k) {
      out += (k > 0 ? ", " : "") + expr((*m)[k].second, 2);
    }
    return out + "}";
  }
  if (t.ends_with("*")) {
    const std::string base = t.substr(0, t.size() - 1);
    const std::string b = base.substr(0, base.find_last_not_of(' ') + 1);
    Strings c;
    for (const auto& v : vars_) {
      if (v.type == b && glob_.contains(v.name)) {
        c.push_back("&" + v.name);
      }
    }
    for (const auto& a : arrs_) {
      if (a.type == b) {
        c.push_back("&" + a.name + "[" + index(a.length) + "]");
      }
    }
    for (const auto& p : ptrs_) {
      if (p.type == b) {
        c.push_back(p.name);
      }
    }
    return pick(c);
  }
  return expr(t, d);
}

std::string Generator::call(const Fn& f, int d) {
  Strings args;
  for (const std::string& t : f.params) {
    args.push_back(value(t, d + 1));
  }
  if (f.kind == "rec") {
    args[0] = draw(5);
  }
  std::string joined;
  for (std::size_t k = 0; k < args.size(); ++k) {
    joined += (k > 0 ? ", " : "") + args[k];
  }
  if (f.kind == "table") {
    return f.name + "[" + expr("uint8_t", 2) + " & 3](" + joined + ")";
  }
  return f.name + "(" + joined + ")";
}

std::string Generator::simple() {
  const double x = r_.random();
  if (x < .12 && !callees().empty()) {
    const std::vector<Fn> c = callees();
    const Fn f = c[r_.choice_index(c.size())];
    if (f.ret == "void" || chance(.4)) {
      return call(f) + ";";
    }
  }
  if (x < .2) {
    std::vector<Var> st;
    for (const auto& v : vars_) {
      if (members(v.type) != nullptr) {
        st.push_back(v);
      }
    }
    if (!st.empty()) {
      const Var v = st[r_.choice_index(st.size())];
      return v.name + " = " + value(v.type) + ";";
    }
  }
  if (x < .24 && !ptrs_.empty()) {
    const Var p = ptrs_[r_.choice_index(ptrs_.size())];
    if (!locked_.contains(p.name)) {
      return p.name + " = " + value(p.type + " *") + ";";
    }
  }
  std::string t;
  Strings a;
  for (int k = 0; k < 8 && a.empty(); ++k) {
    t = type();
    a = atoms(t, true);
  }
  if (a.empty()) {
    return ";";
  }
  const std::string v = pick(a);
  const double y = r_.random();
  const bool is_signed = unsigned_of(t).has_value();
  if (y < .15 && !is_signed) {
    return pick({"++", "--"}) + v + ";";
  }
  if (y < .35 && !is_signed) {
    const std::string op = pick({"+=", "-=", "^=", "|=", "&="});
    return v + " " + op + " " + expr(t, 1) + ";";
  }
  if (y < .45 && a.size() > 1) {
    const std::string w = pick(a);
    ++uid_;
    const std::string tmp = "t" + std::to_string(uid_);
    return "{ " + t + " " + tmp + " = " + v + "; " + v + " = " + w + "; " + w + " = " + tmp + "; }";
  }
  return v + " = " + expr(t) + ";";
}

std::string Generator::ret() {
  if (rt_ == "void") {
    return "return;";
  }
  if (chance(.3)) {
    std::vector<Fn> c;
    for (const Fn& f : callees()) {
      if (f.ret == rt_ || (f.ret == "uint8_t" && is_unsigned(rt_))) {
        c.push_back(f);
      }
    }
    if (!c.empty()) {
      const Fn& f = c[r_.choice_index(c.size())];
      return "return " + call(f) + ";";
    }
  }
  return "return " + value(rt_, 1, true) + ";";
}

std::string Generator::stmt(int d, int inl) {
  const double x = r_.random();
  if (inl != 0 && x < .04) {
    const std::string c = condition();
    return "if (" + c + ") " + ret();
  }
  if (inl != 0 && x < .09) {
    const std::string c = condition();
    const std::string exit = go_ ? pick({"break", "break", "goto out"}) : pick({"break"});
    return "if (" + c + ") " + exit + ";";
  }
  if (inl == 2 && x < .12) {
    return "if (" + condition() + ") continue;";
  }
  if (x < .28 && d < 4) {
    const std::string c = condition();
    std::string s = "if (" + c + ") {\n" + block(d + 1, inl) + "\n}";
    if (chance(.4)) {
      s += " else {\n" + block(d + 1, inl) + "\n}";
    }
    return s;
  }
  if (x < .36 && d < 3) {
    return switch_stmt(d);
  }
  if (x < .47 && d < 2 && loops_ < 3) {
    return loop(d);
  }
  return simple();
}

std::string Generator::switch_stmt(int d) {
  const int n = std::stoi(pick({"3", "5", "6", "8", "9"}));
  const int base = std::stoi(pick({"0", "0", "1", "250"}));
  std::string s;
  if (chance(.6)) {
    s = "switch ((uint8_t)(" + expr("uint8_t", 1) + " & 15)) {\n";
  } else {
    s = "switch (" + expr("uint8_t", 1) + ") {\n";
  }
  std::set<int> used;
  for (int k = 0; k < n; ++k) {
    const int v = (base + k) % 256;
    if (chance(.1) || used.contains(v)) {
      continue;
    }
    used.insert(v);
    const std::string body = chance(.75) ? simple() : block(d + 2, 0);
    const double y = r_.random();
    const std::string end = y < .75 ? "break;" : y < .85 ? ret() : "";
    s += "case " + std::to_string(v) + ": " + body + " " + end + "\n";
  }
  if (chance(.5)) {
    s += "default: " + simple() + "\n";
  }
  return s + "}";
}

std::string Generator::block(int d, int inl) {
  const int n = randint(1, 2);
  std::string out;
  for (int k = 0; k < n; ++k) {
    out += (k > 0 ? "\n" : "") + stmt(d, inl);
  }
  return out;
}

std::string Generator::loop(int d) {
  ++loops_;
  ++uid_;
  const std::string t = pick({"uint8_t", "uint8_t", "uint8_t", "uint8_t", "uint8_t", "uint8_t",
                              "uint16_t", "uint16_t", "int8_t", "int16_t", "uint32_t", "B24", "B12",
                              "uint64_t"});
  const std::string v = "i" + std::to_string(uid_);
  const int n = randint(1, 7);
  decl_.push_back(t + " " + v + " = 0;");
  locked_.insert(v);
  vars_.push_back({v, t});
  if (t == "uint8_t") {
    vars_.push_back({v, t});
    vars_.push_back({v, t});
  }
  const std::vector<Var> saved = ptrs_;
  // The start, the test, and the step, with `$` for the counter.
  using Form = std::tuple<std::string, std::string, std::string>;
  const std::string ns = std::to_string(n);
  const std::string neg = std::to_string(-n);
  std::vector<Form> forms;
  if (unsigned_of(t)) {
    forms = {{ns, "$ >= 0", "$--"}, {neg, "$ < 2", "$++"}, {ns, "$", "$--"}, {neg, "$", "$++"}};
  } else if (t == "uint8_t") {
    forms = {{ns, "$", "$--"},
             {"0", "$ < " + ns, "$++"},
             {ns, "$ != 0xFF", "$--"},
             {"0", "$ != " + std::to_string(2 * n), "$ += 2"},
             {std::to_string(0x80 + n), "$ >= 0x80", "$--"},
             {std::to_string(256 - n), "$", "$++"},
             {"0", "$ <= " + ns, "$++"}};
  } else if (t == "B12") {
    forms = {{"0", "$ != " + ns, "$++"}};
  } else {
    forms = {{std::to_string(250 + n), "$ < 260", "$++"},
             {ns, "$", "$--"},
             {std::to_string(0x100 + n), "$ > 0xFE", "$--"},
             {"0", "$ != " + std::to_string(n * 0x40), "$ += 0x40"}};
  }
  const Form f = t == "B12" ? forms[0] : forms[r_.choice_index(forms.size())];
  const auto with = [&](std::string s) {
    s.replace(s.find('$'), 1, v);
    return s;
  };
  const std::string i = std::get<0>(f);
  const std::string c = with(std::get<1>(f));
  const std::string s = with(std::get<2>(f));
  const double y = r_.random();
  std::string out;
  if (y < .5) {
    out = "for (" + v + " = " + i + "; " + c + "; " + s + ") {\n" + block(d + 1, 2) + "\n}";
  } else if (y < .75) {
    out = v + " = " + i + ";\ndo {\n" + block(d + 1, 1) + "\n" + s + ";\n} while (" + c + ");";
  } else {
    out = v + " = " + i + ";\nwhile (" + c + ") {\n" + s + ";\n" + block(d + 1, 2) + "\n}";
  }
  ptrs_ = saved;
  return out;
}

void Generator::scope() {
  vars_ = gv_;
  arrs_ = ga_;
  ptrs_.clear();
  locked_.clear();
  decl_.clear();
  loops_ = 0;
}

std::tuple<Fn, std::string> Generator::function(int i, const std::string& force) {
  scope();
  nocall_ = false;
  std::string kind = force;
  if (kind.empty()) {
    const Strings kinds = {"plain", "rec", "soft"};
    kind = kinds[r_.choices_indices({7, 1.5, 1.5}, 1)[0]];
  }
  Strings rets = {"uint8_t", "uint8_t", "uint8_t", "uint8_t", "uint16_t", "uint16_t",
                  "bool",    "bool",    "void",    "int8_t",  "int16_t",  "uint32_t",
                  "uint64_t", "B24",    "B12"};
  for (const std::string& s : struct_names()) {
    rets.push_back(s);
  }
  rt_ = pick(rets);
  if (theme_ == "struct" && chance(.5)) {
    rt_ = pick(struct_names());
  }
  Strings ps;
  if (kind == "rec") {
    ps.push_back("uint8_t");
  }
  const int np = std::stoi(pick({"0", "1", "1", "2", "2", "3"}));
  for (int k = 0; k < np; ++k) {
    const double x = r_.random();
    if (x < .75) {
      ps.push_back(type());
    } else if (x < .88) {
      ps.push_back(pick(struct_names()));
    } else {
      ps.push_back(pick({"uint8_t *", "uint16_t *", "P3 *", "P9 *"}));
    }
  }
  if (force == "table") {
    rt_ = tab_.first;
    ps = tab_.second;
  }
  Strings names;
  for (std::size_t k = 0; k < ps.size(); ++k) {
    const std::string& t = ps[k];
    const std::string n = "p" + std::to_string(k);
    const std::string first = t.substr(0, t.find(' '));
    names.push_back((members(first) != nullptr ? "struct " : "") + t + " " + n);
    if (t.ends_with("*")) {
      ptrs_.push_back({n, t.substr(0, t.size() - 2)});
    } else {
      vars_.push_back({n, t});
      if (t == "uint8_t") {
        vars_.push_back({n, t});
      }
    }
  }
  if (kind == "rec") {
    locked_.insert("p0");
  }
  std::string ini;
  const int nv = randint(1, 2);
  for (int k = 0; k < nv; ++k) {
    const std::string t = chance(.85) ? type() : pick(struct_names());
    const std::string n = "v" + std::to_string(k);
    ini += tag(t) + " " + n + " = " + value(t) + ";\n";
    vars_.push_back({n, t});
    vars_.push_back({n, t});
  }
  if (chance(.12)) {
    ini += "volatile uint8_t vv = " + expr("uint8_t") + ";\n";
    vars_.push_back({"vv", "uint8_t"});
  }
  if (chance(.25)) {
    std::vector<Var> c;
    for (const auto& v : vars_) {
      if ((v.name[0] == 'v' || v.name[0] == 'p') && v.name != "vv" && !locked_.contains(v.name) &&
          v.name != "vg" &&
          (v.type == "uint8_t" || v.type == "uint16_t" || v.type == "P3" || v.type == "P9")) {
        c.push_back(v);
      }
    }
    if (c.empty()) {
      c.push_back({"g0", "uint8_t"});
    }
    const Var v = c[r_.choice_index(c.size())];
    ini += tag(v.type) + " *q = &" + v.name + ";\n";
    ptrs_.push_back({"q", v.type});
  }
  go_ = chance(.3);
  std::string body;
  if (kind == "rec") {
    body += "if (!p0) " + ret() + "\n";
  }
  const std::string name = "f" + std::to_string(i);
  std::string blk = block(1, 0);
  blk += "\n" + loop(0);
  blk += "\n" + simple();
  if (kind == "rec") {
    std::string args = "(uint8_t)(p0 - 1)";
    for (std::size_t k = 1; k < ps.size(); ++k) {
      args += ", " + value(ps[k], 2);
    }
    std::string c = name + "(" + args + ")";
    Strings targets;
    for (const auto& v : vars_) {
      if (v.type == rt_ && !locked_.contains(v.name)) {
        targets.push_back(v.name);
      }
    }
    if (!targets.empty() && chance(.8)) {
      c = pick(targets) + " = " + c + ";";
    } else {
      c += ";";
    }
    blk += "\n" + c;
    blk += "\n" + simple();
  }
  const std::string tail = ret();
  body += blk + "\n" + (go_ ? "out: " : "") + tail;
  std::string at;
  if (kind == "plain" &&
      (rt_ == "uint8_t" || rt_ == "bool" || rt_ == "void" || rt_ == "int8_t") && chance(.2)) {
    at = pick({"[[c6502::preserves_x]] ", "[[c6502::preserves_y]] ",
               "[[c6502::preserves_x, c6502::preserves_y]] "});
  }
  const bool is_static = chance(.5);
  std::string params;
  for (std::size_t k = 0; k < names.size(); ++k) {
    params += (k > 0 ? ", " : "") + names[k];
  }
  const std::string head = at + (is_static ? "static " : "") + tag(rt_) + " " + name + "(" +
                           (params.empty() ? "void" : params) + ")";
  std::string decls;
  for (std::size_t k = 0; k < decl_.size(); ++k) {
    decls += (k > 0 ? "\n" : "") + decl_[k];
  }
  const std::string text = head + " {\n" + ini + decls + "\n" + body + "\n}\n";
  return {Fn{name, rt_, ps, kind}, text};
}

// The statements that fold the value `e` of type `t` into the checksum.
std::string dump(const std::string& e, const std::string& t) {
  if (const Members* m = members(t)) {
    std::string out;
    for (std::size_t k = 0; k < m->size(); ++k) {
      out += (k > 0 ? " " : "") + dump(e + "." + (*m)[k].first, (*m)[k].second);
    }
    return out;
  }
  if (t == "uint8_t" || t == "int8_t" || t == "bool") {
    return "mix((uint8_t)" + e + ");";
  }
  if (t == "uint16_t" || t == "int16_t" || t == "B12") {
    return "mixw((uint16_t)" + e + ");";
  }
  if (t == "uint64_t" || t == "B40") {
    return "mixl((uint32_t)" + e + "); mixl((uint32_t)(" + e + " >> 16));";
  }
  return "mixl((uint32_t)" + e + ");";
}

std::string Generator::program() {
  std::string head =
      "#include <stdint.h>\n#include <stdbool.h>\n#include <stddef.h>\n"
      "typedef unsigned _BitInt(12) B12;\ntypedef unsigned _BitInt(24) B24;\n"
      "typedef unsigned _BitInt(40) B40;\ntypedef _BitInt(20) I20;\n";
  if (with_packs_) {
    // Above the soft stack, which starts at $7FFF. pk's address shares
    // no bit with an offset, po's shares several, and pp's low byte is 0.
    head +=
        "extern uint8_t pk [[c6502::address(0x9000)]][0x400];\n"
        "extern uint8_t po [[c6502::address(0x9505)]][0x400];\n"
        "extern uint8_t pp [[c6502::address(0x9A00)]][0x400];\n";
  }
  for (const auto& [s, fs] : structs()) {
    head += "struct " + s + " {";
    for (const auto& [f, t] : fs) {
      head += " " + t + " " + f + ";";
    }
    head += " };\n";
  }
  nocall_ = true;
  std::string defs;
  std::vector<Var> gs = {{"g0", "uint8_t"}, {"g1", "uint8_t"},  {"g2", "uint8_t"},
                         {"w0", "uint16_t"}, {"w1", "uint16_t"}, {"l0", "uint32_t"},
                         {"b0", "B24"},      {"s0", "int8_t"},   {"s1", "int16_t"},
                         {"e0", "P9"},       {"e1", "P3"},       {"e2", "P2"}};
  if (chance(.4)) {
    gs.push_back({"q0", "uint64_t"});
  }
  if (chance(.5)) {
    gs.push_back({"vg", "uint8_t"});
  }
  for (const auto& [n, t] : gs) {
    const std::string pre =
        pick({"", "", "[[c6502::zeropage]] "}) + (n == "vg" ? "volatile " : "");
    std::string iv;
    if (const Members* m = members(t)) {
      iv = "{";
      for (std::size_t k = 0; k < m->size(); ++k) {
        iv += (k > 0 ? ", " : "") + draw(100);
      }
      iv += "}";
    } else {
      iv = draw(120);
    }
    defs += pre + pick({"", "static "}) + tag(t) + " " + n + " = " + iv + ";\n";
    gv_.push_back({n, t});
    if (n != "vg" && (t == "uint8_t" || t == "uint16_t" || t == "P3" || t == "P9")) {
      glob_.insert(n);
    }
  }
  const std::vector<Arr> arrays = {{"a0", "uint8_t", 16}, {"a1", "uint8_t", 8},
                                   {"aw", "uint16_t", 8}, {"al", "uint32_t", 4},
                                   {"as", "P3", 4},       {"ae", "P9", 2}};
  for (const Arr& a : arrays) {
    defs += tag(a.type) + " " + a.name + "[" + std::to_string(a.length) + "];\n";
    ga_.push_back(a);
  }
  std::vector<Fn> fs;
  Strings texts;
  const int nf = randint(1, 3);
  int i = 0;
  if (chance(.25)) {
    tab_.first = pick({"uint8_t", "uint16_t", "bool", "P2", "uint32_t", "void"});
    const int np = randint(0, 2);
    tab_.second.clear();
    for (int k = 0; k < np; ++k) {
      tab_.second.push_back(pick({"uint8_t", "uint16_t", "P2"}));
    }
    Strings tb;
    for (int k = 0; k < 4; ++k) {
      auto [f, tx] = function(i, "table");
      ++i;
      tb.push_back(f.name);
      fs.push_back({f.name, f.ret, f.params, "plain"});
      texts.push_back(tx);
    }
    std::string ps;
    for (std::size_t k = 0; k < tab_.second.size(); ++k) {
      ps += (k > 0 ? ", " : "") + tag(tab_.second[k]);
    }
    const std::string sig =
        tag(tab_.first) + " (*const tab[4])(" + (ps.empty() ? "void" : ps) + ")";
    texts.push_back("static " + sig + " = {" + tb[0] + ", " + tb[1] + ", " + tb[2] + ", " + tb[3] +
                    "};\n");
    fns_ = {fs[0], fs[1], Fn{"tab", tab_.first, tab_.second, "table"},
            Fn{"tab", tab_.first, tab_.second, "table"}};
  } else {
    fns_.clear();
  }
  for (int k = 0; k < nf; ++k) {
    auto [f, tx] = function(i);
    ++i;
    fs.push_back(f);
    texts.push_back(tx);
    fns_.push_back(f);
  }
  const std::string mix =
      "uint16_t acc = 1;\nvoid mix(uint8_t v) { acc = (uint16_t)(acc * 5u + v + (acc >> 9)); }\n"
      "void mixw(uint16_t v) { mix((uint8_t)v); mix((uint8_t)(v >> 8)); }\n"
      "void mixl(uint32_t v) { mixw((uint16_t)v); mixw((uint16_t)(v >> 16)); }\n";
  std::string dg = "void dumpg(void) {\n";
  for (std::size_t k = 0; k < gv_.size(); ++k) {
    dg += (k > 0 ? "\n" : "") + dump(gv_[k].name, gv_[k].type);
  }
  dg += "\n";
  for (const Arr& a : ga_) {
    dg += "for (uint8_t i = 0; i < " + std::to_string(a.length) + "; i++) { " +
          dump(a.name + "[i]", a.type) + " }\n";
  }
  dg += "}\n";
  std::string main = "int main(void) {\n";
  if (with_packs_) {
    // The simulator's memory and the TAC interpreter's start with
    // different bytes at a fixed address.
    main +=
        "for (uint16_t k = 0; k < 0x400; k++) { pk[k] = (uint8_t)(k * 7u + (k >> 8)); "
        "po[k] = (uint8_t)(k * 13u + 5u + (k >> 8)); pp[k] = (uint8_t)(k * 29u + (k >> 7)); }\n";
  }
  scope();
  int k = 0;
  for (int rep = 0; rep < 2; ++rep) {
    for (const Fn& f : fs) {
      nocall_ = true;
      const std::string c = call(f);
      if (f.ret == "void") {
        main += c + ";\n";
      } else {
        const std::string r = "r" + std::to_string(k);
        main += "{ " + tag(f.ret) + " " + r + " = " + c + "; " + dump(r, f.ret) + " }\n";
      }
      ++k;
      if (chance(.4)) {
        main += "dumpg();\n";
      }
    }
  }
  main += "dumpg();\nreturn acc & 0x7FFF;\n}\n";
  std::string joined;
  for (std::size_t t = 0; t < texts.size(); ++t) {
    joined += (t > 0 ? "\n" : "") + texts[t];
  }
  return head + defs + joined + mix + dg + main;
}

}  // namespace values

namespace chains {

std::string type_name(char t) {
  switch (t) {
    case 'b': return "uint8_t";
    case 'w': return "uint16_t";
    case 'l': return "uint32_t";
    default: return "int8_t";
  }
}

struct Own {
  std::string name;
  char type;
};

struct ChainFn {
  std::string name;
  char ret;
  std::string params;
};

class Generator {
 public:
  explicit Generator(asdl::Int seed) : r_(seed) {}
  std::string program();

 private:
  std::string pick(const Strings& from) { return r_.choice(from); }
  char pick_char(std::string_view from) { return from[r_.choice_index(from.size())]; }

  std::string val(const std::vector<Own>& vs, char ty, int d = 0);
  std::string call(const ChainFn& f, const std::vector<Own>& vs);
  std::string cond(const std::vector<Own>& vs);
  std::string stmt(int d, const std::set<std::string>& lock);

  py_random::Random r_;
  std::vector<ChainFn> fs_;
  // The state of the function being written.
  std::vector<Own> own_;
  std::string locals_;
  int cnt_ = 0;
};

std::string Generator::val(const std::vector<Own>& vs, char ty, int d) {
  Strings c;
  for (const Own& o : vs) {
    if (o.type == ty) {
      c.push_back(o.name);
    }
  }
  const double x = r_.random();
  if (x < .5 && !c.empty()) {
    return pick(c);
  }
  if (x < .7 || d > 1) {
    // A constant is drawn for each of the four types, whichever one is asked for.
    const std::string b = pick({"0", "1", "3", "7", "255", "g0", "g1", "z0"});
    const std::string s = pick({"-1", "2", "0"});
    const std::string w = pick({"0u", "1u", "0x0303u", "0x100u", "w0"});
    const std::string l = pick({"1UL", "0x01020304UL", "0x10000UL"});
    return ty == 'b' ? b : ty == 's' ? s : ty == 'w' ? w : l;
  }
  if (x < .8) {
    const Own o = vs.empty() ? Own{"g0", 'b'} : vs[r_.choice_index(vs.size())];
    if (r_.random() < .5 || o.type == 'b' || o.type == 's') {
      return "(" + type_name(ty) + ")" + o.name;
    }
    return "(" + type_name(ty) + ")(" + o.name + " >> 8)";
  }
  if (ty == 'b' && x < .87) {
    return "t[(uint8_t)" + val(vs, 'b', d + 1) + " & 15]";
  }
  const std::string u = ty == 's' ? "uint8_t" : type_name(ty);
  const std::string a = val(vs, ty, d + 1);
  const std::string op(1, pick_char("+-^&|"));
  const std::string b = val(vs, ty, d + 1);
  return "(" + type_name(ty) + ")((" + u + ")" + a + " " + op + " (" + u + ")" + b + ")";
}

std::string Generator::call(const ChainFn& f, const std::vector<Own>& vs) {
  std::string args;
  for (std::size_t k = 0; k < f.params.size(); ++k) {
    args += (k > 0 ? ", " : "") + val(vs, f.params[k]);
  }
  return f.name + "(" + args + ")";
}

std::string Generator::cond(const std::vector<Own>& vs) {
  const char t = pick_char("bbws");
  const std::string form = pick({"==", "!=", "<", ">="});
  const std::string a = val(vs, t);
  const std::string b = val(vs, t);
  return a + " " + form + " " + b;
}

std::string Generator::stmt(int d, const std::set<std::string>& lock) {
  const double x = r_.random();
  std::vector<Own> wr;
  for (const Own& o : own_) {
    if (!lock.contains(o.name)) {
      wr.push_back(o);
    }
  }
  if (x < .32 && !wr.empty()) {
    const Own o = wr[r_.choice_index(wr.size())];
    return o.name + " = " + val(own_, o.type) + ";\n";
  }
  if (x < .42 && !wr.empty()) {
    const std::string op = pick({"++", "--"});
    Strings names;
    for (const Own& o : wr) {
      if (o.type != 's') {
        names.push_back(o.name);
      }
    }
    if (names.empty()) {
      names.push_back("g0");
    }
    return op + pick(names) + ";\n";
  }
  if (x < .52) {
    const std::string form = pick({"g0 ^= ", "g1 += ", "t[$ & 15]++", "z0 = ", "*ptr += "});
    const std::string v = val(own_, 'b');
    if (form == "t[$ & 15]++") {
      return "t[" + v + " & 15]++;\n";
    }
    return form + v + ";\n";
  }
  if (x < .7 && !fs_.empty()) {
    const ChainFn f = fs_[r_.choice_index(fs_.size())];
    const std::string c = call(f, own_);
    Strings w;
    for (const Own& o : wr) {
      if (o.type == f.ret) {
        w.push_back(o.name);
      }
    }
    std::string s;
    if (!w.empty() && r_.random() < .7) {
      s = pick(w) + " = " + c + ";\n";
    } else {
      s = c + ";\n";
    }
    return s + (r_.random() < .3 ? s : "");
  }
  if (x < .82 && d < 2) {
    const std::string c = cond(own_);
    std::string then = stmt(d + 1, lock);
    then += stmt(d + 1, lock);
    std::string otherwise;
    if (r_.random() < .4) {
      otherwise = " else {\n" + stmt(d + 1, lock) + "}";
    }
    return "if (" + c + ") {\n" + then + "}" + otherwise + "\n";
  }
  if (d < 2 && cnt_ < 2) {
    ++cnt_;
    const std::string c = "c" + std::to_string(cnt_);
    Strings bs;
    for (const Own& o : own_) {
      if ((o.type == 'b' || o.type == 'w') && !lock.contains(o.name)) {
        bs.push_back(o.name);
      }
    }
    const std::string fixed = decimal(r_.randint(1, 6));
    const std::string masked = "(uint8_t)(" + val(own_, 'b') + " & 7) + 1";
    const std::string i0 = pick({fixed, masked});
    if (!bs.empty() && r_.random() < .5) {
      // A parameter or a local is its own counter.
      const std::string n = pick(bs);
      char t = 0;
      for (const Own& o : own_) {
        if (o.name == n) {
          t = o.type;
        }
      }
      if (t == 'b') {
        std::set<std::string> inner = lock;
        inner.insert(n);
        std::string body = stmt(d + 1, inner);
        body += stmt(d + 1, inner);
        return n + " = (" + n + " & 7) + 1;\ndo {\n" + body + n + "--;\n} while (" + n + ");\n";
      }
    }
    locals_ += "  uint8_t " + c + " = 0;\n";
    const std::string s1 = c + " = " + i0 + ";\ndo {\n";
    own_.push_back({c, 'b'});
    std::set<std::string> inner = lock;
    inner.insert(c);
    std::string body = stmt(d + 1, inner);
    body += stmt(d + 1, inner);
    return s1 + body + c + "--;\n} while (" + c + ");\n";
  }
  return "g1 ^= " + val(own_, 'b') + ";\n";
}

std::string Generator::program() {
  std::string o =
      "#include <stdint.h>\n#include <stdbool.h>\nuint8_t g0 = 1, g1 = 7, t[16];\n"
      "uint16_t w0 = 300;\nuint8_t *ptr = t;\n";
  o += pick({"", "[[c6502::zeropage]] "}) + "uint8_t z0 = 3;\n";
  const int nf = static_cast<int>(r_.randint(3, 7));
  for (int i = 0; i < nf; ++i) {
    const int np = std::stoi(pick({"1", "2", "3", "3", "4", "4", "5", "6"}));
    std::string ps;
    for (int k = 0; k < np; ++k) {
      ps += pick_char("bbbbwwls");
    }
    const char ret = pick_char("bbbwwvvc");
    std::vector<Own> vs;
    for (std::size_t k = 0; k < ps.size(); ++k) {
      vs.push_back({"p" + std::to_string(k), ps[k]});
    }
    locals_.clear();
    own_ = vs;
    const int nv = static_cast<int>(r_.randint(0, 2));
    for (int k = 0; k < nv; ++k) {
      const char t = pick_char("bbw");
      const std::string n = "v" + std::to_string(k);
      locals_ += "  " + type_name(t) + " " + n + " = " + val(vs, t) + ";\n";
      own_.push_back({n, t});
    }
    cnt_ = 0;
    const int n0 = static_cast<int>(r_.randint(1, 4));
    std::string body;
    for (int k = 0; k < n0; ++k) {
      body += stmt(0, {});
    }
    std::vector<ChainFn> same;
    for (const ChainFn& f : fs_) {
      if (f.ret == ret || (ret == 'w' && f.ret == 'b') || ret == 'v') {
        same.push_back(f);
      }
    }
    std::string tail;
    if (ret == 'v') {
      if (!same.empty() && r_.random() < .5) {
        tail = call(same[r_.choice_index(same.size())], own_) + ";\n";
      }
    } else if (!same.empty() && r_.random() < .5) {
      tail = "return " + call(same[r_.choice_index(same.size())], own_) + ";\n";
    } else if (ret == 'c') {
      tail = "return " + cond(own_) + ";\n";
    } else {
      tail = "return " + val(own_, ret) + ";\n";
    }
    std::string at;
    if (ret == 'b' || ret == 'v' || ret == 'c') {
      at = pick({"", "", "", "[[c6502::preserves_x]] ", "[[c6502::preserves_y]] "});
    }
    const std::string rt = ret == 'v' ? "void" : ret == 'c' ? "bool" : type_name(ret);
    const std::string is_static = pick({"static ", ""});
    std::string params;
    for (std::size_t k = 0; k < ps.size(); ++k) {
      params += (k > 0 ? ", " : "") + type_name(ps[k]) + " p" + std::to_string(k);
    }
    o += at + is_static + rt + " f" + std::to_string(i) + "(" + params + ") {\n" + locals_ + body +
         tail + "}\n";
    fs_.push_back({"f" + std::to_string(i), ret, ps});
  }
  o += "uint16_t acc = 1;\nvoid mix(uint16_t v) { acc = (uint16_t)(acc * 5u + v + (acc >> 9)); }\n"
       "int main(void) {\n";
  const int calls = static_cast<int>(r_.randint(3, 6));
  for (int k = 0; k < calls; ++k) {
    const ChainFn f = fs_[r_.choice_index(fs_.size())];
    const std::string c = call(f, {});
    const std::string s = "  " + (f.ret == 'v' ? c + ";\n" : "mix((uint16_t)" + c + ");\n");
    o += s + (r_.random() < .7 ? s : "");
    if (r_.random() < .5) {
      o += "  mix(g0); mix(g1); mix(z0); mix(w0);\n";
    }
  }
  return o +
         "  mix(g0); mix(g1); mix(z0);\n  for (uint8_t i = 0; i < 16; i++) mix(t[i]);\n"
         "  return acc & 0x7FFF;\n}\n";
}

}  // namespace chains

}  // namespace

GeneratedProgram make_program(asdl::Int seed) {
  if (seed % 5 == 4) {
    return {chains::Generator(seed).program(), std::nullopt};
  }
  return {values::Generator(seed).program(), std::nullopt};
}

}  // namespace c6502::fuzz::mixed
