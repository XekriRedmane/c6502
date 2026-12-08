int ckd8(unsigned long v1, signed char v5) {
    long long r;
    return __c6502_ckd_mul(&r, ((short)v5), (19 + (v1 >= 2))) != 0 || r != ((long long)0x85ULL);
}
int ckd9(long v0, signed char v5) {
    long long r;
    return __c6502_ckd_add(&r, ((unsigned char)v0), v5) != 0 || r != ((long long)0x7ULL);
}
int ckd10(signed char v5) {
    short r;
    return __c6502_ckd_add(&r, ((long)0x7FFFFFFEULL), v5) != 1 || r != ((short)0x5ULL);
}
int ckd11(long v0, unsigned long v1) {
    long r;
    return __c6502_ckd_mul(&r, (20 + (v1 >= 5)), v0) != 1 || r != ((long)0x0ULL);
}
int ckd(long v0, unsigned long v1, unsigned long v2, unsigned int v3, unsigned long v4, signed char v5) {
    int fail = 0;
    if (ckd8(v1, v5)) fail |= 256;
    if (ckd9(v0, v5)) fail |= 512;
    if (ckd10(v5)) fail |= 1024;
    if (ckd11(v0, v1)) fail |= 2048;
    return fail;
}
int check(long v0, unsigned long v1, unsigned long v2, unsigned int v3, unsigned long v4, signed char v5) {
    int fail = 0;
    { unsigned int r = ((unsigned int)(((unsigned int)2u))); if (r != ((unsigned int)2u)) fail |= 1; }
    { unsigned char r = ((unsigned char)0); if (r != ((unsigned char)0)) fail |= 2; }
    { int r = (!((unsigned long)((v1 || v1)))); if (r != ((int)1)) fail |= 4; }
    { unsigned long r = ((unsigned long)845589051UL); if (r != ((unsigned long)845589051UL)) fail |= 8; }
    { int r = ((int)(((((long)32768L) * v2) - (v2 & v3)))); if (r != ((int)0)) fail |= 16; }
    { long r = ((long)((((int)32768UL) > (((long)7L) == v1)))); if (r != ((long)0L)) fail |= 32; }
    { long r = (-((long)255L)); if (r != ((long)4294967041UL)) fail |= 64; }
    { unsigned long r = v2; if (r != ((unsigned long)3961355680UL)) fail |= 128; }
    return fail;
}
int main(void) { return check(((long)2147483648UL), ((unsigned long)0UL), ((unsigned long)3961355680UL), ((unsigned int)15u), ((unsigned long)14UL), ((signed char)7)) | ckd(((long)2147483648UL), ((unsigned long)0UL), ((unsigned long)3961355680UL), ((unsigned int)15u), ((unsigned long)14UL), ((signed char)7)); }
