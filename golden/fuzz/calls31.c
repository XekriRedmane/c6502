signed char g0 = 195;
unsigned int g1 = 36;
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
long f2(long p0, unsigned int p1, unsigned char p2) {
    unsigned char l0 = g1;
    unsigned char l1 = g1;
    unsigned long l2 = ((((l1) + (g0))) | (g0));
    return l0;
}
[[c6502::preserves_x]] static signed char f1(int * pp) {
    int l0 = ((g1) & (((g1) >> ((1) & 7))));
    long l1 = ((((int)(l0))) | (((unsigned long)(g1))));
    register unsigned char ry = (unsigned char)(l0);
    *pp += (int)(l1);
    l0 += ssum("\x7F\x05x", (unsigned char)(g0)) ^ sfwd((unsigned char)(g0), "HELLO");
    return (((*pp)) & (l0));
}
bool f0(bool pc [[c6502::in_carry]], unsigned char p0, unsigned long p1, unsigned char p2, unsigned char p3) {
    long l0 = ((((p0) % ((1000) | 1))) ^ (((p0) > (p3))));
    signed char l1 = p3;
    unsigned char l2 = (!((3) & (g0)));
    unsigned int l3 = ((((p3) >> ((l1) & 7))) >> ((((p1) | (g1))) & 7));
    l0 += pc ? (((long)(1))) : 5;
    return (~(-p2));
}
int main(void) {
    long r = (long)f0(false, 157, 104, 217, 157);
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
