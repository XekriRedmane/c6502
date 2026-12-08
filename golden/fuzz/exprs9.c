unsigned int v0 = ((unsigned int)32768u);
unsigned char v1 = ((unsigned char)0);
signed char v2 = ((signed char)255);
long v3 = ((long)1L);
long v4 = ((long)0L);
unsigned int v5 = ((unsigned int)65535u);
int ckd8(void) {
    unsigned char r;
    return __c6502_ckd_add(&r, (7 + (v1 >= 20)), ((unsigned long long)v2)) != 1 || r != ((unsigned char)0x6ULL);
}
int ckd9(void) {
    long r;
    return __c6502_ckd_add(&r, ((unsigned long)v3), ((unsigned long long)v5)) != 0 || r != ((long)0x10000ULL);
}
int ckd10(void) {
    int r;
    return __c6502_ckd_sub(&r, (2 + (v4 >= 11)), v3) != 0 || r != ((int)0x1ULL);
}
int ckd11(void) {
    unsigned long r;
    return __c6502_ckd_add(&r, ((long)v5), v3) != 0 || r != ((unsigned long)0x10000ULL);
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
    { unsigned int r = (v1 + ((v5 ^ ((int)65535UL)) | (v2 - ((unsigned int)128u)))); if (r != ((unsigned int)65407u)) fail |= 1; }
    { signed char r = ((signed char)((v0 < ((unsigned char)(((unsigned char)0)))))); if (r != ((signed char)0)) fail |= 2; }
    { int r = (!((v0 * v5) << (-((unsigned long)0UL)))); if (r != ((int)0)) fail |= 4; }
    { int r = ((((unsigned char)(((unsigned int)62319u))) > v5) >= ((((signed char)221) | v3) + (v0 < v4))); if (r != ((int)1)) fail |= 8; }
    { signed char r = v2; if (r != ((signed char)255)) fail |= 16; }
    { long r = ((long)(((unsigned char)(((unsigned long)(((unsigned int)128u))))))); if (r != ((long)128L)) fail |= 32; }
    { int r = ((int)(v3)); if (r != ((int)1)) fail |= 64; }
    { int r = ((!(~v4)) || v1); if (r != ((int)0)) fail |= 128; }
    return fail;
}
int main(void) { return check() | ckd(); }
