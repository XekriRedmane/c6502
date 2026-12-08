long v0 = ((long)4294967295UL);
int v1 = ((int)1);
unsigned char v2 = ((unsigned char)1);
_BitInt(34) v3 = ((_BitInt(34))0x133C57CDFULL);
long v4 = ((long)1767790497L);
unsigned _BitInt(7) v5 = ((unsigned _BitInt(7))0x7FULL);
int ckd8(void) {
    unsigned long r;
    return __c6502_ckd_mul(&r, v2, v4) != 0 || r != ((unsigned long)0x695E57A1ULL);
}
int ckd9(void) {
    unsigned int r;
    return __c6502_ckd_mul(&r, (4 + (v2 >= 3)), (6 + (v2 >= 5))) != 0 || r != ((unsigned int)0x18ULL);
}
int ckd10(void) {
    long r;
    return __c6502_ckd_sub(&r, (12 + (v0 >= 19)), ((unsigned int)0x1ULL)) != 0 || r != ((long)0xBULL);
}
int ckd11(void) {
    signed char r;
    return __c6502_ckd_mul(&r, ((unsigned long long)v4), (2 + (v4 >= 3))) != 1 || r != ((signed char)0xFFFFFFFFFFFFFFE3ULL);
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
    { int r = (v2 * ((v2 | ((int)0)) * (((signed char)255) >= ((_BitInt(34))0x8000ULL)))); if (r != ((int)0)) fail |= 1; }
    { _BitInt(34) r = ((_BitInt(34))((!v3))); if (r != ((_BitInt(34))0x0ULL)) fail |= 2; }
    { unsigned int r = ((unsigned int)255u); if (r != ((unsigned int)255u)) fail |= 4; }
    { long r = v0; if (r != ((long)4294967295UL)) fail |= 8; }
    { _BitInt(34) r = ((~((_BitInt(34))(v0))) - (((unsigned char)(v0)) / (v4 ^ ((unsigned int)0u)))); if (r != ((_BitInt(34))0x0ULL)) fail |= 16; }
    { int r = (-((v4 % v5) <= ((int)7))); if (r != ((int)0)) fail |= 32; }
    { int r = (v2 || ((v3 != v1) != (((long)65535L) && v4))); if (r != ((int)1)) fail |= 64; }
    { int r = (((v3 - v0) - v0) == ((v0 != v2) | ((unsigned char)(v4)))); if (r != ((int)0)) fail |= 128; }
    return fail;
}
int main(void) { return check() | ckd(); }
