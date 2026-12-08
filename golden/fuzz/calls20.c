unsigned char g0 = 83;
int g1 = 6;
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
[[c6502::preserves_y]] bool f3(int * pp, unsigned char p0, register unsigned int p1, bool pc [[c6502::in_carry]], unsigned int p2) {
    signed char l0 = p1;
    *pp += (int)(g1);
    l0 += pc ? (((g1) + (p0))) : 5;
    return (~((p1) || (7)));
}
[[c6502::preserves_x, c6502::preserves_y]] static unsigned long f2(register unsigned _BitInt(6) p0, unsigned char p1) {
    int l0 = (((~p1)) / ((p0) | 1));
    l0 += ssum("ab cd ef gh", (unsigned char)(((32767) % ((p1) | 1)))) ^ sfwd((unsigned char)(((g1) + (p0))), "\x7F\x05x");
    int box3 = (int)(l0);
    l0 ^= f3(&box3, 100, ((p0) / ((2) | 1)), (p0) > 40, ((l0) < (p0)));
    l0 += box3;
    return ((((p0) % ((l0) | 1))) | (((p0) ^ (p1))));
}
[[c6502::return_bool_in_carry]] [[c6502::preserves_y]] bool f1(unsigned int p0, register unsigned int p1, unsigned long p2) {
    unsigned _BitInt(6) l0 = ((((unsigned _BitInt(6))(p2))) >> ((((unsigned long)(3))) & 7));
    int l1 = ((long)(100));
    l0 += ssum("ab cd ef gh", (unsigned char)((!g1))) ^ sfwd((unsigned char)(7), "ab cd ef gh");
    l1 ^= f2(((g1) && (p0)), g1);
    g1 += l1;
    int box3 = (int)(l0);
    if (f3(&box3, ((p0) <= (p1)), ((unsigned _BitInt(64))(7)), false, g1)) l1 += 3; else l1 ^= 5;
    l1 += box3;
    return ((g0) ^ (100));
}
[[c6502::return_bool_in_carry]] static bool f0(unsigned long p0 [[c6502::inline_arg]]) {
    long l0 = ((((p0) + (g0))) > (((g0) % ((p0) | 1))));
    unsigned long l1 = ((long)(((255) && (g1))));
    return ((l0) % ((((g1) || (100))) | 1));
}
int main(void) {
    long r = (long)f0(275);
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
