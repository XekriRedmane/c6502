unsigned char g0 = 123;
long g1 = 162;
unsigned long g2 = 115;
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
static int f3(bool pc [[c6502::in_carry]], unsigned char py) {
    unsigned char l0 = g2;
    int l1 = ((((g0) << ((g2) & 7))) || (((g2) != (l0))));
    signed char l2 = ((((g1) | (7))) % ((((g0) || (l1))) | 1));
    unsigned int l3 = ((((g2) > (g0))) + (l2));
    l0 += py + (((l0) << ((g2) & 7)));
    l0 += pc ? ((~l2)) : 9;
    return (((!l3)) + (((l1) <= (g2))));
}
_BitInt(25) f2(int * pp, _BitInt(18) p0, unsigned char p1 [[c6502::inline_arg(self_contained)]], unsigned char py) {
    unsigned char l0 = ((g0) & (((g1) <= (p0))));
    _BitInt(18) l1 = ((((l0) >= (7))) / ((((g1) % ((g2) | 1))) | 1));
    _BitInt(18) l2 = ((((l1) <= (100))) ^ (((7) - (g2))));
    int l3 = p1;
    register unsigned char ry = (unsigned char)(l0);
    *pp += (int)((~l0));
    l0 += py + (((l0) >> ((g0) & 7)));
    return (((-p0)) >= (((100) - (l3))));
}
[[c6502::return_bool_in_carry]] bool f1(const char *ps [[c6502::inline_arg(text, self_contained)]]) {
    unsigned int l0 = ((((g1) % ((g2) | 1))) != (((_BitInt(25))(g0))));
    _BitInt(25) l1 = ((((g0) << ((g1) & 7))) > ((~l0)));
    unsigned int l2 = ((((3) << ((g0) & 7))) >= (1));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    l1 += ssum("", (unsigned char)(((3) != (l2)))) ^ sfwd((unsigned char)(((3) / ((g0) | 1))), "ab cd ef gh");
    return ((7) > (l0));
}
[[c6502::return_bool_in_carry]] bool f0(bool pc [[c6502::in_carry]], _BitInt(18) p0, long p1, unsigned char py) {
    int l0 = ((((p0) <= (0))) * (((g1) + (g2))));
    register unsigned char ry = (unsigned char)(l0);
    l0 += py + (((p0) & (ry)));
    l0 += pc ? (ry) : 3;
    l0 += ssum("A", (unsigned char)(((255) > (l0)))) ^ sfwd((unsigned char)(g0), "\x7F\x05x");
    int box2 = (int)(l0);
    l0 ^= f2(&box2, ((ry) << ((p1) & 7)), g0, 100);
    l0 += box2;
    g1 += l0;
    for (int it = 0; it < 3; it++) l0 += (f3((((g2) + (g2))) > 15, ((g0) && (g2)))) + it;
    g2 += l0;
    return ((unsigned char)(((2) ^ (l0))));
}
int main(void) {
    long r = (long)f0(true, 210, 29, 254);
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    return (int)(r ^ (r >> 16));
}
