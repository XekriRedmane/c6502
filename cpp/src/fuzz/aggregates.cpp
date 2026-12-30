#include "fuzz/aggregates.h"

#include <algorithm>
#include <cstddef>
#include <optional>
#include <regex>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "fuzz/aligned_automatic.h"
#include "fuzz/anonymous_members.h"
#include "fuzz/bit_precise_types.h"
#include "fuzz/compatible_structs.h"
#include "fuzz/initializer_braces.h"
#include "fuzz/struct_tags.h"
#include "py_random.h"

namespace c6502::fuzz::aggregates {

namespace {

using Int = asdl::Int;
using Strings = std::vector<std::string>;
using Fields = std::vector<std::pair<std::string, std::string>>;

// Each draw below is made in a statement of its own, since C++ leaves
// the order of a call's arguments and of an operator's operands
// unspecified, and a seed has to keep naming the same program.

// The checksum `h`, whose low 15 bits `main` returns, and the function
// that folds a word into it.
const char* const kMix =
    "uint16_t h;\nstatic void mix(uint16_t v) { h = (uint16_t)((h << 5 | h >> 11) ^ v) + 1; }\n";

const char* const kHeader =
    "#include <stdint.h>\n"
    "#include <stdbool.h>\n"
    "#include <stddef.h>\n"
    "union U { uint32_t l; uint16_t w[2]; uint8_t b[4]; int16_t s; float f; };\n"
    "union D { double d; uint32_t l[2]; uint8_t b[8]; };\n"
    "struct N { uint8_t a; uint16_t w; };\n"
    "struct S { uint8_t a; uint16_t w; uint8_t b[4]; struct N n; union U u; struct S *x; };\n"
    "struct T { uint8_t k; int8_t s; uint8_t v[2]; };\n"
    "struct M { uint8_t c[4]; uint16_t w; };\n";

// The fields of each aggregate that an expression reads or writes, with
// their types. A `%N` in a field stands for an index below N.
const Fields* fields_of(const std::string& t) {
  static const std::vector<std::pair<std::string, Fields>> kFields = {
      {"struct S",
       {{"a", "uint8_t"},
        {"w", "uint16_t"},
        {"b[%4]", "uint8_t"},
        {"n.a", "uint8_t"},
        {"n.w", "uint16_t"},
        {"u.l", "uint32_t"},
        {"u.w[%2]", "uint16_t"},
        {"u.b[%4]", "uint8_t"},
        {"u.s", "int16_t"},
        {"x->a", "uint8_t"},
        {"x->w", "uint16_t"},
        {"x->x->b[%4]", "uint8_t"}}},
      {"struct T", {{"k", "uint8_t"}, {"s", "int8_t"}, {"v[%2]", "uint8_t"}}},
      {"struct M", {{"c[%4]", "uint8_t"}, {"w", "uint16_t"}}},
      {"struct N", {{"a", "uint8_t"}, {"w", "uint16_t"}}},
      {"union U", {{"l", "uint32_t"}, {"w[%2]", "uint16_t"}, {"b[%4]", "uint8_t"}, {"s", "int16_t"}}},
      {"union D", {{"l[%2]", "uint32_t"}, {"b[%8]", "uint8_t"}}},
  };
  for (const auto& [name, fields] : kFields) {
    if (name == t) {
      return &fields;
    }
  }
  return nullptr;
}

bool is_unsigned(const std::string& t) {
  return t == "uint8_t" || t == "uint16_t" || t == "uint32_t";
}

// The unsigned type that a signed type's values are made in.
std::optional<std::string> unsigned_of(const std::string& t) {
  if (t == "int8_t") return "uint8_t";
  if (t == "int16_t") return "uint16_t";
  if (t == "int32_t") return "uint32_t";
  return std::nullopt;
}

bool is_pointer(const std::string& t) { return !t.empty() && t.back() == '*'; }

// The type a pointer type such as `struct S *` points to.
std::string pointee(const std::string& t) { return t.substr(0, t.size() - 2); }

std::string replace_all(std::string s, const std::string& from, const std::string& to) {
  for (std::size_t at = s.find(from); at != std::string::npos; at = s.find(from, at + to.size())) {
    s.replace(at, from.size(), to);
  }
  return s;
}

std::string join(const Strings& parts, const std::string& sep) {
  std::string out;
  for (std::size_t k = 0; k < parts.size(); ++k) {
    out += (k > 0 ? sep : "") + parts[k];
  }
  return out;
}

// Returns `s` without the characters of `chars` at its end.
std::string rstrip(std::string s, const std::string& chars) {
  while (!s.empty() && chars.find(s.back()) != std::string::npos) {
    s.pop_back();
  }
  return s;
}

struct Var {
  std::string name;
  std::string type;
};

struct Arr {
  std::string name;
  std::string type;
  int length = 0;
};

// A function the generated code may call. `table` marks the two
// functions of one signature that are also called through `ft`.
struct Fn {
  std::string name;
  std::string ret;
  Strings params;
  bool rec = false;
  bool table = false;
};

// The lengths of the scopes' lists, which `trim` cuts them back to.
struct Mark {
  std::size_t v = 0;
  std::size_t ptr = 0;
  std::size_t arr = 0;
  std::size_t pp = 0;
  std::size_t fl = 0;
};

class Generator {
 public:
  explicit Generator(Int seed)
      : r_(seed), with_align_(seed >= kAlignSeeds), align_r_(seed * 104723 + 7) {}

  std::string prog();

 private:
  std::string p(const Strings& from) { return r_.choice(from); }
  std::string p_int(const std::vector<Int>& from) { return decimal(r_.choice(from)); }
  bool c(double x) { return r_.random() < x; }
  std::string fresh(const std::string& k = "v") { return k + std::to_string(++n_); }
  int randint(int a, int b) { return static_cast<int>(r_.randint(a, b)); }

  std::string ty();
  std::string con(const std::string& t);
  std::string idx(int m);
  std::string fld(const std::string& base, std::string f);
  Strings lv(const std::string& t, bool w = false);
  std::string e(const std::string& t, int d = 0);
  std::string cond(int d = 0);
  std::string aval(const std::string& t, int d);
  std::string flt(int d = 0);
  std::string call(const Fn& f, int d = 1);
  std::string asg();
  template <class Body>
  std::string loopvar(Body body);
  Mark mark() const { return {v_.size(), ptr_.size(), arr_.size(), pp_.size(), fl_.size()}; }
  void trim(const Mark& k);
  std::string block(int d, int n = 0);
  std::string body(int d, int n = 0);
  std::string stmt(int d);
  std::string strings(int d);
  std::string volatile_pointer();
  std::string new_local();
  std::string fold(const std::string& x);
  std::string res(const Fn& f, const std::string& c);
  std::string rv();
  void globs();
  std::string func(int k, const std::optional<std::pair<std::string, Strings>>& sig = std::nullopt);
  std::string z() { return p({"", "", "[[c6502::zeropage]] ", ""}); }
  std::string aligned_part();

  py_random::Random r_;
  // Whether the program has the aligned objects of `kAlignSeeds`, and
  // the stream they draw from.
  bool with_align_;
  py_random::Random align_r_;
  int n_ = 0;
  std::vector<Fn> fns_;
  bool dead_ = false;

  std::vector<Var> v_;
  std::vector<Arr> arr_;
  std::vector<Var> ptr_;
  std::vector<Var> pp_;
  Strings fl_;
  std::set<std::string> lock_;
  std::set<std::string> reg_;
  bool nocall_ = false;
  int loop_ = 0;
  // The return type of the function being written, or empty in `main`.
  std::string ret_;
};

std::string Generator::ty() {
  return p({"uint8_t", "uint8_t", "uint8_t", "uint8_t", "uint8_t", "uint8_t", "uint16_t",
            "uint16_t", "uint16_t", "uint16_t", "uint32_t", "int8_t", "int8_t", "int16_t",
            "int32_t"});
}

std::string Generator::con(const std::string& t0) {
  const std::string t = unsigned_of(t0).value_or(t0);
  if (t == "uint8_t") {
    const Int any = r_.randrange(256);
    return p_int({0, 1, 2, 3, 4, 7, 15, 127, 128, 254, 255, any});
  }
  if (t == "uint16_t") {
    const Int any = r_.randrange(65536);
    return p_int({0, 1, 255, 256, 257, 0x7FFF, 0x8000, 0xFFFF, any}) + "u";
  }
  const Int any = r_.randrange(Int(1) << 32);
  return p_int({0, 1, 255, 65535, 65536, 0x80000000, 0xFFFFFFFF, any}) + "UL";
}

std::string Generator::idx(int m) {
  Strings bytes;
  for (const auto& v : v_) {
    if (v.type == "uint8_t") bytes.push_back(v.name);
  }
  if (c(.35) || bytes.empty()) {
    return decimal(r_.randrange(m));
  }
  const std::string x = p(bytes);
  const std::string mask = std::to_string(m - 1);
  return p({x + " & " + mask, "(" + x + " + 1) & " + mask, "(uint8_t)(" + x + " >> 1) & " + mask});
}

std::string Generator::fld(const std::string& base, std::string f) {
  for (std::size_t i = f.find('%'); i != std::string::npos; i = f.find('%')) {
    const std::string index = idx(f[i + 1] - '0');
    f = f.substr(0, i) + index + f.substr(i + 2);
  }
  return base + f;
}

Strings Generator::lv(const std::string& t, bool w) {
  const auto locked = [&](const std::string& n) { return w && lock_.contains(n); };
  Strings o;
  for (const auto& v : v_) {
    if (v.type == t && !locked(v.name)) o.push_back(v.name);
  }
  const Strings once = o;
  o.insert(o.end(), once.begin(), once.end());
  for (const auto& v : v_) {
    if (const Fields* fs = fields_of(v.type)) {
      for (const auto& [f, ft] : *fs) {
        if (ft == t && !locked(v.name)) o.push_back(fld(v.name + ".", f));
      }
    }
  }
  for (const auto& q : ptr_) {
    if (q.type == t) o.push_back("(*" + q.name + ")");
    if (const Fields* fs = fields_of(q.type)) {
      for (const auto& [f, ft] : *fs) {
        if (ft == t) o.push_back(fld(q.name + "->", f));
      }
    }
  }
  for (const auto& a : arr_) {
    if (a.type == t) {
      const std::string i = idx(a.length);
      o.push_back(a.name + "[" + i + "]");
    }
    Strings fs;
    if (const Fields* all = fields_of(a.type)) {
      for (const auto& [f, ft] : *all) {
        if (ft == t) fs.push_back(f);
      }
    }
    if (!fs.empty()) {
      const std::string i = idx(a.length);
      const std::string f = p(fs);
      const std::string member = fld(".", f);
      o.push_back(a.name + "[" + i + "]" + member);
    }
  }
  for (const auto& q : pp_) {
    if (q.type == t) o.push_back("(**" + q.name + ")");
    if (const Fields* fs = fields_of(q.type)) {
      for (const auto& [f, ft] : *fs) {
        if (ft == t) o.push_back(fld("(*" + q.name + ")->", f));
      }
    }
  }
  return o;
}

std::string Generator::e(const std::string& t, int d) {
  const double x = r_.random();
  if (const auto ut = unsigned_of(t)) {
    const Strings a = lv(t);
    if (!a.empty() && x < .6) return p(a);
    return "(" + t + ")" + e(*ut, d + 1);
  }
  const Strings a = lv(t);
  if (x < .15 || d > 3) return con(t);
  if ((x < .5 || d > 2) && !a.empty()) return p(a);
  if (x < .58) {
    const std::string from = ty();
    return "(" + t + ")" + e(from, d + 1);
  }
  if (x < .82) {
    const std::string l = e(t, d + 1);
    const std::string op = p({"+", "+", "-", "-", "^", "&", "|"});
    const std::string r = e(t, d + 1);
    return "(" + t + ")(" + l + " " + op + " " + r + ")";
  }
  if (x < .87) {
    const std::string l = e(t, d + 1);
    const std::string op = p({"<<", ">>"});
    const std::string n = decimal(r_.randrange(1, 8));
    return "(" + t + ")(" + l + " " + op + " " + n + ")";
  }
  if (x < .89) {
    const std::string m = t == "uint8_t" ? "uint16_t" : t;
    const std::string l = e(t, d + 1);
    const std::string k = rstrip(con(t), "uUL") + (t == "uint32_t" ? "UL" : "u");
    return "(" + t + ")((" + m + ")" + l + " * " + k + ")";
  }
  if (x < .905) {
    const std::string l = e(t, d + 1);
    const std::string op = p({"/", "%"});
    const std::string k = con(t);
    return "(" + t + ")(" + l + " " + op + " (" + k + " | 1))";
  }
  if (x < .94) {
    const std::string q = cond(d + 1);
    const std::string a1 = e(t, d + 1);
    const std::string a2 = e(t, d + 1);
    return "(" + t + ")(" + q + " ? " + a1 + " : " + a2 + ")";
  }
  if (!fns_.empty() && d < 3 && !nocall_) {
    const Fn f = r_.choice(fns_);
    if (f.ret == "uint8_t" || f.ret == "uint16_t" || f.ret == "uint32_t" || f.ret == "bool") {
      return "(" + t + ")" + call(f, d + 1);
    }
  }
  return "(" + t + ")~" + e(t, d + 1);
}

std::string Generator::cond(int d) {
  const double x = r_.random();
  const std::string t = ty();
  if (x < .12) return e(t, d + 1);
  if (x < .22) return "!" + e(t, d + 1);
  if (x < .3 && d < 2) {
    const std::string l = cond(d + 1);
    const std::string op = p({"&&", "||"});
    const std::string r = cond(d + 1);
    return "((" + l + ") " + op + " (" + r + "))";
  }
  if (x < .36 && fl_.size() > 1) {
    const std::string l = p(fl_);
    const std::string op = p({"==", "!="});
    const std::string r = p(fl_);
    return l + " " + op + " " + r;
  }
  if (x < .42 && ptr_.size() > 1) {
    const Var a = r_.choice(ptr_);
    const std::string op = p({"==", "!="});
    Strings same;
    for (const auto& q : ptr_) {
      if (q.type == a.type) same.push_back(q.name);
    }
    const std::string r = p(same);
    return a.name + " " + op + " " + r;
  }
  const std::string l = e(t, d + 1);
  const std::string op = p({"==", "!=", "<", ">=", ">", "<="});
  const std::string r = e(t, d + 1);
  return l + " " + op + " " + r;
}

std::string Generator::aval(const std::string& t, int d) {
  if (is_pointer(t)) {
    const std::string b = pointee(t);
    Strings o;
    for (const auto& q : ptr_) {
      if (q.type == b) o.push_back(q.name);
    }
    for (const auto& v : v_) {
      if (v.type == b && !lock_.contains(v.name) && !reg_.contains(v.name)) o.push_back("&" + v.name);
    }
    for (const auto& a : arr_) {
      if (a.type == b) {
        const std::string i = idx(a.length);
        o.push_back("&" + a.name + "[" + i + "]");
      }
    }
    if (b == "uint8_t") {
      o.push_back("&z0");
      o.push_back("&g0");
      for (const auto& q : ptr_) {
        if (q.type == "struct S") o.push_back("&" + fld(q.name + "->", "b[%4]"));
      }
    }
    return p(o);
  }
  if (fields_of(t) != nullptr) {
    Strings o;
    for (const auto& v : v_) {
      if (v.type == t) o.push_back(v.name);
    }
    for (const auto& q : ptr_) {
      if (q.type == t) o.push_back("*" + q.name);
    }
    for (const auto& a : arr_) {
      if (a.type == t) {
        const std::string i = idx(a.length);
        o.push_back(a.name + "[" + i + "]");
      }
    }
    std::vector<Fn> callees;
    if (!nocall_ && d < 3) {
      for (const auto& f : fns_) {
        if (f.ret == t) callees.push_back(f);
      }
    }
    if (!callees.empty() && (o.empty() || c(.4))) {
      const Fn f = r_.choice(callees);
      return call(f, d + 1);
    }
    if (t == "struct N") {
      const std::string a = e("uint8_t", d + 1);
      const std::string w = e("uint16_t", d + 1);
      o.push_back("(struct N){" + a + ", " + w + "}");
    }
    if (t == "union U") {
      const std::string l = e("uint32_t", d + 1);
      o.push_back("(union U){.l = " + l + "}");
      const std::string f = flt(d);
      o.push_back("(union U){.f = " + f + "}");
    }
    if (t == "struct T") {
      const std::string k = e("uint8_t", d + 1);
      const std::string v = e("uint8_t", d + 1);
      o.push_back("(struct T){" + k + ", .v = {" + v + "}}");
    }
    if (t == "struct M") {
      const std::string w = e("uint16_t", d + 1);
      const std::string c1 = e("uint8_t", d + 1);
      o.push_back("(struct M){.w = " + w + ", .c[1] = " + c1 + "}");
    }
    return p(o);
  }
  if (t == "float") return flt(d);
  return e(t, d);
}

std::string Generator::flt(int d) {
  Strings o = {"1.5f", "-0.25f", "3e7f", "gf"};
  for (const auto& v : v_) {
    if (v.type == "float") o.push_back(v.name);
  }
  std::vector<Fn> callees;
  if (!nocall_ && d < 3) {
    for (const auto& f : fns_) {
      if (f.ret == "float") callees.push_back(f);
    }
  }
  if (!callees.empty() && c(.4)) {
    const Fn f = r_.choice(callees);
    return call(f, d + 1);
  }
  return p(o);
}

std::string Generator::call(const Fn& f, int d) {
  Strings args;
  for (const auto& t : f.params) {
    args.push_back(aval(t, d));
  }
  std::string n = f.name;
  if (f.table && c(.4)) {
    n = "ft[" + idx(4) + "]";
  }
  return n + "(" + join(args, ", ") + ")";
}

std::string Generator::asg() {
  const std::string t = ty();
  const Strings a = lv(t, true);
  if (a.empty()) return ";";
  const std::string l = p(a);
  const double x = r_.random();
  if (x < .45) {
    const std::string r = e(t);
    return l + " = " + r + ";";
  }
  if (is_unsigned(t) && x < .8) {
    const std::string op = p({"+", "-", "^", "&", "|", "+", "-"});
    const std::string r = e(t);
    return l + " " + op + "= " + r + ";";
  }
  if (is_unsigned(t) && x < .9) {
    return p({l + "++;", l + "--;", "++" + l + ";", "--" + l + ";"});
  }
  if (is_unsigned(t)) {
    const std::string op = p({"<<", ">>"});
    const std::string n = decimal(r_.randrange(1, 8));
    return l + " " + op + "= " + n + ";";
  }
  const std::string ut = *unsigned_of(t);
  const std::string r = e(ut);
  return l + " = (" + t + ")((" + ut + ")" + l + " + " + r + ");";
}

template <class Body>
std::string Generator::loopvar(Body body) {
  const std::string n = p_int({1, 2, 3, 4, 5, 7, 8});
  const std::string i = fresh("i");
  const std::string t = p({"uint8_t", "uint8_t", "uint8_t", "uint16_t", "int8_t"});
  v_.push_back({i, t});
  lock_.insert(i);
  const std::string b = body();
  v_.pop_back();
  const Int f = r_.randrange(5);
  if (f == 0) {
    return "{ " + t + " " + i + " = " + n + "; do { " + b + " } while (--" + i + "); }";
  }
  if (f == 1 && t != "int8_t") {
    return "for (" + t + " " + i + " = " + n + "; " + i + "-- != 0; ) { " + b + " }";
  }
  if (f == 2) {
    return "{ " + t + " " + i + " = 0; while (" + i + " < " + n + ") { " +
           replace_all(b, "continue;", ";") + "; " + i + "++; } }";
  }
  const std::string op = p({"<", "!="});
  return "for (" + t + " " + i + " = 0; " + i + " " + op + " " + n + "; " + i + "++) { " + b + " }";
}

void Generator::trim(const Mark& k) {
  v_.resize(std::min(v_.size(), k.v));
  ptr_.resize(std::min(ptr_.size(), k.ptr));
  arr_.resize(std::min(arr_.size(), k.arr));
  pp_.resize(std::min(pp_.size(), k.pp));
  fl_.resize(std::min(fl_.size(), k.fl));
}

std::string Generator::block(int d, int n) {
  const Mark k = mark();
  const int count = n != 0 ? n : static_cast<int>(r_.choice(std::vector<Int>{1, 1, 2, 2, 3}));
  Strings parts;
  for (int i = 0; i < count; ++i) {
    parts.push_back(stmt(d + 1));
  }
  trim(k);
  return join(parts, " ");
}

// The body of a loop. A loop in a loop makes no calls, which keeps the
// programs' run time down.
std::string Generator::body(int d, int n) {
  const bool nc = nocall_;
  nocall_ = nc || loop_ > 0 || c(.4);
  ++loop_;
  std::string b = block(d, n);
  if (c(.25)) {
    const std::string q = cond();
    const std::string w = p({"break;", "continue;"});
    b += " if (" + q + ") " + w;
  }
  --loop_;
  nocall_ = nc;
  return b;
}

// A loop over a string or the bytes of `by`.
std::string Generator::strings(int) {
  const std::string q = fresh("q");
  const std::string w = fresh("w");
  const std::string n = fresh("n");
  const Int k = r_.randrange(9);
  const std::string a = p({"buf", "sb"});
  const std::string b = p({"buf", "sb", "msg"});
  if (k == 0 || (k == 1 && a == b)) {
    const std::string f = fold(n);
    return "{ uint8_t " + n + " = 0; const char *" + q + " = " + b + "; while (*" + q + "++) " + n +
           "++; " + f + " }";
  }
  if (k == 1) {
    return "{ char *" + q + " = " + a + "; const char *" + w + " = " + b + "; while ((*" + q +
           "++ = *" + w + "++)); }";
  }
  if (k == 2) {
    return "for (char *" + q + " = " + a + "; *" + q + "; " + q + "++) if (*" + q + " >= 'a' && *" +
           q + " <= 'z') *" + q + " -= 32;";
  }
  if (k == 3) {
    std::string s =
        "{ uint8_t N = 0; while (A[N]) N++; char *Q = A, *W = A + N; while (Q < W) { char c = "
        "*--W; *W = *Q; *Q++ = c; } }";
    const std::vector<std::pair<std::string, std::string>> subs = {
        {"N", n}, {"Q", q}, {"W", w}, {"A", a}};
    for (const auto& [from, to] : subs) {
      s = replace_all(s, from, to);
    }
    return s;
  }
  if (k == 4) {
    const std::string f = fold("(uint8_t)(*Q - *W)");
    std::string s = "{ const char *Q = A, *W = B; while (*Q && *Q == *W) { Q++; W++; } R }";
    const std::vector<std::pair<std::string, std::string>> subs = {
        {"R", f}, {"Q", q}, {"W", w}, {"A", a}, {"B", b}};
    for (const auto& [from, to] : subs) {
      s = replace_all(s, from, to);
    }
    return s;
  }
  if (k == 5) {
    const std::string m = p_int({1, 5, 8, 16});
    const std::string at = p_int({0, 1, 3, 16});
    const std::string op = p({"+", "^", "|"});
    const std::string x = con("uint8_t");
    return "{ uint8_t *" + q + " = by + " + at + "; uint8_t " + n + " = " + m + "; const uint8_t *" +
           w + " = by; do { *" + q + "++ = *" + w + "++ " + op + " " + x + "; } while (--" + n +
           "); }";
  }
  if (k == 6) {
    return "{ uint16_t " + n + " = 5381; for (const char *" + q + " = " + b + "; *" + q + "; ) " + n +
           " = " + n + " * 33u ^ (uint8_t)*" + q + "++; g1 += " + n + "; }";
  }
  if (k == 7) {
    const std::string x = e("uint16_t");
    return "{ uint16_t " + n + " = " + x + "; char *" + q + " = sb + 11; *" + q + " = 0; do { *--" +
           q + " = '0' + " + n + " % 10; } while (" + n + " /= 10); g0 += *" + q + "; }";
  }
  const std::string x = e("uint8_t");
  return "{ uint8_t " + n + " = " + x + "; for (uint8_t *" + q + " = by; " + q + " < by + 32; " + q +
         " += 2) " + q + "[1] = *" + q + " ^ " + n + "; }";
}

// Compound assignments and reads through a pointer to a volatile byte,
// word, or long.
std::string Generator::volatile_pointer() {
  const std::string q = fresh("vp");
  const std::string t = p({"uint8_t", "uint8_t", "uint16_t", "uint32_t"});
  const Strings targets = t == "uint8_t"    ? Strings{"vb", "&vb[1]"}
                          : t == "uint16_t" ? Strings{"&vw"}
                                            : Strings{"&vl"};
  Strings l = {"*" + q};
  if (t == "uint8_t") {
    l.push_back(q + "[" + idx(2) + "]");
  }
  std::string o;
  const int count = randint(1, 4);
  for (int k = 0; k < count; ++k) {
    Strings ops;
    std::string s = p(l);
    std::string x = e(t);
    ops.push_back(s + " += " + x + "; ");
    s = p(l);
    x = e(t);
    ops.push_back(s + " ^= " + x + "; ");
    ops.push_back("(" + p(l) + ")++; ");
    ops.push_back("--" + p(l) + "; ");
    s = p(l);
    x = e(t);
    ops.push_back(s + " = " + x + "; ");
    ops.push_back("g0 += (uint8_t)" + p(l) + "; ");
    s = p(l);
    const std::string s2 = p(l);
    const std::string s3 = p(l);
    ops.push_back(s + " = (" + t + ")(" + s2 + " - " + s3 + "); ");
    s = p(l);
    x = decimal(r_.randint(1, 7));
    ops.push_back(s + " >>= " + x + "; ");
    ops.push_back("if (" + p(l) + " & 1) g1++; ");
    o += p(ops);
  }
  const std::string target = p(targets);
  return "{ volatile " + t + " *" + q + " = " + target + "; " + o + " }";
}

// A declaration of a new local of a scalar, aggregate, or pointer type.
std::string Generator::new_local() {
  Strings types = {"union U",    "union U",   "struct N",   "struct T", "struct M",
                   "struct S *", "uint8_t *", "uint16_t *", "union D",  "float"};
  const std::string any = ty();
  types.insert(types.end(), 5, any);
  const std::string t = p(types);
  const std::string n = fresh();
  std::string o;
  if (t == "union D") {
    o = "union D " + n + " = {.d = " + p({"1.5", "-2.25e10", "gd", "0.1"}) + "};";
  } else if (t == "float") {
    o = "float " + n + " = " + flt() + ";";
    fl_.push_back(n);
  } else if (is_pointer(t)) {
    o = t + n + " = " + aval(t, 1) + ";";
    ptr_.push_back({n, pointee(t)});
    return o;
  } else {
    std::string q;
    if (c(.08) && is_unsigned(t)) {
      q = "static ";
    } else if (c(.06) && is_unsigned(t)) {
      q = "volatile ";
    }
    if (q == "volatile ") {
      reg_.insert(n);
    }
    const std::string x = q == "static " ? con(t) : aval(t, 1);
    o = q + t + " " + n + " = " + x + ";";
  }
  v_.push_back({n, t});
  return o;
}

std::string Generator::stmt(int d) {
  const double x = r_.random();
  if (d > 3 || x < .22) return asg();
  if (x < .28) {
    const std::string q = cond();
    const std::string then = block(d);
    std::string out = "if (" + q + ") { " + then + " }";
    if (c(.4)) {
      out += " else { " + block(d) + " }";
    }
    return out;
  }
  if (x < .33) return loopvar([&] { return body(d); });
  if (x < .42) {
    // A loop over an array of structs by pointer.
    std::vector<Arr> structs;
    for (const auto& a : arr_) {
      if (a.type == "struct S" || a.type == "struct T" || a.type == "struct M") structs.push_back(a);
    }
    const Arr pick = r_.choice(structs);
    const std::string& t = pick.type;
    const std::string& a = pick.name;
    const std::string m = std::to_string(pick.length);
    const std::string q = fresh("p");
    const std::string end = fresh("e");
    const Mark k = mark();
    ptr_.insert(ptr_.end(), 3, Var{q, t});
    const int n = randint(1, 3);
    const std::string b = body(d, n);
    trim(k);
    const Int f = r_.randrange(4);
    if (f == 0) {
      const std::string op = p({"<", "!="});
      return "for (" + t + " *" + q + " = " + a + "; " + q + " " + op + " " + a + " + " + m + "; " + q +
             "++) { " + b + " }";
    }
    if (f == 1) {
      return "{ " + t + " *" + q + " = " + a + " + " + m + "; while (" + q + " != " + a + ") { " + q +
             "--; " + b + " } }";
    }
    if (f == 2) {
      return "{ " + t + " *" + q + " = " + a + ", *" + end + " = &" + a + "[" + m + "]; do { " + b +
             " } while (++" + q + " != " + end + "); }";
    }
    const std::string i = fresh("i");
    return "{ " + t + " *" + q + " = " + a + "; for (uint8_t " + i + " = " + m + "; " + i + "; " + i +
           "--, " + q + "++) { " + b + " } }";
  }
  if (x < .50) return strings(d);
  if (x < .56) {
    // Writes through a pointer to a pointer to a byte.
    const std::string cur = fresh("c");
    const std::string pp = fresh("pp");
    const std::string m = std::to_string(randint(1, 8));
    const std::string o = std::to_string(randint(0, 8));
    const std::string i = fresh("i");
    const Mark k = mark();
    pp_.push_back({pp, "uint8_t"});
    const std::string b = replace_all(body(d, 1), "continue;", ";");
    trim(k);
    const std::string op = p({"", "+", "^", "|"});
    const std::string x1 = e("uint8_t");
    const std::string z1 = "*(*" + pp + ")++ " + op + "= " + x1 + ";";
    const std::string x2 = e("uint8_t");
    const std::string z = p({z1, "*++*" + pp + " = " + x2 + ";", "g0 ^= *(*" + pp + ")++;",
                             "(*" + pp + ")[1] = **" + pp + "; *" + pp + " += 1;"});
    return "{ uint8_t *" + cur + " = by + " + o + "; uint8_t **" + pp + " = &" + cur + "; uint8_t " +
           i + " = " + m + "; do { " + z + " " + b + " } while (--" + i + "); g1 += (uint16_t)(" +
           cur + " - by); }";
  }
  if (x < .60) {
    // A walk of the array of pointers to structs.
    const std::string pp = fresh("pp");
    const Mark k = mark();
    pp_.insert(pp_.end(), 3, Var{pp, "struct S"});
    const std::string b = body(d);
    trim(k);
    if (c(.5)) {
      return "for (struct S **" + pp + " = ps; " + pp + " < ps + 3; " + pp + "++) { " + b + " }";
    }
    const std::string i = idx(2);
    return "{ struct S **" + pp + " = &ps[" + i + "]; struct S *t = *" + pp + "; *" + pp +
           " = ps[0]; ps[0] = t; do { " + b + " } while (0); }";
  }
  if (x < .68) return volatile_pointer();
  if (x < .74 && !fns_.empty() && !nocall_) {
    const Fn f = r_.choice(fns_);
    const std::string call_text = call(f);
    return res(f, call_text);
  }
  if (x < .80) return new_local();
  if (x < .85) {
    // A copy of a whole struct or union.
    const std::string t = p({"struct S", "struct N", "struct T", "struct M", "union U"});
    Strings a;
    for (const auto& v : v_) {
      if (v.type == t && !lock_.contains(v.name)) a.push_back(v.name);
    }
    for (const auto& q : ptr_) {
      if (q.type == t) a.push_back("*" + q.name);
    }
    for (const auto& arr : arr_) {
      if (arr.type == t) a.push_back(arr.name + "[" + idx(arr.length) + "]");
    }
    if (a.empty()) return asg();
    const std::string l = p(a);
    const std::string v = t == "struct S" ? p(a) : aval(t, 1);
    return l + " = " + v + ";";
  }
  if (x < .90) {
    // A choice of pointer, or a row of `m2` reached through a pointer.
    Strings types;
    for (const auto& q : ptr_) {
      types.push_back(q.type);
    }
    const std::string t = p(types);
    Strings same;
    for (const auto& q : ptr_) {
      if (q.type == t) same.push_back(q.name);
    }
    if (same.size() > 1 && fields_of(t) != nullptr) {
      Strings fs;
      for (const auto& [f, ft] : *fields_of(t)) {
        if (is_unsigned(ft)) fs.push_back(f);
      }
      const std::string f = p(fs);
      const std::string q = cond();
      const std::string a = p(same);
      const std::string b = p(same);
      const std::string lhs = fld("(" + q + " ? " + a + " : " + b + ")->", f);
      const std::string op = p({"+", "^", "-"});
      const std::string v = e("uint8_t");
      return lhs + " " + op + "= " + v + ";";
    }
    const std::string i = idx(4);
    const std::string j = idx(4);
    const std::string x0 = e("uint8_t");
    const std::string x1 = e("uint8_t");
    const std::string x2 = e("uint8_t");
    return p({"{ uint8_t (*row)[4] = &m2[" + i + "]; (*row)[" + j + "] += " + x0 + "; }",
              "for (uint8_t (*row)[4] = m2; row < m2 + 4; row++) for (uint8_t j = 0; j < 4; j++) "
              "(*row)[j] ^= (uint8_t)(j + " +
                  x1 + ");",
              "m2[" + i + "][" + j + "] = " + x2 + ";"});
  }
  if (x < .95) {
    const std::string t = p({"uint8_t", "uint8_t", "uint16_t"});
    const std::string v = e(t);
    const std::string m = p_int({3, 7, 15});
    std::string o = "switch ((" + t + ")(" + v + " & " + m + ")) { ";
    const int cases = randint(2, 6);
    for (int k = 0; k < cases; ++k) {
      const std::string b = block(d, 1);
      const std::string end = p({"break;", "break;", "[[fallthrough]];"});
      o += "case " + std::to_string(k) + ": { " + b + " } " + end + " ";
    }
    return o + "default: { " + block(d, 1) + " } }";
  }
  if (x < .97 && !ret_.empty() && ret_ != "void" && d > 0) {
    const std::string q = cond();
    return "if (" + q + ") return " + rv() + ";";
  }
  const std::string q = cond();
  Strings a = lv("uint8_t", true);
  if (a.empty()) a = {"g0"};
  const std::string l = p(a);
  return "if (" + q + ") " + l + " = " + e("uint8_t") + ";";
}

std::string Generator::fold(const std::string& x) {
  return p({"g0 += " + x + ";", "g0 = (uint8_t)(g0 * 3u + " + x + ");", "g1 ^= " + x + ";",
            "if (" + x + ") g0++;"});
}

std::string Generator::res(const Fn& f, const std::string& c) {
  const std::string& t = f.ret;
  if (t == "void") return c + ";";
  if (const Fields* fs = fields_of(t)) {
    Strings names;
    for (const auto& [a, u] : *fs) {
      if (is_unsigned(u)) names.push_back(a);
    }
    std::string b = p(names);
    b = replace_all(b, "[%4]", "[1]");
    b = replace_all(b, "[%2]", "[0]");
    b = replace_all(b, "[%8]", "[3]");
    return "g1 += " + c + "." + b + ";";
  }
  if (t == "float") return "gf = " + c + ";";
  if (is_pointer(t)) return "*" + c + " += 3;";
  return fold("(uint8_t)" + c);
}

std::string Generator::rv() {
  if (ret_ == "bool") return cond();
  if (ret_ != "uint8_t *") return aval(ret_, 1);
  const std::string a = idx(16);
  const std::string b = idx(4);
  return p({"&by[" + a + "]", "&nod[" + b + "].a"});
}

void Generator::globs() {
  v_ = {{"g0", "uint8_t"},  {"g1", "uint16_t"}, {"z0", "uint8_t"},
        {"z1", "uint16_t"}, {"gu", "union U"},  {"gl", "uint32_t"}};
  arr_ = {{"nod", "struct S", 4},
          {"tt", "struct T", 4},
          {"by", "uint8_t", 16},
          {"wt", "uint16_t", 4},
          {"mm", "struct M", 2}};
  ptr_ = {{"gp", "struct S"}, {"zp", "uint8_t"}};
  pp_.clear();
  fl_ = {"gf"};
  lock_.clear();
  reg_.clear();
  nocall_ = false;
  loop_ = 0;
  ret_.clear();
}

std::string Generator::func(int k, const std::optional<std::pair<std::string, Strings>>& sig) {
  std::string ret;
  Strings ps;
  if (sig) {
    ret = sig->first;
    ps = sig->second;
  } else {
    ret = p({"uint8_t", "uint8_t", "uint8_t", "uint8_t", "uint8_t", "uint16_t", "uint16_t",
             "uint16_t", "uint32_t", "bool", "void", "void", "union U", "struct N", "struct T",
             "struct M", "float", "uint8_t *"});
    const auto count = r_.choice(std::vector<Int>{1, 1, 2, 2, 3, 3, 4, 5});
    for (Int i = 0; i < count; ++i) {
      ps.push_back(p({"uint8_t",   "uint8_t",    "uint8_t",    "uint8_t",   "uint8_t",
                      "uint8_t",   "uint16_t",   "uint16_t",   "uint16_t",  "uint16_t",
                      "uint32_t",  "int8_t",     "int16_t",    "struct S *", "struct S *",
                      "uint8_t *", "uint8_t *",  "uint16_t *", "union U",   "union U *",
                      "struct N",  "struct T",   "struct M",   "struct M",  "float"}));
    }
  }
  const bool rec = !sig && c(.12);
  if (rec) ps[0] = "uint8_t";
  globs();
  ret_ = ret;
  Strings params;
  for (std::size_t i = 0; i < ps.size(); ++i) {
    const std::string& t = ps[i];
    const std::string n = "a" + std::to_string(i);
    params.push_back(t + " " + n);
    if (is_pointer(t)) {
      ptr_.insert(ptr_.end(), 2, Var{n, pointee(t)});
    } else {
      v_.insert(v_.end(), fields_of(t) != nullptr ? 1 : 3, Var{n, t});
      if (t == "float") fl_.push_back(n);
    }
  }
  if (rec) lock_.insert("a0");
  nocall_ = c(.35);
  Strings o;
  // A pointer to the bytes of a parameter, which may stay in `zp` until
  // the function returns.
  for (std::size_t i = 0; i < ps.size(); ++i) {
    const std::string& t = ps[i];
    if (c(.18) && !is_pointer(t) && t != "uint8_t" && t != "float") {
      const std::string q = fresh("ap");
      const std::string plus = t != "int8_t" ? p({"", "", " + 1"}) : "";
      o.push_back("uint8_t *" + q + " = (uint8_t *)&a" + std::to_string(i) + plus + ";");
      ptr_.insert(ptr_.end(), 2, Var{q, "uint8_t"});
      if (c(.4)) {
        o.push_back("zp = " + q + ";");
        dead_ = true;
      }
    }
  }
  const int count = randint(1, 4);
  for (int i = 0; i < count; ++i) {
    o.push_back(stmt(0));
  }
  const std::string name = "f" + std::to_string(k);
  if (rec) {
    const Fn f{name, ret, ps, true, false};
    const bool nc = nocall_;
    nocall_ = true;
    std::size_t scalars = 0;
    std::size_t pointers = 0;
    for (const auto& t : ps) {
      if (is_pointer(t)) {
        ++pointers;
      } else {
        scalars += fields_of(t) != nullptr ? 1 : 3;
      }
    }
    trim({6 + scalars, 2 + 2 * pointers, 5, 0, 1});
    Strings args;
    for (const auto& t : ps) {
      args.push_back(aval(t, 3));
    }
    args[0] = "(uint8_t)(a0 - 1)";
    const auto at = static_cast<std::size_t>(r_.randrange(static_cast<Int>(o.size() + 1)));
    const std::string s = "if (a0) { " + res(f, name + "(" + join(args, ", ") + ")") + " }";
    o.insert(o.begin() + static_cast<std::ptrdiff_t>(at), s);
    nocall_ = nc;
    o.insert(o.begin(), "a0 &= 3;");
  }
  if (ret != "void") {
    o.push_back("return " + rv() + ";");
  }
  if (dead_) {
    dead_ = false;
    static const std::regex kReturn(R"(\breturn ([^;]*);)");
    for (auto& y : o) {
      y = std::regex_replace(y, kReturn, "{ " + ret + " rr = $1; zp = by; return rr; }");
    }
    if (ret == "void") o.push_back("zp = by;");
  }
  std::string at;
  if (c(.4) && !rec && (ret == "uint8_t" || ret == "bool" || ret == "void")) {
    at = p({"[[c6502::preserves_x]] ", "[[c6502::preserves_y]] ",
            "[[c6502::preserves_x, c6502::preserves_y]] "});
  }
  fns_.push_back({name, ret, ps, rec, sig.has_value()});
  const std::string st = !at.empty() || c(.6) ? "" : "static ";
  return at + st + ret + " " + name + "(" + join(params, ", ") + ") {\n  " + join(o, "\n  ") + "\n}\n";
}

// Removes `static ` and a `[[c6502::preserves_...]]` from the start of
// each line of `b`, the two functions of the table, since the
// declaration before the table declares them with neither.
std::string strip_table_functions(const std::string& b) {
  std::string out;
  std::size_t start = 0;
  while (start < b.size()) {
    std::size_t end = b.find('\n', start);
    end = end == std::string::npos ? b.size() : end + 1;
    std::string line = b.substr(start, end - start);
    if (line.starts_with("static ")) line.erase(0, 7);
    static const std::string kPres = "[[c6502::pres";
    if (line.starts_with(kPres)) {
      const std::size_t close = line.find("]] ", kPres.size());
      if (close != std::string::npos) line.erase(0, close + 3);
    }
    out += line;
    start = end;
  }
  return out;
}

// The aligned type, its objects, `touch_aligned`, which writes them,
// and `sum_aligned`, which folds them into the checksum. An object of
// `struct A` has no specifier or one stricter than the type's alignment,
// which is its members' strictest, since a weaker one is an error.
std::string Generator::aligned_part() {
  const auto pick = [this](const std::vector<Int>& from) { return align_r_.choice(from); };
  const auto value = [this](Int bound) { return decimal(align_r_.randrange(bound)); };
  const Int k1 = pick({0, 1, 2, 4, 8});
  const Int k2 = pick({1, 2, 4, 16});
  const Int type_align = std::max<Int>({k1, k2, 1});
  const Int g3 = pick({0, 0, type_align * 2});
  const Int g1 = pick({2, 4, 8, 64, 256});
  const Int g2 = pick({1, 2, 32});
  const Int g4 = pick({1, 16, 256});
  std::string o = "struct A { uint8_t a; alignas(" + decimal(k1) + ") uint16_t w; uint8_t b[3]; alignas(" +
                  decimal(k2) + ") uint8_t c; };\n";
  const std::string a_spec = g3 == 0 ? "" : "alignas(" + decimal(g3) + ") ";
  const std::string v1 = value(256);
  const std::string v2 = value(65536);
  const std::string v3 = value(256);
  o += a_spec + "struct A aa[2] = {{" + v1 + ", " + v2 + ", {3, 4}, " + v3 + "}, {.w = 600, .c = 7}};\n";
  const std::string v4 = value(256);
  const std::string v5 = value(256);
  o += a_spec + "struct A ab = {" + v4 + ", 10, {11}, " + v5 + "};\n";
  Strings bytes;
  for (int k = 0; k < 8; ++k) bytes.push_back(value(256));
  o += "alignas(" + decimal(g1) + ") uint8_t ga[8] = {" + join(bytes, ", ") + "};\n";
  const std::string v6 = value(65536);
  o += "alignas(" + decimal(g2) + ") static uint16_t gw = " + v6 + ";\n";
  bytes.clear();
  for (int k = 0; k < 8; ++k) bytes.push_back(value(256));
  o += "alignas(" + decimal(g4) + ") static const uint8_t at[8] = {" + join(bytes, ", ") + "};\n";
  o += "static void touch_aligned(uint8_t k) {\n"
       "  struct A *p = &aa[k & 1];\n"
       "  p->a += ga[k & 7]; p->w ^= gw; p->b[k % 3] = at[(k + 1) & 7]; p->c -= k;\n"
       "  ga[(k + 3) & 7] = (uint8_t)(p->w >> 8);\n"
       "  gw += p->c;\n"
       "  aa[1 - (k & 1)] = *p;\n}\n";
  o += "static void sum_aligned(void) {\n"
       "  for (uint8_t k = 0; k < 2; k++) { mix(aa[k].a); mix(aa[k].w); mix(aa[k].b[0]); "
       "mix(aa[k].b[2]); mix(aa[k].c); }\n"
       "  for (uint8_t k = 0; k < 8; k++) mix(ga[k]);\n"
       "  const uint8_t *q = (const uint8_t *)&ab;\n"
       "  for (uint8_t k = 0; k < sizeof ab; k++) mix(q[k]);\n"
       "  mix(gw); mix(sizeof(struct A)); mix(offsetof(struct A, c)); mix(alignof(struct A));\n"
       "  mix((uint16_t)((uintptr_t)aa & (alignof(struct A) - 1)));\n"
       "  mix((uint16_t)((uintptr_t)ga & " +
       decimal(g1 - 1) + ")); mix((uint16_t)((uintptr_t)&gw & " + decimal(g2 - 1) +
       ")); mix((uint16_t)((uintptr_t)at & " + decimal(g4 - 1) + "));\n}\n";
  return o;
}

std::string Generator::prog() {
  std::string o = kHeader;
  {
    const std::string a = z();
    const std::string b = z();
    const std::string c3 = z();
    o += a + "uint8_t g0 = 3;\n" + b +
         "uint16_t g1 = 700;\n[[c6502::zeropage]] uint8_t z0 = 9;\n[[c6502::zeropage]] uint16_t z1 "
         "= 0x1234;\n" +
         c3 + "uint32_t gl = 0x89ABCDEFUL;\n";
  }
  {
    const std::string a = z();
    const std::string b = z();
    o += a + "union U gu = {.l = 77};\n" + b + "float gf = 2.5f;\ndouble gd = -7.75;\n";
  }
  o += "extern struct S nod[4];\nstruct S nod[4] = {{1, 2, {3, 4, 5, 6}, {7, 8}, {.l = 9}, &nod[1]}, "
       "{11, 300, {1}, {2, 600}, {.b = {1, 2, 3, 4}}, &nod[2]}, {.x = &nod[3]}, {.a = 255, .x = "
       "&nod[0]}};\n";
  {
    const std::string a = z();
    const std::string b = z();
    o += a + "struct S *gp = &nod[2];\nstruct S *ps[3] = {&nod[2], &nod[0], &nod[1]};\n" + b +
         "struct T tt[4] = {{1, -1, {2, 3}}, {4, 5}, {.s = -128}};\nstruct M mm[2] = {{{1, 2, 3, 4}, "
         "5}, {{9}, 1000}};\n";
  }
  o += "uint8_t by[40] = {1, 2, 3, 250, 128};\n" + z() +
       "uint16_t wt[4] = {1, 256, 0xFFFF, 0x80};\nuint8_t m2[4][4];\n[[c6502::zeropage]] uint8_t *zp "
       "= by;\n";
  {
    const std::string a = z();
    const std::string b = z();
    const std::string c3 = z();
    o += "char buf[16] = \"Hello, wor\";\nchar sb[16] = \"help\";\nconst char msg[] = \"some text "
         "z\";\n" +
         a + "volatile uint8_t vb[3] = {1, 2, 3};\n" + b + "volatile uint16_t vw = 9;\n" + c3 +
         "volatile uint32_t vl = 0x10000UL;\n";
  }
  int n = 0;
  if (c(.3)) {
    const std::string sret = p({"uint8_t", "uint16_t", "void"});
    const int count = randint(1, 3);
    Strings sps;
    for (int i = 0; i < count; ++i) {
      sps.push_back(p({"uint8_t", "uint16_t", "struct S *", "uint8_t *", "struct N"}));
    }
    const std::pair<std::string, Strings> sig{sret, sps};
    std::string b = func(0, sig);
    b += func(1, sig);
    // The two don't call through the table, which could recurse.
    static const std::regex kTable(R"(ft\[[^\]]*\]\()");
    b = strip_table_functions(std::regex_replace(b, kTable, "f0("));
    const std::string list = join(sps, ", ");
    o += sret + " f0(" + list + "), f1(" + list + ");\n" + sret + " (*const ft[4])(" + list +
         ") = {f0, f1, f1, f0};\n" + b;
    n = 2;
  }
  const int count = randint(1, 4);
  for (int k = n; k < n + count; ++k) {
    o += func(k);
  }
  globs();
  v_.push_back({"i", "uint8_t"});
  lock_ = {"i"};
  // The checksum is split into small functions, so that each frame of
  // the unoptimized build stays within the 253 bytes it can address.
  o += kMix;
  o += "static void sum_scalars(void) {\n"
       "  mix(z0); mix(z1); mix((uint16_t)gl); mix((uint16_t)(gl >> 16)); mix(gu.w[0]); "
       "mix(gu.w[1]); mix(vw); mix((uint16_t)vl); mix((uint16_t)(vl >> 16));\n}\n"
       "static void sum_node(uint8_t k) {\n"
       "  mix(nod[k].a); mix(nod[k].w); mix(nod[k].b[k]); mix(nod[k].b[0]); mix(nod[k].n.a); "
       "mix(nod[k].n.w); mix(nod[k].u.w[0]); mix(nod[k].u.w[1]); mix((uint16_t)(nod[k].x - nod));\n}\n"
       "static void sum_tables(uint8_t k) {\n"
       "  mix(tt[k].k); mix((uint8_t)tt[k].s); mix(tt[k].v[1]); mix(wt[k]); mix(m2[k][k]); "
       "mix(m2[k][1]); mix(mm[k & 1].w); mix(mm[k & 1].c[k]); mix(vb[k & 1]);\n}\n"
       "static void sum_rest(void) {\n"
       "  for (uint8_t k = 0; k < 4; k++) { sum_node(k); sum_tables(k); }\n"
       "  for (uint8_t k = 0; k < 40; k++) mix(by[k]);\n"
       "  for (uint8_t k = 0; k < 16; k++) { mix((uint8_t)buf[k]); mix((uint8_t)sb[k]); }\n"
       "  mix((uint16_t)(zp == by)); mix((uint16_t)(gp - nod));\n"
       "  union U t; t.f = gf; mix(t.w[0]); mix(t.w[1]);\n}\n";
  if (with_align_) {
    o += aligned_part();
  }
  o += "int main(void) {\n";
  Strings ks;
  for (int round = 0; round < 2; ++round) {
    for (std::size_t k = 0; k < fns_.size(); ++k) {
      const Fn f = fns_[k];
      const std::string c1 = call(f, 2);
      ks.push_back("  " + res(f, c1) + " mix(g0); mix(g1);");
    }
  }
  if (c(.5)) {
    o += "  for (uint8_t i = 0; i < 3; i++) {\n" + join(ks, "\n") + "\n  }\n";
  } else {
    o += "  uint8_t i = 1;\n" + join(ks, "\n") + "\n";
  }
  if (with_align_) {
    o += "  for (uint8_t k = 0; k < 5; k++) touch_aligned(k);\n  sum_aligned();\n";
  }
  o += "  sum_scalars(); sum_rest();\n  return h & 0x7FFF;\n}\n";
  return o;
}

}  // namespace

GeneratedProgram make_program(asdl::Int seed) {
  if (seed >= kUpdateSeeds) {
    return {initializer_braces::program(seed, initializer_braces::Overrides::kAny), 0};
  }
  if (seed >= kCompatibleSeeds) {
    return {compatible_structs::program(seed), 0};
  }
  if (seed >= kEveryTagSeeds) {
    return {struct_tags::program(seed, struct_tags::Places::kAllForms), std::nullopt};
  }
  if (seed >= kBraceSeeds) {
    return {initializer_braces::program(seed, initializer_braces::Overrides::kBraced), 0};
  }
  if (seed >= kAnonymousSeeds) {
    return {anonymous_members::program(seed), 0};
  }
  if (seed >= kTagSeeds) {
    return {struct_tags::program(seed, seed >= kNestedTagSeeds ? struct_tags::Places::kMembers
                                                               : struct_tags::Places::kNoMore),
            std::nullopt};
  }
  if (seed >= kAutoAlignSeeds) {
    const AlignedAutomatic automatic = aligned_automatic(seed);
    return {std::string(kHeader) + kMix + automatic.functions + "int main(void) {\n" +
                automatic.calls + "  return h & 0x7FFF;\n}\n",
            std::nullopt};
  }
  return {Generator(seed).prog(), std::nullopt};
}

}  // namespace c6502::fuzz::aggregates
