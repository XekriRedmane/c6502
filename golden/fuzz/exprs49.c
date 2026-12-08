signed char v0 = ((signed char)88);
int v1 = ((int)1);
signed char v2 = ((signed char)0);
int v3 = ((int)0);
signed char v4 = ((signed char)1);
unsigned char v5 = ((unsigned char)1);
int ckd8(void) {
    unsigned short r;
    return __c6502_ckd_sub(&r, ((unsigned short)0x0ULL), ((unsigned long)v4)) != 1 || r != ((unsigned short)0xFFFFULL);
}
int ckd9(void) {
    signed char r;
    return __c6502_ckd_sub(&r, ((unsigned long)v0), (14 + (v3 >= 1))) != 0 || r != ((signed char)0x4AULL);
}
int ckd10(void) {
    long r;
    return __c6502_ckd_sub(&r, v1, ((unsigned short)v5)) != 0 || r != ((long)0x0ULL);
}
int ckd11(void) {
    long r;
    return __c6502_ckd_mul(&r, (17 + (v0 >= 15)), (12 + (v5 >= 2))) != 0 || r != ((long)0xD8ULL);
}
int ckd(void) {
    int fail = 0;
    if (ckd8()) fail |= 256;
    if (ckd9()) fail |= 512;
    if (ckd10()) fail |= 1024;
    if (ckd11()) fail |= 2048;
    return fail;
}
int check(void) {
    int fail = 0;
    { int r = (((v3 || v5) * ((signed char)51)) == (((unsigned int)(((unsigned long)0UL))) << (v3 & v3))); if (r != ((int)0)) fail |= 1; }
    { int r = (v2 << ((((long)2147483648UL) + v1) == v3)); if (r != ((int)0)) fail |= 2; }
    { int r = (((v0 != v0) ^ (!v2)) << ((v1 - v3) && ((unsigned char)(v3)))); if (r != ((int)1)) fail |= 4; }
    { int r = (-((v5 < v1) < v5)); if (r != ((int)65535UL)) fail |= 8; }
    { int r = (((((unsigned char)69) + ((signed char)255)) < (v3 & v1)) != v2); if (r != ((int)0)) fail |= 16; }
    { int r = ((int)32768UL); if (r != ((int)32768UL)) fail |= 32; }
    { long r = ((long)32768L); if (r != ((long)32768L)) fail |= 64; }
    { unsigned long r = ((unsigned long)0UL); if (r != ((unsigned long)0UL)) fail |= 128; }
    return fail;
}
int main(void) { return check() | ckd(); }
