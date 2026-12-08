struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
int g0 = 170;
int tbox = 9;
unsigned char tcount;
unsigned char (*gp)(int, unsigned char);
typedef void (*tail_fn)(void);
tail_fn gv [[c6502::zeropage]];
[[c6502::preserves_x, c6502::preserves_y]] unsigned char f3(int p0, unsigned char py) {
    unsigned char l0 = (((!g0)) * ((!g0)));
    l0 += py + (((p0) ^ (p0)));
    return ((p0) % ((((unsigned long)(l0))) | 1));
}
unsigned char tail_g(void) { return gp((int)70, (unsigned char)28); }
unsigned char tail_p(unsigned char (*f)(int, unsigned char)) { return f((int)70, (unsigned char)28); }
void bump_v(void) { tcount += 7; }
void tail_v(void) { gv(); }
long f2(void) {
    long l0 = ((((g0) + (g0))) % ((g0) | 1));
    unsigned char (*fp)(int, unsigned char) = f3;
    __c6502_php(); __c6502_sei();
    l0 ^= fp(l0, g0);
    __c6502_plp();
    g0 += l0;
    return ((((g0) < (l0))) >> ((l0) & 7));
}
struct s2 f1(unsigned long p0, unsigned char p1, bool pc [[c6502::in_carry]], unsigned long p2, unsigned char py) {
    signed char l0 = ((unsigned char)(((0) <= (p2))));
    unsigned int l1 = p1;
    l0 += py + (((32767) + (255)));
    l0 += pc ? (((l0) | (p2))) : 1;
    struct s2 r;
    r.a = (unsigned char)(((((p1) >= (p1))) || (((p1) != (1)))));
    r.b = (signed char)(((((g0) >> ((p0) & 7))) - (((100) >= (p2)))));
    return r;
}
unsigned int f0(unsigned char py) {
    long l0 = ((g0) || (((g0) || (g0))));
    int l1 = ((((l0) >> ((g0) & 7))) % ((100) | 1));
    long l2 = l1;
    l0 += py + (((l1) / ((l1) | 1)));
    l0 ^= (f1(((l0) > (l2)), ((g0) | (l1)), (((g0) < (l1))) > 65, 7, ((l1) == (g0)))).b;
    l0 ^= f2();
    return l1;
}
int main(void) {
    gp = f3;
    gv = bump_v;
    tail_v();
    tail_v();
    long r = (long)f0(38);
    r ^= (long)g0;
    r ^= (long)tail_g() ^ (long)tail_p(f3) ^ tcount;
    return (int)(r ^ (r >> 16));
}
