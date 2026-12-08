int ckd8(signed char v3, unsigned long v4) {
    unsigned char r;
    return __c6502_ckd_sub(&r, (19 + (v3 >= 0)), (4 + (v4 >= 2))) != 0 || r != ((unsigned char)0xEULL);
}
int ckd9(unsigned long v4, signed char v5) {
    unsigned long r;
    return __c6502_ckd_mul(&r, ((int)v4), (11 + (v5 >= 12))) != 0 || r != ((unsigned long)0x0ULL);
}
int ckd10(signed char v5) {
    short r;
    return __c6502_ckd_mul(&r, ((unsigned int)v5), ((long long)0x7FFFFFFFFFFFFFFEULL)) != 1 || r != ((short)0x100ULL);
}
int ckd11(unsigned long v4) {
    int r;
    return __c6502_ckd_add(&r, (5 + (v4 >= 15)), ((unsigned long long)v4)) != 1 || r != ((int)0x6ULL);
}
int ckd(long v0, long v1, int v2, signed char v3, unsigned long v4, signed char v5) {
    int fail = 0;
    if (ckd8(v3, v4)) fail |= 256;
    if (ckd9(v4, v5)) fail |= 512;
    if (ckd10(v5)) fail |= 1024;
    if (ckd11(v4)) fail |= 2048;
    return fail;
}
int check(long v0, long v1, int v2, signed char v3, unsigned long v4, signed char v5) {
    int fail = 0;
    { long r = v0; if (r != ((long)1L)) fail |= 1; }
    { unsigned long r = (~((v5 | ((unsigned long)65535UL)) % ((long)(((unsigned int)255u))))); if (r != ((unsigned long)4294967295UL)) fail |= 2; }
    { signed char r = ((signed char)0); if (r != ((signed char)0)) fail |= 4; }
    { long r = (v0 / (v3 | ((unsigned char)(((int)0))))); if (r != ((long)4294967295UL)) fail |= 8; }
    { signed char r = v3; if (r != ((signed char)255)) fail |= 16; }
    { int r = (v3 & (v3 < v5)); if (r != ((int)0)) fail |= 32; }
    { unsigned int r = ((unsigned int)65535u); if (r != ((unsigned int)65535u)) fail |= 64; }
    { unsigned long r = ((v2 & v4) << ((unsigned char)((v2 >= v1)))); if (r != ((unsigned long)0UL)) fail |= 128; }
    return fail;
}
int main(void) { return check(((long)1L), ((long)1L), ((int)25750), ((signed char)255), ((unsigned long)2147483648UL), ((signed char)128)) | ckd(((long)1L), ((long)1L), ((int)25750), ((signed char)255), ((unsigned long)2147483648UL), ((signed char)128)); }
