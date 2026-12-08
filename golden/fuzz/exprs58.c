int ckd8(long v0, unsigned long v1) {
    unsigned short r;
    return __c6502_ckd_add(&r, ((long)v1), (16 + (v0 >= 13))) != 0 || r != ((unsigned short)0x1FULL);
}
int ckd9(long v0, signed char v2) {
    unsigned int r;
    return __c6502_ckd_add(&r, ((unsigned long long)v2), ((unsigned long long)v0)) != 1 || r != ((unsigned int)0xFFFFULL);
}
int ckd10(int v3, unsigned int v4) {
    int r;
    return __c6502_ckd_add(&r, (12 + (v4 >= 20)), (11 + (v3 >= 19))) != 0 || r != ((int)0x18ULL);
}
int ckd11(void) {
    short r;
    return __c6502_ckd_add(&r, ((unsigned long long)0xFFFFFFFFFFFFFFFFULL), ((unsigned long)0xB600BED7ULL)) != 1 || r != ((short)0xFFFFFFFFFFFFBED6ULL);
}
int ckd(long v0, unsigned long v1, signed char v2, int v3, unsigned int v4, int v5) {
    int fail = 0;
    if (ckd8(v0, v1)) fail |= 256;
    if (ckd9(v0, v2)) fail |= 512;
    if (ckd10(v3, v4)) fail |= 1024;
    if (ckd11()) fail |= 2048;
    return fail;
}
int check(long v0, unsigned long v1, signed char v2, int v3, unsigned int v4, int v5) {
    int fail = 0;
    { long r = v0; if (r != ((long)0L)) fail |= 1; }
    { int r = (((((long)128L) * v2) > (!v1)) > ((v5 - v0) >= ((signed char)255))); if (r != ((int)0)) fail |= 2; }
    { int r = ((v4 <= (v3 | v0)) <= ((signed char)2)); if (r != ((int)1)) fail |= 4; }
    { int r = ((int)(((unsigned char)((((unsigned int)0u) - ((unsigned int)36081u)))))); if (r != ((int)15)) fail |= 8; }
    { int r = v3; if (r != ((int)32768UL)) fail |= 16; }
    { long r = (((long)((v4 >= v2))) >> (((long)(((int)0))) & (v3 <= ((unsigned long)7UL)))); if (r != ((long)1L)) fail |= 32; }
    { int r = ((v4 + v1) == (((int)(((unsigned char)255))) <= (v5 + ((signed char)2)))); if (r != ((int)0)) fail |= 64; }
    { int r = (!((unsigned char)((v0 && ((signed char)0))))); if (r != ((int)1)) fail |= 128; }
    return fail;
}
int main(void) { return check(((long)0L), ((unsigned long)15UL), ((signed char)255), ((int)32768UL), ((unsigned int)65535u), ((int)57136UL)) | ckd(((long)0L), ((unsigned long)15UL), ((signed char)255), ((int)32768UL), ((unsigned int)65535u), ((int)57136UL)); }
