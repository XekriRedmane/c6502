#include "fuzz/calls.h"

#include <algorithm>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "fuzz/bit_precise_types.h"
#include "py_random.h"

namespace c6502::fuzz::calls {

namespace {

const std::vector<std::string> kTypes = {"signed char", "unsigned char", "int",
                                         "unsigned int", "long",          "unsigned long"};
const std::map<std::string, int> kSize = {{"signed char", 1}, {"unsigned char", 1},
                                          {"int", 2},         {"unsigned int", 2},
                                          {"long", 4},        {"unsigned long", 4}};

constexpr const char* kPointer = "int *";
constexpr const char* kString = "const char *";

// The string literals passed to the inline-string parameters, among them
// the empty string, a tab byte of Ultima I's text, and bytes with bit 7
// set. None holds a NUL before its end, which the type checker rejects.
const std::vector<std::string> kStrings = {"\"\"",          "\"A\"",       "\"HELLO\"",
                                           "\"\\x7F\\x05x\"", "\"\\xC1\\xFF\"", "\"ab cd ef gh\""};

// Two functions that take their string after the JSR, the second of
// which passes its own string on to the first as its last action.
constexpr const char* kStringFns =
    "int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {\n"
    "    int t = k;\n"
    "    while (*s) t = t * 3 + (unsigned char)*s++;\n"
    "    return t;\n"
    "}\n"
    "int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {\n"
    "    g0 += k;\n"
    "    return ssum(s, k);\n"
    "}";

constexpr const char* kRec =
    "int rec(int d, int x) { if (d <= 0) return x & 255; "
    "return rec(d - 1, (x * 3 + d) & 1023) + 1; }";
constexpr const char* kRecSaved =
    "int rec(int d, int x) {\n"
    "    unsigned char a = (unsigned char)(x * 7);\n"
    "    long b = (long)x * 3;\n"
    "    if (d <= 0) return x & 255;\n"
    "    [[c6502::save_hardware_stack]] int r = rec(d - 1, (x * 3 + d) & 1023);\n"
    "    return (r + a + (int)(b & 15)) & 1023;\n"
    "}";

struct Param {
  std::string type;
  std::string name;
};

// The structs and unions a function may return, with the type of each
// member. The first four are 1 or 2 bytes and come back in A (and X),
// `struct s4` is 3 bytes and comes back in A, X, and Y, and `struct s5`
// is wider and comes back through the hidden sret pointer. Only the
// union's first member is written, and both are read.
struct Aggregate {
  std::string type;
  std::vector<Param> members;
};

const std::vector<Aggregate>& aggregates() {
  static const std::vector<Aggregate> kAggregates = {
      {"struct s1", {{"unsigned char", "a"}}},
      {"struct s2", {{"unsigned char", "a"}, {"signed char", "b"}}},
      {"struct s3", {{"int", "a"}}},
      {"union u2", {{"int", "a"}, {"unsigned char", "b"}}},
      {"struct s4", {{"unsigned char", "a"}, {"int", "b"}}},
      {"struct s5", {{"long", "a"}, {"unsigned char", "b"}, {"int", "c"}}},
  };
  return kAggregates;
}

constexpr const char* kAggregateDecls =
    "struct s1 { unsigned char a; };\n"
    "struct s2 { unsigned char a; signed char b; };\n"
    "struct s3 { int a; };\n"
    "union u2 { int a; unsigned char b; };\n"
    "struct s4 { unsigned char a; int b; };\n"
    "struct s5 { long a; unsigned char b; int c; };";

const Aggregate* aggregate_of(const std::string& type) {
  for (const Aggregate& a : aggregates()) {
    if (a.type == type) return &a;
  }
  return nullptr;
}

// Returns the C expression that sums the members of the variable `name`
// of type `agg`, each cast to `long`.
std::string member_sum(const Aggregate& agg, const std::string& name) {
  std::vector<std::string> terms;
  for (const Param& m : agg.members) terms.push_back("(long)" + name + "." + m.name);
  std::string out;
  for (std::size_t i = 0; i < terms.size(); ++i) {
    if (i != 0) out += " + ";
    out += terms[i];
  }
  return "(" + out + ")";
}

struct Signature {
  std::string ret;
  std::vector<Param> params;
};

std::string join(const std::vector<std::string>& items, const std::string& sep) {
  std::string out;
  for (std::size_t i = 0; i < items.size(); ++i) {
    if (i != 0) out += sep;
    out += items[i];
  }
  return out;
}

bool has_pointer(const std::vector<Param>& params) {
  return std::any_of(params.begin(), params.end(), [](const Param& p) { return p.type == kPointer; });
}

class Generator {
 public:
  Generator(py_random::Random& rng, std::vector<std::string> types)
      : rng_(rng), types_(std::move(types)) {}

  std::string expr(const std::vector<std::string>& vars, int depth) {
    if (depth == 0 || rng_.random() < 0.3) {
      if (!vars.empty() && rng_.random() < 0.8) return rng_.choice(vars);
      static const std::vector<std::string> kConstants = {"0",   "1",   "2",    "3",    "7",
                                                          "100", "255", "1000", "32767"};
      return rng_.choice(kConstants);
    }
    const double k = rng_.random();
    const std::string a = expr(vars, depth - 1);
    if (k < 0.1) return "((" + rng_.choice(types_) + ")(" + a + "))";
    if (k < 0.17) {
      static const std::vector<std::string> kUnary = {"-", "~", "!"};
      return "(" + rng_.choice(kUnary) + a + ")";
    }
    const std::string b = expr(vars, depth - 1);
    static const std::vector<std::string> kBinary = {"+",  "-",  "*", "/", "%",  "&",  "|",
                                                     "^",  "<<", ">>", "<", ">", "<=", ">=",
                                                     "==", "!=", "&&", "||"};
    const std::string& op = rng_.choice(kBinary);
    if (op == "/" || op == "%") return "((" + a + ") " + op + " ((" + b + ") | 1))";
    if (op == "<<" || op == ">>") return "((" + a + ") " + op + " ((" + b + ") & 7))";
    return "((" + a + ") " + op + " (" + b + "))";
  }

  const std::string& type() { return rng_.choice(types_); }

 private:
  py_random::Random& rng_;
  std::vector<std::string> types_;
};

std::vector<std::string> locals_of(const std::vector<std::string>& vars) {
  std::vector<std::string> out;
  for (const std::string& v : vars) {
    if (v.rfind('l', 0) == 0) out.push_back(v);
  }
  return out;
}

// Returns the functions that abi_selection leaves on the soft stack
// under -O, where function i calls the functions `calls[i]`, and `rec`
// when `calls_rec[i]`. `rec` has a private pool when `rec_has_pool`.
std::set<int> soft_stack_functions(const std::vector<std::vector<int>>& calls,
                                   const std::vector<bool>& calls_rec,
                                   const std::function<bool(int)>& pointer_called,
                                   bool rec_has_pool) {
  const int n = static_cast<int>(calls.size());
  std::set<int> soft;
  for (int i = 0; i < n; ++i) {
    const bool calls_through_pointer = std::any_of(calls[i].begin(), calls[i].end(), pointer_called);
    if (pointer_called(i) || calls_through_pointer || (calls_rec[i] && !rec_has_pool)) soft.insert(i);
  }
  for (int i = n - 1; i >= 0; --i) {
    for (int j : calls[i]) {
      if (soft.count(j) != 0) {
        soft.insert(i);
        break;
      }
    }
  }
  return soft;
}

}  // namespace

GeneratedProgram make_program(Int seed) {
  py_random::Random rng(seed);
  // The carry-flag choices come from a stream of their own, so the rest
  // of each seed's program is what it was before they existed.
  py_random::Random crng(seed * 7919 + 1);
  // So does the choice of recursive function.
  const bool saved_rec = py_random::Random(seed * 104729 + 3).random() < 0.5;
  std::vector<std::string> types = kTypes;
  std::map<std::string, int> size = kSize;
  TypeTable bp_types;
  for (const std::string& key : choose_bit_precise(bp_types, seed, 2)) {
    const IntType& t = bp_types.at(key);
    types.push_back(t.spelling);
    size[t.spelling] = (t.width + 7) / 8;
  }
  Generator gen(rng, types);
  const int n = static_cast<int>(rng.randint(3, 6));
  std::vector<std::string> out;
  std::vector<std::string> globals;
  const int n_globals = static_cast<int>(rng.randint(1, 3));
  for (int i = 0; i < n_globals; ++i) {
    const std::string g = "g" + std::to_string(i);
    globals.push_back(g);
    const std::string t = gen.type();
    out.push_back(t + " " + g + " = " + decimal(rng.randint(0, 200)) + ";");
  }
  const bool use_rec = rng.random() < 0.4;
  const bool use_ptr_fn = rng.random() < 0.4;
  auto pointer_called = [&](int i) { return use_ptr_fn && i == n - 1; };

  std::vector<Signature> sigs(n);
  for (int i = 0; i < n; ++i) {
    sigs[i].ret = gen.type();
    const int n_params = static_cast<int>(rng.randint(0, 4));
    for (int k = 0; k < n_params; ++k) sigs[i].params.push_back({gen.type(), "p" + std::to_string(k)});
    if (rng.random() < 0.25) sigs[i].params.push_back({kPointer, "pp"});
  }
  std::vector<std::vector<int>> calls(n);
  for (int i = 0; i < n; ++i) {
    std::vector<int> callees;
    for (int j = i + 1; j < n; ++j) callees.push_back(j);
    rng.shuffle(callees);
    const auto keep = static_cast<std::size_t>(rng.randint(0, 2));
    callees.resize(std::min(keep, callees.size()));
    calls[i] = callees;
  }
  std::vector<bool> calls_rec(n);
  for (int i = 0; i < n; ++i) calls_rec[i] = use_rec && rng.random() < 0.5;
  std::set<int> carry;
  for (int i = 0; i < n; ++i) {
    if (crng.random() < 0.3 && !pointer_called(i)) carry.insert(i);
  }
  for (int i : carry) sigs[i].ret = "bool";
  py_random::Random arng(seed * 15485863 + 5);
  std::set<int> marked;
  for (int i : carry) {
    if (arng.random() < 0.5) marked.insert(i);
  }
  // The struct and union returns come from a stream of their own too, so
  // that the rest of a seed's program doesn't depend on them.
  py_random::Random srng(seed * 32452843 + 7);
  bool any_aggregate = false;
  for (int i = 0; i < n; ++i) {
    if (carry.count(i) == 0 && srng.random() < 0.3) {
      sigs[i].ret = srng.choice(aggregates()).type;
      any_aggregate = true;
    }
  }
  if (any_aggregate) out.insert(out.begin(), kAggregateDecls);
  // The choices that give a one-byte parameter the Y register come from
  // a stream of their own as well. A function may lead with its pointer,
  // which takes A and X, take an extra `unsigned char` parameter `py`
  // after the others, or be `static`, in which case -O passes a parameter
  // in Y only when that makes the function and its calls smaller.
  py_random::Random yrng(seed * 49979687 + 11);
  Generator ygen(yrng, types);
  std::set<int> internal;
  std::set<int> with_py;
  for (int i = 0; i < n; ++i) {
    std::vector<Param>& params = sigs[i].params;
    if (has_pointer(params) && yrng.random() < 0.5) {
      std::rotate(params.begin(), params.end() - 1, params.end());
    }
    if (yrng.random() < 0.3) {
      params.push_back({"unsigned char", "py"});
      with_py.insert(i);
    }
    if (yrng.random() < 0.3) internal.insert(i);
  }
  Generator sgen(srng, types);
  int n_temps = 0;

  const std::set<int> soft = soft_stack_functions(calls, calls_rec, pointer_called, saved_rec);
  auto reg_ok = [&](int i) { return soft.count(i) == 0; };

  // The inline-string parameters come from a stream of their own too. A
  // function that -O gives zp_abi and that isn't called through a
  // pointer may take one, first or last, since the attribute is an error
  // on any other function. `ssum` and `sfwd` may be called from any
  // function.
  py_random::Random irng(seed * 67867967 + 13);
  Generator igen(irng, types);
  const bool use_string_fns = irng.random() < 0.3;
  // In some seeds one literal goes to most of the calls, so that a unit
  // passes it at several calls of one function, which -O shares through
  // a stub. Those choices come from `rrng`, so `irng`'s draws stay where
  // they were.
  py_random::Random rrng(seed * 49979687 + 29);
  const bool repeat = rrng.random() < 0.4;
  const std::string repeated = rrng.choice(kStrings);
  auto literal = [&]() {
    std::string s = irng.choice(kStrings);
    if (repeat && rrng.random() < 0.7) s = repeated;
    return s;
  };
  py_random::Random wrng(seed * 15485863 + 41);
  // Some calls run between `__c6502_php(); __c6502_sei();` and
  // `__c6502_plp();`, so that the callee's return address sits on a
  // pushed status register and the caller's values live across the
  // builtins. Those choices come from a stream of their own.
  py_random::Random prng(seed * 32452843 + 47);
  std::set<int> with_string;
  std::set<int> walks;
  std::set<int> requires_self;
  for (int i = 0; i < n; ++i) {
    if (reg_ok(i) && !pointer_called(i) && irng.random() < 0.3) {
      if (wrng.random() < 0.5) {
        walks.insert(i);
        if (wrng.random() < 0.5) requires_self.insert(i);
      }
      std::vector<Param>& params = sigs[i].params;
      const Param ps{kString, "ps"};
      if (irng.random() < 0.5) {
        params.insert(params.begin(), ps);
      } else {
        params.push_back(ps);
      }
      with_string.insert(i);
    }
  }
  // Some functions take a `bool` parameter `pc` in the carry flag. A
  // stream of its own picks those functions, the place of `pc` among
  // their parameters, and the arguments passed for it.
  py_random::Random cprng(seed * 86028121 + 53);
  Generator cgen(cprng, types);
  std::set<int> with_carry;
  for (int i = 0; i < n; ++i) {
    if (reg_ok(i) && !pointer_called(i) && cprng.random() < 0.3) {
      std::vector<Param>& params = sigs[i].params;
      const auto at = static_cast<std::ptrdiff_t>(cprng.randint(0, static_cast<Int>(params.size())));
      params.insert(params.begin() + at, Param{"bool", "pc"});
      with_carry.insert(i);
    }
  }
  auto carry_arg = [&](const std::vector<std::string>& vars) -> std::string {
    const double r = cprng.random();
    if (r < 0.25) return "true";
    if (r < 0.5) return "false";
    return "(" + cgen.expr(vars, 1) + ") > " + decimal(cprng.randint(0, 100));
  };

  // `preserves_x` and `preserves_y` come from a stream of their own as
  // well. X is left out for a 2-byte result, whose high byte comes back
  // in X, both are left out for `struct s4`, whose 3 bytes come back in
  // A, X, and Y, and for a function with an inline string, which can't
  // save a register.
  py_random::Random xyrng(seed * 86028121 + 31);
  std::vector<std::string> promises(n);
  for (int i = 0; i < n; ++i) {
    if (with_string.count(i) != 0 || xyrng.random() >= 0.3) continue;
    const std::string& ret = sigs[i].ret;
    const bool x_ok = aggregate_of(ret) == nullptr && (ret == "bool" || size.at(ret) != 2);
    const double pick = xyrng.random();
    if (ret == "struct s4") continue;
    if (!x_ok || pick < 0.4) {
      promises[i] = "[[c6502::preserves_y]] ";
    } else if (pick < 0.7) {
      promises[i] = "[[c6502::preserves_x]] ";
    } else {
      promises[i] = "[[c6502::preserves_x, c6502::preserves_y]] ";
    }
  }

  // The `[[c6502::inline_arg]]` value parameters come from a stream of
  // their own too. A function that -O gives zp_abi, that isn't called
  // through a pointer, and that takes neither a string nor a carry may
  // mark one of its integer parameters, some with `self_contained`.
  // Most calls pass a constant for it, which follows the JSR, and the
  // others an expression, which the call writes into the parameter's
  // slot. Such a function may also take `preserves_x` or `preserves_y`.
  py_random::Random vrng(seed * 86028121 + 59);
  std::map<int, std::string> value_param;
  std::set<int> value_self;
  for (int i = 0; i < n; ++i) {
    if (!reg_ok(i) || pointer_called(i) || with_string.count(i) != 0 ||
        with_carry.count(i) != 0 || vrng.random() >= 0.3) {
      continue;
    }
    std::vector<std::string> names;
    for (const Param& p : sigs[i].params) {
      if (kSize.count(p.type) != 0 && p.name != "py") names.push_back(p.name);
    }
    if (names.empty()) continue;
    value_param[i] = vrng.choice(names);
    if (vrng.random() < 0.3) value_self.insert(i);
  }
  auto is_value = [&](int i, const Param& p) {
    const auto it = value_param.find(i);
    return it != value_param.end() && it->second == p.name;
  };
  // The tail calls through a pointer come from a stream of their own, and
  // add to the program without changing what was there. In some seeds the
  // function called through a pointer gets two wrappers that end by
  // calling it through a pointer, `tail_g` through the global `gp`, which
  // main sets, and `tail_p` through its parameter. `tail_g` has no frame
  // to tear down, so -O makes its call a `JMP (addr)`. Main calls both,
  // and `tail_v`, which jumps through `gv`, a pointer in zero page.
  py_random::Random trng(seed * 86028121 + 17);
  const int pointee = n - 1;
  const bool use_tail =
      use_ptr_fn && aggregate_of(sigs[pointee].ret) == nullptr && trng.random() < 0.6;
  std::vector<std::string> tail_lines;
  if (use_tail) {
    std::vector<std::string> ptypes;
    std::vector<std::string> targs;
    for (const Param& p : sigs[pointee].params) {
      ptypes.push_back(p.type);
      targs.push_back(p.type == kPointer ? "&tbox"
                                         : "(" + p.type + ")" + decimal(trng.randint(0, 300)));
    }
    const std::string& ret = sigs[pointee].ret;
    const std::string sig = "(" + (ptypes.empty() ? std::string("void") : join(ptypes, ", ")) + ")";
    out.push_back("int tbox = 9;");
    out.push_back("unsigned char tcount;");
    out.push_back(ret + " (*gp)" + sig + ";");
    out.push_back("typedef void (*tail_fn)(void);");
    out.push_back("tail_fn gv [[c6502::zeropage]];");
    tail_lines = {
        ret + " tail_g(void) { return gp(" + join(targs, ", ") + "); }",
        ret + " tail_p(" + ret + " (*f)" + sig + ") { return f(" + join(targs, ", ") + "); }",
        "void bump_v(void) { tcount += 7; }",
        "void tail_v(void) { gv(); }",
    };
  }

  std::vector<std::string> lines;
  if (use_string_fns) lines.push_back(kStringFns);
  if (use_rec) lines.push_back(saved_rec ? kRecSaved : kRec);
  for (int i = n - 1; i >= 0; --i) {
    const std::vector<Param>& params = sigs[i].params;
    std::vector<std::string> decl;
    int reg_bytes = 0;
    for (const Param& p : params) {
      if (p.type == kString) {
        decl.push_back(p.type + p.name +
                       (requires_self.count(i) != 0 ? " [[c6502::inline_arg(text, self_contained)]]"
                                                    : " [[c6502::inline_arg(text)]]"));
        continue;
      }
      if (p.name == "pc") {
        decl.push_back("bool pc [[c6502::in_carry]]");
        continue;
      }
      std::string q;
      if (reg_ok(i) && p.type != kPointer && p.name != "py" && reg_bytes + size.at(p.type) <= 2 &&
          rng.random() < 0.4) {
        q = "register ";
        reg_bytes += size.at(p.type);
      }
      if (is_value(i, p)) {
        decl.push_back(p.type + " " + p.name +
                       (value_self.count(i) != 0 ? " [[c6502::inline_arg(self_contained)]]"
                                                 : " [[c6502::inline_arg]]"));
        continue;
      }
      decl.push_back(q + p.type + " " + p.name);
    }
    std::vector<std::string> body;
    std::vector<std::string> vars;
    for (const Param& p : params) {
      if (p.type != kPointer && p.type != kString && p.name != "py" && p.name != "pc") {
        vars.push_back(p.name);
      }
    }
    vars.insert(vars.end(), globals.begin(), globals.end());
    const int n_locals = static_cast<int>(rng.randint(1, 4));
    for (int k = 0; k < n_locals; ++k) {
      const std::string t = gen.type();
      body.push_back("    " + t + " l" + std::to_string(k) + " = " + gen.expr(vars, 2) + ";");
      vars.push_back("l" + std::to_string(k));
    }
    if (reg_ok(i) && rng.random() < 0.3) {
      body.push_back("    register unsigned char ry = (unsigned char)(l0);");
      vars.push_back("ry");
    }
    if (has_pointer(params)) {
      body.push_back("    *pp += (int)(" + gen.expr(vars, 1) + ");");
      vars.push_back("(*pp)");
    }
    if (with_py.count(i) != 0) {
      body.push_back("    l0 += py + (" + ygen.expr(vars, 1) + ");");
    }
    if (with_carry.count(i) != 0) {
      body.push_back("    l0 += pc ? (" + cgen.expr(vars, 1) + ") : " + decimal(cprng.randint(0, 9)) + ";");
    }
    // A function that doesn't read its string still moves its return
    // address past it.
    if (with_string.count(i) != 0) {
      const bool reads = irng.random() < 0.8;
      if (walks.count(i) != 0) {
        body.push_back("    for (; *ps; ++ps) l0 += (unsigned char)*ps;");
      } else if (reads) {
        body.push_back("    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;");
      }
    }
    if (use_string_fns && irng.random() < 0.4) {
      body.push_back("    " + irng.choice(locals_of(vars)) + " += ssum(" + literal() +
                     ", (unsigned char)(" + igen.expr(vars, 1) + ")) ^ sfwd((unsigned char)(" +
                     igen.expr(vars, 1) + "), " + literal() + ");");
    }
    for (int j : calls[i]) {
      const std::string fj = "f" + std::to_string(j);
      const std::vector<Param>& cparams = sigs[j].params;
      const bool needs_box = has_pointer(cparams);
      const std::string box = "box" + std::to_string(j);
      if (needs_box) body.push_back("    int " + box + " = (int)(l0);");
      std::vector<std::string> args;
      for (const Param& p : cparams) {
        args.push_back(p.type == kPointer  ? "&" + box
                       : p.type == kString ? literal()
                       : p.name == "py"    ? ygen.expr(vars, 1)
                       : p.name == "pc"    ? carry_arg(vars)
                                           : gen.expr(vars, 1));
        if (is_value(j, p) && vrng.random() < 0.7) {
          const int bytes = size.at(p.type);
          args.back() = std::to_string(static_cast<long long>(
              vrng.randint(0, bytes == 1 ? 127 : bytes == 2 ? 32767 : 1000000)));
        }
      }
      std::string call = fj + "(" + join(args, ", ") + ")";
      if (pointer_called(j)) {
        std::vector<std::string> ptypes;
        for (const Param& p : cparams) ptypes.push_back(p.type);
        body.push_back("    " + sigs[j].ret + " (*fp)(" + join(ptypes, ", ") + ") = " + fj + ";");
        call = "fp(" + join(args, ", ") + ")";
      }
      const std::string dst = rng.choice(locals_of(vars));
      const bool masked = prng.random() < 0.15;
      if (masked) body.push_back("    __c6502_php(); __c6502_sei();");
      if (const Aggregate* agg = aggregate_of(sigs[j].ret)) {
        // The draw from `rng` is the one a scalar call makes here, so the
        // rest of the program is the same as with a scalar return.
        const std::string t = "t" + std::to_string(n_temps++);
        if (rng.random() < 0.3) {
          body.push_back("    for (int it = 0; it < 3; it++) { " + agg->type + " " + t + " = " + call +
                         "; " + dst + " += " + member_sum(*agg, t) + " + it; }");
        } else if (srng.random() < 0.5) {
          body.push_back("    " + dst + " ^= (" + call + ")." + srng.choice(agg->members).name + ";");
        } else {
          body.push_back("    " + agg->type + " " + t + " = " + call + ";");
          body.push_back("    " + dst + " ^= " + member_sum(*agg, t) + ";");
        }
      } else if (carry.count(j) != 0 && crng.random() < 0.5) {
        body.push_back("    if (" + call + ") " + dst + " += 3; else " + dst + " ^= 5;");
      } else if (rng.random() < 0.3) {
        body.push_back("    for (int it = 0; it < 3; it++) " + dst + " += (" + call + ") + it;");
      } else {
        body.push_back("    " + dst + " ^= " + call + ";");
      }
      if (needs_box) body.push_back("    " + dst + " += " + box + ";");
      if (masked) body.push_back("    __c6502_plp();");
      if (!globals.empty() && rng.random() < 0.5) {
        body.push_back("    " + rng.choice(globals) + " += " + dst + ";");
      }
    }
    if (calls_rec[i]) {
      const std::string dst = rng.choice(locals_of(vars));
      body.push_back("    " + dst + " += rec(3, (int)(" + gen.expr(vars, 1) + "));");
    }
    // The first value is the expression a scalar return draws from `rng`,
    // and the values of an aggregate's other members come from `srng`, so
    // the draws from `rng` are the same as with a scalar return.
    const std::string value = gen.expr(vars, 2);
    if (const Aggregate* agg = aggregate_of(sigs[i].ret)) {
      const bool is_union = agg->type.rfind("union", 0) == 0;
      const std::size_t written = is_union ? 1 : agg->members.size();
      std::vector<std::string> values{value};
      for (std::size_t m = 1; m < written; ++m) values.push_back(sgen.expr(vars, 2));
      if (srng.random() < 0.3) {
        std::vector<std::string> inits;
        for (std::size_t m = 0; m < written; ++m) {
          inits.push_back("(" + agg->members[m].type + ")(" + values[m] + ")");
        }
        body.push_back("    return (" + agg->type + "){" + join(inits, ", ") + "};");
      } else {
        body.push_back("    " + agg->type + " r;");
        for (std::size_t m = 0; m < written; ++m) {
          body.push_back("    r." + agg->members[m].name + " = (" + agg->members[m].type + ")(" +
                         values[m] + ");");
        }
        body.push_back("    return r;");
      }
    } else {
      body.push_back("    return " + value + ";");
    }
    const std::string attr =
        (marked.count(i) != 0 ? "[[c6502::return_bool_in_carry]] " : "") + promises[i];
    const std::string params_text = decl.empty() ? "void" : join(decl, ", ");
    const std::string linkage = internal.count(i) != 0 ? "static " : "";
    lines.push_back(attr + linkage + sigs[i].ret + " f" + std::to_string(i) + "(" + params_text +
                    ") {");
    lines.insert(lines.end(), body.begin(), body.end());
    lines.push_back("}");
    if (i == pointee) lines.insert(lines.end(), tail_lines.begin(), tail_lines.end());
  }

  std::vector<std::string> pre;
  if (use_tail) {
    pre.push_back("    gp = f" + std::to_string(pointee) + ";");
    pre.push_back("    gv = bump_v;");
    pre.push_back("    tail_v();");
    pre.push_back("    tail_v();");
  }
  std::vector<std::string> margs;
  for (const Param& p : sigs[0].params) {
    if (p.type == kPointer) {
      pre.push_back("    int mbox = 5;");
      margs.push_back("&mbox");
    } else if (p.type == kString) {
      margs.push_back(literal());
    } else if (p.name == "py") {
      margs.push_back(decimal(yrng.randint(0, 300)));
    } else if (p.name == "pc") {
      margs.push_back(cprng.random() < 0.5 ? "true" : "false");
    } else {
      margs.push_back(decimal(rng.randint(0, 300)));
    }
  }
  std::vector<std::string> mix;
  for (std::size_t k = 0; k < globals.size(); ++k) mix.push_back("(long)g" + std::to_string(k));
  std::vector<std::string> all = out;
  all.insert(all.end(), lines.begin(), lines.end());
  all.push_back("int main(void) {");
  all.insert(all.end(), pre.begin(), pre.end());
  if (const Aggregate* agg = aggregate_of(sigs[0].ret)) {
    all.push_back("    " + agg->type + " m = f0(" + join(margs, ", ") + ");");
    all.push_back("    long r = " + member_sum(*agg, "m") + ";");
  } else {
    all.push_back("    long r = (long)f0(" + join(margs, ", ") + ");");
  }
  all.push_back("    r ^= " + join(mix, " ^ ") + ";");
  if (use_tail) {
    all.push_back("    r ^= (long)tail_g() ^ (long)tail_p(f" + std::to_string(pointee) +
                  ") ^ tcount;");
  }
  all.push_back("    return (int)(r ^ (r >> 16));");
  all.push_back("}");
  return {join(all, "\n") + "\n", std::nullopt};
}

}  // namespace c6502::fuzz::calls
