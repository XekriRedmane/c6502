struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
_BitInt(2) g0 = 1;
[[c6502::return_bool_in_carry]] [[c6502::preserves_y]] bool f4(register unsigned char p0, signed char p1, unsigned int p2, unsigned int p3 [[c6502::inline_arg]]) {
    signed char l0 = ((g0) >> (((!p2)) & 7));
    int l1 = ((((0) + (1))) && (((p0) >= (p1))));
    _BitInt(23) l2 = ((((p2) >> ((l1) & 7))) <= (((p2) ^ (g0))));
    long l3 = ((l2) / ((g0) | 1));
    register unsigned char ry = (unsigned char)(l0);
    return l2;
}
static signed char f3(bool pc [[c6502::in_carry]], signed char p0) {
    long l0 = p0;
    int l1 = ((((p0) / ((1000) | 1))) + (((g0) || (g0))));
    long l2 = (!l0);
    unsigned long l3 = ((((0) == (l0))) ^ (((l0) << ((l0) & 7))));
    l0 += pc ? (((32767) >= (l0))) : 4;
    l3 ^= f4((!100), ((1000) >> ((1000) & 7)), 0, 23516);
    return l2;
}
[[c6502::return_bool_in_carry]] bool f2(void) {
    _BitInt(2) l0 = ((((g0) + (g0))) <= (100));
    unsigned long l1 = ((((long)(l0))) / ((g0) | 1));
    long l2 = (((!0)) || (((l1) == (l0))));
    __c6502_php(); __c6502_sei();
    if (f4(((_BitInt(23))(l2)), g0, ((7) / ((l2) | 1)), 15084)) l2 += 3; else l2 ^= 5;
    __c6502_plp();
    return ((((l2) != (g0))) % ((l2) | 1));
}
[[c6502::return_bool_in_carry]] static bool f1(int * pp, bool pc [[c6502::in_carry]], register _BitInt(2) p0, _BitInt(23) p1, unsigned long p2, unsigned int p3) {
    _BitInt(23) l0 = ((int)(p2));
    signed char l1 = ((((p0) && (l0))) ^ (((p1) & (g0))));
    unsigned long l2 = ((((l1) < (l0))) <= (((p0) / ((l0) | 1))));
    *pp += (int)(((7) >= (p2)));
    l0 += pc ? (p1) : 5;
    __c6502_php(); __c6502_sei();
    l0 ^= f3((((p3) % (((*pp)) | 1))) > 6, 7);
    __c6502_plp();
    g0 += l0;
    __c6502_php(); __c6502_sei();
    if (f4(((1000) <= (l0)), ((l2) <= (p3)), l1, 18250)) l0 += 3; else l0 ^= 5;
    __c6502_plp();
    return ((((g0) && (p3))) % ((((l1) && (l1))) | 1));
}
struct s5 f0(const char *ps [[c6502::inline_arg(text, self_contained)]], register _BitInt(2) p0, unsigned long p1, int p2) {
    unsigned char l0 = g0;
    _BitInt(23) l1 = ((((g0) ^ (g0))) >> ((((p0) ^ (p0))) & 7));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    l1 ^= f3(false, ((p0) >> ((p0) & 7)));
    g0 += l1;
    struct s5 r;
    r.a = (long)(p2);
    r.b = (unsigned char)(((p1) << ((l0) & 7)));
    r.c = (int)(((((32767) + (p0))) || (p0)));
    return r;
}
int main(void) {
    struct s5 m = f0("\x7F\x05x", 107, 171, 99);
    long r = ((long)m.a + (long)m.b + (long)m.c);
    r ^= (long)g0;
    return (int)(r ^ (r >> 16));
}
