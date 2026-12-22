#include <stdint.h>
#include <stdbool.h>
[[c6502::zeropage]] uint8_t g0 = 1;
uint8_t g1 = 7, g2;
static uint8_t m0 = 3;
static uint8_t m1 = 0;
uint8_t buf[40];
uint16_t w0, w1 = 0x1234;
uint8_t h0(uint8_t q) {
  uint8_t s = 0, i = 4;
  do {
    s += g0;
    s ^= m0;
    buf[(q + i) & 31] += s;
  } while (--i);
  return s + g1;
}
uint8_t h1(void) {
  return g0 ^ g2 ^ m1;
}
[[c6502::preserves_x, c6502::preserves_y]] static void f0(uint8_t a) {
  uint8_t t0 = g1;
  uint8_t s;
  uint8_t t1 = 3;
  uint8_t *p = buf + 10;
  uint8_t i1 = 0;
  if (!(uint8_t)(t0 - 0x20)) {
    if (m1 >= 3) {
      w1 += 1;
      w0 = w1 ^ 3;
    }
    g0 = t1;
  } else {
    if (m0 == 0x20) {
      p[a & 7] = t1;
      m0 = 3;
    }
    if (g1 >= 9) {
      ++g2;
      if (g1 >= 9) {
        g1 = t0;
        p[t1 & 7] = t1;
      } else {
        --t0;
      }
    } else {
      g0 = buf[t0 & 31];
      w1 += 1;
    }
  }
  i1 = (uint8_t)((t0 & 7) + 1);
  do {
    --i1;
    buf[i1] = g2;
  } while (i1 != 0);
  {
    h0(buf[a & 31]);
    return;
  }
}
unsigned acc = 1;
void mix(uint8_t v) {
  acc = acc * 5 + v + (acc >> 9);
}
int main(void) {
  f0(0);
  mix(0);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  f0(3);
  mix(0);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  for (uint8_t i = 0; i < 40; i++) mix(buf[i]);
  return acc & 0x7FFF;
}
