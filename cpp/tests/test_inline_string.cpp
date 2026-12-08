// `[[c6502::inline_arg(text)]]` (docs/attributes.md, "inline_arg"): the
// errors of each rule on the parameter, the argument, and the function,
// and the code of the caller and the callee under -O and without it.
// test_inline_string_sim.cpp runs the programs.
#include <algorithm>
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"

namespace {

namespace suite = c6502::suite;

suite::Error rejected(const std::string& src, bool optimize = true) {
  suite::Options o;
  o.optimize = optimize;
  return suite::compile_error(suite::Stage::kCodegen, src, o);
}

void check_error(const std::string& src, const std::string& type, const std::string& words,
                 bool optimize = true) {
  const suite::Error e = rejected(src, optimize);
  CHECK(e.type == type);
  CHECK_MESSAGE(suite::contains(e.message, words), e.message);
}

// Returns the `-S` text with each run of spaces and tabs made one space,
// so that a line reads as `JSR f`.
std::string compiled(const std::string& src, bool optimize = true) {
  std::string out;
  for (const char c : suite::codegen(src, optimize)) {
    const bool blank = c == ' ' || c == '\t';
    if (!(blank && !out.empty() && out.back() == ' ')) out += blank ? ' ' : c;
  }
  return out;
}

bool has_line(const std::vector<std::string>& body, const std::string& line) {
  for (const auto& l : body) {
    if (l == line) return true;
  }
  return false;
}

// A function whose loop steps `s` past the NUL, so it takes the helper
// form.
const std::string kSay =
    "unsigned char out[16];\n"
    "unsigned char n;\n"
    "void say(const char *s [[c6502::inline_arg(text)]]) {\n"
    "    for (unsigned char c; (c = *s++) != 0;) out[n++] = c;\n"
    "}\n";

// A function that meets the rule of the self-contained form, since it
// changes `s` only with `++` and returns right after the test that finds
// the NUL.
const std::string kPut =
    "unsigned char out[16];\n"
    "unsigned char n;\n"
    "void put(const char *s [[c6502::inline_arg(text)]]) {\n"
    "    for (; *s; ++s) out[n++] = *s;\n"
    "}\n";

std::string self_contained(const std::string& body, const std::string& params = "const char *s") {
  return "unsigned char out[16];\nunsigned char n;\n[[noreturn]] void die(void);\n"
         "void f(" + params + " [[c6502::inline_arg(text, self_contained)]]) {\n" + body +
         "}\nint main(void) { f(\"AB\"); return n; }\n";
}

}  // namespace

TEST_CASE("inline_string: inline_arg takes text and self_contained") {
  check_error("void f(const char *s [[c6502::inline_arg(1)]]);", "ParserError",
              "takes `text`, `self_contained`, or both; saw 1");
  check_error("void f(const char *s [[c6502::inline_arg(text, helpers)]]);", "ParserError",
              "saw text,helpers");
  check_error("void f(const char *s [[c6502::inline_arg(text, text)]]);", "ParserError",
              "each of them once");
  check_error("void f(const char *s [[c6502::inline_arg(text self_contained)]]);", "ParserError",
              "names separated by commas");
  check_error("void f(const char *s [[c6502::inline_arg(\"text\")]]);", "ParserError",
              "takes `text`, `self_contained`, or both");
  // Names are arguments of inline_arg alone.
  check_error("[[c6502::section(text)]] void f(void);", "ParserError",
              "has to be one integer constant or one string literal");
  // The order of the names doesn't matter.
  CHECK(suite::contains(compiled(self_contained("    for (; *s; ++s) out[n++] = *s;\n")), "PLA"));
  CHECK(suite::contains(
      compiled("void f(const char *s [[c6502::inline_arg(self_contained, text)]]) {"
               " while (*s) ++s; }\nint main(void) { f(\"A\"); return 0; }\n"),
      "PLA"));
}

TEST_CASE("inline_string: inline_string is spelled inline_arg(text)") {
  check_error("void f(const char *s [[c6502::inline_string]]);", "ParserError",
              "`[[c6502::inline_string]]` is spelled `[[c6502::inline_arg(text)]]`");
  check_error("void f(const char *s [[c6502::inline_string(self_contained)]]);", "ParserError",
              "`inline_arg(text, self_contained)`");
}

TEST_CASE("inline_string: the self-contained form pulls the return address and pushes the NUL's") {
  const std::string text = compiled(self_contained("    for (; *s; ++s) out[n++] = *s;\n"));
  const auto f = suite::function_body(text, "f");
  CHECK(f.front() == "PLA");
  CHECK(f.back() == "RTS");
  CHECK(f[f.size() - 2] == "PHA");
  CHECK(std::count(f.begin(), f.end(), "PLA") == 2);
  CHECK(std::count(f.begin(), f.end(), "PHA") == 2);
  CHECK_FALSE(suite::contains(text, "inline_str_"));
  // The callers are the same as for the helper form.
  const auto main_body = suite::function_body(text, "main");
  CHECK(has_line(main_body, "JSR f"));
  CHECK(has_line(main_body, "DC.B $41, $42, $00"));
}

TEST_CASE("inline_string: -O takes the self-contained form when every function of the unit meets the rule") {
  const std::string alone = compiled(kPut + "int main(void) { put(\"AB\"); put(\"C\"); return n; }\n");
  CHECK_FALSE(suite::contains(alone, "inline_str_"));
  CHECK(suite::function_body(alone, "put").front() == "PLA");
  // `say` steps `s` past the NUL, so the helpers are linked, and `put`
  // uses them too, since that form is smaller.
  const std::string mixed = compiled(kPut +
                                     "void say(const char *s [[c6502::inline_arg(text)]]) {\n"
                                     "    for (unsigned char c; (c = *s++) != 0;) out[n++] = c;\n"
                                     "}\n"
                                     "int main(void) { put(\"AB\"); say(\"C\"); return n; }\n");
  CHECK(suite::function_body(mixed, "put").front() == "JSR inline_str_arg");
  CHECK(suite::function_body(mixed, "say").front() == "JSR inline_str_arg");
  // `self_contained` holds `put` to its form whatever `say` does.
  std::string required = kPut + "void say(const char *s [[c6502::inline_arg(text)]]) {\n"
                                "    for (unsigned char c; (c = *s++) != 0;) out[n++] = c;\n"
                                "}\n"
                                "int main(void) { put(\"AB\"); say(\"C\"); return n; }\n";
  const std::string attr = "[[c6502::inline_arg(text)]]";
  required.replace(required.find(attr), attr.size(),
                   "[[c6502::inline_arg(text, self_contained)]]");
  const std::string held = compiled(required);
  CHECK(suite::function_body(held, "put").front() == "PLA");
  CHECK(suite::function_body(held, "say").front() == "JSR inline_str_arg");
}

TEST_CASE("inline_string: self_contained accepts the bodies whose returns follow a test that found the NUL") {
  const std::vector<std::string> bodies = {
      // The test in a `while`, a `for`, and a `do`, and a `++` before
      // the test.
      "    while (*s) { out[n++] = *s; ++s; }\n",
      "    while (*s) out[n++] = *s++;\n",
      "    for (; *s != 0; s++) out[n++] = *s;\n",
      "    if (!*s) return;\n    do { out[n++] = *s; ++s; } while (*s);\n",
      // The byte in a local, tested later, and `s[0]`.
      "    unsigned char c;\n    while ((c = (unsigned char)*s) != 0) { out[n++] = c; ++s; }\n",
      "    for (;;) {\n        unsigned char c = *s;\n        if (c == 0) return;\n"
      "        out[n++] = c;\n        ++s;\n    }\n",
      "    while (s[0] != 0) ++s;\n",
      // A `return` in the loop, after a test of its own, and a `goto`.
      "    for (;;) { if (*s == 0) return; if (*s == 'Q') { out[0] = 1; } ++s; }\n",
      "again:\n    if (*s) { ++s; goto again; }\n",
      // A `switch` on the byte whose `case 0` returns.
      "    for (;;) {\n        switch (*s) {\n        case 0: return;\n"
      "        default: out[n++] = *s; break;\n        }\n        ++s;\n    }\n",
      // A call of a noreturn function ends its path.
      "    if (n > 9) die();\n    while (*s) ++s;\n",
      // A body that never returns.
      "    out[0] = *s;\n    for (;;) {}\n",
  };
  for (const auto& body : bodies) {
    for (const bool optimize : {false, true}) {
      INFO(body << "optimize=" << optimize);
      CHECK_NOTHROW(suite::codegen(self_contained(body), optimize));
    }
  }
}

TEST_CASE("inline_string: self_contained names the return the proof fails at") {
  struct Case {
    std::string body;
    std::string words;
  };
  const std::vector<Case> cases = {
      {"    while (*s++) n++;\n", "control can reach the end of the body on a path"},
      {"    while (*s) { ++s; }\n    ++s;\n", "control can reach the end of the body"},
      {"    if (n) return;\n    while (*s) ++s;\n",
       "its first `return` statement, counting from the top of the body, is reached"},
      {"    while (*s) { if (*s == 'X') return; ++s; }\n", "its first `return` statement"},
      {"    while (*s) ++s;\n    if (n) return;\n    for (;;) {}\n", ""},
      {"    while (*s && n < 9) { ++s; n++; }\n", "control can reach the end of the body"},
      {"    s = s + 1;\n    while (*s) ++s;\n", "it assigns to `s`"},
      {"    s += 1;\n    while (*s) ++s;\n", "it changes `s` with a compound assignment"},
      {"    --s;\n    while (*s) ++s;\n", "it decrements `s`"},
      {"    const char **p = &s;\n    while (**p) ++s;\n", "it takes the address of `s`"},
      {"    const char *q = s;\n    while (*q) ++q;\n", "control can reach the end of the body"},
      {"    unsigned char c = *s;\n    ++s;\n    if (c == 0) return;\n    while (*s) ++s;\n",
       "its first `return` statement"},
  };
  for (const auto& c : cases) {
    for (const bool optimize : {false, true}) {
      INFO(c.body << "optimize=" << optimize);
      if (c.words.empty()) {
        CHECK_NOTHROW(suite::codegen(self_contained(c.body), optimize));
        continue;
      }
      check_error(self_contained(c.body), "TypeCheckError", c.words, optimize);
      check_error(self_contained(c.body), "TypeCheckError",
                  "has `[[c6502::inline_arg(text, self_contained)]]`", optimize);
    }
  }
  // A function that passes the string on has to leave the return address
  // on the stack.
  check_error(kPut + "void g(const char *s [[c6502::inline_arg(text, self_contained)]]) {\n"
                     "    if (*s == 'A') { put(s); return; }\n"
                     "    out[0] = *s;\n"
                     "}\n",
              "TypeCheckError", "it passes `s` on to `put`");
  // A function that only passes its string on has no form to take.
  CHECK_NOTHROW(suite::codegen(kPut + "void g(const char *s [[c6502::inline_arg(text, self_contained)]]) {\n"
                                      "    out[0] = 1;\n"
                                      "    put(s);\n"
                                      "}\n"
                                      "int main(void) { g(\"A\"); return 0; }\n",
                               true));
}

TEST_CASE("inline_string: the argument on any declaration applies to the definition") {
  check_error("void f(const char *s [[c6502::inline_arg(text, self_contained)]]);\n"
              "void f(const char *s [[c6502::inline_arg(text)]]) { while (*s++) {} }\n",
              "TypeCheckError", "control can reach the end of the body");
  const std::string text = compiled("unsigned char n;\n"
                                    "void f(const char *s [[c6502::inline_arg(text, self_contained)]]);\n"
                                    "void f(const char *s [[c6502::inline_arg(text)]]) { while (*s) { n++; ++s; } }\n"
                                    "void g(const char *s [[c6502::inline_arg(text)]]) { while (*s++) n++; }\n"
                                    "int main(void) { f(\"A\"); g(\"B\"); return n; }\n");
  CHECK(suite::function_body(text, "f").front() == "PLA");
  CHECK(suite::function_body(text, "g").front() == "JSR inline_str_arg");
}

TEST_CASE("inline_string: -O chooses a static function in the self-contained form when that pays") {
  // Four calls save 16 bytes. The helper form spends 6 bytes and the
  // helpers' 55, and the self-contained form 14, so `show` is chosen in
  // the self-contained form.
  std::string calls;
  for (int k = 0; k < 4; ++k) calls += "    show(\"M" + std::to_string(k) + "\");\n";
  const std::string text =
      compiled("unsigned char out[8];\nunsigned char n;\n"
               "static void show(const char *s) { while (*s) { out[n++] = *s; ++s; } }\n"
               "int main(void) {\n" + calls + "    return n;\n}\n");
  CHECK(suite::contains(text, "DC.B $4D, $33, $00"));
  CHECK(suite::function_body(text, "show").front() == "PLA");
  CHECK_FALSE(suite::contains(text, "inline_str_"));
  // Three calls save 12 bytes, fewer than either form spends.
  std::string three;
  for (int k = 0; k < 3; ++k) three += "    show(\"M" + std::to_string(k) + "\");\n";
  const std::string few =
      compiled("unsigned char out[8];\nunsigned char n;\n"
               "static void show(const char *s) { while (*s) { out[n++] = *s; ++s; } }\n"
               "int main(void) {\n" + three + "    return n;\n}\n");
  CHECK(suite::contains(few, "str@0"));
  CHECK_FALSE(suite::contains(few, "PLA"));
}

TEST_CASE("inline_string: the attribute goes on a parameter alone") {
  check_error("void f(register const char *s [[c6502::inline_arg(text)]]);", "ParserError",
              "a `register` parameter arrives in a register");
  check_error("void f(const char *s [[c6502::inline_arg(text), c6502::in_x]]);", "ParserError",
              "a parameter takes one attribute");
  check_error("[[c6502::inline_arg(text)]] void f(const char *s);", "ParserError",
              "goes on the parameter whose argument follows the JSR");
  check_error("const char *p [[c6502::inline_arg(text)]];", "ParserError",
              "goes on a function's parameter");
}

TEST_CASE("inline_string: the parameter is one pointer to a const character type") {
  check_error("void f(const char *a [[c6502::inline_arg(text)]], const char *b [[c6502::inline_arg(text)]]);",
              "TypeCheckError", "only one string can follow the JSR");
  check_error("void f(int x [[c6502::inline_arg(text)]]);", "TypeCheckError",
              "has to be a pointer to const char, const signed char, or const unsigned char");
  check_error("void f(char *s [[c6502::inline_arg(text)]]);", "TypeCheckError",
              "has to be a pointer to const char");
  check_error("void f(const int *s [[c6502::inline_arg(text)]]);", "TypeCheckError",
              "has to be a pointer to const char");
  // `unsigned char` and `signed char` are allowed, and a const pointer.
  CHECK(suite::contains(compiled("void f(const unsigned char *const s [[c6502::inline_arg(text)]]) {}\n"
                                 "int main(void) { f((const unsigned char *)\"AB\"); return 0; }\n"),
                        "JSR f"));
}

TEST_CASE("inline_string: not on main, and every declaration agrees") {
  check_error("int main(const char *s [[c6502::inline_arg(text)]]) { return 0; }", "TypeCheckError",
              "`main` can't have an `[[c6502::inline_arg(text)]]` parameter");
  check_error("void f(const char *s);\nvoid f(const char *s [[c6502::inline_arg(text)]]) {}\n",
              "TypeCheckError", "disagree on `[[c6502::inline_arg(text)]]`");
  check_error("void f(const char *s [[c6502::inline_arg(text)]]);\nvoid f(const char *s) {}\n",
              "TypeCheckError", "disagree on `[[c6502::inline_arg(text)]]`");
}

TEST_CASE("inline_string: every argument is a string literal with no NUL before its end") {
  check_error(kSay + "const char *msg = \"HI\";\nint main(void) { say(msg); return 0; }\n",
              "TypeCheckError", "has to be a string literal");
  check_error(kSay + "char buf[4];\nint main(void) { say(buf); return 0; }\n", "TypeCheckError",
              "has to be a string literal");
  check_error(kSay + "int main(void) { say((const char[]){'A', 0}); return 0; }\n",
              "TypeCheckError", "has to be a string literal");
  check_error(kSay + "int main(void) { say(\"A\\0B\"); return 0; }\n", "TypeCheckError",
              "holds a NUL before its end");
}

TEST_CASE("inline_string: the function's address can't be taken") {
  check_error(kSay + "int main(void) { void (*p)(const char *) = say; p(\"A\"); return 0; }\n",
              "TypeCheckError", "can't take the address of `say`");
  check_error(kSay + "int main(void) { return say != 0; }\n", "TypeCheckError",
              "can't take the address of `say`");
}

TEST_CASE("inline_string: the function's own string passes on only as its last action") {
  check_error(kSay +
                  "void twice(const char *s [[c6502::inline_arg(text)]]) { say(s); say(s); }\n",
              "TypeCheckError", "other than as its last action");
  check_error(kSay +
                  "void skip(const char *s [[c6502::inline_arg(text)]]) { s++; say(s); }\n",
              "TypeCheckError", "can't change the parameter");
  check_error(kSay +
                  "void loop(const char *s [[c6502::inline_arg(text)]]) {\n"
                  "    for (int i = 0; i < 2; i++) say(s);\n"
                  "}\n",
              "TypeCheckError", "other than as its last action");
  // The string passed to an ordinary pointer parameter is fine anywhere.
  CHECK(suite::contains(compiled(kSay +
                                 "void put(const char *p) { out[0] = *p; }\n"
                                 "void both(const char *s [[c6502::inline_arg(text)]]) { put(s); }\n"
                                 "int main(void) { both(\"Q\"); return out[0]; }\n"),
                        "JSR inline_str_arg"));
}

TEST_CASE("inline_string: a call under a case or default label followed by return passes the string on") {
  const std::string text = compiled(kSay +
                                    "void shout(const char *s [[c6502::inline_arg(text)]]) { out[1] = *s; }\n"
                                    "void pick(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {\n"
                                    "    switch (k) {\n"
                                    "    case 1:\n"
                                    "        say(s);\n"
                                    "        return;\n"
                                    "    default:\n"
                                    "        shout(s);\n"
                                    "        return;\n"
                                    "    }\n"
                                    "}\n"
                                    "int main(void) { pick(1, \"A\"); return out[0]; }\n");
  const auto pick = suite::function_body(text, "pick");
  CHECK(suite::tail_calls(text, "pick", "say"));
  CHECK(suite::tail_calls(text, "pick", "shout"));
  CHECK_FALSE(has_line(pick, "JSR inline_str_ret"));
  // A call that ends the last case of a switch that ends the function is
  // its last action too, though the switch's break label, where the
  // dispatch goes when no case matches, comes between it and the return.
  const auto last = suite::function_body(
      compiled(kSay +
               "void last(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {\n"
               "    switch (k) {\n"
               "    case 1:\n"
               "        say(s);\n"
               "    }\n"
               "}\n"
               "int main(void) { last(1, \"A\"); return out[0]; }\n"),
      "last");
  CHECK(has_line(last, "JMP say"));
  // A call in a case that falls through into the next one isn't the
  // function's last action.
  check_error(kSay +
                  "void fall(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {\n"
                  "    switch (k) {\n"
                  "    case 1:\n"
                  "        say(s);\n"
                  "    case 2:\n"
                  "        out[3] = 1;\n"
                  "    }\n"
                  "}\n",
              "TypeCheckError", "other than as its last action");
}

TEST_CASE("inline_string: a call that ends a branch of an if at the end passes the string on") {
  // The other path reaches the return that the call's path skips, so the
  // label of that return follows the call in the TAC.
  const std::string text = compiled(kSay +
                                    "void shout(const char *s [[c6502::inline_arg(text)]]) { out[1] = *s; }\n"
                                    "void only(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {\n"
                                    "    if (k) say(s);\n"
                                    "}\n"
                                    "void both(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {\n"
                                    "    if (k) say(s); else shout(s);\n"
                                    "}\n"
                                    "int main(void) { only(1, \"A\"); both(0, \"B\"); return out[0]; }\n");
  const auto only = suite::function_body(text, "only");
  CHECK(suite::tail_calls(text, "only", "say"));
  CHECK(has_line(only, "JSR inline_str_ret"));
  const auto both = suite::function_body(text, "both");
  CHECK(suite::tail_calls(text, "both", "say"));
  CHECK(suite::tail_calls(text, "both", "shout"));
  CHECK_FALSE(has_line(both, "JSR inline_str_ret"));
}

TEST_CASE("inline_string: a function that can't have zp_abi under -O is an error") {
  check_error("int down(const char *s [[c6502::inline_arg(text)]], int k) {\n"
              "    return k == 0 ? *s : down(\"X\", k - 1);\n"
              "}\n"
              "int main(void) { return down(\"A\", 2); }\n",
              "AbiSelectionError", "declares an `inline_arg(text)` parameter");
}

TEST_CASE("inline_string: a call passing the string on that can't become a JMP is an error") {
  // The conversion of `say_n`'s byte to `int` comes between the call and
  // the return.
  check_error("unsigned char say_n(const char *s [[c6502::inline_arg(text)]]) { return *s; }\n"
              "int wide(const char *s [[c6502::inline_arg(text)]]) { return say_n(s); }\n"
              "int main(void) { return wide(\"A\"); }\n",
              "AbiSelectionError", "couldn't become a `JMP`");
}

TEST_CASE("inline_string: a routine at a fixed address needs zp_abi") {
  check_error("[[c6502::address(0xD200)]] void rom(const char *s [[c6502::inline_arg(text)]]);\n"
              "int main(void) { rom(\"A\"); return 0; }\n",
              "AbiSelectionError", "`inline_arg(text)` parameter but no `[[c6502::zp_abi]]`");
}

TEST_CASE("inline_string: without -O, passing the string on to a routine at a fixed address is an error") {
  check_error("[[c6502::zp_abi, c6502::address(0xD200)]] void rom(const char *s [[c6502::inline_arg(text)]]);\n"
              "void fwd(const char *s [[c6502::inline_arg(text)]]) { rom(s); }\n"
              "int main(void) { fwd(\"A\"); return 0; }\n",
              "AbiSelectionError", "compile with -O", false);
}

TEST_CASE("inline_string: the caller puts the string after its JSR, and the callee returns past it") {
  const std::string text = compiled(kSay + "int main(void) { say(\"AB\"); say(\"\"); return n; }\n");
  const auto main_body = suite::function_body(text, "main");
  CHECK(has_line(main_body, "JSR say"));
  CHECK(has_line(main_body, "DC.B $41, $42, $00"));
  CHECK(has_line(main_body, "DC.B $00"));
  // No address of a literal is loaded, and the literals' statics are gone.
  CHECK_FALSE(suite::contains(text, "str@"));
  const auto say = suite::function_body(text, "say");
  CHECK(say.front() == "JSR inline_str_arg");
  CHECK(has_line(say, "JSR inline_str_ret"));
  CHECK(say.back() == "RTS");
  CHECK_FALSE(has_line(say, "JMP inline_str_ret"));
}

TEST_CASE("inline_string: the other parameters take A, X, and Y as if the string weren't there") {
  const std::string text = compiled(kSay +
                                    "void at(unsigned char c, unsigned char r, const char *s [[c6502::inline_arg(text)]]) {\n"
                                    "    out[14] = c; out[15] = r; say(s);\n"
                                    "}\n"
                                    "int main(void) { at(3, 4, \"Z\"); return out[14]; }\n");
  const auto main_body = suite::function_body(text, "main");
  CHECK(has_line(main_body, "LDA #$03"));
  CHECK(has_line(main_body, "LDX #$04"));
  CHECK(has_line(main_body, "JSR at"));
  CHECK(has_line(main_body, "DC.B $5A, $00"));
  // `at` reads `s` only to pass it on, so it doesn't call
  // `inline_str_arg`, and passes the string on by running on into `say`,
  // which leaves the return address where `say` reads it.
  const auto at = suite::function_body(text, "at");
  CHECK_FALSE(has_line(at, "JSR inline_str_arg"));
  CHECK(suite::tail_calls(text, "at", "say"));
}

TEST_CASE("inline_string: a call before the return moves the return address first and becomes a JMP") {
  const std::string text = compiled(kSay +
                                    "void tail(const char *s [[c6502::inline_arg(text)]]) {\n"
                                    "    out[0] = *s;\n"
                                    "    say(\"T\");\n"
                                    "}\n"
                                    "void last(void) { out[1] = 1; }\n"
                                    "void tail2(const char *s [[c6502::inline_arg(text)]]) {\n"
                                    "    out[2] = *s;\n"
                                    "    last();\n"
                                    "}\n"
                                    "int main(void) { tail(\"A\"); tail2(\"B\"); return out[0]; }\n");
  // A call with a string of its own stays a JSR.
  const auto tail = suite::function_body(text, "tail");
  CHECK(has_line(tail, "JSR say"));
  const auto tail2 = suite::function_body(text, "tail2");
  CHECK(has_line(tail2, "JSR inline_str_ret"));
  CHECK(suite::tail_calls(text, "tail2", "last"));
}

TEST_CASE("inline_string: a call of a noreturn function stays a JSR with its string") {
  const std::string text = compiled("unsigned char g;\n"
                                    "[[noreturn]] void die(const char *s [[c6502::inline_arg(text)]]) {\n"
                                    "    g = *s;\n"
                                    "    for (;;) {}\n"
                                    "}\n"
                                    "int main(void) { if (g) die(\"X\"); return 0; }\n");
  const auto main_body = suite::function_body(text, "main");
  CHECK(has_line(main_body, "JSR die"));
  CHECK(has_line(main_body, "DC.B $58, $00"));
  CHECK_FALSE(has_line(main_body, "JMP die"));
}

TEST_CASE("inline_string: without -O, calls between compiled functions pass a pointer") {
  const std::string text = compiled(kSay + "int main(void) { say(\"AB\"); return n; }\n", false);
  const auto main_body = suite::function_body(text, "main");
  CHECK(has_line(main_body, "JSR say"));
  CHECK_FALSE(has_line(main_body, "DC.B $41, $42, $00"));
  CHECK_FALSE(suite::contains(text, "inline_str_arg"));
}

TEST_CASE("inline_string: a routine at a fixed address takes its string after the JSR in both pipelines") {
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    const std::string text =
        compiled("[[c6502::zp_abi, c6502::address(0xD200)]]\n"
                 "unsigned char rom(const char *s [[c6502::inline_arg(text)]], unsigned char k [[c6502::in_x]]);\n"
                 "int main(void) { return rom(\"OK\", 7); }\n",
                 optimize);
    CHECK(suite::contains(text, "JSR rom"));
    CHECK(suite::contains(text, "$4F, $4B, $00"));
  }
}

TEST_CASE("inline_string: -O chooses a static function every call passes a literal to") {
  std::string calls;
  for (int k = 0; k < 20; ++k) calls += "    show(\"M" + std::to_string(k) + "\");\n";
  const std::string chosen =
      compiled("unsigned char out[8];\n"
               "static void show(const char *s) { out[0] = s[0]; out[1] = s[1]; }\n"
               "int main(void) {\n" + calls + "    return out[1];\n}\n");
  CHECK(suite::contains(chosen, "JSR inline_str_arg"));
  CHECK(suite::contains(chosen, "DC.B $4D, $31, $39, $00"));
  // Two calls don't pay for the helpers.
  const std::string few = compiled("unsigned char out[8];\n"
                                   "static void show(const char *s) { out[0] = s[0]; out[1] = s[1]; }\n"
                                   "int main(void) { show(\"A\"); show(\"B\"); return out[0]; }\n");
  CHECK_FALSE(suite::contains(few, "inline_str_arg"));
  // A call with anything but a literal, or an address taken, rules it out.
  const std::string mixed = compiled("unsigned char out[8];\nconst char *m = \"Q\";\n"
                                     "static void show(const char *s) { out[0] = s[0]; out[1] = s[1]; }\n"
                                     "int main(void) {\n" + calls + "    show(m);\n    return out[1];\n}\n");
  CHECK_FALSE(suite::contains(mixed, "inline_str_arg"));
  const std::string taken = compiled("unsigned char out[8];\n"
                                     "static void show(const char *s) { out[0] = s[0]; out[1] = s[1]; }\n"
                                     "void (*keep)(const char *) = show;\n"
                                     "int main(void) {\n" + calls + "    return out[1];\n}\n");
  CHECK_FALSE(suite::contains(taken, "inline_str_arg"));
  // A function with external linkage is never chosen.
  const std::string global = compiled("unsigned char out[8];\n"
                                      "void show(const char *s) { out[0] = s[0]; out[1] = s[1]; }\n"
                                      "int main(void) {\n" + calls + "    return out[1];\n}\n");
  CHECK_FALSE(suite::contains(global, "inline_str_arg"));
}

TEST_CASE("inline_string: -O counts the helpers as linked only when a function it defines calls one") {
  // Five calls save 20 bytes and `show` spends 6, and 14 bytes don't pay
  // for the helpers, so `show` is chosen only when they're in the
  // program already.
  std::string calls;
  for (int k = 0; k < 5; ++k) calls += "    show(\"M" + std::to_string(k) + "\");\n";
  const std::string show = "static void show(const char *s) { out[0] = s[0]; out[1] = s[1]; }\n";
  const std::string rom = "[[c6502::zp_abi, c6502::address(0xD200)]]\n"
                          "void rom(const char *s [[c6502::inline_arg(text)]]);\n";
  const auto chosen = [](const std::string& text) {
    return suite::function_body(text, "show").front() == "JSR inline_str_arg";
  };
  // A call of a routine at a fixed address with the attribute calls no
  // helper.
  CHECK_FALSE(chosen(compiled("unsigned char out[8];\n" + rom + show +
                              "int main(void) {\n" + calls + "    rom(\"R\");\n    return out[1];\n}\n")));
  // A function that only passes its string on calls no helper either.
  CHECK_FALSE(chosen(compiled("unsigned char out[8];\n" + rom + show +
                              "void fwd(const char *s [[c6502::inline_arg(text)]]) { rom(s); }\n"
                              "int main(void) {\n" + calls + "    fwd(\"F\");\n    return out[1];\n}\n")));
  // A function that reads its string calls both.
  CHECK(chosen(compiled("unsigned char out[8];\n" + show +
                        "void say(const char *s [[c6502::inline_arg(text)]]) { out[2] = s[0]; }\n"
                        "int main(void) {\n" + calls + "    say(\"S\");\n    return out[1];\n}\n")));
  // In a function whose body ends in a `for (;;)` with no `break`, and
  // whose one return comes right after the call that passes its string
  // on, control reaches no return that calls `inline_str_ret`.
  const std::string spin =
      "unsigned char out[8];\n" + rom + show +
      "void spin(const char *s [[c6502::inline_arg(text)]], unsigned char k) {\n"
      "    for (;;) {\n"
      "        if (k > 3) { rom(s); return; }\n"
      "        k++;\n"
      "    }\n"
      "}\n"
      "int main(void) {\n" + calls + "    spin(\"P\", 0);\n    return out[1];\n}\n";
  const std::string spun = compiled(spin);
  CHECK_FALSE(chosen(spun));
  CHECK_FALSE(suite::contains(spun, "inline_str_ret"));
  // A `while (1)` gives the same result when its body is a `switch` whose
  // `default` continues the loop and whose other case passes the string
  // on and returns.
  CHECK_FALSE(chosen(compiled(
      "unsigned char out[8];\n" + rom + show +
      "void spin(const char *s [[c6502::inline_arg(text)]], unsigned char k) {\n"
      "    while (1) {\n"
      "        switch (k) {\n"
      "        case 4: rom(s); return;\n"
      "        default: k++; continue;\n"
      "        }\n"
      "    }\n"
      "}\n"
      "int main(void) {\n" + calls + "    spin(\"P\", 0);\n    return out[1];\n}\n")));
}

TEST_CASE("inline_string: -O shares a literal passed at several calls through a stub") {
  const std::string text = compiled(kSay +
                                    "void at(unsigned char c, unsigned char r, const char *s [[c6502::inline_arg(text)]]) {\n"
                                    "    out[14] = c; out[15] = r; say(s);\n"
                                    "}\n"
                                    "void two(void) { say(\"MISS\"); out[1] = 2; say(\"MISS\"); }\n"
                                    "void last(void) { out[2] = 3; say(\"MISS\"); }\n"
                                    "int main(void) {\n"
                                    "    two(); last();\n"
                                    "    at(1, 2, \"MISS\"); at(3, 4, \"MISS\");\n"
                                    "    say(\"AB\"); n++; say(\"AB\");\n"
                                    "    return n;\n"
                                    "}\n");
  CHECK(suite::function_body(text, "say@str0") ==
        std::vector<std::string>{"JSR say", "DC.B $4D, $49, $53, $53, $00", "RTS"});
  const auto two = suite::function_body(text, "two");
  CHECK(std::count(two.begin(), two.end(), "JSR say@str0") == 1);
  CHECK(two.back() == "JMP say@str0");
  CHECK_FALSE(has_line(two, "DC.B $4D, $49, $53, $53, $00"));
  // A call that ends its function becomes a JMP, and the stub's RTS then
  // returns to that function's caller.
  CHECK(suite::function_body(text, "last").back() == "JMP say@str0");
  // `at` gets a stub of its own, since its callee differs, and its
  // arguments in A and X pass through the stub untouched.
  CHECK(suite::function_body(text, "at@str0") ==
        std::vector<std::string>{"JSR at", "DC.B $4D, $49, $53, $53, $00", "RTS"});
  const auto main_body = suite::function_body(text, "main");
  CHECK(has_line(main_body, "LDX #$02"));
  CHECK(std::count(main_body.begin(), main_body.end(), "JSR at@str0") == 2);
  // Two copies of a 3-byte literal take 12 bytes, and a stub would take
  // 13, so they stay after their calls.
  CHECK(std::count(main_body.begin(), main_body.end(), "DC.B $41, $42, $00") == 2);
  CHECK_FALSE(suite::contains(text, "say@str1"));
}

TEST_CASE("inline_string: a stub of a noreturn function ends with its string") {
  const std::string text = compiled("unsigned char g;\n"
                                    "[[noreturn]] void die(const char *s [[c6502::inline_arg(text)]]) {\n"
                                    "    g = *s;\n"
                                    "    for (;;) {}\n"
                                    "}\n"
                                    "void a(void) { if (g == 1) die(\"FAIL\"); g = 2; }\n"
                                    "void b(void) { if (g == 3) die(\"FAIL\"); g = 4; }\n"
                                    "int main(void) { a(); b(); return g; }\n");
  CHECK(suite::function_body(text, "die@str0") ==
        std::vector<std::string>{"JSR die", "DC.B $46, $41, $49, $4C, $00"});
}

TEST_CASE("inline_string: calls from functions in different sections don't share a stub") {
  const std::string text = compiled(kSay +
                                    "[[c6502::section(\".boot\")]] void boot(void) { say(\"MISS\"); }\n"
                                    "int main(void) { boot(); say(\"MISS\"); return n; }\n");
  CHECK_FALSE(suite::contains(text, "say@str"));
  CHECK(has_line(suite::function_body(text, "boot"), "DC.B $4D, $49, $53, $53, $00"));
  CHECK(has_line(suite::function_body(text, "main"), "DC.B $4D, $49, $53, $53, $00"));
}
