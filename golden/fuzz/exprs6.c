int ckd8(long v0, int v4) {
    unsigned int r;
    return __c6502_ckd_sub(&r, ((long)v0), ((short)v4)) != 1 || r != ((unsigned int)0xFFF3ULL);
}
int ckd9(unsigned long v2, unsigned long v5) {
    unsigned long r;
    return __c6502_ckd_sub(&r, (14 + (v5 >= 5)), ((unsigned int)v2)) != 0 || r != ((unsigned long)0xEULL);
}
int ckd10(unsigned long v5) {
    unsigned int r;
    return __c6502_ckd_add(&r, ((unsigned int)0x9F6AULL), (2 + (v5 >= 18))) != 0 || r != ((unsigned int)0x9F6CULL);
}
int ckd11(int v1, int v4) {
    signed char r;
    return __c6502_ckd_mul(&r, (14 + (v4 >= 10)), (20 + (v1 >= 20))) != 1 || r != ((signed char)0x2CULL);
}
int ckd(long v0, int v1, unsigned long v2, int v3, int v4, unsigned long v5) {
    int fail = 0;
    if (ckd8(v0, v4)) fail |= 256;
    if (ckd9(v2, v5)) fail |= 512;
    if (ckd10(v5)) fail |= 1024;
    if (ckd11(v1, v4)) fail |= 2048;
    return fail;
}
int check(long v0, int v1, unsigned long v2, int v3, int v4, unsigned long v5) {
    int fail = 0;
    { int r = v1; if (r != ((int)0)) fail |= 1; }
    { unsigned long r = ((v5 / (((unsigned long)7UL) > v2)) << ((long)1L)); if (r != ((unsigned long)2UL)) fail |= 2; }
    { unsigned long r = (-(-((unsigned long)0UL))); if (r != ((unsigned long)0UL)) fail |= 4; }
    { unsigned long r = v5; if (r != ((unsigned long)1UL)) fail |= 8; }
    { unsigned long r = ((((signed char)255) == (v3 == v0)) + (v2 & (v5 != v3))); if (r != ((unsigned long)0UL)) fail |= 16; }
    { int r = v4; if (r != ((int)12)) fail |= 32; }
    { int r = (!((((unsigned int)256u) != v3) <= (v5 & ((int)65535UL)))); if (r != ((int)0)) fail |= 64; }
    { int r = (((v0 & v0) > ((signed char)69)) ^ (((long)(v2)) != ((long)1L))); if (r != ((int)1)) fail |= 128; }
    return fail;
}
int main(void) { return check(((long)4294967295UL), ((int)0), ((unsigned long)0UL), ((int)20931), ((int)12), ((unsigned long)1UL)) | ckd(((long)4294967295UL), ((int)0), ((unsigned long)0UL), ((int)20931), ((int)12), ((unsigned long)1UL)); }
