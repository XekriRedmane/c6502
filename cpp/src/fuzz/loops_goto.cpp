// The `loops` programs of labels and `goto`s (loops_families.h), after
// gen3.py, the generator that a review of branch_value_thread used, with
// a budget on the functions that `main` calls.
#include <string>
#include <vector>

#include "fuzz/bit_precise_types.h"
#include "fuzz/loops_families.h"
#include "py_random.h"

namespace c6502::fuzz::loops {

namespace {

using Strings = std::vector<std::string>;

// Returns the function f<index>, which counts each pass through a label
// down from `budget` and returns when the count reaches 0, or runs with
// no budget when `budget` is 0.
std::string function(py_random::Random& r, int index, int budget) {
  const Strings k = {"0", "1", "2", "0xFF", "0x80"};
  const int labels = static_cast<int>(r.randint(2, 7));
  const Strings all = {"a", "b", "c", "d"};
  const Strings vs(all.begin(), all.begin() + static_cast<std::ptrdiff_t>(r.randint(1, 4)));
  Strings both = k;
  both.insert(both.end(), vs.begin(), vs.end());
  std::string o = "uint8_t f" + std::to_string(index) + "(uint8_t p) {\n  uint8_t a = " + r.choice(k);
  o += ", b = " + r.choice(k);
  o += ", c = " + r.choice(k) + ", d = p;\n";
  if (budget != 0) {
    o += "  uint8_t fuel = " + std::to_string(budget) + ";\n";
  }
  const auto label = [&] { return "l" + decimal(r.randrange(labels)); };
  for (int i = 0; i < labels; ++i) {
    o += " l" + std::to_string(i) + ":\n";
    if (budget != 0) {
      o += "  if (!--fuel) return " + r.choice(vs) + ";\n";
    }
    const int statements = static_cast<int>(r.randint(0, 3));
    for (int s = 0; s < statements; ++s) {
      const std::string v = r.choice(vs);
      std::string line;
      switch (static_cast<int>(r.randrange(10))) {
        case 0: line = v + " = " + r.choice(k) + ";"; break;
        case 1: line = v + " = " + r.choice(vs) + ";"; break;
        case 2: line = v + "++;"; break;
        case 3: line = v + "--;"; break;
        case 4: line = "g1 = " + v + ";"; break;
        case 5: line = "buf[" + v + " & 7] = " + r.choice(vs) + ";"; break;
        case 6: line = v + " = g0;"; break;
        case 7: line = v + " ^= 1;"; break;
        case 8: line = v + " = h(" + r.choice(vs) + ");"; break;
        default: line = "g0 = " + r.choice(k) + ";"; break;
      }
      o += "  " + line + "\n";
    }
    const int tests = static_cast<int>(r.randint(0, 2));
    for (int t = 0; t < tests; ++t) {
      const std::string left = r.choice(vs);
      const std::string op = r.choice(Strings{"==", "!=", "<", ">="});
      const std::string right = r.choice(both);
      o += "  if (" + left + " " + op + " " + right + ") goto " + label() + ";\n";
    }
    const double x = r.random();
    if (x < 0.5) {
      o += "  goto " + label() + ";\n";
    } else if (x < 0.6) {
      o += "  return " + r.choice(vs) + ";\n";
    }
  }
  // A function with no budget may end in a loop that never leaves.
  Strings ends = {"goto l0;", "return a;", "goto " + label() + ";"};
  if (budget == 0) {
    ends.push_back("for (;;) ;");
  }
  o += "  " + r.choice(ends) + "\n}\n";
  return o;
}

}  // namespace

std::string goto_program(asdl::Int seed) {
  py_random::Random r(seed);
  std::string o = "#include <stdint.h>\nuint8_t g0 = 1, g1, buf[8];\nuint8_t h(uint8_t a) { return a + g0; }\n";
  std::vector<int> metered;
  for (int f = 0; f < 3; ++f) {
    const int budget = r.random() < 0.5 ? static_cast<int>(r.randint(4, 40)) : 0;
    o += function(r, f, budget);
    if (budget != 0) {
      metered.push_back(f);
    }
  }
  o += "unsigned acc = 1;\nvoid mix(uint8_t v) { acc = acc * 5 + v + (acc >> 9); }\nint main(void) {\n";
  const Strings args = {"0", "1", "2", "0x7F", "0x80", "0xFF"};
  for (int rep = 0; rep < 2; ++rep) {
    for (int f : metered) {
      o += "  mix(f" + std::to_string(f) + "(" + r.choice(args) + "));\n  mix(g0);\n  mix(g1);\n";
    }
  }
  o += "  for (uint8_t i = 0; i < 8; i++) mix(buf[i]);\n  return acc & 0x7FFF;\n}\n";
  return o;
}

}  // namespace c6502::fuzz::loops
