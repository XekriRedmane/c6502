signed char v0 = ((signed char)1);
unsigned char v1 = ((unsigned char)255);
unsigned long v2 = ((unsigned long)2147483648UL);
int v3 = ((int)38993UL);
long v4 = ((long)2147483648UL);
unsigned char v5 = ((unsigned char)128);
int ckd8(void) {
    unsigned long r;
    return __c6502_ckd_add(&r, v3, (1 + (v2 >= 14))) != 1 || r != ((unsigned long)0xFFFF9853ULL);
}
int ckd9(void) {
    short r;
    return __c6502_ckd_sub(&r, v4, ((unsigned long)0x1ULL)) != 1 || r != ((short)0xFFFFFFFFFFFFFFFFULL);
}
int ckd10(void) {
    unsigned short r;
    return __c6502_ckd_sub(&r, (4 + (v3 >= 1)), (7 + (v3 >= 17))) != 1 || r != ((unsigned short)0xFFFDULL);
}
int ckd11(void) {
    unsigned long long r;
    return __c6502_ckd_sub(&r, ((unsigned int)0x1ULL), ((unsigned short)0xFFFFULL)) != 1 || r != ((unsigned long long)0xFFFFFFFFFFFF0002ULL);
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
    { signed char r = v0; if (r != ((signed char)1)) fail |= 1; }
    { int r = (v3 / v5); if (r != ((int)65329UL)) fail |= 2; }
    { int r = (((v3 - v5) / v3) | ((v5 % v0) / v3)); if (r != ((int)1)) fail |= 4; }
    { unsigned _BitInt(31) r = (((unsigned _BitInt(31))((v3 - v2))) | (v0 * v1)); if (r != ((unsigned _BitInt(31))0x7FFF98FFULL)) fail |= 8; }
    { unsigned int r = (((v3 / ((unsigned long)74565UL)) < (v4 * v2)) - (((unsigned int)(v0)) * (v5 && ((unsigned char)0)))); if (r != ((unsigned int)0u)) fail |= 16; }
    { int r = ((int)((((signed char)7) == v4))); if (r != ((int)0)) fail |= 32; }
    { long r = v4; if (r != ((long)2147483648UL)) fail |= 64; }
    { unsigned long r = (((unsigned _BitInt(31))(v3)) - v2); if (r != ((unsigned long)4294940753UL)) fail |= 128; }
    return fail;
}
int main(void) { return check() | ckd(); }
