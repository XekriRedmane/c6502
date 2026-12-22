// The `loops` programs over words, signed values, pointers, struct
// members, and global counters (loops_families.h). The draws are made in
// the order gen2.py makes them, so that a seed writes the program that
// gen2.py writes. Python evaluates the items of a list or a tuple from
// left to right, so each draw that sits inside one is made in a
// statement of its own here.
#include <functional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "fuzz/bit_precise_types.h"
#include "fuzz/loops_families.h"
#include "py_random.h"

namespace c6502::fuzz::loops {

namespace {

using Strings = std::vector<std::string>;

// A function the generated code may call, and the type of each
// parameter, 'b' for a byte and 'w' for a word.
struct Callee {
  std::string name;
  std::string params;
};

std::string replace_all(std::string s, const std::string& from, const std::string& to) {
  std::size_t at = 0;
  while ((at = s.find(from, at)) != std::string::npos) {
    s.replace(at, from.size(), to);
    at += to.size();
  }
  return s;
}

std::string hex(asdl::Int v) {
  static const char digits[] = "0123456789ABCDEF";
  std::string out;
  do {
    out.insert(out.begin(), digits[static_cast<int>(v % 16)]);
    v /= 16;
  } while (v != 0);
  return "0x" + out;
}

std::string str(asdl::Int v) { return decimal(v); }

class Wide {
 public:
  explicit Wide(asdl::Int seed) : r_(seed) {}

  std::string program();

 private:
  std::string pick(const Strings& xs) { return r_.choice(xs); }
  bool ch(double p) { return r_.random() < p; }

  std::string cb();
  std::string cw();
  std::string b(int d = 0);
  std::string w(int d = 0);
  std::string s();
  std::string cond();
  std::string call();
  std::string ret();
  std::string simple();
  std::string target();
  std::string stmt(int depth, bool inl, bool cont);
  std::string block(asdl::Int n, int depth, bool inl, bool cont);
  std::string loop(int depth);
  std::string function(int i, std::string& params);

  py_random::Random r_;
  int uid_ = 0;
  std::vector<Callee> funcs_;
  std::string ftype_;
  // The byte, word, signed, byte pointer, word pointer, and struct
  // pointer values in scope.
  Strings bv_, wv_, sv_, pv_, wpv_, spv_;
  std::set<std::string> locked_;
  Strings decl_;
  int loops_ = 0;
  bool used_out_ = false;
  std::set<std::string> gused_;
};

std::string Wide::cb() {
  const std::string any = str(r_.randrange(256));
  return pick({"0", "0", "1", "2", "3", "7", "0x20", "0x7F", "0x80", "0xFF", any});
}

std::string Wide::cw() {
  const std::string any = str(r_.randrange(65536));
  return pick({"0", "1", "0xFF", "0x100", "0x7FFF", "0x8000", "0xFFFF", any}) + "u";
}

// Returns an expression of a byte's value.
std::string Wide::b(int d) {
  const double x = r_.random();
  if (x < 0.18) return cb();
  if (x < 0.36) return pick({"g0", "g1", "g2", "gc", "s0.a", "s0.d[1]"});
  if (x < 0.62 || d > 1) return pick(bv_);
  if (x < 0.68) return "buf[" + pick(bv_) + " & 31]";
  if (x < 0.72) {
    const std::string i = pick(bv_);
    return "sa[" + i + " & 3]." + pick({"a", "d[2]"});
  }
  if (x < 0.75) return "(uint8_t)" + w(2);
  if (x < 0.78) return "(uint8_t)(" + w(2) + " >> 8)";
  if (x < 0.82) return "*bp";
  if (x < 0.84 && !spv_.empty()) return pick(spv_) + "->a";
  if (x < 0.86 && !pv_.empty()) return "*" + pick(pv_);
  const std::string left = b(d + 1);
  const std::string op = pick({"+", "-", "^", "&", "|", "+"});
  return "(uint8_t)(" + left + " " + op + " " + b(d + 1) + ")";
}

// Returns an expression of type uint16_t.
std::string Wide::w(int d) {
  const double x = r_.random();
  if (x < 0.15) return cw();
  if (x < 0.32) return pick({"w0", "w1", "s0.b", "gw"});
  if (x < 0.62 || d > 1) return pick(wv_);
  if (x < 0.70) return "wa[" + pick(bv_) + " & 15]";
  if (x < 0.74) return "sa[" + pick(bv_) + " & 3].b";
  if (x < 0.77 && !wpv_.empty()) return "*" + pick(wpv_);
  if (x < 0.80 && !spv_.empty()) return pick(spv_) + "->b";
  if (x < 0.86) return "(uint16_t)" + b(d + 1);
  const std::string left = w(d + 1);
  const std::string op = pick({"+", "-", "^", "&", "|", "+"});
  return "(uint16_t)(" + left + " " + op + " " + w(d + 1) + ")";
}

// Returns a signed expression.
std::string Wide::s() {
  const std::string a = "(int8_t)" + b(1);
  const std::string c = "(int16_t)" + w(1);
  const std::string e = "ia[" + pick(bv_) + " & 7]";
  Strings xs = {a, c, "sg", "s0.c", e};
  xs.insert(xs.end(), sv_.begin(), sv_.end());
  return pick(xs);
}

std::string Wide::cond() {
  const double x = r_.random();
  const std::string op = pick({"==", "!=", "<", ">=", ">", "<="});
  if (x < 0.12) {
    const std::string n = pick({"", "!"});
    return n + b(1);
  }
  if (x < 0.2) {
    const std::string n = pick({"", "!"});
    return n + w(1);
  }
  if (x < 0.55) {
    const std::string left = b(1);
    const std::string c = cb();
    const std::string other = b(1);
    return left + " " + op + " " + pick({c, other});
  }
  if (x < 0.75) {
    const std::string left = w(1);
    const std::string c = cw();
    const std::string other = w(1);
    return left + " " + op + " " + pick({c, other});
  }
  if (x < 0.85) {
    const std::string left = b(1);
    return "(" + left + " ^ " + b(1) + ") & 0x80";
  }
  const std::string left = s();
  const std::string other = s();
  return left + " " + op + " " + pick({"0", "-1", "3", other});
}

std::string Wide::call() {
  const Callee& f = r_.choice(funcs_);
  std::string args;
  for (std::size_t i = 0; i < f.params.size(); ++i) {
    args += (i == 0 ? "" : ", ") + (f.params[i] == 'b' ? b(1) : w(1));
  }
  return f.name + "(" + args + ")";
}

std::string Wide::ret() {
  if (ftype_ == "void") return "return;";
  if (ftype_ == "uint16_t" || ftype_ == "int16_t") {
    const std::string v = w();
    const std::string c = call();
    return "return " + pick({v, c, "0"}) + ";";
  }
  const std::string v = b();
  const std::string c = call();
  return "return " + pick({v, c, "0", "1"}) + ";";
}

// Returns a statement with no control flow.
std::string Wide::simple() {
  const double x = r_.random();
  Strings bw, ww;
  for (const std::string& v : bv_) {
    if (!locked_.contains(v)) bw.push_back(v);
  }
  for (const std::string& v : wv_) {
    if (!locked_.contains(v)) ww.push_back(v);
  }
  Strings gbs = {"g0", "g1", "g2", "s0.a", "s0.d[1]"};
  gbs.push_back("buf[" + pick(bv_) + " & 31]");
  gbs.push_back("sa[" + pick(bv_) + " & 3].a");
  gbs.push_back("*bp");
  if (!spv_.empty()) gbs.push_back(pick(spv_) + "->a");
  if (!pv_.empty()) gbs.push_back("*" + pick(pv_));
  const std::string gb = pick(gbs);
  Strings gws = {"w0", "w1", "s0.b"};
  gws.push_back("wa[" + pick(bv_) + " & 15]");
  gws.push_back("sa[" + pick(bv_) + " & 3].b");
  if (!wpv_.empty()) gws.push_back("*" + pick(wpv_));
  if (!spv_.empty()) gws.push_back(pick(spv_) + "->b");
  const std::string gw = pick(gws);
  if (x < 0.16) return gb + " = " + b() + ";";
  if (x < 0.28) return gw + " = " + w() + ";";
  if (x < 0.40 && !bw.empty()) {
    const std::string v = pick(bw);
    return v + " = " + b() + ";";
  }
  if (x < 0.52 && !ww.empty()) {
    const std::string v = pick(ww);
    return v + " = " + w() + ";";
  }
  if (x < 0.58 && !bw.empty()) {
    const std::string op = pick({"++", "--"});
    return op + pick(bw) + ";";
  }
  if (x < 0.63 && !ww.empty()) {
    const std::string op = pick({"++", "--"});
    return op + pick(ww) + ";";
  }
  if (x < 0.68 && ww.size() > 1) {
    const Strings ab = r_.sample(ww, 2);
    const std::string& a = ab[0];
    const std::string& c = ab[1];
    return pick({"tw = " + a + "; " + a + " = " + c + "; " + c + " = tw;",
                 "tw = " + a + " + " + c + "; " + a + " = " + c + "; " + c + " = tw;"});
  }
  if (x < 0.72 && bw.size() > 1) {
    const Strings ab = r_.sample(bw, 2);
    return "tb = " + ab[0] + "; " + ab[0] + " = " + ab[1] + "; " + ab[1] + " = tb;";
  }
  if (x < 0.76) {
    const std::string op = pick({"+=", "^=", "|=", "-="});
    return gb + " " + op + " " + b(1) + ";";
  }
  if (x < 0.80) {
    const std::string op = pick({"+=", "^=", "|=", "-="});
    return gw + " " + op + " " + w(1) + ";";
  }
  if (x < 0.84) {
    if (gb[0] != '*' && gw[0] != '*') {
      const std::string op = pick({"++", "--"});
      return op + pick({gb, gw}) + ";";
    }
    return gb + " = " + b() + ";";
  }
  if (x < 0.88) return "bp = " + target() + ";";
  if (x < 0.92) {
    const std::string v = pick({"sg", "s0.c"});
    return v + " = (int8_t)" + b(1) + ";";
  }
  if (x < 0.94) {
    const std::string i = pick(bv_);
    return "ia[" + i + " & 7] = (int16_t)" + w(1) + ";";
  }
  return call() + ";";
}

std::string Wide::target() {
  const std::string e = "&buf[" + pick(bv_) + " & 31]";
  return pick({"&g0", "&g1", "&g2", "&s0.a", e, "(uint8_t *)&w0", "&sa[1].d[2]", "&b0"});
}

std::string Wide::stmt(int depth, bool inl, bool cont) {
  const double x = r_.random();
  if (inl && x < 0.05) {
    const std::string c = cond();
    return "if (" + c + ") " + ret();
  }
  if (inl && x < 0.10) return "if (" + cond() + ") break;";
  if (cont && x < 0.13) return "if (" + cond() + ") continue;";
  if (inl && x < 0.15) {
    used_out_ = true;
    return "if (" + cond() + ") goto out;";
  }
  if (x < 0.32 && depth < 4) {
    const std::string c = cond();
    const asdl::Int n = r_.randint(1, 2);
    std::string out = "if (" + c + ") { " + block(n, depth + 1, inl, cont) + " }";
    if (ch(0.4)) {
      const asdl::Int m = r_.randint(1, 2);
      out += " else { " + block(m, depth + 1, inl, cont) + " }";
    }
    return out;
  }
  if (x < 0.42 && depth < 2 && loops_ < 3) return loop(depth);
  return simple();
}

std::string Wide::block(asdl::Int n, int depth, bool inl, bool cont) {
  std::string out;
  for (asdl::Int i = 0; i < n; ++i) {
    out += (i == 0 ? "" : " ") + stmt(depth, inl, cont);
  }
  return out;
}

// Returns a loop over a new counter, of a kind drawn from twelve. Kinds
// 0 to 11 are, in turn, a local byte, `gc`, `gw`, a local word, two of
// a signed byte, two of a signed word, two of a byte pointer, a word
// pointer, and a struct pointer. A kind whose global counter is already
// in use falls back to the local of its width.
std::string Wide::loop(int depth) {
  ++loops_;
  ++uid_;
  const std::string u = str(uid_);
  const asdl::Int k = r_.randint(1, 4);
  const asdl::Int n = r_.randint(1, 9);
  const std::string ns = str(n);
  const Strings sbv = bv_, swv = wv_, ssv = sv_, spv = pv_, swpv = wpv_, sspv = spv_;
  const asdl::Int kind = r_.randrange(12);
  const bool inc_first = ch(0.3);

  const auto wrap = [&](const std::string& init, const std::string& test, const std::string& step) {
    const double y = r_.random();
    if (y < 0.5) {
      return "for (" + init + "; " + test + "; " + step + ") { " + block(k, depth + 1, true, true) + " }";
    }
    if (y < 0.75) {
      return init + "; do { " + block(k, depth + 1, true, false) + " " + step + "; } while (" + test + ");";
    }
    if (inc_first && kind < 6) {
      return init + "; while (" + test + ") { " + step + "; " + block(k, depth + 1, true, true) + " }";
    }
    return init + "; while (" + test + ") { " + block(k, depth + 1, true, false) + " " + step + "; }";
  };
  // Draws one of `forms` and returns what it writes.
  const auto one_of = [&](const std::vector<std::function<std::string()>>& forms) {
    return forms[r_.choice_index(forms.size())]();
  };

  std::string out;
  if (kind == 0 || (kind == 1 && gused_.contains("gc"))) {
    const std::string v = "i" + u;
    decl_.push_back("uint8_t " + v + " = 0;");
    locked_.insert(v);
    bv_.insert(bv_.end(), {v, v});
    out = one_of({[&] { return wrap(v + " = " + ns, v, v + "--"); },
                  [&] { return wrap(v + " = 0", v + " < " + ns, v + "++"); },
                  [&] { return wrap(v + " = " + ns, v + " != 0xFF", v + "--"); }});
  } else if (kind == 1) {
    gused_.insert("gc");
    out = one_of({[&] { return wrap("gc = " + ns, "gc", "gc--"); },
                  [&] { return wrap("gc = 0", "gc < " + ns, "gc++"); },
                  [&] { return "gc = " + ns + "; do { " + block(k, depth + 1, true, true) + " } while (--gc);"; }});
  } else if (kind == 2 && !gused_.contains("gw")) {
    gused_.insert("gw");
    out = one_of({[&] { return wrap("gw = " + str(250 + n), "gw != 262", "gw++"); },
                  [&] { return "gw = " + ns + "; do { " + block(k, depth + 1, true, true) + " } while (--gw);"; },
                  [&] { return wrap("gw = " + hex(0x200 + n), "gw >= 0x1FE", "gw--"); }});
  } else if (kind == 2 || kind == 3) {
    const std::string v = "j" + u;
    decl_.push_back("uint16_t " + v + " = 0;");
    locked_.insert(v);
    wv_.insert(wv_.end(), {v, v});
    out = one_of({[&] { return wrap(v + " = " + str(250 + n), v + " < 261", v + "++"); },
                  [&] { return wrap(v + " = " + str(2 * n), v, v + " -= 2"); },
                  [&] { return wrap(v + " = 0", v + " != " + str(n * 0x80), v + " += 0x80"); },
                  [&] { return wrap(v + " = " + hex(0x100 + n), v + " > 0xFE", v + "--"); }});
  } else if (kind == 4 || kind == 5) {
    const std::string v = "k" + u;
    decl_.push_back("int8_t " + v + " = 0;");
    locked_.insert(v);
    sv_.insert(sv_.end(), {v, v});
    bv_.push_back("(uint8_t)" + v);
    locked_.insert("(uint8_t)" + v);
    out = one_of({[&] { return wrap(v + " = " + ns, v + " >= 0", v + "--"); },
                  [&] { return wrap(v + " = " + ns, v + " > 0", v + "--"); },
                  [&] { return wrap(v + " = " + str(-n), v + " < 3", v + "++"); },
                  [&] { return wrap(v + " = 120", v + " > " + str(119 - n), v + "--"); },
                  [&] { return wrap(v + " = " + str(-n), v, v + "++"); }});
  } else if (kind == 6 || kind == 7) {
    const std::string v = "l" + u;
    decl_.push_back("int16_t " + v + " = 0;");
    locked_.insert(v);
    sv_.insert(sv_.end(), {v, v});
    wv_.push_back("(uint16_t)" + v);
    locked_.insert("(uint16_t)" + v);
    out = one_of({[&] { return wrap(v + " = " + ns, v + " >= 0", v + "--"); },
                  [&] { return wrap(v + " = " + str(-n), v + " <= 2", v + "++"); },
                  [&] { return wrap(v + " = " + str(256 + n), v + " > 250", v + " -= 3"); }});
  } else if (kind == 8 || kind == 9) {
    const std::string v = "p" + u;
    decl_.push_back("uint8_t *" + v + " = buf;");
    pv_.insert(pv_.end(), {v, v});
    out = one_of({[&] {
                    const std::string init = v + " = buf + " + str(r_.randrange(8));
                    return wrap(init, v + " != buf + " + str(8 + n), v + "++");
                  },
                  [&] { return wrap(v + " = buf + " + ns, v + " > buf", v + "--"); },
                  [&] { return wrap(v + " = buf", v + " < buf + " + str(4 * n), v + " += 4"); }});
  } else if (kind == 10) {
    const std::string v = "q" + u;
    decl_.push_back("uint16_t *" + v + " = wa;");
    wpv_.insert(wpv_.end(), {v, v});
    out = one_of({[&] { return wrap(v + " = wa", v + " < wa + " + ns, v + "++"); },
                  [&] { return wrap(v + " = wa + " + ns, v + " != wa", v + "--"); }});
  } else {
    const std::string v = "e" + u;
    decl_.push_back("struct S *" + v + " = sa;");
    spv_.insert(spv_.end(), {v, v});
    out = one_of({[&] { return wrap(v + " = sa", v + " < sa + 3", v + "++"); },
                  [&] { return wrap(v + " = sa + 3", v + " != sa", v + "--"); }});
  }
  // A counter keeps its final value after the loop, which later
  // statements may read. Pointers leave scope here, since one past the
  // end can't be read through.
  bv_ = sbv;
  wv_ = swv;
  sv_ = ssv;
  pv_ = spv;
  wpv_ = swpv;
  spv_ = sspv;
  if ((kind == 0 || kind == 3) && ch(0.6)) {
    (kind == 0 ? bv_ : wv_).push_back((kind == 0 ? "i" : "j") + u);
  }
  if (kind == 1 && depth == 0) gused_.erase("gc");
  return out;
}

std::string Wide::function(int i, std::string& params) {
  ftype_ = pick({"uint8_t", "uint16_t", "int8_t", "bool", "void", "int16_t", "uint8_t"});
  const asdl::Int np = r_.randint(0, 3);
  params.clear();
  for (asdl::Int j = 0; j < np; ++j) {
    params += pick({"b", "b", "w"});
  }
  bv_ = {"b0"};
  wv_ = {"x0", "x1"};
  sv_.clear();
  pv_.clear();
  wpv_.clear();
  spv_.clear();
  locked_.clear();
  decl_.clear();
  loops_ = 0;
  used_out_ = false;
  gused_.clear();
  Strings ps;
  for (char t : params) {
    const std::string n = "a" + str(static_cast<asdl::Int>(ps.size()));
    ps.push_back((t == 'b' ? "uint8_t " : "uint16_t ") + n);
    (t == 'b' ? bv_ : wv_).push_back(n);
  }
  const std::string b0 = pick({"0", "g1", "7"});
  const std::string x0 = pick({"1u", "w0"});
  const std::string x1 = pick({"1u", "w1", "0xFF00u"});
  std::string init = "uint8_t b0 = " + b0 + "; uint8_t tb = 0; uint16_t tw = 0; uint16_t x0 = " + x0 +
                     "; uint16_t x1 = " + x1 + ";";
  if (ch(0.5)) {
    init += " uint8_t b1 = " + b(2) + ";";
    bv_.push_back("b1");
  }
  init += " uint8_t *bp = " + target() + ";";
  const asdl::Int n0 = r_.randint(0, 1);
  std::string body = block(n0, 2, false, false);
  body += " " + loop(0);
  const asdl::Int n1 = r_.randint(0, 2);
  body += " " + block(n1, 1, false, false);
  const std::string tail = ret();
  // `b0` and the like may be written in a call's caller only.
  std::string attr = pick({"", "", "", "[[c6502::preserves_x]] ", "[[c6502::preserves_y]] "});
  if ((ftype_ == "uint16_t" || ftype_ == "int16_t") && attr.find("_x") != std::string::npos) attr = "";
  const std::string sto = pick({"", "static "});
  std::string plist;
  for (std::size_t j = 0; j < ps.size(); ++j) plist += (j == 0 ? "" : ", ") + ps[j];
  if (plist.empty()) plist = "void";
  std::string decls;
  for (std::size_t j = 0; j < decl_.size(); ++j) decls += (j == 0 ? "" : " ") + decl_[j];
  return attr + sto + ftype_ + " f" + str(i) + "(" + plist + ") { " + init + " " + decls + " " + body + " " +
         (used_out_ ? "out: " : "") + tail + " }";
}

std::string Wide::program() {
  const auto z = [&] { return pick({"", "[[c6502::zeropage]] "}); };
  std::string o = "#include <stdint.h>\n#include <stdbool.h>\n";
  o += "struct S { uint8_t a; uint16_t b; int8_t c; uint8_t d[4]; };\n";
  o += z() + "uint8_t g0 = 1;\n";
  o += z() + "static uint8_t g1 = 7;\nuint8_t g2;\n";
  o += z() + "uint8_t gc = 5;\n";
  o += z() + "uint16_t gw = 0x102;\n";
  o += "int8_t sg = -3;\nuint16_t w0 = 0x1234;\n";
  o += z() + "static uint16_t w1 = 0xFF;\n";
  o += "struct S s0 = {1, 0x4567, -2, {1, 2, 3, 4}};\nstruct S sa[4];\nuint8_t buf[64];\nuint16_t wa[16];\n"
       "int16_t ia[8];\n";
  // Two functions that read and write the globals a loop uses.
  o += pick({"", "[[c6502::preserves_x]] ", "[[c6502::preserves_y]] ",
             "[[c6502::preserves_x, c6502::preserves_y]] "});
  o += "uint8_t h0(void) { g1 += gc; w0 += gw; return g0; }\n";
  o += pick({"", "static ", "[[c6502::preserves_y]] "});
  o += "uint16_t h1(uint16_t v) { uint16_t t = 0; for (uint8_t i = 3; i; i--) { t += v ^ wa[i]; wa[i] = t; } "
       "g0 ^= gc; return t; }\n";
  funcs_ = {{"h0", ""}, {"h1", "w"}};
  struct Defined {
    std::string name, params, type;
  };
  std::vector<Defined> fs;
  const asdl::Int nf = r_.randint(1, 2);
  for (asdl::Int i = 0; i < nf; ++i) {
    std::string params;
    o += function(static_cast<int>(i), params) + "\n";
    // A function that a loop on `gc` or `gw` calls must not write that
    // counter, so only the helpers are callable.
    fs.push_back({"f" + str(i), params, ftype_});
  }
  o += "unsigned acc = 1;\nvoid mix(uint8_t v) { acc = acc * 5 + v + (acc >> 9); }\n"
       "void mixw(uint16_t v) { mix((uint8_t)v); mix((uint8_t)(v >> 8)); }\n";
  o += "int main(void) {\n";
  for (int rep = 0; rep < 2; ++rep) {
    for (const Defined& f : fs) {
      std::string args;
      for (std::size_t j = 0; j < f.params.size(); ++j) {
        args += (j == 0 ? "" : ", ") + (f.params[j] == 'b' ? cb() : cw());
      }
      const std::string c = f.name + "(" + args + ")";
      o += "  " + (f.type == "void" ? c : "mixw((uint16_t)" + c + ")") + ";\n";
      o += "  mix(g0); mix(g1); mix(g2); mix(gc); mixw(gw); mix((uint8_t)sg); mixw(w0); mixw(w1);\n";
      o += "  mix(s0.a); mixw(s0.b); mix((uint8_t)s0.c); mix(s0.d[1]);\n";
    }
  }
  o += "  for (uint8_t i = 0; i < 64; i++) mix(buf[i]);\n  for (uint8_t i = 0; i < 16; i++) mixw(wa[i]);\n";
  o += "  for (uint8_t i = 0; i < 8; i++) mixw((uint16_t)ia[i]);\n";
  o += "  for (uint8_t i = 0; i < 4; i++) { mix(sa[i].a); mixw(sa[i].b); mix(sa[i].d[2]); }\n";
  o += "  return acc & 0x7FFF;\n}\n";
  return replace_all(replace_all(replace_all(o, "; ", ";\n"), "{ ", "{\n"), "(;\n", "(; ");
}

}  // namespace

std::string wide_program(asdl::Int seed) { return Wide(seed).program(); }

}  // namespace c6502::fuzz::loops
