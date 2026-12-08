struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned int g0 = 69;
long g1 = 74;
unsigned char g2 = 168;
[[c6502::return_bool_in_carry]] bool f2(long p0 [[c6502::inline_arg(self_contained)]], int * pp) {
    unsigned char l0 = 255;
    *pp += (int)(((p0) & (g1)));
    return ((((l0) && (g1))) << ((p0) & 7));
}
struct s3 f1(long p0, unsigned long p1) {
    unsigned char l0 = p0;
    unsigned char l1 = ((g0) == (((p0) ^ (g1))));
    unsigned _BitInt(32) l2 = l0;
    register unsigned char ry = (unsigned char)(l0);
    int box2 = (int)(l0);
    if (f2(738078, &box2)) l1 += 3; else l1 ^= 5;
    l1 += box2;
    g2 += l1;
    struct s3 r;
    r.a = (int)(l2);
    return r;
}
_BitInt(5) f0(bool pc [[c6502::in_carry]], unsigned char p0, long p1, register unsigned int p2) {
    signed char l0 = p0;
    l0 += pc ? (((255) == (p1))) : 7;
    return 100;
}
int main(void) {
    long r = (long)f0(false, 128, 58, 17);
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    return (int)(r ^ (r >> 16));
}
