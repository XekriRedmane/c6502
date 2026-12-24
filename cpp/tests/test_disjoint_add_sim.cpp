// Sums and ORs of shifted, masked, and multiplied bit fields of a byte,
// which src/passes/optimization/disjoint_add.h turns into ORs where the
// fields share no bit, give the values C does for every byte in both
// pipelines. Some fields overlap, so that a carry does occur.
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

// One expression of the byte `l`, in C for the 6502 and in C++, where
// `int` is wider. Every result is taken modulo 2^16.
struct Field {
  const char* c;
  std::function<std::uint16_t(std::uint8_t)> ref;
};

std::int16_t s8(std::uint8_t l) { return static_cast<std::int8_t>(l); }

const std::vector<Field>& fields() {
  static const std::vector<Field> all = {
      // The address of hi-res line l, as hgr1_line in
      // examples/ultima1/makeindata.c computes it.
      {"0x2000 + (l & 7) * 0x400 + (l >> 3 & 7) * 0x80 + (l >> 6) * 0x28",
       [](std::uint8_t l) {
         return std::uint16_t(0x2000 + (l & 7) * 0x400 + (l >> 3 & 7) * 0x80 + (l >> 6) * 0x28);
       }},
      {"0x2000 | (l & 7) << 10 | (l >> 3 & 7) << 7 | (l >> 6) * 0x28",
       [](std::uint8_t l) {
         return std::uint16_t(0x2000 | (l & 7) << 10 | (l >> 3 & 7) << 7 | (l >> 6) * 0x28);
       }},
      {"(l >> 6) * 0x28 + (l >> 3 & 7) * 0x80 + (l & 7) * 0x400 + 0x2000",
       [](std::uint8_t l) {
         return std::uint16_t((l >> 6) * 0x28 + (l >> 3 & 7) * 0x80 + (l & 7) * 0x400 + 0x2000);
       }},
      // Bits 6 to 8 against bits 4 to 9, which carry.
      {"(l & 7) * 0x40 + (l >> 2) * 0x10",
       [](std::uint8_t l) { return std::uint16_t((l & 7) * 0x40 + (l >> 2) * 0x10); }},
      {"(l & 0x0F) + (l & 0xF0)", [](std::uint8_t l) { return std::uint16_t((l & 0x0F) + (l & 0xF0)); }},
      // Bit 3 in both, which carries.
      {"(l & 0x18) + (l & 0x0C)", [](std::uint8_t l) { return std::uint16_t((l & 0x18) + (l & 0x0C)); }},
      {"((int8_t)l >> 2) + ((int8_t)l & 3)",
       [](std::uint8_t l) { return std::uint16_t((s8(l) >> 2) + (s8(l) & 3)); }},
      {"((int8_t)l >> 4) * 16 + (l & 15)",
       [](std::uint8_t l) { return std::uint16_t((s8(l) >> 4) * 16 + (l & 15)); }},
      // A packed color, and a row and column of a 40-column table.
      {"((l & 7) << 5) + ((l >> 3 & 7) << 2) + (l >> 6)",
       [](std::uint8_t l) { return std::uint16_t(((l & 7) << 5) + ((l >> 3 & 7) << 2) + (l >> 6)); }},
      {"(l >> 3) * 40 + (l & 7)", [](std::uint8_t l) { return std::uint16_t((l >> 3) * 40 + (l & 7)); }},
      {"0x400 + (l >> 4) * 0x80 + (l & 15) * 2",
       [](std::uint8_t l) { return std::uint16_t(0x400 + (l >> 4) * 0x80 + (l & 15) * 2); }},
      {"(uint8_t)((l & 0xF0) + (l >> 4))",
       [](std::uint8_t l) { return std::uint16_t(std::uint8_t((l & 0xF0) + (l >> 4))); }},
      // A packed date.
      {"((l & 0x1F) << 9) + ((l >> 5) << 5) + (l & 0x1F)",
       [](std::uint8_t l) { return std::uint16_t(((l & 0x1F) << 9) + ((l >> 5) << 5) + (l & 0x1F)); }},
      // A 16-bit operand, whose bytes are both l.
      {"(w & 0xF0F0) + (w & 0x0F0F) + ((w >> 8) << 4)",
       [](std::uint8_t l) {
         const std::uint16_t w = l * 0x101;
         return std::uint16_t((w & 0xF0F0) + (w & 0x0F0F) + ((w >> 8) << 4));
       }},
      // A volatile operand, read for each field.
      {"(v & 7) * 0x400 + (v >> 3 & 7) * 0x80 + (v >> 6) * 0x28",
       [](std::uint8_t l) { return std::uint16_t((l & 7) * 0x400 + (l >> 3 & 7) * 0x80 + (l >> 6) * 0x28); }},
      // A 32-bit sum, of which the low 16 bits are kept.
      {"(uint16_t)((((uint32_t)l & 0xF) << 12) + ((uint32_t)l >> 4) + ((uint32_t)l << 20))",
       [](std::uint8_t l) {
         return std::uint16_t(((std::uint32_t(l) & 0xF) << 12) + (std::uint32_t(l) >> 4) +
                              (std::uint32_t(l) << 20));
       }},
      // The add of 1 to an even value, which INC could do.
      {"(l & 0xFE) + 1", [](std::uint8_t l) { return std::uint16_t((l & 0xFE) + 1); }},
      // Pointers into objects at fixed addresses. HGR's address has no bit
      // of the fields, and HGR_ODD's has bit 8, which the second field
      // carries into.
      {"(uint16_t)(HGR + (l & 7) * 0x400 + (l >> 3 & 7) * 0x80 + (l >> 6) * 0x28)",
       [](std::uint8_t l) {
         return std::uint16_t(0x4000 + (l & 7) * 0x400 + (l >> 3 & 7) * 0x80 + (l >> 6) * 0x28);
       }},
      {"(uint16_t)(HGR_ODD + (l & 7) * 0x400 + (l >> 3 & 7) * 0x80 + (l >> 6) * 0x28)",
       [](std::uint8_t l) {
         return std::uint16_t(0x6100 + (l & 7) * 0x400 + (l >> 3 & 7) * 0x80 + (l >> 6) * 0x28);
       }},
      // A member 4 bytes into an 8-byte entry of a table at a page, and of
      // one whose address has bits that the entry's offset carries into.
      {"(uint16_t)(TABLE + (l & 7) * 8 + 4)",
       [](std::uint8_t l) { return std::uint16_t(0x1F00 + (l & 7) * 8 + 4); }},
      {"(uint16_t)(TABLE_ODD + (l & 7) * 8 + 4)",
       [](std::uint8_t l) { return std::uint16_t(0x1E05 + (l & 7) * 8 + 4); }},
  };
  return all;
}

std::string program() {
  std::string src =
      "#include <stdint.h>\n"
      "extern uint8_t HGR [[c6502::address(0x4000)]][0x2000];\n"
      "extern uint8_t HGR_ODD [[c6502::address(0x6100)]][0x2000];\n"
      "extern uint8_t TABLE [[c6502::address(0x1F00)]][0x50];\n"
      "extern uint8_t TABLE_ODD [[c6502::address(0x1E05)]][0x50];\n"
      "uint16_t out[" + std::to_string(fields().size()) + "][256];\n";
  for (std::size_t k = 0; k < fields().size(); ++k) {
    src += "static uint16_t f" + std::to_string(k) +
           "(uint8_t l) {\n"
           "    uint16_t w = l * 0x101u;\n"
           "    volatile uint8_t v = l;\n"
           "    (void)w;\n"
           "    (void)v;\n"
           "    return " +
           fields()[k].c + ";\n}\n";
    // A loop of its own for each field keeps main's frame within the
    // unoptimized pipeline's 254 bytes.
    src += "static void run" + std::to_string(k) +
           "(void) {\n"
           "    uint8_t l = 0;\n"
           "    do {\n"
           "        out[" + std::to_string(k) + "][l] = f" + std::to_string(k) +
           "(l);\n"
           "    } while (++l != 0);\n"
           "}\n";
  }
  src += "int main(void) {\n";
  for (std::size_t k = 0; k < fields().size(); ++k) {
    src += "    run" + std::to_string(k) + "();\n";
  }
  src += "    return 0;\n}\n";
  return src;
}

TEST_CASE("shard: disjoint_add: fields of every byte give C's values in both pipelines") {
  const std::string src = program();
  const std::int64_t size = static_cast<std::int64_t>(fields().size()) * 512;
  for (const Pipeline pipeline : kBothPipelines) {
    INFO("pipeline=" << pipeline);
    const LoggedRun run = run_logged(src, pipeline, "out", size, 50'000'000);
    REQUIRE(run.log.size() == static_cast<std::size_t>(size));
    for (std::size_t k = 0; k < fields().size(); ++k) {
      int wrong = 0;
      for (int l = 0; l < 256; ++l) {
        const std::size_t at = (k * 256 + l) * 2;
        const int got = run.log[at] | run.log[at + 1] << 8;
        if (got != fields()[k].ref(static_cast<std::uint8_t>(l))) {
          ++wrong;
        }
      }
      CHECK_MESSAGE(wrong == 0, fields()[k].c << " is wrong for " << wrong << " values");
    }
  }
}

TEST_CASE("disjoint_add: the add whose overflow ckd_add reads stays an add") {
  // The code generator takes the overflow from the flags of the sum's
  // own ADC chain, from exprs seed 7000182, where an OR of -16 and 2 or 3
  // cost a second chain and 12 bytes.
  const std::string src =
      "volatile unsigned char v;\n"
      "int f(void) {\n"
      "    short r;\n"
      "    return __c6502_ckd_add(&r, (long)-16, 2 + (v >= 11)) != 0 || r != -14;\n"
      "}\n"
      "int main(void) { v = 3; return f(); }\n";
  for (const std::string& line : function_body(codegen(src, Pipeline::kOptimized), "f")) {
    CHECK_MESSAGE(!contains(line, "ORA"), line);
  }
  for (const Pipeline pipeline : kBothPipelines) {
    INFO("pipeline=" << pipeline);
    SimOptions options;
    options.optimize = optimized(pipeline);
    CHECK(build_sim(src, options).run().return_int() == 0);
  }
}

}  // namespace
}  // namespace c6502::suite
