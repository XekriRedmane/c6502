unsigned char v0 = ((unsigned char)1);
unsigned char v1 = ((unsigned char)13);
long v2 = ((long)4294967295UL);
long v3 = ((long)0L);
unsigned long v4 = ((unsigned long)0UL);
int v5 = ((int)32768UL);
int ckd8(void) {
    short r;
    return __c6502_ckd_mul(&r, ((long)0x7FFFFFFEULL), v1) != 1 || r != ((short)0xFFFFFFFFFFFFFFE6ULL);
}
int ckd9(void) {
    unsigned long long r;
    return __c6502_ckd_sub(&r, v0, ((unsigned long)v0)) != 0 || r != ((unsigned long long)0x0ULL);
}
int ckd10(void) {
    int r;
    return __c6502_ckd_mul(&r, ((unsigned short)v4), ((long)v3)) != 0 || r != ((int)0x0ULL);
}
int ckd11(void) {
    unsigned int r;
    return __c6502_ckd_sub(&r, (1 + (v2 >= 8)), v0) != 0 || r != ((unsigned int)0x0ULL);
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
    { unsigned int r = (((unsigned int)(v0)) & ((v5 == v0) / (-v0))); if (r != ((unsigned int)0u)) fail |= 1; }
    { int r = (((((int)256) > ((long)2L)) - (v3 || v3)) | ((v2 + ((unsigned int)65535u)) != (((long)32767L) != ((int)14739)))); if (r != ((int)1)) fail |= 2; }
    { int r = (((v2 % ((int)256)) & (((unsigned char)127) + v5)) <= ((((int)9029) == v3) <= ((unsigned long)(((int)65535UL))))); if (r != ((int)1)) fail |= 4; }
    { int r = ((int)0); if (r != ((int)0)) fail |= 8; }
    { unsigned long r = (v4 & ((long)((((signed char)0) && ((unsigned long)0UL))))); if (r != ((unsigned long)0UL)) fail |= 16; }
    { int r = ((!(v3 * ((unsigned int)255u))) ^ ((int)((((unsigned long)32768UL) == ((unsigned char)255))))); if (r != ((int)1)) fail |= 32; }
    { int r = (((unsigned int)(((unsigned char)255))) || v1); if (r != ((int)1)) fail |= 64; }
    { long r = v3; if (r != ((long)0L)) fail |= 128; }
    return fail;
}
int main(void) { return check() | ckd(); }
