int ckd8(signed char v2) {
    int r;
    return __c6502_ckd_mul(&r, (12 + (v2 >= 18)), ((unsigned int)v2)) != 0 || r != ((int)0xCULL);
}
int ckd9(unsigned char v0) {
    unsigned short r;
    return __c6502_ckd_sub(&r, (3 + (v0 >= 9)), ((unsigned short)0x11ULL)) != 1 || r != ((unsigned short)0xFFF3ULL);
}
int ckd10(void) {
    unsigned long long r;
    return __c6502_ckd_mul(&r, ((unsigned short)0x1ULL), ((short)0x7FFEULL)) != 0 || r != ((unsigned long long)0x7FFEULL);
}
int ckd11(unsigned char v3) {
    long long r;
    return __c6502_ckd_add(&r, (18 + (v3 >= 1)), v3) != 0 || r != ((long long)0x79ULL);
}
int ckd(unsigned char v0, unsigned char v1, signed char v2, unsigned char v3, unsigned int v4, unsigned int v5) {
    int fail = 0;
    if (ckd8(v2)) fail |= 256;
    if (ckd9(v0)) fail |= 512;
    if (ckd10()) fail |= 1024;
    if (ckd11(v3)) fail |= 2048;
    return fail;
}
int check(unsigned char v0, unsigned char v1, signed char v2, unsigned char v3, unsigned int v4, unsigned int v5) {
    int fail = 0;
    { unsigned char r = v0; if (r != ((unsigned char)255)) fail |= 1; }
    { int r = (((v0 / v3) * (v3 % ((long)7L))) || ((int)((~((unsigned int)32768u))))); if (r != ((int)1)) fail |= 2; }
    { signed char r = v2; if (r != ((signed char)1)) fail |= 4; }
    { int r = (v1 ^ (((unsigned char)1) >= ((int)2))); if (r != ((int)49)) fail |= 8; }
    { unsigned char r = v3; if (r != ((unsigned char)102)) fail |= 16; }
    { long r = (((long)(v4)) & ((((signed char)0) / ((int)65535UL)) & (((signed char)0) - v0))); if (r != ((long)0L)) fail |= 32; }
    { int r = (v1 ^ (v4 == (((long)1L) > ((unsigned int)255u)))); if (r != ((int)49)) fail |= 64; }
    { unsigned char r = v0; if (r != ((unsigned char)255)) fail |= 128; }
    return fail;
}
int main(void) { return check(((unsigned char)255), ((unsigned char)49), ((signed char)1), ((unsigned char)102), ((unsigned int)65535u), ((unsigned int)65535u)) | ckd(((unsigned char)255), ((unsigned char)49), ((signed char)1), ((unsigned char)102), ((unsigned int)65535u), ((unsigned int)65535u)); }
