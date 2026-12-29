/* Integer argument reduction of the kernels of Tape, for x86-64 and ARM64. */
enum { CX_TRIG_LIMBS = 48, CX_TRIG_RADIX = 16777216 };

/* First 1152 fractional bits of 2/pi, most significant first. These
 * digits also appear in Sun fdlibm k_rem_pio2 (via musl __rem_pio2_large). */
static const int cx_trig_invpi[CX_TRIG_LIMBS] = {
    0xa2f983, 0x6e4e44, 0x1529fc, 0x2757d1, 0xf534dd, 0xc0db62,
    0x95993c, 0x439041, 0xfe5163, 0xabdebb, 0xc561b7, 0x246e3a,
    0x424dd2, 0xe00649, 0x2eea09, 0xd1921c, 0xfe1deb, 0x1cb129,
    0xa73ee8, 0x8235f5, 0x2ebb44, 0x84e99c, 0x7026b4, 0x5f7e41,
    0x3991d6, 0x398353, 0x39f49c, 0x845f8b, 0xbdf928, 0x3b1ff8,
    0x97ffde, 0x05980f, 0xef2f11, 0x8b5a0a, 0x6d1f6d, 0x367ecf,
    0x27cb09, 0xb74f46, 0x3f669e, 0x5fea2d, 0x7527ba, 0xc7ebe5,
    0xf17b3d, 0x0739f7, 0x8a5292, 0xea6bfb, 0x5fb11f, 0x8d5d08
};

static int cx_trig_bit(const int *p, int n) {
    return (p[n / 24] >> (n % 24)) & 1;
}

/* Return the quadrant; write the fractional part relative to the nearest
 * multiple of pi/2. At the largest finite binary64 exponent the table
 * truncation contributes less than 2^-128 to x*(2/pi). */
static int cx_trig_reduce(long bits, int exp, long *words) {
    int product[CX_TRIG_LIMBS + 3];
    int mant[3];
    mant[0] = (int)(bits & (CX_TRIG_RADIX - 1));
    mant[1] = (int)((bits >> 24) & (CX_TRIG_RADIX - 1));
    mant[2] = (int)(((bits >> 48) & 15) | 16);
    int point = CX_TRIG_LIMBS * 24 + 52 + 1023 - exp;
    int count = (point + 1) / 24 + 1;
    long column = 0;
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < 3; j++) {
            int k = i - j;
            if (k >= 0 && k < CX_TRIG_LIMBS) {
                long limb = cx_trig_invpi[CX_TRIG_LIMBS - 1 - k];
                long m = mant[j];
                column += limb * m;
            }
        }
        product[i] = (int)(column & (CX_TRIG_RADIX - 1));
        column >>= 24;
    }
    int quadrant = cx_trig_bit(product, point) + 2 * cx_trig_bit(product, point + 1);
    int up = cx_trig_bit(product, point - 1);
    int pos = point - 1;
    while (pos >= 0 && cx_trig_bit(product, pos) == up) pos--;
    words[0] = point - 1 - pos;
    for (int k = 1; k < 4; k++) {
        long word = 0;
        for (int j = 0; j < 30; j++) {
            word <<= 1;
            if (pos >= 0 && cx_trig_bit(product, pos) != up) word++;
            pos--;
        }
        words[k] = word;
    }
    words[4] = up;
    return (quadrant + up) & 3;
}
