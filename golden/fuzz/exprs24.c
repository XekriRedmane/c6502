unsigned long v0 = ((unsigned long)1UL);
unsigned char v1 = ((unsigned char)15);
unsigned char v2 = ((unsigned char)0);
signed char v3 = ((signed char)12);
unsigned long v4 = ((unsigned long)1217071532UL);
unsigned int v5 = ((unsigned int)0u);
int ckd8(void) {
    unsigned int r;
    return __c6502_ckd_sub(&r, (13 + (v3 >= 10)), ((unsigned short)v0)) != 0 || r != ((unsigned int)0xDULL);
}
int ckd9(void) {
    unsigned long r;
    return __c6502_ckd_add(&r, ((unsigned char)v4), (14 + (v5 >= 15))) != 0 || r != ((unsigned long)0xBAULL);
}
int ckd10(void) {
    unsigned long r;
    return __c6502_ckd_mul(&r, v5, (9 + (v1 >= 17))) != 0 || r != ((unsigned long)0x0ULL);
}
int ckd11(void) {
    unsigned short r;
    return __c6502_ckd_sub(&r, ((unsigned short)0xFFFEULL), ((unsigned int)0xFFFFULL)) != 1 || r != ((unsigned short)0xFFFFULL);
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
    { int r = ((int)(((v0 & v2) < (v5 | v0)))); if (r != ((int)1)) fail |= 1; }
    { unsigned int r = ((unsigned int)(v1)); if (r != ((unsigned int)15u)) fail |= 2; }
    { int r = (((v5 >> v1) > (((int)2) ^ ((unsigned int)0u))) == ((unsigned long)256UL)); if (r != ((int)0)) fail |= 4; }
    { unsigned int r = ((unsigned int)(v3)); if (r != ((unsigned int)12u)) fail |= 8; }
    { int r = ((v2 + ((signed char)0)) <= (v3 + (v3 < v2))); if (r != ((int)1)) fail |= 16; }
    { int r = ((!v5) - v1); if (r != ((int)65522UL)) fail |= 32; }
    { unsigned char r = v1; if (r != ((unsigned char)15)) fail |= 64; }
    { int r = (((long)((v1 * v4))) == ((v3 >= v3) % (((unsigned char)1) & v1))); if (r != ((int)0)) fail |= 128; }
    return fail;
}
int main(void) { return check() | ckd(); }
