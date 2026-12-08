int ckd8(signed char v2) {
    unsigned int r;
    return __c6502_ckd_mul(&r, ((unsigned short)v2), ((short)0x1ULL)) != 0 || r != ((unsigned int)0x0ULL);
}
int ckd9(signed char v1) {
    unsigned long long r;
    return __c6502_ckd_mul(&r, (15 + (v1 >= 10)), ((long long)0xFFFFFFFFFFFFFFF7ULL)) != 1 || r != ((unsigned long long)0xFFFFFFFFFFFFFF79ULL);
}
int ckd10(signed char v2) {
    unsigned long long r;
    return __c6502_ckd_sub(&r, (4 + (v2 >= 14)), ((unsigned long long)0x1ULL)) != 0 || r != ((unsigned long long)0x3ULL);
}
int ckd11(void) {
    unsigned int r;
    return __c6502_ckd_mul(&r, ((long long)0xFFFFFFFFFFFFFFFFULL), ((short)0xFFFFFFFFFFFF8000ULL)) != 0 || r != ((unsigned int)0x8000ULL);
}
int ckd(_BitInt(46) v0, signed char v1, signed char v2, _BitInt(45) v3, int v4, _BitInt(46) v5) {
    int fail = 0;
    if (ckd8(v2)) fail |= 256;
    if (ckd9(v1)) fail |= 512;
    if (ckd10(v2)) fail |= 1024;
    if (ckd11()) fail |= 2048;
    return fail;
}
int check(_BitInt(46) v0, signed char v1, signed char v2, _BitInt(45) v3, int v4, _BitInt(46) v5) {
    int fail = 0;
    { _BitInt(45) r = ((_BitInt(45))((((_BitInt(45))0x7ULL) && v1))); if (r != ((_BitInt(45))0x0ULL)) fail |= 1; }
    { long r = ((long)(((v3 >= v1) <= (v1 * v4)))); if (r != ((long)0L)) fail |= 2; }
    { signed char r = v1; if (r != ((signed char)0)) fail |= 4; }
    { int r = v4; if (r != ((int)65535UL)) fail |= 8; }
    { int r = (((signed char)128) & v4); if (r != ((int)65408UL)) fail |= 16; }
    { _BitInt(45) r = ((_BitInt(45))0x7FULL); if (r != ((_BitInt(45))0x7FULL)) fail |= 32; }
    { _BitInt(45) r = ((_BitInt(45))0x100ULL); if (r != ((_BitInt(45))0x100ULL)) fail |= 64; }
    { _BitInt(45) r = ((_BitInt(45))0x8000ULL); if (r != ((_BitInt(45))0x8000ULL)) fail |= 128; }
    return fail;
}
int main(void) { return check(((_BitInt(46))0x5ULL), ((signed char)0), ((signed char)0), ((_BitInt(45))0x72B22B0919AULL), ((int)65535UL), ((_BitInt(46))0x6ULL)) | ckd(((_BitInt(46))0x5ULL), ((signed char)0), ((signed char)0), ((_BitInt(45))0x72B22B0919AULL), ((int)65535UL), ((_BitInt(46))0x6ULL)); }
