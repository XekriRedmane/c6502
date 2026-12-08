int ckd8(signed char v0) {
    int r;
    return __c6502_ckd_add(&r, v0, ((int)v0)) != 0 || r != ((int)0xFFFFFFFFFFFFFF00ULL);
}
int ckd9(signed char v0, signed char v1) {
    short r;
    return __c6502_ckd_add(&r, ((unsigned long)v0), ((short)v1)) != 1 || r != ((short)0xFFFFFFFFFFFFFF80ULL);
}
int ckd10(unsigned char v4) {
    unsigned char r;
    return __c6502_ckd_sub(&r, ((short)0xFFFFFFFFFFFFCEA2ULL), ((short)v4)) != 1 || r != ((unsigned char)0xA3ULL);
}
int ckd11(signed char v0, signed char v1) {
    unsigned long long r;
    return __c6502_ckd_mul(&r, v0, ((unsigned short)v1)) != 0 || r != ((unsigned long long)0x0ULL);
}
int ckd(signed char v0, signed char v1, unsigned _BitInt(42) v2, unsigned _BitInt(17) v3, unsigned char v4, _BitInt(58) v5) {
    int fail = 0;
    if (ckd8(v0)) fail |= 256;
    if (ckd9(v0, v1)) fail |= 512;
    if (ckd10(v4)) fail |= 1024;
    if (ckd11(v0, v1)) fail |= 2048;
    return fail;
}
int check(signed char v0, signed char v1, unsigned _BitInt(42) v2, unsigned _BitInt(17) v3, unsigned char v4, _BitInt(58) v5) {
    int fail = 0;
    { signed char r = v1; if (r != ((signed char)0)) fail |= 1; }
    { int r = (((unsigned int)((~((unsigned long)255UL)))) && ((unsigned _BitInt(17))0x80ULL)); if (r != ((int)1)) fail |= 2; }
    { int r = (((v4 == ((_BitInt(58))0x21E3469AB1A23EAULL)) || (((int)65535UL) ^ v3)) && (v0 ^ (((unsigned _BitInt(42))0x2ULL) != v3))); if (r != ((int)1)) fail |= 4; }
    { int r = ((v5 ^ (((unsigned long)2147483647UL) > v2)) >= ((((signed char)1) >= v0) >= v0)); if (r != ((int)1)) fail |= 8; }
    { unsigned _BitInt(42) r = (((((_BitInt(58))0x7FFFULL) | v1) > v1) * ((unsigned _BitInt(42))0x1ULL)); if (r != ((unsigned _BitInt(42))0x1ULL)) fail |= 16; }
    { int r = (((v1 * v2) % v5) || v2); if (r != ((int)0)) fail |= 32; }
    { int r = (((unsigned _BitInt(42))0x1ULL) && ((v4 != v5) > (v1 || ((int)2)))); if (r != ((int)0)) fail |= 64; }
    { unsigned _BitInt(42) r = v2; if (r != ((unsigned _BitInt(42))0x0ULL)) fail |= 128; }
    return fail;
}
int main(void) { return check(((signed char)128), ((signed char)0), ((unsigned _BitInt(42))0x0ULL), ((unsigned _BitInt(17))0x1ULL), ((unsigned char)255), ((_BitInt(58))0xCULL)) | ckd(((signed char)128), ((signed char)0), ((unsigned _BitInt(42))0x0ULL), ((unsigned _BitInt(17))0x1ULL), ((unsigned char)255), ((_BitInt(58))0xCULL)); }
