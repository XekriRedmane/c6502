int ckd8(int v3, unsigned long v4) {
    long long r;
    return __c6502_ckd_add(&r, ((long long)v4), ((unsigned char)v3)) != 0 || r != ((long long)0x108ULL);
}
int ckd9(unsigned long v1, long v5) {
    unsigned char r;
    return __c6502_ckd_mul(&r, (2 + (v5 >= 18)), v1) != 1 || r != ((unsigned char)0xFEULL);
}
int ckd10(unsigned long v4) {
    unsigned char r;
    return __c6502_ckd_mul(&r, ((long long)0x7FFFFFFFFFFFFFFFULL), ((unsigned int)v4)) != 1 || r != ((unsigned char)0xF7ULL);
}
int ckd11(unsigned long v1, unsigned long v4) {
    unsigned long long r;
    return __c6502_ckd_sub(&r, v4, v1) != 1 || r != ((unsigned long long)0xFFFFFFFF0000000AULL);
}
int ckd(unsigned int v0, unsigned long v1, signed char v2, int v3, unsigned long v4, long v5) {
    int fail = 0;
    if (ckd8(v3, v4)) fail |= 256;
    if (ckd9(v1, v5)) fail |= 512;
    if (ckd10(v4)) fail |= 1024;
    if (ckd11(v1, v4)) fail |= 2048;
    return fail;
}
int check(unsigned int v0, unsigned long v1, signed char v2, int v3, unsigned long v4, long v5) {
    int fail = 0;
    { unsigned long r = v1; if (r != ((unsigned long)4294967295UL)) fail |= 1; }
    { int r = ((-(v0 && v0)) >= ((unsigned int)65535u)); if (r != ((int)1)) fail |= 2; }
    { unsigned int r = ((v2 ^ (((unsigned char)255) + ((unsigned int)32767u))) & ((unsigned char)(v4))); if (r != ((unsigned int)1u)) fail |= 4; }
    { int r = v3; if (r != ((int)65535UL)) fail |= 8; }
    { int r = (((unsigned char)((v3 ^ v3))) ^ (((unsigned char)0) & v2)); if (r != ((int)0)) fail |= 16; }
    { int r = (v2 == (v5 << (v4 > v3))); if (r != ((int)0)) fail |= 32; }
    { int r = ((int)(v4)); if (r != ((int)9)) fail |= 64; }
    { int r = (((((int)0) * v4) + (v2 & ((unsigned long)255UL))) || (~v0)); if (r != ((int)1)) fail |= 128; }
    return fail;
}
int main(void) { return check(((unsigned int)1u), ((unsigned long)4294967295UL), ((signed char)255), ((int)65535UL), ((unsigned long)9UL), ((long)1L)) | ckd(((unsigned int)1u), ((unsigned long)4294967295UL), ((signed char)255), ((int)65535UL), ((unsigned long)9UL), ((long)1L)); }
