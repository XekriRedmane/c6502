int g0 = 88;
unsigned long g1 = 78;
int g2 = 179;
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
[[c6502::preserves_x, c6502::preserves_y]] static unsigned char f2(unsigned long p0, signed char p1, _BitInt(57) p2, long p3, unsigned char py) {
    unsigned long l0 = ((((100) | (g2))) <= (p0));
    unsigned char l1 = (!p0);
    l0 += py + (3);
    l0 += ssum("ab cd ef gh", (unsigned char)(((g2) >= (p0)))) ^ sfwd((unsigned char)(100), "ab cd ef gh");
    return ((((l0) << ((p1) & 7))) | (((g0) ^ (g1))));
}
[[c6502::return_bool_in_carry]] bool f1(signed char p0, _BitInt(61) p1, unsigned char p2) {
    int l0 = ((((signed char)(g1))) ^ (((g2) == (p2))));
    unsigned long l1 = ((((p1) < (p0))) & (((p1) != (0))));
    _BitInt(57) l2 = ((3) > (((g0) + (g2))));
    l2 += ssum("ab cd ef gh", (unsigned char)(((unsigned char)(l2)))) ^ sfwd((unsigned char)(((p2) * (l0))), "ab cd ef gh");
    unsigned char (*fp)(unsigned long, signed char, _BitInt(57), long, unsigned char) = f2;
    for (int it = 0; it < 3; it++) l2 += (fp(((l0) < (p0)), ((g2) - (0)), ((g1) * (1)), ((0) < (p2)), ((unsigned long)(g0)))) + it;
    return ((l1) >= (((l1) || (p1))));
}
static bool f0(void) {
    _BitInt(57) l0 = 2;
    int l1 = (!g1);
    long l2 = ((((g1) * (g0))) * (((g0) | (l0))));
    l1 += ssum("ab cd ef gh", (unsigned char)(((2) >> ((l2) & 7)))) ^ sfwd((unsigned char)(((g0) >= (l1))), "A");
    return ((((g1) << ((l0) & 7))) <= (((32767) && (g1))));
}
int main(void) {
    long r = (long)f0();
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    return (int)(r ^ (r >> 16));
}
