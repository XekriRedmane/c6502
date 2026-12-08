int v0 = ((int)32768UL);
unsigned int v1 = ((unsigned int)14853u);
unsigned int v2 = ((unsigned int)0u);
int v3 = ((int)10);
signed char v4 = ((signed char)128);
unsigned long v5 = ((unsigned long)0UL);
int ckd8(void) {
    unsigned char r;
    return __c6502_ckd_sub(&r, (13 + (v4 >= 1)), ((unsigned char)v1)) != 0 || r != ((unsigned char)0x8ULL);
}
int ckd9(void) {
    unsigned long long r;
    return __c6502_ckd_add(&r, ((unsigned int)v3), (18 + (v3 >= 19))) != 0 || r != ((unsigned long long)0x1CULL);
}
int ckd10(void) {
    long long r;
    return __c6502_ckd_add(&r, ((unsigned short)v5), v5) != 0 || r != ((long long)0x0ULL);
}
int ckd11(void) {
    unsigned int r;
    return __c6502_ckd_sub(&r, ((unsigned long long)v1), (3 + (v5 >= 6))) != 0 || r != ((unsigned int)0x3A02ULL);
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
    { unsigned char r = ((unsigned char)(v0)); if (r != ((unsigned char)0)) fail |= 1; }
    { int r = (v3 * (~(v3 / v3))); if (r != ((int)65516UL)) fail |= 2; }
    { int r = ((int)(v3)); if (r != ((int)10)) fail |= 4; }
    { unsigned long r = v5; if (r != ((unsigned long)0UL)) fail |= 8; }
    { unsigned int r = (v1 << (v3 >= (((unsigned int)127u) | v0))); if (r != ((unsigned int)14853u)) fail |= 16; }
    { int r = (v3 | ((-v1) >= (v1 & v3))); if (r != ((int)11)) fail |= 32; }
    { int r = (((((int)256) != v5) != v1) < (((unsigned int)(v0)) && v0)); if (r != ((int)0)) fail |= 64; }
    { unsigned long r = ((v2 & v5) >> v2); if (r != ((unsigned long)0UL)) fail |= 128; }
    return fail;
}
int main(void) { return check() | ckd(); }
