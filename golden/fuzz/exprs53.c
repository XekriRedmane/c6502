int ckd8(unsigned long v5) {
    long r;
    return __c6502_ckd_sub(&r, ((int)0xFFFFFFFFFFFF8001ULL), ((unsigned int)v5)) != 0 || r != ((long)0xFFFFFFFFFFFF8001ULL);
}
int ckd9(long v0) {
    signed char r;
    return __c6502_ckd_add(&r, (10 + (v0 >= 18)), (19 + (v0 >= 13))) != 0 || r != ((signed char)0x1EULL);
}
int ckd10(long v0) {
    unsigned long long r;
    return __c6502_ckd_add(&r, ((signed char)0xFFFFFFFFFFFFFF91ULL), (13 + (v0 >= 18))) != 1 || r != ((unsigned long long)0xFFFFFFFFFFFFFF9EULL);
}
int ckd11(unsigned long v2) {
    unsigned int r;
    return __c6502_ckd_add(&r, ((unsigned char)v2), v2) != 0 || r != ((unsigned int)0x0ULL);
}
int ckd(long v0, unsigned int v1, unsigned long v2, unsigned int v3, unsigned char v4, unsigned long v5) {
    int fail = 0;
    if (ckd8(v5)) fail |= 256;
    if (ckd9(v0)) fail |= 512;
    if (ckd10(v0)) fail |= 1024;
    if (ckd11(v2)) fail |= 2048;
    return fail;
}
int check(long v0, unsigned int v1, unsigned long v2, unsigned int v3, unsigned char v4, unsigned long v5) {
    int fail = 0;
    { unsigned int r = v1; if (r != ((unsigned int)65535u)) fail |= 1; }
    { int r = (v5 > ((v1 || v5) ^ (v1 != ((unsigned int)0u)))); if (r != ((int)0)) fail |= 2; }
    { unsigned int r = (((int)(((long)(((unsigned int)255u))))) ^ ((unsigned int)((v4 | v2)))); if (r != ((unsigned int)127u)) fail |= 4; }
    { int r = (v2 <= v0); if (r != ((int)1)) fail |= 8; }
    { long r = (((((unsigned char)255) >= ((long)256L)) & ((long)2L)) & ((((signed char)62) || v5) & (v2 < v3))); if (r != ((long)0L)) fail |= 16; }
    { unsigned long r = (((unsigned long)((((unsigned long)32767UL) <= v1))) - ((v0 + v2) - ((long)(v4)))); if (r != ((unsigned long)115UL)) fail |= 32; }
    { int r = (((v4 / v4) && (((long)0L) | v3)) - ((v4 != v1) >= v5)); if (r != ((int)0)) fail |= 64; }
    { int r = ((!(v5 % ((unsigned int)255u))) || v1); if (r != ((int)1)) fail |= 128; }
    return fail;
}
int main(void) { return check(((long)14L), ((unsigned int)65535u), ((unsigned long)0UL), ((unsigned int)47712u), ((unsigned char)128), ((unsigned long)0UL)) | ckd(((long)14L), ((unsigned int)65535u), ((unsigned long)0UL), ((unsigned int)47712u), ((unsigned char)128), ((unsigned long)0UL)); }
