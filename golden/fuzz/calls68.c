struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned long g0 = 128;
signed char g1 = 155;
long g2 = 62;
int tbox = 9;
unsigned char tcount;
unsigned long (*gp)(signed char, long, unsigned long, unsigned char, unsigned char);
typedef void (*tail_fn)(void);
tail_fn gv [[c6502::zeropage]];
[[c6502::preserves_x]] unsigned long f5(signed char p0, long p1, unsigned long p2, unsigned char p3, unsigned char py) {
    unsigned int l0 = p0;
    unsigned int l1 = (!100);
    int l2 = ((p3) + (((32767) >> ((g2) & 7))));
    l0 += py + (((g2) >> ((p2) & 7)));
    return p1;
}
unsigned long tail_g(void) { return gp((signed char)176, (long)17, (unsigned long)58, (unsigned char)51, (unsigned char)285); }
unsigned long tail_p(unsigned long (*f)(signed char, long, unsigned long, unsigned char, unsigned char)) { return f((signed char)176, (long)17, (unsigned long)58, (unsigned char)51, (unsigned char)285); }
void bump_v(void) { tcount += 7; }
void tail_v(void) { gv(); }
bool f4(unsigned int p0, register unsigned int p1, long p2, unsigned int p3 [[c6502::inline_arg(self_contained)]]) {
    long l0 = ((((g2) << ((g0) & 7))) >= (((0) == (g0))));
    long l1 = ((((g1) | (p2))) > (((3) != (g2))));
    unsigned int l2 = ((p0) / (((!g0)) | 1));
    register unsigned char ry = (unsigned char)(l0);
    return ((((g0) <= (7))) > (((signed char)(l0))));
}
long f3(unsigned char p0 [[c6502::inline_arg]], unsigned char py) {
    unsigned char l0 = ((((g1) == (g1))) > (((g1) != (g1))));
    register unsigned char ry = (unsigned char)(l0);
    l0 += py + (((255) || (32767)));
    __c6502_php(); __c6502_sei();
    l0 ^= f4(((p0) & (100)), g0, 3, 27985);
    __c6502_plp();
    g1 += l0;
    return ((((g0) - (ry))) * (((7) != (p0))));
}
[[c6502::preserves_y]] struct s3 f2(int * pp, signed char p0, int p1, signed char p2) {
    long l0 = (((~p1)) / ((((unsigned long)(p1))) | 1));
    unsigned int l1 = ((((l0) << ((p2) & 7))) == (((g0) < (p0))));
    unsigned char l2 = p1;
    *pp += (int)(((l2) | (l1)));
    unsigned long (*fp)(signed char, long, unsigned long, unsigned char, unsigned char) = f5;
    for (int it = 0; it < 3; it++) l2 += (fp(p2, (((*pp)) > (32767)), ((g1) >= (p1)), ((l0) & (p1)), ((unsigned int)(l1)))) + it;
    g1 += l2;
    struct s3 r;
    r.a = (int)(p1);
    return r;
}
[[c6502::preserves_y]] struct s1 f1(int * pp) {
    unsigned char l0 = ((((0) == (32767))) * (0));
    unsigned int l1 = g1;
    unsigned int l2 = ((signed char)(((g1) << ((g0) & 7))));
    unsigned long l3 = 255;
    register unsigned char ry = (unsigned char)(l0);
    *pp += (int)(l2);
    struct s1 r;
    r.a = (unsigned char)(((3) & (ry)));
    return r;
}
static unsigned long f0(const char *ps [[c6502::inline_arg(text)]], register unsigned int p0, bool pc [[c6502::in_carry]], long p1) {
    int l0 = p0;
    l0 += pc ? (((3) ^ (g1))) : 5;
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    __c6502_php(); __c6502_sei();
    l0 ^= f4(((p1) << ((g0) & 7)), ((p1) || (0)), ((1000) <= (p0)), 8476);
    __c6502_plp();
    g0 += l0;
    return p1;
}
int main(void) {
    gp = f5;
    gv = bump_v;
    tail_v();
    tail_v();
    long r = (long)f0("\xC1\xFF", 91, true, 29);
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    r ^= (long)tail_g() ^ (long)tail_p(f5) ^ tcount;
    return (int)(r ^ (r >> 16));
}
