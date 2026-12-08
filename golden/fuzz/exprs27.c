unsigned _BitInt(29) v0 = ((unsigned _BitInt(29))0x10000000ULL);
unsigned int v1 = ((unsigned int)32768u);
unsigned _BitInt(4) v2 = ((unsigned _BitInt(4))0x8ULL);
unsigned _BitInt(33) v3 = ((unsigned _BitInt(33))0xEULL);
unsigned _BitInt(29) v4 = ((unsigned _BitInt(29))0x0ULL);
unsigned char v5 = ((unsigned char)255);
int ckd8(void) {
    long long r;
    return __c6502_ckd_mul(&r, ((unsigned short)v1), ((unsigned long long)v1)) != 0 || r != ((long long)0x40000000ULL);
}
int ckd9(void) {
    long long r;
    return __c6502_ckd_mul(&r, v5, ((int)0xFFFFFFFFFFFF8001ULL)) != 0 || r != ((long long)0xFFFFFFFFFF8080FFULL);
}
int ckd10(void) {
    int r;
    return __c6502_ckd_mul(&r, ((unsigned short)v5), ((long)v1)) != 1 || r != ((int)0xFFFFFFFFFFFF8000ULL);
}
int ckd11(void) {
    unsigned char r;
    return __c6502_ckd_add(&r, ((unsigned long)0x1ULL), ((short)0x0ULL)) != 0 || r != ((unsigned char)0x1ULL);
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
    { long r = (v0 & ((long)0L)); if (r != ((long)0L)) fail |= 1; }
    { int r = ((-(v3 > ((unsigned _BitInt(29))0x0ULL))) * (!(v1 != v5))); if (r != ((int)0)) fail |= 2; }
    { unsigned int r = v1; if (r != ((unsigned int)32768u)) fail |= 4; }
    { unsigned _BitInt(33) r = (v3 - (((unsigned long)0UL) > (v5 * v3))); if (r != ((unsigned _BitInt(33))0xEULL)) fail |= 8; }
    { long r = ((long)2L); if (r != ((long)2L)) fail |= 16; }
    { int r = (((v1 | v3) - (v1 < v1)) <= (-(v3 % v0))); if (r != ((int)1)) fail |= 32; }
    { int r = (((signed char)0) < ((v1 | v4) > v3)); if (r != ((int)1)) fail |= 64; }
    { int r = ((!(((unsigned _BitInt(33))0x1ULL) - v0)) != (~(v3 % v5))); if (r != ((int)1)) fail |= 128; }
    return fail;
}
int main(void) { return check() | ckd(); }
