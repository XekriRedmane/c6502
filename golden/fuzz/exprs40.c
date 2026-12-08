int ckd8(unsigned int v2) {
    unsigned long long r;
    return __c6502_ckd_sub(&r, ((short)0xFFFFFFFFFFFF8001ULL), ((unsigned long long)v2)) != 1 || r != ((unsigned long long)0xFFFFFFFFFFFF0001ULL);
}
int ckd9(signed char v4) {
    signed char r;
    return __c6502_ckd_mul(&r, v4, v4) != 0 || r != ((signed char)0x0ULL);
}
int ckd10(int v5) {
    unsigned short r;
    return __c6502_ckd_add(&r, ((unsigned long long)0x0ULL), ((unsigned long long)v5)) != 0 || r != ((unsigned short)0xAULL);
}
int ckd11(unsigned int v2, int v5) {
    long r;
    return __c6502_ckd_mul(&r, ((unsigned long long)v5), v2) != 0 || r != ((long)0x50000ULL);
}
int ckd(_BitInt(16) v0, signed char v1, unsigned int v2, long v3, signed char v4, int v5) {
    int fail = 0;
    if (ckd8(v2)) fail |= 256;
    if (ckd9(v4)) fail |= 512;
    if (ckd10(v5)) fail |= 1024;
    if (ckd11(v2, v5)) fail |= 2048;
    return fail;
}
int check(_BitInt(16) v0, signed char v1, unsigned int v2, long v3, signed char v4, int v5) {
    int fail = 0;
    { _BitInt(36) r = ((-((_BitInt(36))(((int)32767)))) >> ((long)((v5 && v1)))); if (r != ((_BitInt(36))0xFFFFF8001ULL)) fail |= 1; }
    { int r = (((v5 >> v1) ^ (v2 - v1)) >= ((unsigned int)255u)); if (r != ((int)1)) fail |= 2; }
    { _BitInt(16) r = ((_BitInt(16))((((int)(v0)) >= (v5 < v1)))); if (r != ((_BitInt(16))0x1ULL)) fail |= 4; }
    { long r = ((long)256L); if (r != ((long)256L)) fail |= 8; }
    { _BitInt(16) r = ((_BitInt(16))0x43B6ULL); if (r != ((_BitInt(16))0x43B6ULL)) fail |= 16; }
    { int r = (!((v0 ^ ((long)0L)) == (v4 - ((unsigned _BitInt(26))0x1ULL)))); if (r != ((int)1)) fail |= 32; }
    { _BitInt(36) r = ((_BitInt(36))0x1ULL); if (r != ((_BitInt(36))0x1ULL)) fail |= 64; }
    { int r = (((((unsigned _BitInt(26))0x7ULL) * v0) >> ((_BitInt(16))(v5))) != ((~v3) > ((unsigned _BitInt(26))(v0)))); if (r != ((int)0)) fail |= 128; }
    return fail;
}
int main(void) { return check(((_BitInt(16))0x1ULL), ((signed char)0), ((unsigned int)32768u), ((long)4294967295UL), ((signed char)0), ((int)10)) | ckd(((_BitInt(16))0x1ULL), ((signed char)0), ((unsigned int)32768u), ((long)4294967295UL), ((signed char)0), ((int)10)); }
