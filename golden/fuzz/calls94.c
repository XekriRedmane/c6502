int g0 = 77;
unsigned int f3(int * pp, unsigned long p0, unsigned char p1, int p2) {
    signed char l0 = ((0) | (((p0) != (2))));
    unsigned int l1 = 32767;
    unsigned long l2 = ((((7) || (l1))) & ((~0)));
    *pp += (int)((!l2));
    return g0;
}
unsigned int f2(unsigned char p0, unsigned long p1) {
    int l0 = (-((g0) >= (g0)));
    unsigned int l1 = ((((g0) && (p0))) % ((p1) | 1));
    int l2 = ((l0) % ((l1) | 1));
    int box3 = (int)(l0);
    unsigned int (*fp)(int *, unsigned long, unsigned char, int) = f3;
    l2 ^= fp(&box3, ((p0) == (p0)), ((int)(p0)), ((100) & (p0)));
    l2 += box3;
    return ((l1) && (((l1) >> ((p1) & 7))));
}
[[c6502::preserves_y]] int f1(signed char p0, unsigned int p1 [[c6502::inline_arg]], signed char p2, unsigned long p3) {
    signed char l0 = ((p2) <= (((long)(p1))));
    int l1 = 100;
    unsigned char l2 = 32767;
    unsigned char l3 = l2;
    return ((((0) >= (p2))) | (((2) / ((p1) | 1))));
}
unsigned int f0(int p0, unsigned int p1, const char *ps [[c6502::inline_arg(text, self_contained)]]) {
    signed char l0 = ((((p0) == (p0))) != (((g0) || (p0))));
    unsigned char l1 = ((1) * ((~l0)));
    int l2 = ((unsigned int)(((1) ^ (p1))));
    register unsigned char ry = (unsigned char)(l0);
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    l2 ^= f1(((l1) <= (g0)), ((l2) + (100)), ((l0) ^ (p0)), ((g0) * (1)));
    return ((((32767) * (l2))) & (((p0) >> ((3) & 7))));
}
int main(void) {
    long r = (long)f0(65, 9, "");
    r ^= (long)g0;
    return (int)(r ^ (r >> 16));
}
