// The `-S -O` text of reads of `static const` scalars and arrays, which
// fold to immediates, with their constant adds reassociated.
#include <string>

#include "compile_case.h"
#include "doctest.h"

namespace suite = c6502::suite;

TEST_CASE("static_const_fold: a static const scalar plus one is an immediate") {
  const std::string text = suite::codegen(
      "static const int magic = 0x1234;\n"
      "int main(void) { return magic + 1; }\n",
      true);
  CHECK_FALSE(suite::contains(text, "magic:"));
  // 0x1235, low byte first.
  CHECK(suite::contains(text, "#$35"));
  CHECK(suite::contains(text, "#$12"));
}

TEST_CASE("static_const_fold: a const array at a constant index folds") {
  const std::string text = suite::codegen(
      "#include <stdint.h>\n"
      "static const uint16_t arr[3] = {0x1234, 0x5678, 0x9ABC};\n"
      "int main(void) { return arr[2]; }\n",
      true);
  CHECK_FALSE(suite::contains(text, "LDA   arr,X"));
  CHECK(suite::contains(text, "#$BC"));
  CHECK(suite::contains(text, "#$9A"));
}

TEST_CASE("static_const_fold: the constants of an add combine") {
  // a + b + col is (a + b) + col, 300 + col, so neither 100 ($64) nor
  // 200 ($C8) is an immediate.
  const std::string text = suite::codegen(
      "static const int a = 100;\n"
      "static const int b = 200;\n"
      "int main(int col) { return a + b + col; }\n",
      true);
  CHECK(suite::contains(text, "#$2C"));
  CHECK_FALSE(suite::contains(text, "#$64"));
  CHECK_FALSE(suite::contains(text, "#$C8"));
}

// Ultima I's title_redraw reads a member through `GAME_VARS`, a `const`
// pointer static that holds MAP_BASE's address, and passes the pointer
// to a call as well. The member is read with absolute operands, and no
// pointer is built in zero page for `(p),Y`.
TEST_CASE("static_const_fold: a read through a const pointer static is absolute") {
  const std::string text = suite::codegen(
      "#include <stdint.h>\n"
      "struct block { uint8_t tag; uint16_t length; };\n"
      "uint8_t STORE[300];\n"
      "static uint8_t *const VARS = &STORE[10];\n"
      "uint8_t load(uint8_t *at);\n"
      "int main(void) {\n"
      "  const struct block *b = (const struct block *)VARS;\n"
      "  if (load(VARS) == 0 && b->length == 458) return 1;\n"
      "  return 0;\n"
      "}\n",
      true);
  CHECK(suite::contains(text, "STORE+11"));
  CHECK_FALSE(suite::contains(text, "),Y"));
}

// Ultima I's load_cached copies a name to `ram_path + 5` through a local
// pointer that it passes to a call afterwards. The copy writes
// `ram_path+5,X` or `,Y` with the index, and no pointer is built in
// zero page for `(p),Y`.
TEST_CASE("static_const_fold: a pointer to a static plus a constant indexes it absolutely") {
  const std::string text = suite::codegen(
      "#include <stdint.h>\n"
      "char path[40];\n"
      "char text[20];\n"
      "uint8_t len;\n"
      "void use(char *p);\n"
      "void copy(void) {\n"
      "  char *name = path + 5;\n"
      "  for (uint8_t i = 0; i < len; i++) name[i] = text[i];\n"
      "  use(name);\n"
      "}\n",
      true);
  CHECK(suite::contains(text, "path+5,"));
  CHECK_FALSE(suite::contains(text, "),Y"));
}
