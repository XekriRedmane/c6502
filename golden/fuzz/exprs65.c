int ckd8(signed char v4, int v5) {
    short r;
    return __c6502_ckd_mul(&r, ((int)v5), (9 + (v4 >= 14))) != 0 || r != ((short)0xFFFFFFFFFFFFFFF7ULL);
}
int ckd9(unsigned int v0, unsigned long v3) {
    long long r;
    return __c6502_ckd_mul(&r, (13 + (v3 >= 2)), v0) != 0 || r != ((long long)0xEULL);
}
int ckd10(unsigned int v0, unsigned long v3) {
    signed char r;
    return __c6502_ckd_mul(&r, ((short)v3), (19 + (v0 >= 13))) != 1 || r != ((signed char)0xAULL);
}
int ckd11(unsigned int v0) {
    short r;
    return __c6502_ckd_mul(&r, ((int)0xFFFFFFFFFFFF8001ULL), v0) != 0 || r != ((short)0xFFFFFFFFFFFF8001ULL);
}
int ckd(unsigned int v0, unsigned char v1, unsigned int v2, unsigned long v3, signed char v4, int v5) {
    int fail = 0;
    if (ckd8(v4, v5)) fail |= 256;
    if (ckd9(v0, v3)) fail |= 512;
    if (ckd10(v0, v3)) fail |= 1024;
    if (ckd11(v0)) fail |= 2048;
    return fail;
}
int check(unsigned int v0, unsigned char v1, unsigned int v2, unsigned long v3, signed char v4, int v5) {
    int fail = 0;
    { unsigned long r = ((unsigned long)(v1)); if (r != ((unsigned long)1UL)) fail |= 1; }
    { unsigned long r = (~((((unsigned long)255UL) % v0) * (v2 >= ((int)2)))); if (r != ((unsigned long)4294967295UL)) fail |= 2; }
    { long r = (((long)32767L) + (~(((int)7) | v2))); if (r != ((long)65527L)) fail |= 4; }
    { unsigned int r = ((unsigned int)256u); if (r != ((unsigned int)256u)) fail |= 8; }
    { signed char r = v4; if (r != ((signed char)255)) fail |= 16; }
    { unsigned int r = ((unsigned int)255u); if (r != ((unsigned int)255u)) fail |= 32; }
    { int r = v5; if (r != ((int)65535UL)) fail |= 64; }
    { int r = (((signed char)7) >> ((v5 & v0) >= ((int)(((unsigned long)2147483647UL))))); if (r != ((int)7)) fail |= 128; }
    return fail;
}
int main(void) { return check(((unsigned int)1u), ((unsigned char)1), ((unsigned int)32768u), ((unsigned long)14UL), ((signed char)255), ((int)65535UL)) | ckd(((unsigned int)1u), ((unsigned char)1), ((unsigned int)32768u), ((unsigned long)14UL), ((signed char)255), ((int)65535UL)); }
