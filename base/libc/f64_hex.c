/* %a/%A writer for src/cx_f64_format_runtime.cx, embedded only for programs with a
 * literal %a or %A conversion (cx_libc_need_hexfloat). As glibc prints them: LEAD is the
 * digit before the point, FRAC the ND fraction digits left-aligned in 64 bits, EXP the binary
 * exponent. Without a precision trailing zero digits go; with one the value rounds to
 * nearest-even on the kept digits. */
static long cx_fp_write_hex(char *dst, size_t cap, long pos, char sp, long width, long prec,
                            int flags, int neg, unsigned long lead, unsigned long frac, int nd,
                            int exp) {
    int upper = sp == 'A';
    const char *hex = upper ? "0123456789ABCDEF" : "0123456789abcdef";
    char sign = neg ? '-' : (flags & 4) ? '+' : (flags & 8) ? ' ' : 0;
    int left = (flags & 1) != 0;
    int zero = (flags & 2) != 0 && !left;
    char d[16];
    for (int i = 0; i < nd; i++) d[i] = (char)(frac >> (60 - 4 * i) & 15);
    long n = nd;
    if (prec < 0) {
        while (n > 0 && !d[n - 1]) n--;
    } else if (prec < nd) {
        int up = d[prec] > 8;
        if (d[prec] == 8) {
            up = prec ? d[prec - 1] & 1 : (int)(lead & 1);
            for (int i = (int)prec + 1; i < nd; i++) if (d[i]) up = 1;
        }
        n = prec;
        for (long i = n - 1; up && i >= 0; i--) {
            d[i] = (char)((d[i] + 1) & 15);
            up = !d[i];
        }
        if (up && ++lead > 15) { lead = 1; exp += 4; }
    }
    long fill = prec > n ? prec - n : 0;
    int dot = n + fill > 0 || (flags & 16);
    int abs_exp = exp < 0 ? -exp : exp, exp_len = 1;
    for (int t = abs_exp; t >= 10; t /= 10) exp_len++;
    long pad = width - (sign != 0) - 2 - 1 - dot - n - fill - 2 - exp_len;
    if (pad < 0) pad = 0;
    if (!left && !zero) pos = cx_f64_repeat(dst, cap, pos, ' ', pad);
    if (sign) pos = cx_f64_repeat(dst, cap, pos, sign, 1);
    pos = cx_f64_repeat(dst, cap, pos, '0', 1);
    pos = cx_f64_repeat(dst, cap, pos, upper ? 'X' : 'x', 1);
    if (zero) pos = cx_f64_repeat(dst, cap, pos, '0', pad);
    pos = cx_f64_repeat(dst, cap, pos, hex[lead], 1);
    if (dot) pos = cx_f64_repeat(dst, cap, pos, '.', 1);
    for (long i = 0; i < n; i++) pos = cx_f64_repeat(dst, cap, pos, hex[(int)d[i]], 1);
    pos = cx_f64_repeat(dst, cap, pos, '0', fill);
    pos = cx_f64_repeat(dst, cap, pos, upper ? 'P' : 'p', 1);
    pos = cx_f64_repeat(dst, cap, pos, exp < 0 ? '-' : '+', 1);
    for (int k = exp_len - 1; k >= 0; k--) {
        int t = abs_exp;
        for (int j = 0; j < k; j++) t /= 10;
        pos = cx_f64_repeat(dst, cap, pos, (char)('0' + t % 10), 1);
    }
    if (left) pos = cx_f64_repeat(dst, cap, pos, ' ', pad);
    return pos;
}

/* printf %a/%A (and %La on x87): BITS is the double, or with WIDE the address of the x87
 * value; inf and nan print as %e does. */
static long cx_fp_a(char *dst, size_t cap, long pos, int wide, long bits, char sp, long width,
                    long prec, int flags) {
    char e = sp == 'a' ? 'e' : 'E';
    if (wide) {
        const unsigned long *x = (const unsigned long *)bits;
        int ef = (int)(x[1] & 32767UL);
        if (ef == 32767) return cx_f80_write(dst, cap, pos, x, e, width, prec, flags);
        return cx_fp_write_hex(dst, cap, pos, sp, width, prec, flags, (x[1] & 32768UL) != 0,
                               x[0] >> 60, x[0] << 4, 15, ef ? ef - 16386 : x[0] ? -16385 : 0);
    }
    int ef = (int)((bits >> 52) & 2047);
    unsigned long m = bits & 4503599627370495L;
    if (ef == 2047) return cx_f64_write(dst, cap, pos, bits, e, width, prec, flags);
    return cx_fp_write_hex(dst, cap, pos, sp, width, prec, flags, bits < 0, ef ? 1 : 0, m << 12, 13,
                           ef ? ef - 1023 : m ? -1022 : 0);
}
