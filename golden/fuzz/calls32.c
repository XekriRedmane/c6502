unsigned char g0 = 77;
unsigned int f2(long p0, signed char p1, unsigned char py) {
    int l0 = ((g0) >= (p0));
    signed char l1 = ((l0) * (7));
    l0 += py + (((l0) > (l0)));
    return ((p1) == (((p0) & (p0))));
}
[[c6502::return_bool_in_carry]] [[c6502::preserves_y]] bool f1(register signed char p0, long p1, unsigned char py) {
    signed char l0 = g0;
    l0 += py + (l0);
    return ((g0) <= (((3) ^ (p1))));
}
[[c6502::preserves_x]] signed char f0(int * pp) {
    long l0 = ((((g0) ^ (g0))) >= (((g0) < (g0))));
    unsigned char l1 = ((long)((!g0)));
    unsigned char l2 = l0;
    unsigned int l3 = ((l0) && (((unsigned long)(l0))));
    *pp += (int)(((l1) ^ (l0)));
    unsigned int (*fp)(long, signed char, unsigned char) = f2;
    l1 ^= fp(((signed char)(g0)), ((g0) / ((g0) | 1)), ((0) * (l3)));
    if (f1(((long)(l0)), (-0), (*pp))) l1 += 3; else l1 ^= 5;
    return (((((*pp)) || (g0))) <= (((g0) ^ ((*pp)))));
}
int main(void) {
    int mbox = 5;
    long r = (long)f0(&mbox);
    r ^= (long)g0;
    return (int)(r ^ (r >> 16));
}
