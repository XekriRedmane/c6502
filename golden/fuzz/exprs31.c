int ckd8(signed char v2, unsigned char v5) {
    unsigned short r;
    return __c6502_ckd_add(&r, v5, ((short)v2)) != 0 || r != ((unsigned short)0xFFULL);
}
int ckd9(unsigned char v3) {
    unsigned char r;
    return __c6502_ckd_add(&r, ((unsigned char)0xFFULL), v3) != 0 || r != ((unsigned char)0xFFULL);
}
int ckd10(unsigned char v1, signed char v2) {
    unsigned char r;
    return __c6502_ckd_sub(&r, v1, v2) != 0 || r != ((unsigned char)0x0ULL);
}
int ckd11(unsigned char v3, signed char v4) {
    signed char r;
    return __c6502_ckd_sub(&r, v3, ((long)v4)) != 0 || r != ((signed char)0x0ULL);
}
int ckd(signed char v0, unsigned char v1, signed char v2, unsigned char v3, signed char v4, unsigned char v5) {
    int fail = 0;
    if (ckd8(v2, v5)) fail |= 256;
    if (ckd9(v3)) fail |= 512;
    if (ckd10(v1, v2)) fail |= 1024;
    if (ckd11(v3, v4)) fail |= 2048;
    return fail;
}
int check(signed char v0, unsigned char v1, signed char v2, unsigned char v3, signed char v4, unsigned char v5) {
    int fail = 0;
    { int r = (((unsigned char)((v1 ^ v2))) * (((int)(v1)) + v3)); if (r != ((int)0)) fail |= 1; }
    { int r = (((((long)256L) != ((signed char)0)) & ((unsigned int)(v2))) || (~(((unsigned char)7) || ((int)2)))); if (r != ((int)1)) fail |= 2; }
    { int r = (((v5 / ((int)128)) - (v2 & v4)) >> ((unsigned int)((-v2)))); if (r != ((int)1)) fail |= 4; }
    { long r = ((((int)(v2)) | (((unsigned char)0) ^ ((unsigned int)7u))) * (((long)(v1)) - (v5 >= v1))); if (r != ((long)4294967289UL)) fail |= 8; }
    { int r = (((int)(v2)) << ((((unsigned char)2) / ((long)128L)) && (v4 != v2))); if (r != ((int)0)) fail |= 16; }
    { unsigned int r = ((v4 < ((signed char)255)) ^ ((unsigned int)((((unsigned int)65535u) - v2)))); if (r != ((unsigned int)65535u)) fail |= 32; }
    { int r = (v3 | ((((unsigned long)128UL) == v0) <= ((long)(v2)))); if (r != ((int)1)) fail |= 64; }
    { int r = ((((unsigned int)255u) < ((unsigned long)2218379038UL)) < ((v4 | v5) << v1)); if (r != ((int)1)) fail |= 128; }
    return fail;
}
int main(void) { return check(((signed char)255), ((unsigned char)0), ((signed char)0), ((unsigned char)0), ((signed char)0), ((unsigned char)255)) | ckd(((signed char)255), ((unsigned char)0), ((signed char)0), ((unsigned char)0), ((signed char)0), ((unsigned char)255)); }
