int ckd8(unsigned char v0, long v4) {
    short r;
    return __c6502_ckd_sub(&r, ((unsigned int)v4), v0) != 0 || r != ((short)0xFFFFFFFFFFFFFF4EULL);
}
int ckd9(unsigned char v0) {
    int r;
    return __c6502_ckd_mul(&r, (15 + (v0 >= 17)), ((unsigned long)0x47FE62F8ULL)) != 1 || r != ((int)0x2F80ULL);
}
int ckd10(unsigned char v0, unsigned char v2) {
    unsigned long r;
    return __c6502_ckd_mul(&r, v0, (7 + (v2 >= 14))) != 0 || r != ((unsigned long)0x598ULL);
}
int ckd11(unsigned char v0) {
    int r;
    return __c6502_ckd_add(&r, ((unsigned char)0x1ULL), v0) != 0 || r != ((int)0xB4ULL);
}
int ckd(unsigned char v0, int v1, unsigned char v2, long v3, long v4, unsigned char v5) {
    int fail = 0;
    if (ckd8(v0, v4)) fail |= 256;
    if (ckd9(v0)) fail |= 512;
    if (ckd10(v0, v2)) fail |= 1024;
    if (ckd11(v0)) fail |= 2048;
    return fail;
}
int check(unsigned char v0, int v1, unsigned char v2, long v3, long v4, unsigned char v5) {
    int fail = 0;
    { int r = (((unsigned char)((v3 ^ ((unsigned int)7u)))) & ((!v1) >= (v3 / ((unsigned char)127)))); if (r != ((int)0)) fail |= 1; }
    { int r = ((-v5) > (-(!((int)2)))); if (r != ((int)0)) fail |= 2; }
    { long r = ((~((long)128L)) * v3); if (r != ((long)129L)) fail |= 4; }
    { long r = (v4 >> ((((unsigned int)256u) ^ ((long)65535L)) != v4)); if (r != ((long)0L)) fail |= 8; }
    { unsigned char r = v2; if (r != ((unsigned char)128)) fail |= 16; }
    { unsigned int r = ((v2 | v1) & (-(v1 - ((unsigned int)1u)))); if (r != ((unsigned int)130u)) fail |= 32; }
    { unsigned char r = ((unsigned char)1); if (r != ((unsigned char)1)) fail |= 64; }
    { int r = (v0 ^ v5); if (r != ((int)178)) fail |= 128; }
    return fail;
}
int main(void) { return check(((unsigned char)179), ((int)15), ((unsigned char)128), ((long)4294967295UL), ((long)1L), ((unsigned char)1)) | ckd(((unsigned char)179), ((int)15), ((unsigned char)128), ((long)4294967295UL), ((long)1L), ((unsigned char)1)); }
