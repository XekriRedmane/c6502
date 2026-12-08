int ckd8(int v0) {
    unsigned short r;
    return __c6502_ckd_mul(&r, ((unsigned char)v0), ((int)0x5872ULL)) != 0 || r != ((unsigned short)0x0ULL);
}
int ckd9(unsigned int v5) {
    signed char r;
    return __c6502_ckd_mul(&r, (4 + (v5 >= 7)), ((unsigned long)0x0ULL)) != 0 || r != ((signed char)0x0ULL);
}
int ckd10(int v0, unsigned char v1) {
    unsigned int r;
    return __c6502_ckd_sub(&r, (3 + (v0 >= 20)), v1) != 0 || r != ((unsigned int)0x2ULL);
}
int ckd11(unsigned char v1, unsigned char v3) {
    int r;
    return __c6502_ckd_add(&r, v1, (15 + (v3 >= 11))) != 0 || r != ((int)0x11ULL);
}
int ckd(int v0, unsigned char v1, int v2, unsigned char v3, unsigned _BitInt(64) v4, unsigned int v5) {
    int fail = 0;
    if (ckd8(v0)) fail |= 256;
    if (ckd9(v5)) fail |= 512;
    if (ckd10(v0, v1)) fail |= 1024;
    if (ckd11(v1, v3)) fail |= 2048;
    return fail;
}
int check(int v0, unsigned char v1, int v2, unsigned char v3, unsigned _BitInt(64) v4, unsigned int v5) {
    int fail = 0;
    { unsigned int r = (-v5); if (r != ((unsigned int)0u)) fail |= 1; }
    { int r = (v5 > ((((int)65535UL) & v3) >= ((unsigned char)2))); if (r != ((int)0)) fail |= 2; }
    { signed char r = ((signed char)7); if (r != ((signed char)7)) fail |= 4; }
    { int r = (v5 && v5); if (r != ((int)0)) fail |= 8; }
    { unsigned char r = v3; if (r != ((unsigned char)128)) fail |= 16; }
    { unsigned _BitInt(64) r = (v4 + ((v3 >> v1) > (v4 * v1))); if (r != ((unsigned _BitInt(64))0xFFFFFFFFFFFFFFFFULL)) fail |= 32; }
    { unsigned _BitInt(19) r = ((unsigned _BitInt(19))(((unsigned _BitInt(6))(v3)))); if (r != ((unsigned _BitInt(19))0x0ULL)) fail |= 64; }
    { unsigned _BitInt(6) r = ((unsigned _BitInt(6))(((((int)256) != v4) == (-v0)))); if (r != ((unsigned _BitInt(6))0x0ULL)) fail |= 128; }
    return fail;
}
int main(void) { return check(((int)0), ((unsigned char)1), ((int)65535UL), ((unsigned char)128), ((unsigned _BitInt(64))0xFFFFFFFFFFFFFFFFULL), ((unsigned int)0u)) | ckd(((int)0), ((unsigned char)1), ((int)65535UL), ((unsigned char)128), ((unsigned _BitInt(64))0xFFFFFFFFFFFFFFFFULL), ((unsigned int)0u)); }
