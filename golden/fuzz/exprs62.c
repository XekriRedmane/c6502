long v0 = ((long)1L);
unsigned int v1 = ((unsigned int)0u);
int v2 = ((int)8);
unsigned char v3 = ((unsigned char)128);
unsigned long v4 = ((unsigned long)737409258UL);
signed char v5 = ((signed char)1);
int ckd8(void) {
    unsigned short r;
    return __c6502_ckd_add(&r, (18 + (v5 >= 13)), v1) != 0 || r != ((unsigned short)0x12ULL);
}
int ckd9(void) {
    long r;
    return __c6502_ckd_mul(&r, (2 + (v3 >= 20)), ((unsigned long)v5)) != 0 || r != ((long)0x3ULL);
}
int ckd10(void) {
    int r;
    return __c6502_ckd_add(&r, ((unsigned char)0x1ULL), ((int)0x21E8ULL)) != 0 || r != ((int)0x21E9ULL);
}
int ckd11(void) {
    unsigned long r;
    return __c6502_ckd_mul(&r, ((unsigned short)v5), ((unsigned long)0x0ULL)) != 0 || r != ((unsigned long)0x0ULL);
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
    { long r = ((long)2L); if (r != ((long)2L)) fail |= 1; }
    { long r = v0; if (r != ((long)1L)) fail |= 2; }
    { unsigned long r = (v0 + ((v4 <= ((unsigned char)2)) / (v0 * v4))); if (r != ((unsigned long)1UL)) fail |= 4; }
    { int r = v2; if (r != ((int)8)) fail |= 8; }
    { int r = (((v2 >= v5) + (v3 > ((signed char)69))) << ((v3 >= ((int)32768UL)) ^ (v0 > ((long)2147483648UL)))); if (r != ((int)2)) fail |= 16; }
    { int r = ((int)(v3)); if (r != ((int)128)) fail |= 32; }
    { unsigned int r = v1; if (r != ((unsigned int)0u)) fail |= 64; }
    { unsigned char r = v3; if (r != ((unsigned char)128)) fail |= 128; }
    return fail;
}
int main(void) { return check() | ckd(); }
