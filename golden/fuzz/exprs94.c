long v0 = ((long)2147483648UL);
int v1 = ((int)28226);
unsigned long v2 = ((unsigned long)2147483648UL);
unsigned int v3 = ((unsigned int)32768u);
long v4 = ((long)87630400L);
unsigned long v5 = ((unsigned long)4294967295UL);
int ckd8(void) {
    unsigned int r;
    return __c6502_ckd_mul(&r, v3, v3) != 1 || r != ((unsigned int)0x0ULL);
}
int ckd9(void) {
    unsigned char r;
    return __c6502_ckd_mul(&r, ((unsigned long)0x1F46DFE6ULL), ((unsigned char)0xFFULL)) != 1 || r != ((unsigned char)0x1AULL);
}
int ckd10(void) {
    signed char r;
    return __c6502_ckd_sub(&r, ((unsigned long)v4), (1 + (v1 >= 18))) != 1 || r != ((signed char)0x3EULL);
}
int ckd11(void) {
    short r;
    return __c6502_ckd_mul(&r, ((int)0x7FFEULL), (17 + (v4 >= 6))) != 1 || r != ((short)0xFFFFFFFFFFFFFFDCULL);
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
    { int r = (((v0 != v2) - (v2 > v5)) | ((v3 & v2) != ((unsigned long)74565UL))); if (r != ((int)1)) fail |= 1; }
    { unsigned char r = ((unsigned char)((((long)(((unsigned long)2603653819UL))) | (-v5)))); if (r != ((unsigned char)187)) fail |= 2; }
    { long r = v4; if (r != ((long)87630400L)) fail |= 4; }
    { int r = ((!((unsigned long)32767UL)) && ((v5 < ((unsigned char)69)) >> (v1 < v2))); if (r != ((int)0)) fail |= 8; }
    { int r = v1; if (r != ((int)28226)) fail |= 16; }
    { unsigned long r = ((unsigned long)(v5)); if (r != ((unsigned long)4294967295UL)) fail |= 32; }
    { long r = (~(v3 % v4)); if (r != ((long)4294934527UL)) fail |= 64; }
    { long r = v0; if (r != ((long)2147483648UL)) fail |= 128; }
    return fail;
}
int main(void) { return check() | ckd(); }
