struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned char g0 = 17;
int tbox = 9;
unsigned char tcount;
unsigned char (*gp)(unsigned int, signed char, unsigned int);
typedef void (*tail_fn)(void);
tail_fn gv [[c6502::zeropage]];
static unsigned char f2(unsigned int p0, signed char p1, unsigned int p2) {
    signed char l0 = 1;
    int l1 = ((((unsigned char)(p0))) != (p1));
    return ((int)(((g0) / ((p0) | 1))));
}
unsigned char tail_g(void) { return gp((unsigned int)59, (signed char)281, (unsigned int)152); }
unsigned char tail_p(unsigned char (*f)(unsigned int, signed char, unsigned int)) { return f((unsigned int)59, (signed char)281, (unsigned int)152); }
void bump_v(void) { tcount += 7; }
void tail_v(void) { gv(); }
long f1(long p0, long p1) {
    unsigned long l0 = ((((p0) <= (p0))) >= (p1));
    int l1 = ((unsigned char)(((p0) >= (l0))));
    signed char l2 = ((255) || (((l0) / ((g0) | 1))));
    long l3 = ((((32767) / ((p0) | 1))) == (((l1) * (l2))));
    unsigned char (*fp)(unsigned int, signed char, unsigned int) = f2;
    __c6502_php(); __c6502_sei();
    l0 ^= fp(((l1) < (l3)), g0, ((p0) >> ((p0) & 7)));
    __c6502_plp();
    g0 += l0;
    return l3;
}
struct s4 f0(const char *ps [[c6502::inline_arg(text)]], register unsigned int p0, unsigned int p1, long p2, unsigned char py) {
    unsigned int l0 = p2;
    register unsigned char ry = (unsigned char)(l0);
    l0 += py + (((unsigned char)(p0)));
    struct s4 r;
    r.a = (unsigned char)(((((g0) && (p0))) == (((p1) | (ry)))));
    r.b = (int)(((((p2) * (0))) | (((p2) == (l0)))));
    return r;
}
int main(void) {
    gp = f2;
    gv = bump_v;
    tail_v();
    tail_v();
    struct s4 m = f0("\xC1\xFF", 178, 198, 167, 263);
    long r = ((long)m.a + (long)m.b);
    r ^= (long)g0;
    r ^= (long)tail_g() ^ (long)tail_p(f2) ^ tcount;
    return (int)(r ^ (r >> 16));
}
