// Loops whose counter's step `counter_step_sink` moves down to the test
// and whose test it drops, run under -O.
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

TEST_CASE("counter_step_sink sim: a byte loop that steps a pointer with its counter") {
  // tm_render.c's blit_copy. The count n is decremented in front of the
  // source pointer's `INC src; BNE`, and the byte loop's entry jumps to
  // the label that the `BNE` goes to, so the moved `DEC n` takes a
  // `.cstep` label of its own. The first call writes 1, 2, 3 to row 4 and
  // 7, 8, 9 to row 5 at columns 37 to 39, and skips row 6. The second
  // writes 1 to 18 to rows 0 to 2 at columns 2 to 7. With each byte
  // weighted by its index plus 1, the rows give 133 + 3067 + 9457 + 1388
  // + 6698.
  const sim::SimResult result = build_sim(R"c(static unsigned char screen[8][48];
static const unsigned char img[] = {6, 3, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18};

unsigned char *row_at(unsigned char row) {
    return screen[row & 7];
}

void blit(unsigned char col, unsigned char row, const unsigned char *image) {
    unsigned char width = image[0];
    unsigned char height = image[1];
    const unsigned char *src = image + 2;
    do {
        if (row >= 6) {
            src += width;
        } else {
            unsigned char *line = row_at(row);
            unsigned char x = col;
            for (unsigned char n = width; n != 0; n--, x++, src++)
                if (x < 40)
                    line[x] = *src;
        }
        row++;
    } while (--height != 0);
}

int main(void) {
    blit(37, 4, img);
    blit(2, 0, img);
    int sum = 0;
    for (unsigned char r = 0; r < 8; r++)
        for (unsigned char c = 0; c < 48; c++)
            sum += screen[r][c] * (r * 48 + c + 1);
    return sum;
}
)c", Pipeline::kOptimized).run(2'000'000);
  CHECK_FALSE(result.timed_out);
  CHECK(result.return_int_signed() == 20743);
}

TEST_CASE("counter_step_sink sim: a column loop whose counter is in X") {
  // stuph_draw.c's font_draw. The count goes down in X in front of the
  // 16-bit add to the bank's pointer, so the `DEX` moves down to the
  // `BNE`. The first call writes 16 * i + 5 at offset 3 + 0x40 * i, and
  // the second writes 16 * i + 2 + 0x80 at offset 4 + 0x40 * i, for i
  // from 0 to 7. Offsets 3 and 4 mod 8 are weighted 4 and 5, so the sum
  // is 4 * 488 + 5 * 1488.
  const sim::SimResult result = build_sim(R"c(static unsigned char screen[512];
static unsigned char bank[8][128];
unsigned char invert;

void glyph_draw(unsigned char *dst, unsigned char g) {
    for (unsigned char i = 0; i < 8; i++) {
        *dst = bank[i][g] ^ invert;
        dst += 0x40;
    }
}

int main(void) {
    for (unsigned char i = 0; i < 8; i++)
        for (unsigned char g = 0; g < 128; g++)
            bank[i][g] = i * 16 + (g & 15);
    glyph_draw(screen + 3, 5);
    invert = 0x80;
    glyph_draw(screen + 4, 2);
    int sum = 0;
    for (int i = 0; i < 512; i++)
        sum += screen[i] * ((i & 7) + 1);
    return sum;
}
)c", Pipeline::kOptimized).run(2'000'000);
  CHECK_FALSE(result.timed_out);
  CHECK(result.return_int_signed() == 9392);
}

}  // namespace c6502::suite
