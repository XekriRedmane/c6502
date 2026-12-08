int ckd8(signed char v3) {
    unsigned short r;
    return __c6502_ckd_mul(&r, v3, (11 + (v3 >= 12))) != 0 || r != ((unsigned short)0x0ULL);
}
int ckd9(signed char v4, int v5) {
    long r;
    return __c6502_ckd_add(&r, v5, v4) != 0 || r != ((long)0xFFFFFFFFFFFFFFF4ULL);
}
int ckd10(long v2, signed char v4) {
    long r;
    return __c6502_ckd_mul(&r, v4, v2) != 0 || r != ((long)0xFFFFFFFFFFFFFFF5ULL);
}
int ckd11(signed char v3, int v5) {
    unsigned int r;
    return __c6502_ckd_mul(&r, v3, v5) != 0 || r != ((unsigned int)0x0ULL);
}
int ckd(int v0, unsigned int v1, long v2, signed char v3, signed char v4, int v5) {
    int fail = 0;
    if (ckd8(v3)) fail |= 256;
    if (ckd9(v4, v5)) fail |= 512;
    if (ckd10(v2, v4)) fail |= 1024;
    if (ckd11(v3, v5)) fail |= 2048;
    return fail;
}
int check(int v0, unsigned int v1, long v2, signed char v3, signed char v4, int v5) {
    int fail = 0;
    { long r = ((long)(((v3 > ((signed char)128)) > (((unsigned char)0) / ((signed char)128))))); if (r != ((long)1L)) fail |= 1; }
    { int r = (((v1 || v2) || v1) < (v4 != (v0 && v5))); if (r != ((int)0)) fail |= 2; }
    { unsigned int r = (v5 % v1); if (r != ((unsigned int)32767u)) fail |= 4; }
    { long r = ((long)32767L); if (r != ((long)32767L)) fail |= 8; }
    { int r = (v0 || (((unsigned int)65535u) % (v4 & v0))); if (r != ((int)1)) fail |= 16; }
    { int r = (v4 > v3); if (r != ((int)0)) fail |= 32; }
    { signed char r = v3; if (r != ((signed char)0)) fail |= 64; }
    { unsigned int r = ((unsigned int)((v0 == (v1 >> v3)))); if (r != ((unsigned int)0u)) fail |= 128; }
    return fail;
}
int main(void) { return check(((int)1), ((unsigned int)32768u), ((long)1L), ((signed char)0), ((signed char)245), ((int)65535UL)) | ckd(((int)1), ((unsigned int)32768u), ((long)1L), ((signed char)0), ((signed char)245), ((int)65535UL)); }
