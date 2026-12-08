int ckd8(int v4) {
    unsigned short r;
    return __c6502_ckd_mul(&r, ((signed char)v4), ((unsigned long)0xB83DD262ULL)) != 0 || r != ((unsigned short)0x0ULL);
}
int ckd9(signed char v5) {
    short r;
    return __c6502_ckd_add(&r, ((unsigned long)0x1ULL), v5) != 0 || r != ((short)0x2ULL);
}
int ckd10(int v4) {
    unsigned long r;
    return __c6502_ckd_add(&r, ((signed char)v4), ((signed char)0x7EULL)) != 0 || r != ((unsigned long)0x7EULL);
}
int ckd11(unsigned long v3, signed char v5) {
    signed char r;
    return __c6502_ckd_add(&r, (10 + (v3 >= 8)), (0 + (v5 >= 11))) != 0 || r != ((signed char)0xAULL);
}
int ckd(_BitInt(51) v0, signed char v1, unsigned char v2, unsigned long v3, int v4, signed char v5) {
    int fail = 0;
    if (ckd8(v4)) fail |= 256;
    if (ckd9(v5)) fail |= 512;
    if (ckd10(v4)) fail |= 1024;
    if (ckd11(v3, v5)) fail |= 2048;
    return fail;
}
int check(_BitInt(51) v0, signed char v1, unsigned char v2, unsigned long v3, int v4, signed char v5) {
    int fail = 0;
    { unsigned char r = v2; if (r != ((unsigned char)128)) fail |= 1; }
    { int r = ((-((unsigned long)2147483648UL)) >= ((v3 & v1) >> ((_BitInt(51))(v0)))); if (r != ((int)1)) fail |= 2; }
    { int r = (((v5 * v3) < v3) < v3); if (r != ((int)1)) fail |= 4; }
    { int r = (((long)32767L) || (!v0)); if (r != ((int)1)) fail |= 8; }
    { unsigned long r = (~((v5 % v3) % v1)); if (r != ((unsigned long)4294967295UL)) fail |= 16; }
    { int r = (v5 >> (v0 < (((long)32767L) < ((unsigned long)1UL)))); if (r != ((int)1)) fail |= 32; }
    { int r = (((long)((((signed char)255) == v0))) == ((unsigned char)((v3 < v1)))); if (r != ((int)0)) fail |= 64; }
    { int r = (((unsigned long)((v0 ^ v2))) > ((v2 && v2) ^ (v1 % v5))); if (r != ((int)1)) fail |= 128; }
    return fail;
}
int main(void) { return check(((_BitInt(51))0x0ULL), ((signed char)128), ((unsigned char)128), ((unsigned long)1UL), ((int)32768UL), ((signed char)1)) | ckd(((_BitInt(51))0x0ULL), ((signed char)128), ((unsigned char)128), ((unsigned long)1UL), ((int)32768UL), ((signed char)1)); }
