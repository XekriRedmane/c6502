struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned int g0 = 28;
int g1 = 192;
struct s1 f2(long p0, register unsigned char p1, long p2, int p3) {
    unsigned long l0 = ((g0) || (((g0) << ((p0) & 7))));
    long l1 = (~((g0) != (g1)));
    int l2 = ((((p3) * (7))) >= (p0));
    int l3 = ((((g0) / ((p1) | 1))) ^ (((p1) ^ (1))));
    struct s1 r;
    r.a = (unsigned char)(((((1) >= (g0))) && (g1)));
    return r;
}
int f1(unsigned int p0) {
    unsigned long l0 = g1;
    unsigned char l1 = ((g1) * (((g0) < (p0))));
    unsigned int l2 = ((((32767) == (p0))) % ((1000) | 1));
    int l3 = ((((7) - (3))) * (p0));
    return ((((l0) < (g1))) < (((unsigned char)(g0))));
}
unsigned long f0(bool pc [[c6502::in_carry]]) {
    signed char l0 = g1;
    signed char l1 = ((((3) * (g1))) ^ ((-l0)));
    register unsigned char ry = (unsigned char)(l0);
    l0 += pc ? (((0) || (g0))) : 7;
    return g1;
}
int main(void) {
    long r = (long)f0(true);
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
