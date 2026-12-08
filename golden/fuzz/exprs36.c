int ckd8(int v3, int v4) {
    signed char r;
    return __c6502_ckd_sub(&r, (6 + (v3 >= 7)), ((unsigned short)v4)) != 0 || r != ((signed char)0x5ULL);
}
int ckd9(int v3) {
    long long r;
    return __c6502_ckd_sub(&r, ((short)v3), ((short)v3)) != 0 || r != ((long long)0x0ULL);
}
int ckd10(int v4) {
    unsigned short r;
    return __c6502_ckd_add(&r, ((long long)v4), ((unsigned short)0x0ULL)) != 0 || r != ((unsigned short)0x1ULL);
}
int ckd11(void) {
    unsigned char r;
    return __c6502_ckd_sub(&r, ((long long)0x7FFFFFFFFFFFFFFEULL), ((long)0xFFFFFFFFCBAE4495ULL)) != 1 || r != ((unsigned char)0x69ULL);
}
int ckd(int v0, int v1, long v2, int v3, int v4, signed char v5) {
    int fail = 0;
    if (ckd8(v3, v4)) fail |= 256;
    if (ckd9(v3)) fail |= 512;
    if (ckd10(v4)) fail |= 1024;
    if (ckd11()) fail |= 2048;
    return fail;
}
int check(int v0, int v1, long v2, int v3, int v4, signed char v5) {
    int fail = 0;
    { unsigned int r = (((!v1) != (v5 <= ((unsigned char)0))) | ((unsigned int)128u)); if (r != ((unsigned int)129u)) fail |= 1; }
    { int r = v1; if (r != ((int)57348UL)) fail |= 2; }
    { unsigned char r = ((unsigned char)2); if (r != ((unsigned char)2)) fail |= 4; }
    { int r = (~((v4 - v4) & (v5 <= v3))); if (r != ((int)65535UL)) fail |= 8; }
    { int r = (v3 >> ((signed char)0)); if (r != ((int)65535UL)) fail |= 16; }
    { int r = (((v2 % v2) * (v3 <= v3)) > v4); if (r != ((int)0)) fail |= 32; }
    { unsigned long r = (-((unsigned long)127UL)); if (r != ((unsigned long)4294967169UL)) fail |= 64; }
    { unsigned long r = (((v0 >= v5) & v5) & (((unsigned long)74565UL) & v5)); if (r != ((unsigned long)1UL)) fail |= 128; }
    return fail;
}
int main(void) { return check(((int)3825), ((int)57348UL), ((long)2L), ((int)65535UL), ((int)1), ((signed char)255)) | ckd(((int)3825), ((int)57348UL), ((long)2L), ((int)65535UL), ((int)1), ((signed char)255)); }
