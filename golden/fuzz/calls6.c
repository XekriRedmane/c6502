int g0 = 9;
signed char g1 = 37;
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
[[c6502::return_bool_in_carry]] bool f2(unsigned long p0, unsigned long p1, register int p2, bool pc [[c6502::in_carry]], unsigned long p3) {
    int l0 = ((signed char)(p2));
    signed char l1 = ((((3) && (g1))) >> ((((unsigned int)(g0))) & 7));
    int l2 = ((unsigned int)(((g0) <= (p3))));
    unsigned char l3 = l2;
    register unsigned char ry = (unsigned char)(l0);
    l0 += pc ? (g1) : 9;
    l3 += ssum("HELLO", (unsigned char)(((g1) % ((p1) | 1)))) ^ sfwd((unsigned char)(((unsigned char)(l0))), "\x7F\x05x");
    return ((int)(((g0) <= (l2))));
}
[[c6502::return_bool_in_carry]] static bool f1(const char *ps [[c6502::inline_arg(text, self_contained)]], long p0, long p1, unsigned long p2, int * pp) {
    unsigned long l0 = ((unsigned int)(((g0) == (p0))));
    unsigned int l1 = ((((p0) << ((l0) & 7))) > (((0) << ((p0) & 7))));
    register unsigned char ry = (unsigned char)(l0);
    *pp += (int)(((l1) != (255)));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    if (f2(ry, ((ry) <= (p2)), ((ry) >> ((p2) & 7)), ((((*pp)) && (1))) > 31, ((2) > (p1)))) l1 += 3; else l1 ^= 5;
    return (((~p0)) > (((p1) > (p1))));
}
unsigned long f0(const char *ps [[c6502::inline_arg(text)]], int p0, signed char p1) {
    long l0 = ((unsigned long)(((g1) + (p0))));
    long l1 = 1;
    register unsigned char ry = (unsigned char)(l0);
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    l1 += ssum("\xC1\xFF", (unsigned char)(((g1) && (g0)))) ^ sfwd((unsigned char)(((p0) <= (l0))), "\xC1\xFF");
    __c6502_php(); __c6502_sei();
    for (int it = 0; it < 3; it++) l1 += (f2(((1000) % ((p0) | 1)), ((1000) || (g1)), p0, (((l1) - (p0))) > 98, ((g0) && (1)))) + it;
    __c6502_plp();
    return ((ry) - (((l1) - (g0))));
}
int main(void) {
    long r = (long)f0("ab cd ef gh", 107, 221);
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
