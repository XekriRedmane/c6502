int ckd8(unsigned char v0, unsigned long v4) {
    unsigned short r;
    return __c6502_ckd_mul(&r, (18 + (v4 >= 1)), v0) != 0 || r != ((unsigned short)0x900ULL);
}
int ckd9(unsigned long v4) {
    short r;
    return __c6502_ckd_add(&r, ((short)v4), (10 + (v4 >= 17))) != 0 || r != ((short)0xAULL);
}
int ckd10(signed char v2, unsigned long v4) {
    unsigned long long r;
    return __c6502_ckd_sub(&r, (3 + (v4 >= 4)), (1 + (v2 >= 0))) != 0 || r != ((unsigned long long)0x1ULL);
}
int ckd11(signed char v5) {
    long r;
    return __c6502_ckd_add(&r, ((unsigned long)0xAA3F79CBULL), v5) != 1 || r != ((long)0xFFFFFFFFAA3F79D0ULL);
}
int ckd(unsigned char v0, signed char v1, signed char v2, int v3, unsigned long v4, signed char v5) {
    int fail = 0;
    if (ckd8(v0, v4)) fail |= 256;
    if (ckd9(v4)) fail |= 512;
    if (ckd10(v2, v4)) fail |= 1024;
    if (ckd11(v5)) fail |= 2048;
    return fail;
}
int check(unsigned char v0, signed char v1, signed char v2, int v3, unsigned long v4, signed char v5) {
    int fail = 0;
    { int r = (~(v4 || ((long)(((signed char)1))))); if (r != ((int)65534UL)) fail |= 1; }
    { int r = (((v4 > v1) + v1) && ((unsigned char)0)); if (r != ((int)0)) fail |= 2; }
    { unsigned long r = (((unsigned long)1852759655UL) - ((signed char)0)); if (r != ((unsigned long)1852759655UL)) fail |= 4; }
    { int r = ((((unsigned char)(v0)) > (((signed char)0) | v3)) % ((signed char)((v1 >= v4)))); if (r != ((int)0)) fail |= 8; }
    { unsigned char r = v0; if (r != ((unsigned char)128)) fail |= 16; }
    { int r = ((-v5) + v3); if (r != ((int)24120)) fail |= 32; }
    { int r = (v5 & ((((unsigned int)9029u) <= v3) != (((unsigned int)7u) != ((long)256L)))); if (r != ((int)0)) fail |= 64; }
    { int r = v3; if (r != ((int)24125)) fail |= 128; }
    return fail;
}
int main(void) { return check(((unsigned char)128), ((signed char)1), ((signed char)0), ((int)24125), ((unsigned long)0UL), ((signed char)5)) | ckd(((unsigned char)128), ((signed char)1), ((signed char)0), ((int)24125), ((unsigned long)0UL), ((signed char)5)); }
