int ckd8(signed char v2, unsigned int v3) {
    unsigned short r;
    return __c6502_ckd_add(&r, v3, ((unsigned int)v2)) != 0 || r != ((unsigned short)0x9ULL);
}
int ckd9(unsigned long v0, signed char v2) {
    long r;
    return __c6502_ckd_mul(&r, ((long)v0), (2 + (v2 >= 11))) != 0 || r != ((long)0x0ULL);
}
int ckd10(unsigned long v0, signed char v2) {
    signed char r;
    return __c6502_ckd_sub(&r, v2, (6 + (v0 >= 18))) != 0 || r != ((signed char)0x3ULL);
}
int ckd11(unsigned long v1, int v5) {
    unsigned char r;
    return __c6502_ckd_sub(&r, (10 + (v5 >= 12)), v1) != 0 || r != ((unsigned char)0x9ULL);
}
int ckd(unsigned long v0, unsigned long v1, signed char v2, unsigned int v3, unsigned long v4, int v5) {
    int fail = 0;
    if (ckd8(v2, v3)) fail |= 256;
    if (ckd9(v0, v2)) fail |= 512;
    if (ckd10(v0, v2)) fail |= 1024;
    if (ckd11(v1, v5)) fail |= 2048;
    return fail;
}
int check(unsigned long v0, unsigned long v1, signed char v2, unsigned int v3, unsigned long v4, int v5) {
    int fail = 0;
    { int r = (((signed char)128) | ((unsigned char)255)); if (r != ((int)65535UL)) fail |= 1; }
    { unsigned int r = ((unsigned int)255u); if (r != ((unsigned int)255u)) fail |= 2; }
    { unsigned int r = (((v2 + v0) >= (((unsigned long)1UL) <= v3)) - ((unsigned int)65535u)); if (r != ((unsigned int)2u)) fail |= 4; }
    { unsigned int r = ((unsigned int)2u); if (r != ((unsigned int)2u)) fail |= 8; }
    { signed char r = ((signed char)(((v4 <= ((long)256L)) + (v3 >> v5)))); if (r != ((signed char)1)) fail |= 16; }
    { unsigned long r = v1; if (r != ((unsigned long)1UL)) fail |= 32; }
    { unsigned int r = v3; if (r != ((unsigned int)0u)) fail |= 64; }
    { int r = (((int)9029) * (((signed char)(v3)) / (((unsigned char)0) >= ((int)49447UL)))); if (r != ((int)0)) fail |= 128; }
    return fail;
}
int main(void) { return check(((unsigned long)0UL), ((unsigned long)1UL), ((signed char)9), ((unsigned int)0u), ((unsigned long)1UL), ((int)0)) | ckd(((unsigned long)0UL), ((unsigned long)1UL), ((signed char)9), ((unsigned int)0u), ((unsigned long)1UL), ((int)0)); }
