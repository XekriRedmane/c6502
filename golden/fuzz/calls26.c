struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned char g0 = 110;
long g1 = 139;
signed char g2 = 32;
long f3(const char *ps [[c6502::inline_arg(text)]], unsigned int p0, int p1, unsigned char p2) {
    int l0 = ((((7) <= (g1))) - (((p0) || (g1))));
    signed char l1 = ((((g1) - (g0))) * (((p0) ^ (g2))));
    unsigned char l2 = ((((l0) <= (l1))) & (((p0) - (l1))));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    return l0;
}
static struct s4 f2(register unsigned char p0, bool pc [[c6502::in_carry]], int * pp, const char *ps [[c6502::inline_arg(text, self_contained)]]) {
    unsigned char l0 = p0;
    signed char l1 = ((long)(g2));
    signed char l2 = ((((l1) / ((p0) | 1))) <= (((g0) <= (32767))));
    long l3 = ((((l1) <= (g0))) < (g1));
    *pp += (int)(p0);
    l0 += pc ? (g2) : 4;
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    l3 ^= f3("HELLO", ((p0) % ((g0) | 1)), (-32767), ((0) / (((*pp)) | 1)));
    g0 += l3;
    struct s4 r;
    r.a = (unsigned char)(l0);
    r.b = (int)((((!(*pp))) && (l0)));
    return r;
}
struct s5 f1(unsigned long p0, register unsigned char p1, unsigned long p2, unsigned char py, const char *ps [[c6502::inline_arg(text)]]) {
    unsigned long l0 = ((((p2) != (7))) & (((p0) >> ((g1) & 7))));
    long l1 = 7;
    l0 += py + (g2);
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    int box2 = (int)(l0);
    l0 ^= (f2(((g2) >> ((l1) & 7)), true, &box2, "ab cd ef gh")).b;
    l0 += box2;
    l1 ^= f3("ab cd ef gh", ((1) > (p1)), g0, ((p1) * (l1)));
    g0 += l1;
    struct s5 r;
    r.a = (long)(((((g2) - (1000))) != (((l1) == (l1)))));
    r.b = (unsigned char)(p1);
    r.c = (int)(((g0) | (((7) * (g1)))));
    return r;
}
signed char f0(long p0, register unsigned char p1, unsigned long p2 [[c6502::inline_arg(self_contained)]], unsigned int p3, unsigned char py) {
    int l0 = g1;
    l0 += py + (((0) << ((p2) & 7)));
    int box2 = (int)(l0);
    __c6502_php(); __c6502_sei();
    struct s4 t1 = f2(((p3) & (p1)), false, &box2, "ab cd ef gh");
    l0 ^= ((long)t1.a + (long)t1.b);
    l0 += box2;
    __c6502_plp();
    g1 += l0;
    l0 ^= f3("", ((p2) != (g0)), ((signed char)(32767)), (!g1));
    return ((((unsigned long)(g2))) & (100));
}
int main(void) {
    long r = (long)f0(178, 187, 123, 71, 256);
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    return (int)(r ^ (r >> 16));
}
