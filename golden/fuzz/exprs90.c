int ckd8(long v1) {
    short r;
    return __c6502_ckd_add(&r, v1, ((signed char)0xFFFFFFFFFFFFFF81ULL)) != 1 || r != ((short)0xFFFFFFFFFFFFFF81ULL);
}
int ckd9(unsigned int v0) {
    unsigned short r;
    return __c6502_ckd_mul(&r, ((long)0x1B8C6DA3ULL), ((unsigned long long)v0)) != 1 || r != ((unsigned short)0x925DULL);
}
int ckd10(long v1, long v3) {
    signed char r;
    return __c6502_ckd_add(&r, ((short)v1), (15 + (v3 >= 1))) != 0 || r != ((signed char)0xFULL);
}
int ckd11(signed char v5) {
    long long r;
    return __c6502_ckd_add(&r, ((short)0x0ULL), ((unsigned long long)v5)) != 0 || r != ((long long)0x0ULL);
}
int ckd(unsigned int v0, long v1, _BitInt(18) v2, long v3, unsigned char v4, signed char v5) {
    int fail = 0;
    if (ckd8(v1)) fail |= 256;
    if (ckd9(v0)) fail |= 512;
    if (ckd10(v1, v3)) fail |= 1024;
    if (ckd11(v5)) fail |= 2048;
    return fail;
}
int check(unsigned int v0, long v1, _BitInt(18) v2, long v3, unsigned char v4, signed char v5) {
    int fail = 0;
    { _BitInt(18) r = ((((int)65535UL) | v2) + v0); if (r != ((_BitInt(18))0xFFFEULL)) fail |= 1; }
    { long r = v1; if (r != ((long)2147483648UL)) fail |= 2; }
    { int r = (!v5); if (r != ((int)1)) fail |= 4; }
    { long r = (((signed char)255) & v3); if (r != ((long)2147483648UL)) fail |= 8; }
    { int r = (v3 > ((unsigned int)((v0 / v3)))); if (r != ((int)0)) fail |= 16; }
    { long r = v1; if (r != ((long)2147483648UL)) fail |= 32; }
    { int r = (!((v1 % ((long)2147483648UL)) >= (v2 / v2))); if (r != ((int)1)) fail |= 64; }
    { unsigned int r = v0; if (r != ((unsigned int)65535u)) fail |= 128; }
    return fail;
}
int main(void) { return check(((unsigned int)65535u), ((long)2147483648UL), ((_BitInt(18))0x20000ULL), ((long)2147483648UL), ((unsigned char)11), ((signed char)0)) | ckd(((unsigned int)65535u), ((long)2147483648UL), ((_BitInt(18))0x20000ULL), ((long)2147483648UL), ((unsigned char)11), ((signed char)0)); }
