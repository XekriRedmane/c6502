int ckd8(unsigned char v3, signed char v4) {
    unsigned long r;
    return __c6502_ckd_add(&r, (5 + (v4 >= 6)), (13 + (v3 >= 0))) != 0 || r != ((unsigned long)0x13ULL);
}
int ckd9(unsigned int v5) {
    short r;
    return __c6502_ckd_sub(&r, ((unsigned int)v5), ((unsigned long)0x1ULL)) != 1 || r != ((short)0xFFFFFFFFFFFFA110ULL);
}
int ckd10(unsigned int v5) {
    int r;
    return __c6502_ckd_mul(&r, ((unsigned short)0xA078ULL), ((unsigned long long)v5)) != 1 || r != ((int)0x1FF8ULL);
}
int ckd11(signed char v4) {
    unsigned char r;
    return __c6502_ckd_add(&r, (8 + (v4 >= 2)), v4) != 0 || r != ((unsigned char)0x9ULL);
}
int ckd(unsigned _BitInt(53) v0, unsigned _BitInt(53) v1, _BitInt(9) v2, unsigned char v3, signed char v4, unsigned int v5) {
    int fail = 0;
    if (ckd8(v3, v4)) fail |= 256;
    if (ckd9(v5)) fail |= 512;
    if (ckd10(v5)) fail |= 1024;
    if (ckd11(v4)) fail |= 2048;
    return fail;
}
int check(unsigned _BitInt(53) v0, unsigned _BitInt(53) v1, _BitInt(9) v2, unsigned char v3, signed char v4, unsigned int v5) {
    int fail = 0;
    { int r = ((!((int)255)) > (v2 >> (v2 > v4))); if (r != ((int)0)) fail |= 1; }
    { unsigned char r = v3; if (r != ((unsigned char)4)) fail |= 2; }
    { unsigned _BitInt(53) r = v0; if (r != ((unsigned _BitInt(53))0x0ULL)) fail |= 4; }
    { _BitInt(9) r = ((_BitInt(9))(v4)); if (r != ((_BitInt(9))0x1ULL)) fail |= 8; }
    { unsigned _BitInt(53) r = (v5 & (v0 / (((unsigned long)255UL) ^ ((unsigned _BitInt(53))0x2ULL)))); if (r != ((unsigned _BitInt(53))0x0ULL)) fail |= 16; }
    { unsigned int r = (((int)(v0)) | (v5 << (v2 && v3))); if (r != ((unsigned int)16930u)) fail |= 32; }
    { unsigned _BitInt(53) r = ((unsigned _BitInt(53))0x1ULL); if (r != ((unsigned _BitInt(53))0x1ULL)) fail |= 64; }
    { unsigned _BitInt(53) r = (v0 | v0); if (r != ((unsigned _BitInt(53))0x0ULL)) fail |= 128; }
    return fail;
}
int main(void) { return check(((unsigned _BitInt(53))0x0ULL), ((unsigned _BitInt(53))0xDULL), ((_BitInt(9))0xEULL), ((unsigned char)4), ((signed char)1), ((unsigned int)41233u)) | ckd(((unsigned _BitInt(53))0x0ULL), ((unsigned _BitInt(53))0xDULL), ((_BitInt(9))0xEULL), ((unsigned char)4), ((signed char)1), ((unsigned int)41233u)); }
