struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
long g0 = 182;
unsigned int g1 = 183;
struct s3 f3(unsigned int p0, int * pp) {
    int l0 = g1;
    *pp += (int)(((g0) != (l0)));
    struct s3 r;
    r.a = (int)(g0);
    return r;
}
[[c6502::preserves_y]] bool f2(int * pp) {
    signed char l0 = g0;
    unsigned int l1 = ((g1) || (3));
    *pp += (int)(((l1) != (2)));
    int box3 = (int)(l0);
    struct s3 t0 = f3(l1, &box3);
    l0 ^= ((long)t0.a);
    l0 += box3;
    g0 += l0;
    return ((((3) != ((*pp)))) == (((32767) << ((g1) & 7))));
}
[[c6502::preserves_y]] bool f1(int p0 [[c6502::inline_arg]]) {
    signed char l0 = ((int)(((int)(g0))));
    unsigned char l1 = ((((100) & (g0))) + (((p0) >= (l0))));
    unsigned long l2 = ((((g0) - (g1))) && (p0));
    long l3 = ((unsigned long)(0));
    int box2 = (int)(l0);
    if (f2(&box2)) l0 += 3; else l0 ^= 5;
    l0 += box2;
    int box3 = (int)(l0);
    __c6502_php(); __c6502_sei();
    l2 ^= (f3(((l2) % ((32767) | 1)), &box3)).a;
    l2 += box3;
    __c6502_plp();
    g1 += l2;
    return ((signed char)(((l0) || (l2))));
}
static unsigned long f0(const char *ps [[c6502::inline_arg(text, self_contained)]]) {
    int l0 = g1;
    int l1 = g1;
    unsigned char l2 = ((((g1) == (l0))) & (((l1) != (g1))));
    long l3 = l1;
    register unsigned char ry = (unsigned char)(l0);
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    int box2 = (int)(l0);
    if (f2(&box2)) l1 += 3; else l1 ^= 5;
    l1 += box2;
    return ((((l1) - (g0))) > (0));
}
int main(void) {
    long r = (long)f0("ab cd ef gh");
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
