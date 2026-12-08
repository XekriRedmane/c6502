#include "fuzz/exprs.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

#include "fuzz/bit_precise_types.h"
#include "py_random.h"

namespace c6502::fuzz::exprs {

namespace {

struct UndefinedBehavior {};

const std::vector<std::string> kStandardKeys = {"schar", "uchar", "int", "uint", "long", "ulong"};

TypeTable standard_types() {
  return {
      {"schar", {"signed char", 8, true}}, {"uchar", {"unsigned char", 8, false}},
      {"int", {"int", 16, true}},          {"uint", {"unsigned int", 16, false}},
      {"long", {"long", 32, true}},        {"ulong", {"unsigned long", 32, false}},
  };
}

const RankTable kRank = {{"int", 1}, {"uint", 1}, {"long", 2}, {"ulong", 2}};
const UnsignedOf kUnsignedOf = {{"int", "uint"}, {"long", "ulong"}};

const Int kLeafConstants[] = {0,     1,     2,      7,          127,       128,
                              255,   256,   0x7FFF, 0x8000,     0xFFFF,    0x12345,
                              Int(0x7FFFFFFF), Int(0x80000000LL)};

struct Var {
  std::string name;
  std::string type;
  Int value;
};

struct Expr {
  std::string text;
  Int value;
  std::string type;
};

class Generator {
 public:
  Generator(py_random::Random& rng, Int seed)
      : rng_(rng), krng_(seed * 104729 + 3), types_(standard_types()) {
    keys_ = kStandardKeys;
    for (std::string& k : choose_bit_precise(types_, seed, 3)) keys_.push_back(std::move(k));
  }

  GeneratedProgram program(int n_exprs, int depth) {
    for (int i = 0; i < 6; ++i) {
      const std::string t = pick_key();
      const int w = type(t).width;
      const Int random_bits = rng_.getrandbits(w);
      const Int low_bits = rng_.getrandbits(4);
      const Int choices[] = {random_bits, low_bits, Int(1) << (w - 1), (Int(1) << w) - 1, 1, 0};
      vars_.push_back({"v" + std::to_string(i), t, wrap(choices[rng_.choice_index(6)], type(t))});
    }
    std::vector<Expr> exprs;
    while (static_cast<int>(exprs.size()) < n_exprs) {
      try {
        exprs.push_back(gen(depth));
      } catch (const UndefinedBehavior&) {
      }
    }
    const bool use_params = rng_.random() < 0.5;
    std::string out;
    // The parameters of a function that takes the variables `vars`, or
    // `void` when the variables are globals.
    const auto params_of = [&](const std::vector<const Var*>& vars) {
      std::string params;
      for (const Var* v : vars) {
        if (!params.empty()) params += ", ";
        params += type(v->type).spelling + " " + v->name;
      }
      return use_params && !params.empty() ? params : std::string("void");
    };
    std::vector<const Var*> all;
    for (const Var& v : vars_) all.push_back(&v);
    if (!use_params) {
      for (const Var& v : vars_) {
        out += type(v.type).spelling + " " + v.name + " = " + lit(v.value, v.type) + ";\n";
      }
    }
    // Each checked operation is a function of its own, which takes only
    // the variables its operands read, and `ckd` calls them apart from
    // `check`, since an 8-byte result or the temporaries of the calls
    // take `check`'s unoptimized frame past its limit for some seeds.
    std::string ckd_calls;
    const int first_ckd = static_cast<int>(exprs.size());
    for (int i = first_ckd; i < first_ckd + 4 && i < 15; ++i) {
      const std::string fn = "ckd" + std::to_string(i);
      ckd_used_.clear();
      const std::string body = ckd_check();
      std::vector<const Var*> used;
      for (const Var* v : all) {
        if (std::find(ckd_used_.begin(), ckd_used_.end(), v) != ckd_used_.end()) used.push_back(v);
      }
      std::string names;
      for (const Var* v : used) {
        if (!names.empty()) names += ", ";
        names += v->name;
      }
      out += "int " + fn + "(" + params_of(used) + ") {\n" + body + "}\n";
      ckd_calls += "    if (" + fn + "(" + (use_params ? names : "") + ")) fail |= " +
                   std::to_string(1 << i) + ";\n";
    }
    out += "int ckd(" + params_of(all) + ") {\n    int fail = 0;\n" + ckd_calls +
           "    return fail;\n}\n";
    out += "int check(" + params_of(all) + ") {\n";
    out += "    int fail = 0;\n";
    for (std::size_t i = 0; i < exprs.size(); ++i) {
      const Expr& e = exprs[i];
      out += "    { " + type(e.type).spelling + " r = " + e.text + "; if (r != " +
             lit(e.value, e.type) + ") fail |= " + std::to_string(1 << i) + "; }\n";
    }
    out += "    return fail;\n}\n";
    if (use_params) {
      std::string args;
      for (const Var& v : vars_) {
        if (!args.empty()) args += ", ";
        args += lit(v.value, v.type);
      }
      out += "int main(void) { return check(" + args + ") | ckd(" + args + "); }\n";
    } else {
      out += "int main(void) { return check() | ckd(); }\n";
    }
    return {out, 0};
  }

 private:
  const IntType& type(const std::string& t) const { return types_.find(t)->second; }

  const std::string& pick_key() { return keys_[rng_.choice_index(keys_.size())]; }

  bool in_range(Int v, const std::string& t) const { return wrap(v, type(t)) == v; }

  // C99 §6.3.1.1.2's integer promotion. With a 16-bit int, both char
  // types promote to int, and a bit-precise type stays as it is.
  static std::string promote(const std::string& t) {
    return t == "schar" || t == "uchar" ? "int" : t;
  }

  // C99 §6.3.1.8's usual arithmetic conversions on two integer types.
  std::string common(const std::string& a0, const std::string& b0) {
    const std::string a = promote(a0);
    const std::string b = promote(b0);
    if (a == b) return a;
    if (is_bit_precise(a) || is_bit_precise(b)) {
      return common_bit_precise(types_, kRank, kUnsignedOf, a, b);
    }
    const bool sa = type(a).is_signed;
    const bool sb = type(b).is_signed;
    if (sa == sb) return kRank.at(a) >= kRank.at(b) ? a : b;
    const std::string& u = sa ? b : a;
    const std::string& s = sa ? a : b;
    if (kRank.at(u) >= kRank.at(s)) return u;
    if (type(s).width > type(u).width) return s;
    return kUnsignedOf.at(s);
  }

  std::string lit(Int v, const std::string& t) const {
    const IntType& it = type(t);
    if (is_bit_precise(t)) return bit_precise_literal(types_, v, t);
    if (t == "schar" || t == "uchar") return "((" + it.spelling + ")" + decimal(v & 0xFF) + ")";
    if (v < 0) {
      return "((" + it.spelling + ")" + decimal(v & ((Int(1) << it.width) - 1)) + "UL)";
    }
    const char* suffix = t == "int" ? "" : t == "uint" ? "u" : t == "long" ? "L" : "UL";
    return "((" + it.spelling + ")" + decimal(v) + suffix + ")";
  }

  Expr gen(int depth) {
    if (depth == 0 || rng_.random() < 0.25) {
      if (rng_.random() < 0.7) {
        const Var& v = vars_[rng_.choice_index(vars_.size())];
        return {v.name, v.value, v.type};
      }
      const std::string t = pick_key();
      const Int random_bits = rng_.getrandbits(type(t).width);
      const std::size_t i = rng_.choice_index(std::size(kLeafConstants) + 1);
      const Int v = wrap(i < std::size(kLeafConstants) ? kLeafConstants[i] : random_bits, type(t));
      return {lit(v, t), v, t};
    }
    const double kind = rng_.random();
    if (kind < 0.12) {
      const Expr a = gen(depth - 1);
      const std::string t = pick_key();
      return {"((" + type(t).spelling + ")(" + a.text + "))", wrap(a.value, type(t)), t};
    }
    if (kind < 0.2) {
      const Expr a = gen(depth - 1);
      static const std::vector<std::string> kUnary = {"-", "~", "!"};
      const std::string& op = rng_.choice(kUnary);
      if (op == "!") return {"(!" + a.text + ")", Int(a.value == 0 ? 1 : 0), "int"};
      const std::string pt = promote(a.type);
      const Int r = op == "-" ? -a.value : ~a.value;
      if (type(pt).is_signed && !in_range(r, pt)) throw UndefinedBehavior{};
      return {"(" + op + a.text + ")", wrap(r, type(pt)), pt};
    }
    const Expr a = gen(depth - 1);
    const Expr b = gen(depth - 1);
    static const std::vector<std::string> kBinary = {"+",  "-",  "*", "/", "%",  "&",  "|",
                                                     "^",  "<<", ">>", "<", ">", "<=", ">=",
                                                     "==", "!=", "&&", "||"};
    const std::string& op = rng_.choice(kBinary);
    const std::string text = "(" + a.text + " " + op + " " + b.text + ")";
    if (op == "&&") return {text, Int(a.value != 0 && b.value != 0 ? 1 : 0), "int"};
    if (op == "||") return {text, Int(a.value != 0 || b.value != 0 ? 1 : 0), "int"};
    if (op == "<<" || op == ">>") {
      // C99 §6.5.7: each operand promotes on its own, and the result has
      // the promoted left operand's type.
      const std::string pt = promote(a.type);
      if (b.value < 0 || b.value >= type(pt).width) throw UndefinedBehavior{};
      const int k = static_cast<int>(b.value);
      if (op == ">>") return {text, a.value >> k, pt};
      if (a.value < 0) throw UndefinedBehavior{};
      const Int r = a.value << k;
      if (type(pt).is_signed && !in_range(r, pt)) throw UndefinedBehavior{};
      return {text, wrap(r, type(pt)), pt};
    }
    const std::string ct = common(a.type, b.type);
    const Int x = wrap(a.value, type(ct));
    const Int y = wrap(b.value, type(ct));
    if (op == "<") return {text, Int(x < y ? 1 : 0), "int"};
    if (op == ">") return {text, Int(x > y ? 1 : 0), "int"};
    if (op == "<=") return {text, Int(x <= y ? 1 : 0), "int"};
    if (op == ">=") return {text, Int(x >= y ? 1 : 0), "int"};
    if (op == "==") return {text, Int(x == y ? 1 : 0), "int"};
    if (op == "!=") return {text, Int(x != y ? 1 : 0), "int"};
    Int r;
    if (op == "/" || op == "%") {
      if (y == 0) throw UndefinedBehavior{};
      // C99 §6.5.5.6: the quotient truncates toward zero.
      Int q = (x < 0 ? -x : x) / (y < 0 ? -y : y);
      if ((x < 0) != (y < 0)) q = -q;
      r = op == "/" ? q : x - q * y;
    } else if (op == "+") {
      r = x + y;
    } else if (op == "-") {
      r = x - y;
    } else if (op == "*") {
      r = wrapping_mul(x, y);
    } else if (op == "&") {
      r = x & y;
    } else if (op == "|") {
      r = x | y;
    } else {
      r = x ^ y;
    }
    if (type(ct).is_signed && !in_range(r, ct)) throw UndefinedBehavior{};
    return {text, wrap(r, type(ct)), ct};
  }

  // A checked operation's operand, as `Expr`, with its type spelled out,
  // since `ckd_add` and the others don't convert their operands.
  struct CkdOperand {
    std::string text;
    Int value;
    IntType type;
  };

  static std::string ckd_literal(Int v, const IntType& t) {
    const auto bits = static_cast<std::uint64_t>(wrap(v, t) & ((Int(1) << 64) - 1));
    char hex[24];
    std::snprintf(hex, sizeof hex, "0x%llXULL", static_cast<unsigned long long>(bits));
    return "((" + t.spelling + ")" + hex + ")";
  }

  Int ckd_value(const IntType& t) {
    const Int min = t.is_signed ? -(Int(1) << (t.width - 1)) : Int(0);
    const Int max = t.is_signed ? (Int(1) << (t.width - 1)) - 1 : (Int(1) << t.width) - 1;
    const Int choices[] = {min, max, 0, 1, -1, min + 1, max - 1, krng_.randrange(-20, 21)};
    if (krng_.random() < 0.3) return wrap(krng_.getrandbits(t.width), t);
    return wrap(choices[krng_.choice_index(std::size(choices))], t);
  }

  // Returns an operand of `ckd_add`, `ckd_sub`, or `ckd_mul`: a
  // variable, a constant, a variable cast to another type, or a small
  // constant plus a comparison, the form that fits a byte's carry.
  CkdOperand ckd_operand() {
    std::vector<const Var*> vars;
    for (const Var& v : vars_) {
      if (!is_bit_precise(v.type)) vars.push_back(&v);
    }
    const std::size_t kind = krng_.choice_index(4);
    if (vars.empty() || kind == 0) {
      const IntType& t = kCkdTypes[krng_.choice_index(std::size(kCkdTypes))];
      const Int v = ckd_value(t);
      return {ckd_literal(v, t), v, t};
    }
    const Var& v = *vars[krng_.choice_index(vars.size())];
    ckd_used_.push_back(&v);
    const IntType& vt = type(v.type);
    if (kind == 1) return {v.name, v.value, vt};
    if (kind == 2) {
      const IntType& t = kCkdTypes[krng_.choice_index(std::size(kCkdTypes))];
      return {"((" + t.spelling + ")" + v.name + ")", wrap(v.value, t), t};
    }
    // k is nonnegative, so the compare's conversions keep both values.
    const Int c = krng_.randrange(0, 21);
    const Int k = krng_.randrange(0, 21);
    return {"(" + decimal(c) + " + (" + v.name + " >= " + decimal(k) + "))",
            c + (v.value >= k ? 1 : 0), type("int")};
  }

  // Returns the body of a function that returns 1 when a checked
  // operation gives the wrong flag or result, and 0 otherwise.
  std::string ckd_check() {
    const CkdOperand a = ckd_operand();
    const CkdOperand b = ckd_operand();
    const IntType& r = kCkdTypes[krng_.choice_index(std::size(kCkdTypes))];
    const std::size_t op = krng_.choice_index(3);
    Int exact = 0;
    bool fits = false;
    Int stored = 0;
    if (op == 2) {
      const Int ma = a.value < 0 ? -a.value : a.value;
      const Int mb = b.value < 0 ? -b.value : b.value;
      // A product past 2^64 fits no type, and its low 64 bits are those
      // of the operands' 64-bit two's complements.
      if (ma != 0 && mb > (Int(1) << 64) / ma) {
        stored = wrap(wrapping_mul(a.value, b.value), r);
      } else {
        exact = a.value * b.value;
        fits = wrap(exact, r) == exact;
        stored = wrap(exact, r);
      }
    } else {
      exact = op == 0 ? a.value + b.value : a.value - b.value;
      fits = wrap(exact, r) == exact;
      stored = wrap(exact, r);
    }
    static const char* const kNames[] = {"__c6502_ckd_add", "__c6502_ckd_sub", "__c6502_ckd_mul"};
    return "    " + r.spelling + " r;\n    return " + kNames[op] + "(&r, " + a.text + ", " +
           b.text + ") != " + (fits ? "0" : "1") + " || r != " + ckd_literal(stored, r) + ";\n";
  }

  static inline const IntType kCkdTypes[] = {
      {"signed char", 8, true},        {"unsigned char", 8, false},
      {"short", 16, true},             {"unsigned short", 16, false},
      {"int", 16, true},               {"unsigned int", 16, false},
      {"long", 32, true},              {"unsigned long", 32, false},
      {"long long", 64, true},         {"unsigned long long", 64, false},
  };

  py_random::Random& rng_;
  // The stream of the checked operations, apart from `rng_`, so that
  // the checked operations leave each seed's other expressions as they
  // are.
  py_random::Random krng_;
  // The variables that the operands of the current checked operation
  // read, in the order they were picked.
  std::vector<const Var*> ckd_used_;
  TypeTable types_;
  std::vector<std::string> keys_;
  std::vector<Var> vars_;
};

}  // namespace

GeneratedProgram make_program(Int seed, int n_exprs, int depth) {
  py_random::Random rng(seed);
  Generator g(rng, seed);
  return g.program(n_exprs, depth);
}

}  // namespace c6502::fuzz::exprs
