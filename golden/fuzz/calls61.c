struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned int g0 = 82;
int rec(int d, int x) {
    unsigned char a = (unsigned char)(x * 7);
    long b = (long)x * 3;
    if (d <= 0) return x & 255;
    [[c6502::save_hardware_stack]] int r = rec(d - 1, (x * 3 + d) & 1023);
    return (r + a + (int)(b & 15)) & 1023;
}
[[c6502::return_bool_in_carry]] bool f5(long p0, _BitInt(16) p1, register _BitInt(16) p2, unsigned int p3 [[c6502::inline_arg]], int * pp, unsigned char py) {
    _BitInt(16) l0 = ((((0) | (100))) / ((((32767) * (p3))) | 1));
    *pp += (int)(((l0) | (l0)));
    l0 += py + ((*pp));
    l0 += rec(3, (int)(((p3) ^ ((*pp)))));
    return p3;
}
bool f4(register _BitInt(2) p0, unsigned long p1 [[c6502::inline_arg]]) {
    long l0 = p0;
    int l1 = (~((_BitInt(16))(p1)));
    int box5 = (int)(l0);
    if (f5(((32767) % ((p0) | 1)), ((l0) - (p1)), l0, 12704, &box5, ((g0) / ((p1) | 1)))) l0 += 3; else l0 ^= 5;
    l0 += box5;
    return p1;
}
struct s4 f3(_BitInt(16) p0, unsigned char py, const char *ps [[c6502::inline_arg(text)]]) {
    int l0 = ((255) << (((~2)) & 7));
    _BitInt(2) l1 = g0;
    unsigned char l2 = ((l1) == (p0));
    l0 += py + (((l1) + (1000)));
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    for (int it = 0; it < 3; it++) l2 += (f4(p0, 11422)) + it;
    l0 += rec(3, (int)(((l2) | (l0))));
    struct s4 r;
    r.a = (unsigned char)(((((long)(g0))) & (((l2) < (g0)))));
    r.b = (int)(((255) + (l1)));
    return r;
}
bool f2(int * pp, unsigned long p0, bool pc [[c6502::in_carry]]) {
    signed char l0 = ((255) & (((p0) * (g0))));
    *pp += (int)(((255) + (7)));
    l0 += pc ? (((_BitInt(16))(3))) : 4;
    l0 += rec(3, (int)(((p0) + (100))));
    return ((p0) ^ (((p0) & (0))));
}
bool f1(unsigned long p0 [[c6502::inline_arg]], unsigned char py) {
    int l0 = ((((unsigned int)(p0))) + (((signed char)(p0))));
    unsigned int l1 = ((p0) % ((g0) | 1));
    l0 += py + (((g0) < (g0)));
    l1 += rec(3, (int)(((l0) * (g0))));
    return ((((l0) / ((2) | 1))) ^ (l0));
}
[[c6502::return_bool_in_carry]] static bool f0(const char *ps [[c6502::inline_arg(text)]], unsigned long p0, unsigned long p1, register unsigned char p2) {
    _BitInt(2) l0 = ((signed char)(((p2) > (100))));
    unsigned long l1 = p1;
    long l2 = ((((p1) == (g0))) << ((((p0) - (p0))) & 7));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    if (f4(((g0) << ((255) & 7)), ((p1) & (l0)))) l1 += 3; else l1 ^= 5;
    g0 += l1;
    int box5 = (int)(l0);
    l0 ^= f5(((p1) * (255)), (!1000), ((p0) >= (p0)), 4044, &box5, ((l1) % ((p2) | 1)));
    l0 += box5;
    g0 += l0;
    l1 += rec(3, (int)(255));
    return p1;
}
int main(void) {
    long r = (long)f0("\xC1\xFF", 157, 128, 217);
    r ^= (long)g0;
    return (int)(r ^ (r >> 16));
}
