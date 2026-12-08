int ckd8(unsigned int v0, long v4) {
    signed char r;
    return __c6502_ckd_sub(&r, v0, v4) != 1 || r != ((signed char)0x70ULL);
}
int ckd9(unsigned long v3) {
    long r;
    return __c6502_ckd_add(&r, ((unsigned char)0xAULL), ((long)v3)) != 0 || r != ((long)0xFFFFFFFFB5DC45DFULL);
}
int ckd10(unsigned int v0, long v4) {
    unsigned char r;
    return __c6502_ckd_sub(&r, v4, ((short)v0)) != 1 || r != ((unsigned char)0x90ULL);
}
int ckd11(unsigned long v3, unsigned long v5) {
    unsigned char r;
    return __c6502_ckd_mul(&r, ((unsigned long long)v5), v3) != 1 || r != ((unsigned char)0x2BULL);
}
int ckd(unsigned int v0, unsigned int v1, signed char v2, unsigned long v3, long v4, unsigned long v5) {
    int fail = 0;
    if (ckd8(v0, v4)) fail |= 256;
    if (ckd9(v3)) fail |= 512;
    if (ckd10(v0, v4)) fail |= 1024;
    if (ckd11(v3, v5)) fail |= 2048;
    return fail;
}
int check(unsigned int v0, unsigned int v1, signed char v2, unsigned long v3, long v4, unsigned long v5) {
    int fail = 0;
    { long r = (v4 * ((v0 != ((signed char)7)) >= (((long)65535L) && v1))); if (r != ((long)2898220809UL)) fail |= 1; }
    { long r = ((long)2147483647L); if (r != ((long)2147483647L)) fail |= 2; }
    { int r = (((_BitInt(56))0x7FFFULL) >= v5); if (r != ((int)0)) fail |= 4; }
    { long r = v4; if (r != ((long)2898220809UL)) fail |= 8; }
    { unsigned int r = v1; if (r != ((unsigned int)0u)) fail |= 16; }
    { unsigned int r = v0; if (r != ((unsigned int)17017u)) fail |= 32; }
    { int r = (((v3 | v1) ^ (v4 != ((unsigned long)0UL))) > ((unsigned _BitInt(56))((((unsigned char)0) && v0)))); if (r != ((int)1)) fail |= 64; }
    { int r = (((_BitInt(56))0x2ULL) < ((((unsigned char)255) / v5) >> v1)); if (r != ((int)0)) fail |= 128; }
    return fail;
}
int main(void) { return check(((unsigned int)17017u), ((unsigned int)0u), ((signed char)128), ((unsigned long)3051111893UL), ((long)2898220809UL), ((unsigned long)4294967295UL)) | ckd(((unsigned int)17017u), ((unsigned int)0u), ((signed char)128), ((unsigned long)3051111893UL), ((long)2898220809UL), ((unsigned long)4294967295UL)); }
