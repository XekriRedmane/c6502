// Calls of `apply_y_peephole`, each with what the function is given and
// what it returns or throws.
#include <string>
#include <vector>

#include "doctest.h"
#include "call_case.h"

TEST_CASE("y_peephole: TestYPeephole.test_blank_and_comment_lines_pass_through (call 1)") {
  c6502::testing::check_y_peephole(
      {
        "",
        "   ; a comment",
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
        "",
        "   ; another comment",
        "   LDY   #$00",
      },
      {
        "",
        "   ; a comment",
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
        "",
        "   ; another comment",
      });
}

TEST_CASE("y_peephole: TestYPeephole.test_drop_redundant_ldy (call 1)") {
  c6502::testing::check_y_peephole(
      {
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
      },
      {
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
        "   LDA   (DPTR),Y",
      });
}

// `main` in tests/chapter_14/valid/dereference/static_var_indirection.c
// tests the high byte of a constant with `LDY #0; STY x+1; BNE`.
TEST_CASE("y_peephole keeps an LDY #k whose N and Z the code after it may read") {
  SUBCASE("a branch reads Z after a store") {
    const std::vector<std::string> text = {
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
        "   LDY   #$00",
        "   STY   x+1",
        "   BNE   .t",
        "   LDA   #$01",
        ".t:",
        "   RTS",
    };
    c6502::testing::check_y_peephole(text, text);
  }
  SUBCASE("a return that may promise N and Z") {
    const std::vector<std::string> text = {
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
        "   LDY   #$00",
        "   RTS",
    };
    c6502::testing::check_y_peephole(text, text);
  }
  SUBCASE("kept where a JMP leads to a branch") {
    const std::vector<std::string> text = {
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
        "   LDY   #$00",
        "   STA   (DPTR),Y",
        "   JMP   .b",
        ".t:",
        "   RTS",
        ".b:",
        "   BEQ   .t",
        "   RTS",
    };
    c6502::testing::check_y_peephole(text, text);
  }
  SUBCASE("dropped where a JMP leads to a load") {
    c6502::testing::check_y_peephole(
        {
            "   LDY   #$00",
            "   LDA   (DPTR),Y",
            "   LDY   #$00",
            "   STA   (DPTR),Y",
            "   JMP   .b",
            ".b:",
            "   LDA   x",
            "   RTS",
        },
        {
            "   LDY   #$00",
            "   LDA   (DPTR),Y",
            "   STA   (DPTR),Y",
            "   JMP   .b",
            ".b:",
            "   LDA   x",
            "   RTS",
        });
  }
  SUBCASE("dropped where a load sets N and Z first") {
    c6502::testing::check_y_peephole(
        {
            "   LDY   #$00",
            "   STA   (DPTR),Y",
            "   LDY   #$00",
            "   STA   x",
            "   LDA   (DPTR),Y",
            "   BNE   .t",
            ".t:",
            "   RTS",
        },
        {
            "   LDY   #$00",
            "   STA   (DPTR),Y",
            "   STA   x",
            "   LDA   (DPTR),Y",
            "   BNE   .t",
            ".t:",
            "   RTS",
        });
  }
}

TEST_CASE("y_peephole: TestYPeephole.test_iny_dey_update_tracker (call 1)") {
  c6502::testing::check_y_peephole(
      {
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
        "   INY",
        "   LDA   (DPTR),Y",
        "   LDY   #$01",
        "   LDA   (DPTR),Y",
      },
      {
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
        "   INY",
        "   LDA   (DPTR),Y",
        "   LDA   (DPTR),Y",
      });
}

TEST_CASE("y_peephole: TestYPeephole.test_iny_underflow_unknown (call 1)") {
  c6502::testing::check_y_peephole(
      {
        "   INY",
        "   LDY   #$05",
      },
      {
        "   INY",
        "   LDY   #$05",
      });
}

TEST_CASE("y_peephole: TestYPeephole.test_jsr_resets_state (call 1)") {
  c6502::testing::check_y_peephole(
      {
        "   LDY   #$00",
        "   JSR   somefn",
        "   LDY   #$00",
      },
      {
        "   LDY   #$00",
        "   JSR   somefn",
        "   LDY   #$00",
      });
}

TEST_CASE("y_peephole: TestYPeephole.test_label_resets_state (call 1)") {
  c6502::testing::check_y_peephole(
      {
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
        ".loop:",
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
        "   INY",
        "   BNE   .loop",
      },
      {
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
        ".loop:",
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
        "   INY",
        "   BNE   .loop",
      });
}

// A pointer's step, `INC p; BNE .done; INC p+1`, reaches `.done` by the
// branch and by falling through, and both carry the Y of the load.
TEST_CASE("y_peephole keeps Y across a label whose ways in all carry it") {
  c6502::testing::check_y_peephole(
      {
        "   LDY   #$00",
        "   LDA   (p),Y",
        "   INC   p",
        "   BNE   .done",
        "   INC   p+1",
        ".done:",
        "   LDY   #$00",
        "   LDA   (p),Y",
        "   LDY   #$01",
      },
      {
        "   LDY   #$00",
        "   LDA   (p),Y",
        "   INC   p",
        "   BNE   .done",
        "   INC   p+1",
        ".done:",
        "   LDA   (p),Y",
        "   INY",
      });
}

TEST_CASE("y_peephole forgets Y at a label whose ways in differ") {
  const std::vector<std::string> lines = {
      "   LDY   #$00",
      "   BEQ   .join",
      "   LDY   #$05",
      ".join:",
      "   LDY   #$05",
  };
  c6502::testing::check_y_peephole(lines, lines);
  SUBCASE("a way in that follows a JSR") {
    const std::vector<std::string> call = {
        "   LDY   #$00",
        "   BEQ   .join",
        "   JSR   f",
        ".join:",
        "   LDY   #$00",
    };
    c6502::testing::check_y_peephole(call, call);
  }
}

// Only the `BCS` reaches `.join`. The code between the `JMP` and the
// label is never run, so its `BNE` adds no way in.
TEST_CASE("y_peephole takes no way in from code that nothing reaches") {
  c6502::testing::check_y_peephole(
      {
        "   LDY   #$02",
        "   BCS   .join",
        "   JMP   .out",
        "   LDY   #$05",
        "   BNE   .join",
        ".join:",
        "   LDY   #$02",
        "   LDA   (DPTR),Y",
        ".out:",
        "   RTS",
      },
      {
        "   LDY   #$02",
        "   BCS   .join",
        "   JMP   .out",
        "   LDY   #$05",
        "   BNE   .join",
        ".join:",
        "   LDA   (DPTR),Y",
        ".out:",
        "   RTS",
      });
}

TEST_CASE("y_peephole forgets Y at a label that something other than a branch names") {
  SUBCASE("a jump table's entry") {
    const std::vector<std::string> lines = {
        "   LDY   #$00",
        "   BEQ   .case",
        ".case:",
        "   LDY   #$00",
        "   RTS",
        ".table:",
        "   DC.W  .case-1",
    };
    c6502::testing::check_y_peephole(lines, lines);
  }
  SUBCASE("a label's address loaded as an operand") {
    const std::vector<std::string> lines = {
        "   LDY   #$00",
        "   LDA   #<.ret",
        ".ret:",
        "   LDY   #$00",
    };
    c6502::testing::check_y_peephole(lines, lines);
  }
  SUBCASE("a function's entry") {
    const std::vector<std::string> lines = {
        "f:",
        "   SUBROUTINE",
        "   LDY   #$00",
        "g:",
        "   SUBROUTINE",
        "   LDY   #$00",
    };
    c6502::testing::check_y_peephole(lines, lines);
  }
}

// dasm scopes a `.` label to its `SUBROUTINE`, so `f` and `g` each
// define `.x` once, and `f`'s branch is no way into `g`'s `.x`.
TEST_CASE("y_peephole follows a label's ways in within its function only") {
  c6502::testing::check_y_peephole(
      {
        "f:",
        "   SUBROUTINE",
        "   LDY   #$05",
        "   BCC   .x",
        ".x:",
        "   RTS",
        "g:",
        "   SUBROUTINE",
        "   LDY   #$00",
        ".x:",
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
        "   RTS",
      },
      {
        "f:",
        "   SUBROUTINE",
        "   LDY   #$05",
        "   BCC   .x",
        ".x:",
        "   RTS",
        "g:",
        "   SUBROUTINE",
        "   LDY   #$00",
        ".x:",
        "   LDA   (DPTR),Y",
        "   RTS",
      });
}

TEST_CASE("y_peephole: TestYPeephole.test_modulo_arithmetic (call 1)") {
  c6502::testing::check_y_peephole(
      {
        "   LDY   #$00",
        "   LDY   #$FF",
      },
      {
        "   LDY   #$00",
        "   DEY",
      });
}

TEST_CASE("y_peephole: TestYPeephole.test_replace_with_dey (call 1)") {
  c6502::testing::check_y_peephole(
      {
        "   LDY   #$01",
        "   LDA   (DPTR),Y",
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
      },
      {
        "   LDY   #$01",
        "   LDA   (DPTR),Y",
        "   DEY",
        "   LDA   (DPTR),Y",
      });
}

TEST_CASE("y_peephole: TestYPeephole.test_replace_with_iny (call 1)") {
  c6502::testing::check_y_peephole(
      {
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
        "   LDY   #$01",
        "   LDA   (DPTR),Y",
      },
      {
        "   LDY   #$00",
        "   LDA   (DPTR),Y",
        "   INY",
        "   LDA   (DPTR),Y",
      });
}

TEST_CASE("y_peephole: TestYPeephole.test_tay_invalidates (call 1)") {
  c6502::testing::check_y_peephole(
      {
        "   LDY   #$00",
        "   TAY",
        "   LDY   #$00",
      },
      {
        "   LDY   #$00",
        "   TAY",
        "   LDY   #$00",
      });
}
