#include <stdint.h>
#include <stdbool.h>
uint8_t g0 = 1;
uint8_t g1 = 7, g2;
[[c6502::zeropage]] static uint8_t m0 = 3;
static uint8_t m1 = 0;
#define buf ((uint8_t *)0x5000)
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
char f0(uint8_t a, uint8_t b, uint8_t c) {
  uint8_t t0 = 0;
  uint8_t s;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t i1 = 0;
  uint8_t i2 = 0;
  uint8_t i3 = 0;
  i1 = 4;
  for (;;) {
    if (i1 == 1) break;
    g0 = 5;
    i2 = 2;
    while (i2) {
      --i2;
      if (i1 == 5) return ((uint8_t)(i2 & c)) >> ((uint8_t)(2 + i2) & 7);
      {
        q = (uint8_t *)((uint16_t)r ^ 0x0200);
        *r = t0;
        *q = g1;
      }
    }
    i3 = (uint8_t)((c & 7) + 1);
    for (;;) {
      if (i3 == 1) return h1();
      b = i1;
      {
        q = (uint8_t *)((uint16_t)r ^ 0x0200);
        *r = t0;
        *q = g1;
      }
      ++c;
      if (g1 == 5) {
        if (m1 >= 0) {
          buf[i1] = a;
          g1 = a;
        }
      } else {
        if (i1 == 5) {
          a = i3;
          b = (uint8_t)((uint8_t)(g2 | 0x7F) & m0);
        }
        g2 = i3;
      }
      i3--;
    }
    ++a;
    i1--;
  }
  i1 = m0;
  buf[c & 31] = i1;
  return h1();
}
[[c6502::preserves_x, c6502::preserves_y]] int8_t f1(uint8_t a) {
  uint8_t t0 = 0;
  uint8_t s;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t *p = buf + 10;
  uint8_t i4 = 0;
  uint8_t i5 = 0;
  uint8_t i6 = 0;
  i4 = (uint8_t)((t0 & 7) + 1);
  for (;;) {
    if (i4 == 1) return h0(1);
    buf[a & 31] = 3;
    i4--;
  }
  for (i5 = 0; i5 < 3; i5++) {
    s = t0;
    t0 = a;
    a = s;
    i6 = 0;
    do {
      buf[i5 & 31] = 222;
      g1 = a;
      --m1;
    } while (++i6 < 9);
    i6 = 2;
    if ((uint8_t)(t0 + i5)) break;
  }
  i5 = a;
  if (a) {
    switch (t0 & 7) {
      case 0: p[a & 7] = g1;
      break;
      case 1: g0 = 0;
      break;
      case 2: buf[a & 7] = m1;
      case 3: if (a < a) {
        if (t0 >= t0) {
          buf[i5 & 31] = g1;
          buf[a & 31] = i5;
        }
      }
      break;
      case 4: i5 = a;
      case 5: buf[i5 & 31] = m0;
      break;
      default: g1 = 5;
    }
  }
  if ((uint16_t)r < 0x5700) r += 0x0100;
  return f0(i5, 0xFF, i5);
}
[[c6502::preserves_x, c6502::preserves_y]] uint8_t f2(void) {
  uint8_t t0 = g1;
  uint8_t s;
  uint8_t t1 = 5;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t *p = buf + 2;
  uint8_t i7 = 0;
  if (!buf[t0 & 31]) {
    --m1;
  } else {
    if (m0 == 0) {
      {
        q = (uint8_t *)((uint16_t)r ^ 0x0200);
        *r = t0;
        *q = g1;
      }
    } else {
      if (g1 != t1) {
        buf[t1 & 31] = (uint8_t)(t1 & buf[t0 & 31]);
        p[t1 & 7] = 0;
      } else {
        if ((uint16_t)r < 0x5700) r += 0x0100;
        buf[t0 & 7] = 0;
      }
    }
  }
  i7 = 9;
  do {
    --i7;
    s = t1;
    t1 = p[i7 & 7];
    g0 = s;
    if (!t1) {
      {
        q = (uint8_t *)((uint16_t)r ^ 0x0200);
        *r = t0;
        *q = g1;
      }
      t0 = t0;
    }
    {
      q = (uint8_t *)((uint16_t)r ^ 0x0200);
      *r = t0;
      *q = g1;
    }
  } while (i7 != 0);
  return 0 >> (0xFF & 7);
}
unsigned acc = 1;
void mix(uint8_t v) {
  acc = acc * 5 + v + (acc >> 9);
}
int main(void) {
  for (uint16_t i = 0; i < 0x0A00; i++) buf[i] = 0;
  mix(f0(1, 2, 0x7F));
  if (f0(1, 2, 0x7F)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f1(0));
  if (f1(0)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f2());
  if (f2()) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f0(2, 0, 5));
  if (f0(2, 0, 5)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f1(0));
  if (f1(0)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f2());
  if (f2()) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  for (uint8_t i = 0; i < 40; i++) mix(buf[i]);
  for (uint16_t i = 48; i < 0x0A00; i += 256) mix(buf[i]);
  return acc & 0x7FFF;
}
