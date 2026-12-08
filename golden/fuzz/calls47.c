struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned int g0 = 141;
int tbox = 9;
unsigned char tcount;
unsigned int (*gp)(signed char);
typedef void (*tail_fn)(void);
tail_fn gv [[c6502::zeropage]];
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
static unsigned int f4(signed char p0) {
    long l0 = ((p0) ^ (((p0) >> ((g0) & 7))));
    long l1 = ((((g0) && (l0))) % ((((p0) || (g0))) | 1));
    unsigned int l2 = p0;
    l2 += ssum("\xC1\xFF", (unsigned char)(((p0) ^ (p0)))) ^ sfwd((unsigned char)(((p0) < (l2))), "");
    return l2;
}
unsigned int tail_g(void) { return gp((signed char)216); }
unsigned int tail_p(unsigned int (*f)(signed char)) { return f((signed char)216); }
void bump_v(void) { tcount += 7; }
void tail_v(void) { gv(); }
int f3(unsigned int p0, unsigned char p1, unsigned char p2, long p3, unsigned char py) {
    unsigned int l0 = ((((p3) + (100))) / ((((p1) % ((p1) | 1))) | 1));
    unsigned char l1 = (((-l0)) | (((p1) != (g0))));
    unsigned int l2 = ((l1) - (l0));
    long l3 = p1;
    l0 += py + (l0);
    unsigned int (*fp)(signed char) = f4;
    for (int it = 0; it < 3; it++) l2 += (fp(l3)) + it;
    return ((((1) || (l0))) > (l1));
}
static signed char f2(unsigned int p0, unsigned long p1, unsigned char py, bool pc [[c6502::in_carry]]) {
    long l0 = 1;
    unsigned int l1 = ((32767) / ((((long)(l0))) | 1));
    unsigned char l2 = ((((l0) + (32767))) <= (((p0) != (l1))));
    signed char l3 = (~((l2) >> ((l1) & 7)));
    l0 += py + (((3) >= (l2)));
    l0 += pc ? (((p0) >= (l1))) : 7;
    l0 += ssum("\xC1\xFF", (unsigned char)(((l1) + (3)))) ^ sfwd((unsigned char)(((long)(l0))), "A");
    return ((((l3) || (g0))) - (((1) > (255))));
}
static struct s3 f1(bool pc [[c6502::in_carry]]) {
    long l0 = ((((g0) == (g0))) + (((0) + (g0))));
    unsigned int l1 = ((((l0) >= (g0))) == (((l0) <= (g0))));
    long l2 = ((((long)(g0))) == (g0));
    register unsigned char ry = (unsigned char)(l0);
    l0 += pc ? (3) : 2;
    struct s3 r;
    r.a = (int)(((signed char)(l2)));
    return r;
}
[[c6502::preserves_x]] static long f0(register unsigned int p0, long p1, signed char p2) {
    unsigned long l0 = (-((long)(p0)));
    unsigned long l1 = ((((g0) < (p1))) / ((((int)(1000))) | 1));
    int l2 = ((((long)(p0))) << ((l0) & 7));
    unsigned long l3 = (((!p2)) != (g0));
    register unsigned char ry = (unsigned char)(l0);
    l0 += ssum("HELLO", (unsigned char)(((7) != (255)))) ^ sfwd((unsigned char)(((p2) << ((l3) & 7))), "\x7F\x05x");
    struct s3 t0 = f1(false);
    l3 ^= ((long)t0.a);
    l1 ^= f2(((p1) ^ (p1)), ((p2) * (p1)), ((p1) << ((p2) & 7)), (((ry) - (l2))) > 21);
    return ry;
}
int main(void) {
    gp = f4;
    gv = bump_v;
    tail_v();
    tail_v();
    long r = (long)f0(112, 177, 46);
    r ^= (long)g0;
    r ^= (long)tail_g() ^ (long)tail_p(f4) ^ tcount;
    return (int)(r ^ (r >> 16));
}
