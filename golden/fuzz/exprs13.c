int ckd8(int v1) {
    unsigned char r;
    return __c6502_ckd_mul(&r, v1, ((int)0x0ULL)) != 0 || r != ((unsigned char)0x0ULL);
}
int ckd9(long v0, int v1) {
    long long r;
    return __c6502_ckd_mul(&r, (6 + (v1 >= 10)), (3 + (v0 >= 15))) != 0 || r != ((long long)0x12ULL);
}
int ckd10(int v1, unsigned int v4) {
    unsigned long long r;
    return __c6502_ckd_add(&r, ((unsigned long)v4), (0 + (v1 >= 16))) != 0 || r != ((unsigned long long)0xBEA4ULL);
}
int ckd11(long v0, int v1) {
    unsigned long r;
    return __c6502_ckd_sub(&r, (11 + (v0 >= 1)), v1) != 0 || r != ((unsigned long)0xBULL);
}
int ckd(long v0, int v1, int v2, int v3, unsigned int v4, unsigned _BitInt(48) v5) {
    int fail = 0;
    if (ckd8(v1)) fail |= 256;
    if (ckd9(v0, v1)) fail |= 512;
    if (ckd10(v1, v4)) fail |= 1024;
    if (ckd11(v0, v1)) fail |= 2048;
    return fail;
}
int check(long v0, int v1, int v2, int v3, unsigned int v4, unsigned _BitInt(48) v5) {
    int fail = 0;
    { int r = v3; if (r != ((int)1)) fail |= 1; }
    { int r = (((int)(((unsigned _BitInt(12))0x7FULL))) > ((v5 % ((unsigned long)74565UL)) - (v3 - v4))); if (r != ((int)0)) fail |= 2; }
    { int r = (!(((signed char)(v2)) || v3)); if (r != ((int)0)) fail |= 4; }
    { int r = ((v1 > (v1 ^ v4)) < ((v2 * v0) <= (v2 || v3))); if (r != ((int)1)) fail |= 8; }
    { int r = v1; if (r != ((int)0)) fail |= 16; }
    { int r = v2; if (r != ((int)0)) fail |= 32; }
    { unsigned long r = ((unsigned long)715711533UL); if (r != ((unsigned long)715711533UL)) fail |= 64; }
    { int r = v2; if (r != ((int)0)) fail |= 128; }
    return fail;
}
int main(void) { return check(((long)0L), ((int)0), ((int)0), ((int)1), ((unsigned int)48804u), ((unsigned _BitInt(48))0x1ULL)) | ckd(((long)0L), ((int)0), ((int)0), ((int)1), ((unsigned int)48804u), ((unsigned _BitInt(48))0x1ULL)); }
