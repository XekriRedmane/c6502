long v0 = ((long)1L);
unsigned long v1 = ((unsigned long)1UL);
unsigned char v2 = ((unsigned char)255);
unsigned char v3 = ((unsigned char)0);
signed char v4 = ((signed char)10);
unsigned char v5 = ((unsigned char)1);
int ckd8(void) {
    signed char r;
    return __c6502_ckd_add(&r, ((unsigned long long)v0), ((long)v2)) != 1 || r != ((signed char)0x0ULL);
}
int ckd9(void) {
    unsigned short r;
    return __c6502_ckd_add(&r, v0, ((long long)v2)) != 0 || r != ((unsigned short)0x100ULL);
}
int ckd10(void) {
    unsigned long long r;
    return __c6502_ckd_add(&r, ((unsigned char)v5), ((unsigned int)0xA25CULL)) != 0 || r != ((unsigned long long)0xA25DULL);
}
int ckd11(void) {
    unsigned int r;
    return __c6502_ckd_add(&r, (2 + (v5 >= 12)), (14 + (v1 >= 16))) != 0 || r != ((unsigned int)0x10ULL);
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
    { long r = (-v0); if (r != ((long)4294967295UL)) fail |= 1; }
    { int r = (~v2); if (r != ((int)65280UL)) fail |= 2; }
    { long r = ((long)(v0)); if (r != ((long)1L)) fail |= 4; }
    { int r = ((((long)0L) % (v3 ^ v0)) != ((v0 < ((unsigned int)27513u)) <= v5)); if (r != ((int)1)) fail |= 8; }
    { unsigned long r = ((unsigned long)128UL); if (r != ((unsigned long)128UL)) fail |= 16; }
    { int r = ((int)(((v3 | ((signed char)2)) ^ ((unsigned char)(((unsigned long)74565UL)))))); if (r != ((int)71)) fail |= 32; }
    { unsigned int r = ((unsigned int)127u); if (r != ((unsigned int)127u)) fail |= 64; }
    { long r = (((((unsigned int)0u) | ((unsigned long)1UL)) >= (((signed char)7) % v1)) % ((long)(((unsigned long)(((signed char)127)))))); if (r != ((long)1L)) fail |= 128; }
    return fail;
}
int main(void) { return check() | ckd(); }
