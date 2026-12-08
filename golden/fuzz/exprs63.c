unsigned _BitInt(55) v0 = ((unsigned _BitInt(55))0x40000000000000ULL);
unsigned _BitInt(55) v1 = ((unsigned _BitInt(55))0x0ULL);
unsigned char v2 = ((unsigned char)10);
long v3 = ((long)0L);
long v4 = ((long)1L);
signed char v5 = ((signed char)10);
int ckd8(void) {
    long r;
    return __c6502_ckd_sub(&r, v4, (13 + (v2 >= 5))) != 0 || r != ((long)0xFFFFFFFFFFFFFFF3ULL);
}
int ckd9(void) {
    unsigned long r;
    return __c6502_ckd_mul(&r, ((long long)0x7FFFFFFFFFFFFFFFULL), ((unsigned short)0x0ULL)) != 0 || r != ((unsigned long)0x0ULL);
}
int ckd10(void) {
    int r;
    return __c6502_ckd_mul(&r, ((unsigned short)v5), ((unsigned long long)0x78109C8CC56ABCD3ULL)) != 1 || r != ((int)0x603EULL);
}
int ckd11(void) {
    long r;
    return __c6502_ckd_mul(&r, v5, (5 + (v3 >= 2))) != 0 || r != ((long)0x32ULL);
}
int ckd(void) {
    int fail = 0;
    if (ckd8()) fail |= 256;
    if (ckd9()) fail |= 512;
    if (ckd10()) fail |= 1024;
    if (ckd11()) fail |= 2048;
    return fail;
}
int check(void) {
    int fail = 0;
    { int r = (((((unsigned int)32768u) > v3) & (((signed char)128) + v0)) == ((v2 * v3) >= (v4 ^ v4))); if (r != ((int)0)) fail |= 1; }
    { signed char r = ((signed char)128); if (r != ((signed char)128)) fail |= 2; }
    { unsigned _BitInt(9) r = ((unsigned _BitInt(9))0x7FULL); if (r != ((unsigned _BitInt(9))0x7FULL)) fail |= 4; }
    { int r = ((-(-v1)) > (-(((unsigned _BitInt(9))0x7FULL) - v3))); if (r != ((int)0)) fail |= 8; }
    { int r = (v3 > ((int)((((unsigned long)2UL) << v3)))); if (r != ((int)0)) fail |= 16; }
    { unsigned _BitInt(51) r = (((unsigned _BitInt(51))0x2ULL) * ((unsigned _BitInt(51))((((unsigned _BitInt(55))0x80ULL) == v3)))); if (r != ((unsigned _BitInt(51))0x0ULL)) fail |= 32; }
    { long r = v4; if (r != ((long)1L)) fail |= 64; }
    { int r = (~((((unsigned int)255u) == v2) >> (v4 & v3))); if (r != ((int)65535UL)) fail |= 128; }
    return fail;
}
int main(void) { return check() | ckd(); }
