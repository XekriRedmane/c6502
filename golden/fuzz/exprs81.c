int ckd8(long v1, unsigned long v3) {
    unsigned short r;
    return __c6502_ckd_sub(&r, ((unsigned char)v3), (4 + (v1 >= 13))) != 1 || r != ((unsigned short)0xFFFDULL);
}
int ckd9(signed char v4, unsigned long v5) {
    signed char r;
    return __c6502_ckd_add(&r, v4, (19 + (v5 >= 10))) != 0 || r != ((signed char)0xFFFFFFFFFFFFFF94ULL);
}
int ckd10(long v1, signed char v4) {
    long r;
    return __c6502_ckd_sub(&r, (4 + (v1 >= 6)), ((long)v4)) != 0 || r != ((long)0x84ULL);
}
int ckd11(long v0, long v1) {
    long long r;
    return __c6502_ckd_mul(&r, ((int)v0), ((long long)v1)) != 0 || r != ((long long)0x0ULL);
}
int ckd(long v0, long v1, signed char v2, unsigned long v3, signed char v4, unsigned long v5) {
    int fail = 0;
    if (ckd8(v1, v3)) fail |= 256;
    if (ckd9(v4, v5)) fail |= 512;
    if (ckd10(v1, v4)) fail |= 1024;
    if (ckd11(v0, v1)) fail |= 2048;
    return fail;
}
int check(long v0, long v1, signed char v2, unsigned long v3, signed char v4, unsigned long v5) {
    int fail = 0;
    { int r = (((long)2L) > ((((unsigned char)0) == v5) >= ((unsigned long)3141981803UL))); if (r != ((int)1)) fail |= 1; }
    { unsigned long r = (((~((unsigned long)2147483648UL)) / (-((unsigned int)7u))) + ((unsigned int)0u)); if (r != ((unsigned long)32771UL)) fail |= 2; }
    { int r = (!((unsigned int)0u)); if (r != ((int)1)) fail |= 4; }
    { int r = (((v5 / ((unsigned int)7u)) | ((unsigned long)74565UL)) && ((v4 | ((long)128L)) - (((unsigned int)127u) % v4))); if (r != ((int)1)) fail |= 8; }
    { unsigned char r = ((unsigned char)127); if (r != ((unsigned char)127)) fail |= 16; }
    { long r = ((long)2L); if (r != ((long)2L)) fail |= 32; }
    { int r = (!((unsigned int)128u)); if (r != ((int)0)) fail |= 64; }
    { int r = (((v3 >= ((int)1)) | v2) - ((!((unsigned long)74565UL)) != (v3 & v5))); if (r != ((int)65535UL)) fail |= 128; }
    return fail;
}
int main(void) { return check(((long)2147483648UL), ((long)4294967295UL), ((signed char)255), ((unsigned long)1UL), ((signed char)128), ((unsigned long)2147483648UL)) | ckd(((long)2147483648UL), ((long)4294967295UL), ((signed char)255), ((unsigned long)1UL), ((signed char)128), ((unsigned long)2147483648UL)); }
