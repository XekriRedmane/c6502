int ckd8(int v1, int v3) {
    unsigned short r;
    return __c6502_ckd_sub(&r, v3, ((unsigned char)v1)) != 1 || r != ((unsigned short)0xFFFFULL);
}
int ckd9(unsigned long v2, signed char v5) {
    signed char r;
    return __c6502_ckd_mul(&r, v2, ((int)v5)) != 0 || r != ((signed char)0x0ULL);
}
int ckd10(unsigned char v0, int v3) {
    short r;
    return __c6502_ckd_sub(&r, ((unsigned int)v0), v3) != 0 || r != ((short)0x0ULL);
}
int ckd11(unsigned char v0) {
    long r;
    return __c6502_ckd_sub(&r, ((unsigned short)0x0ULL), v0) != 0 || r != ((long)0x0ULL);
}
int ckd(unsigned char v0, int v1, unsigned long v2, int v3, unsigned long v4, signed char v5) {
    int fail = 0;
    if (ckd8(v1, v3)) fail |= 256;
    if (ckd9(v2, v5)) fail |= 512;
    if (ckd10(v0, v3)) fail |= 1024;
    if (ckd11(v0)) fail |= 2048;
    return fail;
}
int check(unsigned char v0, int v1, unsigned long v2, int v3, unsigned long v4, signed char v5) {
    int fail = 0;
    { unsigned long r = ((unsigned long)(v4)); if (r != ((unsigned long)6UL)) fail |= 1; }
    { int r = (((v1 & v3) >= (((unsigned long)256UL) < ((unsigned int)0u))) >> v1); if (r != ((int)0)) fail |= 2; }
    { unsigned char r = v0; if (r != ((unsigned char)0)) fail |= 4; }
    { int r = (((~((unsigned _BitInt(62))0x1ULL)) ^ (v2 > v5)) != (-(((int)1) + v5))); if (r != ((int)1)) fail |= 8; }
    { unsigned long r = v2; if (r != ((unsigned long)0UL)) fail |= 16; }
    { unsigned int r = ((unsigned int)128u); if (r != ((unsigned int)128u)) fail |= 32; }
    { int r = (((v1 < v0) & (v1 != ((signed char)0))) * ((v0 == ((unsigned _BitInt(62))0x80ULL)) > ((unsigned long)0UL))); if (r != ((int)0)) fail |= 64; }
    { unsigned char r = v0; if (r != ((unsigned char)0)) fail |= 128; }
    return fail;
}
int main(void) { return check(((unsigned char)0), ((int)1), ((unsigned long)0UL), ((int)0), ((unsigned long)6UL), ((signed char)12)) | ckd(((unsigned char)0), ((int)1), ((unsigned long)0UL), ((int)0), ((unsigned long)6UL), ((signed char)12)); }
