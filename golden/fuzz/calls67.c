struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned int g0 = 119;
unsigned int f2(signed char p0) {
    unsigned int l0 = (((!g0)) <= (3));
    return (!((g0) % ((p0) | 1)));
}
unsigned long f1(int * pp, int p0 [[c6502::inline_arg(self_contained)]]) {
    long l0 = p0;
    unsigned int l1 = ((((l0) >= (l0))) * (g0));
    register unsigned char ry = (unsigned char)(l0);
    *pp += (int)(((p0) && (2)));
    return ((((ry) && (l1))) && ((((*pp)) * (l0))));
}
struct s2 f0(const char *ps [[c6502::inline_arg(text)]], long p0, int p1, unsigned char p2) {
    long l0 = p1;
    long l1 = l0;
    register unsigned char ry = (unsigned char)(l0);
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    int box1 = (int)(l0);
    __c6502_php(); __c6502_sei();
    for (int it = 0; it < 3; it++) l0 += (f1(&box1, 32166)) + it;
    l0 += box1;
    __c6502_plp();
    g0 += l0;
    return (struct s2){(unsigned char)(((((l1) * (ry))) | (((p0) / ((p1) | 1))))), (signed char)(p0)};
}
int main(void) {
    struct s2 m = f0("\x7F\x05x", 245, 51, 48);
    long r = ((long)m.a + (long)m.b);
    r ^= (long)g0;
    return (int)(r ^ (r >> 16));
}
