unsigned long v0 = ((unsigned long)0UL);
signed char v1 = ((signed char)0);
unsigned int v2 = ((unsigned int)1u);
unsigned long v3 = ((unsigned long)2147483648UL);
int v4 = ((int)32768UL);
long v5 = ((long)4294967295UL);
int ckd8(void) {
    signed char r;
    return __c6502_ckd_sub(&r, ((unsigned long long)0xFFFFFFFFFFFFFFFEULL), ((int)v2)) != 1 || r != ((signed char)0xFFFFFFFFFFFFFFFDULL);
}
int ckd9(void) {
    unsigned int r;
    return __c6502_ckd_sub(&r, (8 + (v3 >= 16)), v0) != 0 || r != ((unsigned int)0x9ULL);
}
int ckd10(void) {
    unsigned short r;
    return __c6502_ckd_add(&r, ((unsigned int)0xB803ULL), (9 + (v2 >= 14))) != 0 || r != ((unsigned short)0xB80CULL);
}
int ckd11(void) {
    unsigned long long r;
    return __c6502_ckd_add(&r, (15 + (v5 >= 1)), (11 + (v4 >= 20))) != 0 || r != ((unsigned long long)0x1AULL);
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
    { unsigned int r = ((v3 && ((unsigned long)(v4))) / v2); if (r != ((unsigned int)1u)) fail |= 1; }
    { long r = ((long)(((((signed char)69) > ((unsigned long)2433895564UL)) & (v3 * v3)))); if (r != ((long)0L)) fail |= 2; }
    { int r = v4; if (r != ((int)32768UL)) fail |= 4; }
    { unsigned long r = (v0 << ((v3 != v3) < (-v5))); if (r != ((unsigned long)0UL)) fail |= 8; }
    { unsigned int r = ((unsigned int)((v1 && ((signed char)(v3))))); if (r != ((unsigned int)0u)) fail |= 16; }
    { int r = ((((int)(((long)2503855223UL))) <= (v0 && v5)) && ((v3 == v5) > v5)); if (r != ((int)1)) fail |= 32; }
    { int r = (((unsigned long)(v2)) || (-((signed char)255))); if (r != ((int)1)) fail |= 64; }
    { unsigned long r = (((v1 >= v5) || (v3 && v5)) + ((v0 + v3) - (v4 && v2))); if (r != ((unsigned long)2147483648UL)) fail |= 128; }
    return fail;
}
int main(void) { return check() | ckd(); }
