int ckd8(unsigned char v4, unsigned long v5) {
    long r;
    return __c6502_ckd_add(&r, ((unsigned char)v4), v5) != 0 || r != ((long)0x81ULL);
}
int ckd9(signed char v2) {
    signed char r;
    return __c6502_ckd_sub(&r, v2, v2) != 0 || r != ((signed char)0x0ULL);
}
int ckd10(void) {
    unsigned int r;
    return __c6502_ckd_mul(&r, ((int)0x7FFFULL), ((long long)0xD769463538347777ULL)) != 1 || r != ((unsigned int)0x889ULL);
}
int ckd11(unsigned long v0) {
    unsigned long r;
    return __c6502_ckd_add(&r, v0, ((unsigned long)v0)) != 0 || r != ((unsigned long)0x0ULL);
}
int ckd(unsigned long v0, unsigned _BitInt(34) v1, signed char v2, int v3, unsigned char v4, unsigned long v5) {
    int fail = 0;
    if (ckd8(v4, v5)) fail |= 256;
    if (ckd9(v2)) fail |= 512;
    if (ckd10()) fail |= 1024;
    if (ckd11(v0)) fail |= 2048;
    return fail;
}
int check(unsigned long v0, unsigned _BitInt(34) v1, signed char v2, int v3, unsigned char v4, unsigned long v5) {
    int fail = 0;
    { unsigned long r = (((((_BitInt(47))0x7807E88B663BULL) - ((_BitInt(47))0x2ULL)) > v1) / v5); if (r != ((unsigned long)0UL)) fail |= 1; }
    { unsigned _BitInt(34) r = (((v1 << ((unsigned _BitInt(34))0x0ULL)) | (v5 * v3)) << ((v2 & v4) == ((signed char)(v0)))); if (r != ((unsigned _BitInt(34))0x2FFFF8000ULL)) fail |= 2; }
    { unsigned long r = v5; if (r != ((unsigned long)1UL)) fail |= 4; }
    { int r = ((v1 < (((int)9029) != v4)) || ((long)(v0))); if (r != ((int)0)) fail |= 8; }
    { unsigned _BitInt(34) r = ((v0 * v1) % ((v4 && v3) | (v5 ^ ((long)3906764326UL)))); if (r != ((unsigned _BitInt(34))0x0ULL)) fail |= 16; }
    { int r = v3; if (r != ((int)32768UL)) fail |= 32; }
    { int r = ((((unsigned _BitInt(34))(v0)) - ((unsigned int)255u)) || ((((unsigned int)9029u) == v1) ^ (((unsigned _BitInt(34))0x2AC377946ULL) | v0))); if (r != ((int)1)) fail |= 64; }
    { unsigned _BitInt(34) r = (((((int)7) | v4) / v4) + v1); if (r != ((unsigned _BitInt(34))0x200000001ULL)) fail |= 128; }
    return fail;
}
int main(void) { return check(((unsigned long)0UL), ((unsigned _BitInt(34))0x200000000ULL), ((signed char)178), ((int)32768UL), ((unsigned char)128), ((unsigned long)1UL)) | ckd(((unsigned long)0UL), ((unsigned _BitInt(34))0x200000000ULL), ((signed char)178), ((int)32768UL), ((unsigned char)128), ((unsigned long)1UL)); }
