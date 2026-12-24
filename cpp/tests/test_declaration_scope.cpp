// Where a declared name's scope starts. An identifier's scope begins
// right after its declarator, and an enumeration constant's right after
// its enumerator (C23 §6.2.1p7), so an inner declaration's declarator
// still sees an outer declaration of the same name, and its initializer
// and what follows see the inner one. `kRows` pairs an outer name of
// each kind with an inner declaration of each kind, and uses the name in
// the inner declarator, in its initializer, and after it. Each row's
// value, or its rejection, is what clang 20 gives with `-std=c23`.
// clang's `int` has 4 bytes, so each `sizeof` that equals
// `sizeof(int)` is written as 99, which makes the value the same on
// both compilers.
#include <cstddef>
#include <iterator>
#include <span>
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

struct Row {
  const char* outer;
  const char* inner;
  const char* place;
  const char* source;
  int value;
  bool rejected;
};

const Row kRows[] = {
    {"object", "automatic", "declarator",
     R"~~(char N[3] = {5};
int main(void) { char N[(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))] = {1}; return sizeof N; }
)~~",
     3, false},
    {"object", "automatic", "initializer",
     R"~~(char N[3] = {5};
int main(void) { char N[5] = {(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))}; return N[0]; }
)~~",
     5, false},
    {"object", "automatic", "after",
     R"~~(char N[3] = {5};
int main(void) { char N[5] = {1}; return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
)~~",
     5, false},
    {"object", "static", "declarator",
     R"~~(char N[3] = {5};
int main(void) { static char N[(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))] = {1}; return sizeof N; }
)~~",
     3, false},
    {"object", "static", "initializer",
     R"~~(char N[3] = {5};
int main(void) { static char N[5] = {(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))}; return N[0]; }
)~~",
     5, false},
    {"object", "static", "after",
     R"~~(char N[3] = {5};
int main(void) { static char N[5] = {1}; return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
)~~",
     5, false},
    {"object", "extern", "declarator",
     R"~~(char N[3] = {5};
int main(void) { extern char N[(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))]; return sizeof N; }
)~~",
     3, false},
    {"object", "extern", "after",
     R"~~(char N[3] = {5};
int main(void) { extern char N[5]; return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
)~~",
     0, true},
    {"object", "parameter", "declarator",
     R"~~(char N[3] = {5};
static int g(char (*N)[(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))]) { return sizeof *N; }
int main(void) { return g(0); }
)~~",
     3, false},
    {"object", "parameter", "initializer",
     R"~~(char N[3] = {5};
static int g(char N, char (*b)[(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))]) { return sizeof *b; }
int main(void) { return g(9, 0); }
)~~",
     1, false},
    {"object", "parameter", "after",
     R"~~(char N[3] = {5};
static int g(char N) { return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
int main(void) { return g(9); }
)~~",
     1, false},
    {"object", "for-loop", "declarator",
     R"~~(char N[3] = {5};
int main(void) { for (char N[(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))] = {1};;) return sizeof N; }
)~~",
     3, false},
    {"object", "for-loop", "initializer",
     R"~~(char N[3] = {5};
int main(void) { for (char N[5] = {(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))};;) return N[0]; }
)~~",
     5, false},
    {"object", "for-loop", "after",
     R"~~(char N[3] = {5};
int main(void) { for (char N[5] = {1};;) return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
)~~",
     5, false},
    {"object", "constexpr", "declarator",
     R"~~(char N[3] = {5};
int main(void) { constexpr char N[(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))] = {1}; return sizeof N; }
)~~",
     3, false},
    {"object", "constexpr", "initializer",
     R"~~(char N[3] = {5};
int main(void) { constexpr char N = (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); return N; }
)~~",
     1, false},
    {"object", "constexpr", "after",
     R"~~(char N[3] = {5};
int main(void) { constexpr char N = 7; return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
)~~",
     1, false},
    {"object", "auto", "initializer",
     R"~~(char N[3] = {5};
int main(void) { auto N = (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); return N; }
)~~",
     0, true},
    {"object", "auto", "after",
     R"~~(char N[3] = {5};
int main(void) { auto N = (char)7; return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
)~~",
     1, false},
    {"object", "typedef", "declarator",
     R"~~(char N[3] = {5};
int main(void) { typedef char N[(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))]; return sizeof(N); }
)~~",
     3, false},
    {"object", "typedef", "after",
     R"~~(char N[3] = {5};
int main(void) { typedef char N[5]; return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
)~~",
     5, false},
    {"object", "enumerator", "initializer",
     R"~~(char N[3] = {5};
int main(void) { enum { N = (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)) }; return N; }
)~~",
     3, false},
    {"object", "enumerator", "after",
     R"~~(char N[3] = {5};
int main(void) { enum { N = 8 }; return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
)~~",
     99, false},
    {"typedef", "automatic", "declarator",
     R"~~(typedef char N[3];
int main(void) { char N[(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))] = {1}; return sizeof N; }
)~~",
     3, false},
    {"typedef", "automatic", "initializer",
     R"~~(typedef char N[3];
int main(void) { char N[5] = {(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))}; return N[0]; }
)~~",
     5, false},
    {"typedef", "automatic", "after",
     R"~~(typedef char N[3];
int main(void) { char N[5] = {1}; return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
)~~",
     5, false},
    {"typedef", "static", "declarator",
     R"~~(typedef char N[3];
int main(void) { static char N[(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))] = {1}; return sizeof N; }
)~~",
     3, false},
    {"typedef", "static", "initializer",
     R"~~(typedef char N[3];
int main(void) { static char N[5] = {(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))}; return N[0]; }
)~~",
     5, false},
    {"typedef", "static", "after",
     R"~~(typedef char N[3];
int main(void) { static char N[5] = {1}; return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
)~~",
     5, false},
    {"typedef", "extern", "declarator",
     R"~~(typedef char N[3];
int main(void) { extern char N[(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))]; return sizeof N; }
)~~",
     3, false},
    {"typedef", "extern", "after",
     R"~~(typedef char N[3];
int main(void) { extern char N[5]; return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
)~~",
     5, false},
    {"typedef", "parameter", "declarator",
     R"~~(typedef char N[3];
static int g(char (*N)[(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))]) { return sizeof *N; }
int main(void) { return g(0); }
)~~",
     3, false},
    {"typedef", "parameter", "initializer",
     R"~~(typedef char N[3];
static int g(char N, char (*b)[(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))]) { return sizeof *b; }
int main(void) { return g(9, 0); }
)~~",
     1, false},
    {"typedef", "parameter", "after",
     R"~~(typedef char N[3];
static int g(char N) { return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
int main(void) { return g(9); }
)~~",
     1, false},
    {"typedef", "for-loop", "declarator",
     R"~~(typedef char N[3];
int main(void) { for (char N[(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))] = {1};;) return sizeof N; }
)~~",
     3, false},
    {"typedef", "for-loop", "initializer",
     R"~~(typedef char N[3];
int main(void) { for (char N[5] = {(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))};;) return N[0]; }
)~~",
     5, false},
    {"typedef", "for-loop", "after",
     R"~~(typedef char N[3];
int main(void) { for (char N[5] = {1};;) return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
)~~",
     5, false},
    {"typedef", "constexpr", "declarator",
     R"~~(typedef char N[3];
int main(void) { constexpr char N[(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))] = {1}; return sizeof N; }
)~~",
     3, false},
    {"typedef", "constexpr", "initializer",
     R"~~(typedef char N[3];
int main(void) { constexpr char N = (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); return N; }
)~~",
     1, false},
    {"typedef", "constexpr", "after",
     R"~~(typedef char N[3];
int main(void) { constexpr char N = 7; return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
)~~",
     1, false},
    {"typedef", "auto", "initializer",
     R"~~(typedef char N[3];
int main(void) { auto N = (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); return N; }
)~~",
     0, true},
    {"typedef", "auto", "after",
     R"~~(typedef char N[3];
int main(void) { auto N = (char)7; return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
)~~",
     1, false},
    {"typedef", "typedef", "declarator",
     R"~~(typedef char N[3];
int main(void) { typedef char N[(sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N))]; return sizeof(N); }
)~~",
     3, false},
    {"typedef", "typedef", "after",
     R"~~(typedef char N[3];
int main(void) { typedef char N[5]; return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
)~~",
     5, false},
    {"typedef", "enumerator", "initializer",
     R"~~(typedef char N[3];
int main(void) { enum { N = (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)) }; return N; }
)~~",
     3, false},
    {"typedef", "enumerator", "after",
     R"~~(typedef char N[3];
int main(void) { enum { N = 8 }; return (sizeof(N) == sizeof(int) ? 99 : (int)sizeof(N)); }
)~~",
     99, false},
    {"enum constant", "automatic", "declarator",
     R"~~(enum { N = 3 };
int main(void) { char N[N] = {1}; return sizeof N; }
)~~",
     3, false},
    {"enum constant", "automatic", "initializer",
     R"~~(enum { N = 3 };
int main(void) { char N[5] = {N}; return N[0]; }
)~~",
     0, true},
    {"enum constant", "automatic", "after",
     R"~~(enum { N = 3 };
int main(void) { char N[5] = {1}; return N; }
)~~",
     0, true},
    {"enum constant", "static", "declarator",
     R"~~(enum { N = 3 };
int main(void) { static char N[N] = {1}; return sizeof N; }
)~~",
     3, false},
    {"enum constant", "static", "initializer",
     R"~~(enum { N = 3 };
int main(void) { static char N[5] = {N}; return N[0]; }
)~~",
     0, true},
    {"enum constant", "static", "after",
     R"~~(enum { N = 3 };
int main(void) { static char N[5] = {1}; return N; }
)~~",
     0, true},
    {"enum constant", "extern", "declarator",
     R"~~(enum { N = 3 };
int main(void) { extern char N[N]; return sizeof N; }
)~~",
     3, false},
    {"enum constant", "extern", "after",
     R"~~(enum { N = 3 };
int main(void) { extern char N[5]; return N; }
)~~",
     0, true},
    {"enum constant", "parameter", "declarator",
     R"~~(enum { N = 3 };
static int g(char (*N)[N]) { return sizeof *N; }
int main(void) { return g(0); }
)~~",
     3, false},
    {"enum constant", "parameter", "initializer",
     R"~~(enum { N = 3 };
static int g(char N, char (*b)[N]) { return sizeof *b; }
int main(void) { return g(9, 0); }
)~~",
     0, true},
    {"enum constant", "parameter", "after",
     R"~~(enum { N = 3 };
static int g(char N) { return N; }
int main(void) { return g(9); }
)~~",
     9, false},
    {"enum constant", "for-loop", "declarator",
     R"~~(enum { N = 3 };
int main(void) { for (char N[N] = {1};;) return sizeof N; }
)~~",
     3, false},
    {"enum constant", "for-loop", "initializer",
     R"~~(enum { N = 3 };
int main(void) { for (char N[5] = {N};;) return N[0]; }
)~~",
     0, true},
    {"enum constant", "for-loop", "after",
     R"~~(enum { N = 3 };
int main(void) { for (char N[5] = {1};;) return N; }
)~~",
     0, true},
    {"enum constant", "constexpr", "declarator",
     R"~~(enum { N = 3 };
int main(void) { constexpr char N[N] = {1}; return sizeof N; }
)~~",
     3, false},
    {"enum constant", "constexpr", "initializer",
     R"~~(enum { N = 3 };
int main(void) { constexpr char N = N; return N; }
)~~",
     0, true},
    {"enum constant", "constexpr", "after",
     R"~~(enum { N = 3 };
int main(void) { constexpr char N = 7; return N; }
)~~",
     7, false},
    {"enum constant", "auto", "initializer",
     R"~~(enum { N = 3 };
int main(void) { auto N = N; return N; }
)~~",
     0, true},
    {"enum constant", "auto", "after",
     R"~~(enum { N = 3 };
int main(void) { auto N = (char)7; return N; }
)~~",
     7, false},
    {"enum constant", "typedef", "declarator",
     R"~~(enum { N = 3 };
int main(void) { typedef char N[N]; return sizeof(N); }
)~~",
     3, false},
    {"enum constant", "typedef", "after",
     R"~~(enum { N = 3 };
int main(void) { typedef char N[5]; return N; }
)~~",
     0, true},
    {"enum constant", "enumerator", "initializer",
     R"~~(enum { N = 3 };
int main(void) { enum { N = N }; return N; }
)~~",
     3, false},
    {"enum constant", "enumerator", "after",
     R"~~(enum { N = 3 };
int main(void) { enum { N = 8 }; return N; }
)~~",
     8, false},
    {"constexpr", "automatic", "declarator",
     R"~~(constexpr char N = 3;
int main(void) { char N[N] = {1}; return sizeof N; }
)~~",
     3, false},
    {"constexpr", "automatic", "initializer",
     R"~~(constexpr char N = 3;
int main(void) { char N[5] = {N}; return N[0]; }
)~~",
     0, true},
    {"constexpr", "automatic", "after",
     R"~~(constexpr char N = 3;
int main(void) { char N[5] = {1}; return N; }
)~~",
     0, true},
    {"constexpr", "static", "declarator",
     R"~~(constexpr char N = 3;
int main(void) { static char N[N] = {1}; return sizeof N; }
)~~",
     3, false},
    {"constexpr", "static", "initializer",
     R"~~(constexpr char N = 3;
int main(void) { static char N[5] = {N}; return N[0]; }
)~~",
     0, true},
    {"constexpr", "static", "after",
     R"~~(constexpr char N = 3;
int main(void) { static char N[5] = {1}; return N; }
)~~",
     0, true},
    {"constexpr", "extern", "declarator",
     R"~~(constexpr char N = 3;
int main(void) { extern char N[N]; return sizeof N; }
)~~",
     0, true},
    {"constexpr", "extern", "after",
     R"~~(constexpr char N = 3;
int main(void) { extern char N[5]; return N; }
)~~",
     0, true},
    {"constexpr", "parameter", "declarator",
     R"~~(constexpr char N = 3;
static int g(char (*N)[N]) { return sizeof *N; }
int main(void) { return g(0); }
)~~",
     3, false},
    {"constexpr", "parameter", "initializer",
     R"~~(constexpr char N = 3;
static int g(char N, char (*b)[N]) { return sizeof *b; }
int main(void) { return g(9, 0); }
)~~",
     0, true},
    {"constexpr", "parameter", "after",
     R"~~(constexpr char N = 3;
static int g(char N) { return N; }
int main(void) { return g(9); }
)~~",
     9, false},
    {"constexpr", "for-loop", "declarator",
     R"~~(constexpr char N = 3;
int main(void) { for (char N[N] = {1};;) return sizeof N; }
)~~",
     3, false},
    {"constexpr", "for-loop", "initializer",
     R"~~(constexpr char N = 3;
int main(void) { for (char N[5] = {N};;) return N[0]; }
)~~",
     0, true},
    {"constexpr", "for-loop", "after",
     R"~~(constexpr char N = 3;
int main(void) { for (char N[5] = {1};;) return N; }
)~~",
     0, true},
    {"constexpr", "constexpr", "declarator",
     R"~~(constexpr char N = 3;
int main(void) { constexpr char N[N] = {1}; return sizeof N; }
)~~",
     3, false},
    {"constexpr", "constexpr", "initializer",
     R"~~(constexpr char N = 3;
int main(void) { constexpr char N = N; return N; }
)~~",
     0, true},
    {"constexpr", "constexpr", "after",
     R"~~(constexpr char N = 3;
int main(void) { constexpr char N = 7; return N; }
)~~",
     7, false},
    {"constexpr", "auto", "initializer",
     R"~~(constexpr char N = 3;
int main(void) { auto N = N; return N; }
)~~",
     0, true},
    {"constexpr", "auto", "after",
     R"~~(constexpr char N = 3;
int main(void) { auto N = (char)7; return N; }
)~~",
     7, false},
    {"constexpr", "typedef", "declarator",
     R"~~(constexpr char N = 3;
int main(void) { typedef char N[N]; return sizeof(N); }
)~~",
     3, false},
    {"constexpr", "typedef", "after",
     R"~~(constexpr char N = 3;
int main(void) { typedef char N[5]; return N; }
)~~",
     0, true},
    {"constexpr", "enumerator", "initializer",
     R"~~(constexpr char N = 3;
int main(void) { enum { N = N }; return N; }
)~~",
     3, false},
    {"constexpr", "enumerator", "after",
     R"~~(constexpr char N = 3;
int main(void) { enum { N = 8 }; return N; }
)~~",
     8, false},
    {"function", "automatic", "declarator",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { char N[(int)sizeof(*N())] = {1}; return sizeof N; }
)~~",
     3, false},
    {"function", "automatic", "initializer",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { char N[5] = {(int)sizeof(*N())}; return N[0]; }
)~~",
     0, true},
    {"function", "automatic", "after",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { char N[5] = {1}; return (int)sizeof(*N()); }
)~~",
     0, true},
    {"function", "static", "declarator",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { static char N[(int)sizeof(*N())] = {1}; return sizeof N; }
)~~",
     3, false},
    {"function", "static", "initializer",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { static char N[5] = {(int)sizeof(*N())}; return N[0]; }
)~~",
     0, true},
    {"function", "static", "after",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { static char N[5] = {1}; return (int)sizeof(*N()); }
)~~",
     0, true},
    {"function", "extern", "declarator",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { extern char N[(int)sizeof(*N())]; return sizeof N; }
)~~",
     0, true},
    {"function", "extern", "after",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { extern char N[5]; return (int)sizeof(*N()); }
)~~",
     0, true},
    {"function", "parameter", "declarator",
     R"~~(char (*N(void))[3] { return 0; }
static int g(char (*N)[(int)sizeof(*N())]) { return sizeof *N; }
int main(void) { return g(0); }
)~~",
     3, false},
    {"function", "parameter", "initializer",
     R"~~(char (*N(void))[3] { return 0; }
static int g(char N, char (*b)[(int)sizeof(*N())]) { return sizeof *b; }
int main(void) { return g(9, 0); }
)~~",
     0, true},
    {"function", "parameter", "after",
     R"~~(char (*N(void))[3] { return 0; }
static int g(char N) { return (int)sizeof(*N()); }
int main(void) { return g(9); }
)~~",
     0, true},
    {"function", "for-loop", "declarator",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { for (char N[(int)sizeof(*N())] = {1};;) return sizeof N; }
)~~",
     3, false},
    {"function", "for-loop", "initializer",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { for (char N[5] = {(int)sizeof(*N())};;) return N[0]; }
)~~",
     0, true},
    {"function", "for-loop", "after",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { for (char N[5] = {1};;) return (int)sizeof(*N()); }
)~~",
     0, true},
    {"function", "constexpr", "declarator",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { constexpr char N[(int)sizeof(*N())] = {1}; return sizeof N; }
)~~",
     3, false},
    {"function", "constexpr", "initializer",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { constexpr char N = (int)sizeof(*N()); return N; }
)~~",
     0, true},
    {"function", "constexpr", "after",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { constexpr char N = 7; return (int)sizeof(*N()); }
)~~",
     0, true},
    {"function", "auto", "initializer",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { auto N = (int)sizeof(*N()); return N; }
)~~",
     0, true},
    {"function", "auto", "after",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { auto N = (char)7; return (int)sizeof(*N()); }
)~~",
     0, true},
    {"function", "typedef", "declarator",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { typedef char N[(int)sizeof(*N())]; return sizeof(N); }
)~~",
     3, false},
    {"function", "typedef", "after",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { typedef char N[5]; return (int)sizeof(*N()); }
)~~",
     0, true},
    {"function", "enumerator", "initializer",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { enum { N = (int)sizeof(*N()) }; return N; }
)~~",
     3, false},
    {"function", "enumerator", "after",
     R"~~(char (*N(void))[3] { return 0; }
int main(void) { enum { N = 8 }; return (int)sizeof(*N()); }
)~~",
     0, true},
    {"tag", "automatic", "declarator",
     R"~~(struct N { char c[3]; };
int main(void) { char N[(int)sizeof(struct N)] = {1}; return sizeof N; }
)~~",
     3, false},
    {"tag", "automatic", "initializer",
     R"~~(struct N { char c[3]; };
int main(void) { char N[5] = {(int)sizeof(struct N)}; return N[0]; }
)~~",
     3, false},
    {"tag", "automatic", "after",
     R"~~(struct N { char c[3]; };
int main(void) { char N[5] = {1}; return (int)sizeof(struct N); }
)~~",
     3, false},
    {"tag", "static", "declarator",
     R"~~(struct N { char c[3]; };
int main(void) { static char N[(int)sizeof(struct N)] = {1}; return sizeof N; }
)~~",
     3, false},
    {"tag", "static", "initializer",
     R"~~(struct N { char c[3]; };
int main(void) { static char N[5] = {(int)sizeof(struct N)}; return N[0]; }
)~~",
     3, false},
    {"tag", "static", "after",
     R"~~(struct N { char c[3]; };
int main(void) { static char N[5] = {1}; return (int)sizeof(struct N); }
)~~",
     3, false},
    {"tag", "extern", "declarator",
     R"~~(struct N { char c[3]; };
int main(void) { extern char N[(int)sizeof(struct N)]; return sizeof N; }
)~~",
     3, false},
    {"tag", "extern", "after",
     R"~~(struct N { char c[3]; };
int main(void) { extern char N[5]; return (int)sizeof(struct N); }
)~~",
     3, false},
    {"tag", "parameter", "declarator",
     R"~~(struct N { char c[3]; };
static int g(char (*N)[(int)sizeof(struct N)]) { return sizeof *N; }
int main(void) { return g(0); }
)~~",
     3, false},
    {"tag", "parameter", "initializer",
     R"~~(struct N { char c[3]; };
static int g(char N, char (*b)[(int)sizeof(struct N)]) { return sizeof *b; }
int main(void) { return g(9, 0); }
)~~",
     3, false},
    {"tag", "parameter", "after",
     R"~~(struct N { char c[3]; };
static int g(char N) { return (int)sizeof(struct N); }
int main(void) { return g(9); }
)~~",
     3, false},
    {"tag", "for-loop", "declarator",
     R"~~(struct N { char c[3]; };
int main(void) { for (char N[(int)sizeof(struct N)] = {1};;) return sizeof N; }
)~~",
     3, false},
    {"tag", "for-loop", "initializer",
     R"~~(struct N { char c[3]; };
int main(void) { for (char N[5] = {(int)sizeof(struct N)};;) return N[0]; }
)~~",
     3, false},
    {"tag", "for-loop", "after",
     R"~~(struct N { char c[3]; };
int main(void) { for (char N[5] = {1};;) return (int)sizeof(struct N); }
)~~",
     3, false},
    {"tag", "constexpr", "declarator",
     R"~~(struct N { char c[3]; };
int main(void) { constexpr char N[(int)sizeof(struct N)] = {1}; return sizeof N; }
)~~",
     3, false},
    {"tag", "constexpr", "initializer",
     R"~~(struct N { char c[3]; };
int main(void) { constexpr char N = (int)sizeof(struct N); return N; }
)~~",
     3, false},
    {"tag", "constexpr", "after",
     R"~~(struct N { char c[3]; };
int main(void) { constexpr char N = 7; return (int)sizeof(struct N); }
)~~",
     3, false},
    {"tag", "auto", "initializer",
     R"~~(struct N { char c[3]; };
int main(void) { auto N = (int)sizeof(struct N); return N; }
)~~",
     3, false},
    {"tag", "auto", "after",
     R"~~(struct N { char c[3]; };
int main(void) { auto N = (char)7; return (int)sizeof(struct N); }
)~~",
     3, false},
    {"tag", "typedef", "declarator",
     R"~~(struct N { char c[3]; };
int main(void) { typedef char N[(int)sizeof(struct N)]; return sizeof(N); }
)~~",
     3, false},
    {"tag", "typedef", "after",
     R"~~(struct N { char c[3]; };
int main(void) { typedef char N[5]; return (int)sizeof(struct N); }
)~~",
     3, false},
    {"tag", "enumerator", "initializer",
     R"~~(struct N { char c[3]; };
int main(void) { enum { N = (int)sizeof(struct N) }; return N; }
)~~",
     3, false},
    {"tag", "enumerator", "after",
     R"~~(struct N { char c[3]; };
int main(void) { enum { N = 8 }; return (int)sizeof(struct N); }
)~~",
     3, false},
};

// Names that a parameter's type declares. An enumeration constant or
// enum tag there is in scope to the end of the parameter list, and in
// a function definition to the end of the body (C23 §6.2.1p4). The
// parameters of a pointer-to-function parameter are a list of their own,
// whose names end with it. c6502 puts a struct or union tag there in the
// scope around the list, so a definition's body can name it too.
const Row kParamRows[] = {
    {"enum constant", "definition", "body under an object",
     R"~~(int A = 9;
int f(enum { A = 3 } x) { return A; }
int main(void) { return f(0); }
)~~",
     3, false},
    {"enum constant", "definition", "body",
     R"~~(int f(enum { A = 3 } x) { return A; }
int main(void) { return f(0); }
)~~",
     3, false},
    {"enum constant", "definition", "later parameter",
     R"~~(int f(enum { N = 2 } x, char (*a)[N]) { return sizeof *a; }
int main(void) { return f(0, 0); }
)~~",
     2, false},
    {"enum constant", "definition", "inner block",
     R"~~(int f(enum { A = 3 } x) { { int A = 5; return A; } }
int main(void) { return f(0); }
)~~",
     5, false},
    {"enum constant", "definition", "body declares it again",
     R"~~(int f(enum { A = 3 } x) { int A = 5; return A; }
int main(void) { return f(0); }
)~~",
     0, true},
    {"enum constant", "prototype", "after",
     R"~~(int f(enum { A = 3 } x);
int A = 9;
int main(void) { return A; }
)~~",
     9, false},
    {"enum constant", "pointer's parameters", "body under an object",
     R"~~(int A = 7;
int f(int (*g)(enum { A = 3 } y)) { return A; }
int main(void) { return f(0); }
)~~",
     7, false},
    {"enum constant", "pointer's parameters", "body",
     R"~~(int f(int (*g)(enum { B = 4 } y)) { return B; }
int main(void) { return f(0); }
)~~",
     0, true},
    {"enum constant", "nested declarator", "body under an object",
     R"~~(int A = 9;
int k(void) { return 4; }
int (*f(enum { A = 3 } x))(void) { return A == 3 ? k : 0; }
int main(void) { return f(0)(); }
)~~",
     4, false},
    {"enum tag", "definition", "body",
     R"~~(int f(enum E { A } x) { return (sizeof(enum E) == sizeof(int)) + 1; }
int main(void) { return f(0); }
)~~",
     2, false},
    {"enum tag", "prototype", "after",
     R"~~(int f(enum E { A } x);
enum E { B = 4 };
int main(void) { return B; }
)~~",
     4, false},
    {"enum tag", "nested declarator", "body",
     R"~~(int k(void) { return 5; }
int (*f(enum E { A } x))(void) { enum E e = A; return e == A ? k : 0; }
int main(void) { return f(0)(); }
)~~",
     5, false},
    {"struct tag", "definition", "body",
     R"~~(int f(struct S *p) { struct S *q = p; return q == 0; }
int main(void) { return f(0); }
)~~",
     1, false},
    {"union tag", "definition", "body",
     R"~~(int f(union U *p) { union U *q = p; return q == 0; }
int main(void) { return f(0); }
)~~",
     1, false},
    {"struct tag", "nested declarator", "body",
     R"~~(int k(void) { return 6; }
int (*f(struct S *p))(void) { struct S *q = p; return q == 0 ? k : 0; }
int main(void) { return f(0)(); }
)~~",
     6, false},
};

void check_rows(const Row* rows, std::size_t count) {
  for (const Row& row : std::span(rows, count)) {
    CAPTURE(row.outer);
    CAPTURE(row.inner);
    CAPTURE(row.place);
    CAPTURE(row.source);
    const TacOutcome got = tac_main(row.source);
    if (row.rejected) {
      REQUIRE(got.error);
      CHECK(is_source_error(got.error->type));
    } else {
      CHECK(!got.error);
      CHECK(got.value == row.value);
    }
  }
}

TEST_CASE("each name's scope starts where C23 says, against clang's results") {
  check_rows(kRows, std::size(kRows));
}

TEST_CASE("the names a parameter's type declares are in scope where C23 says") {
  check_rows(kParamRows, std::size(kParamRows));
}

TEST_CASE("a declarator and its initializer see the names in scope at each point") {
  // `T` is an `int` object from the end of its declarator.
  CHECK(both_paths("typedef long T;\n"
                   "int main(void) { int T = sizeof(T); return T; }\n") ==
        PipelineReturns{2, 2});
  // `E` in the initializer is the object, which the comma expression
  // assigns.
  CHECK(both_paths("enum { E = 7 };\n"
                   "int main(void) { int E = (E = 3, E + 1); return E; }\n") ==
        PipelineReturns{4, 4});
  // The bound is the outer `x`, which is in scope until the declarator
  // ends.
  CHECK(both_paths("constexpr int x = 5;\n"
                   "int main(void) { int x[x]; return sizeof x; }\n") ==
        PipelineReturns{10, 10});
  // A parameter is in scope in the declarators of the parameters after
  // it.
  CHECK(both_paths("int f(int a, int b[sizeof a]) { return a; }\n"
                   "int main(void) { return f(3, 0); }\n") == PipelineReturns{3, 3});
  CHECK(both_paths("int main(void) { typeof(int) x = sizeof(typeof(x)); return x; }\n") ==
        PipelineReturns{2, 2});
  CHECK(both_paths("int main(void) { constexpr int x = sizeof x; return x; }\n") ==
        PipelineReturns{2, 2});
  CHECK(both_paths("constexpr long x = sizeof x;\nint main(void) { return x; }\n") ==
        PipelineReturns{4, 4});
  // `auto` declares a new object even where an outer typedef has the
  // name, and the object is in scope after its initializer.
  CHECK(both_paths("typedef long T;\n"
                   "int main(void) { auto T = 1; return T + sizeof T; }\n") ==
        PipelineReturns{3, 3});
  // So does `auto` with a qualifier or a storage class after it, and a
  // name with an attribute specifier sequence after it.
  CHECK(both_paths("typedef long T;\n"
                   "int main(void) { auto const T = 5; return T + sizeof T; }\n") ==
        PipelineReturns{7, 7});
  CHECK(both_paths("typedef long T;\n"
                   "int main(void) { auto static T = 5; return T + sizeof T; }\n") ==
        PipelineReturns{7, 7});
  CHECK(both_paths("typedef long T;\n"
                   "int main(void) { auto T [[maybe_unused]] = 5; return T + sizeof T; }\n") ==
        PipelineReturns{7, 7});
  CHECK(both_paths("typedef long T;\n"
                   "int main(void) { auto const T [[maybe_unused, deprecated(\"]]\")]] = 5; "
                   "return T; }\n") == PipelineReturns{5, 5});
}

TEST_CASE("a label may have the name of a typedef") {
  // Labels have a name space of their own (C23 §6.2.3).
  CHECK(both_paths("typedef int T;\n"
                   "int main(void) { T x = 1; goto T; x = 2; T: return x + sizeof(T); }\n") ==
        PipelineReturns{3, 3});
  // After `case` or `?`, a typedef name before `:` is no label.
  CHECK(both_paths("typedef int T;\n"
                   "int main(void) { int c = 2; switch (c) { case sizeof(T): T: return 4; } "
                   "return c ? sizeof(T) : 1; }\n") == PipelineReturns{4, 4});
}

TEST_CASE("a typedef name used as a value is an error") {
  const Error e = compile_error(Stage::kTac,
                                "int T = 3;\n"
                                "int main(void) { typedef char T; return T; }\n");
  CHECK(is_source_error(e.type));
  CHECK(e.message.find("'T' is a typedef name here") != std::string::npos);
}

TEST_CASE("a constexpr object's value can't name the object outside sizeof") {
  const Error e = compile_error(Stage::kTac, "int main(void) { constexpr int x = x + 1; return x; }\n");
  CHECK(is_source_error(e.type));
}

TEST_CASE("an array size that names an inner object hiding a constant is an error") {
  // The inner N is in scope in the next declaration, so b would be a
  // variable-length array, which c6502 doesn't take.
  const Error e = compile_error(Stage::kTac,
                                "constexpr int N = 3;\n"
                                "int main(void) { int N = 5; int b[N]; return sizeof b; }\n");
  CHECK(is_source_error(e.type));
  CHECK(e.message ==
        "array size must be an integer constant expression: 'N' is an object, and c6502 takes an "
        "object in an integer constant expression only in the operand of `sizeof`, or as a "
        "`constexpr` object of arithmetic type");
}

}  // namespace
}  // namespace c6502::suite
