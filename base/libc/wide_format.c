/* Integer-only decimal formatting for the Linux x87 and binary128 layouts.
 * Base-10^9 limbs hold the exact significand times 2^e (e >= 0), or
 * significand times 5^-e with a decimal scale of e (e < 0). As in the
 * binary64 formatter, round once in decimal, ties to even. */
static int cx_wfmt_limb_mul(long *limb, int n, long factor, long carry) {
    for (int i = 0; i < n; i++) {
        long v = limb[i] * factor + carry;
        carry = v / 1000000000L;
        limb[i] = v - carry * 1000000000L;
    }
    while (carry) {
        limb[n] = carry % 1000000000L;
        carry /= 1000000000L;
        n++;
    }
    return n;
}

static int cx_wfmt_digits(unsigned long lo, unsigned long hi, int e, char *d) {
    /* 113 binary bits times 5^16494 fits in fewer than 11600 digits. */
    long limb[1290];
    int n = 0;
    n = cx_wfmt_limb_mul(limb, n, 4294967296L, (long)(hi >> 32));
    n = cx_wfmt_limb_mul(limb, n, 4294967296L, (long)(hi & 4294967295UL));
    n = cx_wfmt_limb_mul(limb, n, 4294967296L, (long)(lo >> 32));
    n = cx_wfmt_limb_mul(limb, n, 4294967296L, (long)(lo & 4294967295UL));
    while (e >= 32) {
        n = cx_wfmt_limb_mul(limb, n, 4294967296L, 0);
        e -= 32;
    }
    if (e > 0) n = cx_wfmt_limb_mul(limb, n, 1L << e, 0);
    while (e <= -13) {
        n = cx_wfmt_limb_mul(limb, n, 1220703125L, 0);
        e += 13;
    }
    if (e < 0) {
        long factor = 1;
        while (e < 0) { factor *= 5; e++; }
        n = cx_wfmt_limb_mul(limb, n, factor, 0);
    }
    int len = 0;
    for (int i = n - 1; i >= 0; i--) {
        long v = limb[i];
        int div = 100000000;
        while (div > 0) {
            int a = (int)(v / div);
            if (len || a || div == 1) { d[len] = (char)('0' + a); len++; }
            v -= (long)a * div;
            div /= 10;
        }
    }
    return len;
}

static int cx_wfmt_round(char *d, int n, long keep) {
    if (keep < 0 || keep >= n) return 0;
    int k = (int)keep;
    int up = d[k] > '5';
    if (d[k] == '5') {
        up = k > 0 && ((d[k - 1] - '0') & 1);
        for (int i = k + 1; !up && i < n; i++) up = d[i] != '0';
    }
    if (!up) return 0;
    for (int i = k - 1; i >= 0; i--) {
        if (d[i] != '9') { d[i] = (char)(d[i] + 1); return 0; }
        d[i] = '0';
    }
    d[0] = '1';
    return 1;
}

static long cx_wfmt_repeat(char *dst, unsigned long cap, long pos, char ch, long count) {
    long end = pos + count;
    while (pos < end && (unsigned long)pos + 1 < cap) { dst[pos] = ch; pos++; }
    return end;
}

static long cx_f64_repeat(char *dst, unsigned long cap, long pos, char ch, long count) {
    return cx_wfmt_repeat(dst, cap, pos, ch, count);
}
#include "fp_hex_digits.h"

static int cx_wfmt_exp_len(int exp) {
    if (exp < 0) exp = -exp;
    if (exp >= 1000) return 4;
    if (exp >= 100) return 3;
    return 2;
}

static long cx_wfmt_exponent(char *dst, unsigned long cap, long pos, int exp, int upper) {
    int abs_exp = exp < 0 ? -exp : exp;
    int div = 10;
    while (abs_exp / div >= 10) div *= 10;
    pos = cx_wfmt_repeat(dst, cap, pos, upper ? 'E' : 'e', 1);
    pos = cx_wfmt_repeat(dst, cap, pos, exp < 0 ? '-' : '+', 1);
    while (div) {
        pos = cx_wfmt_repeat(dst, cap, pos, (char)('0' + (abs_exp / div) % 10), 1);
        div /= 10;
    }
    return pos;
}

/* form: digit count, decimal exponent, negative, special (1 inf, 2 nan),
 * fixed notation, uppercase, decimal point. */
static long cx_wfmt_number(char *dst, unsigned long cap, long pos, char *d, long *form, long prec) {
    int n = (int)form[0];
    int exp = (int)form[1];
    int fixed = (int)form[4];
    int di = fixed && exp < 0 ? exp : 0;
    int whole = fixed && exp > 0 ? exp + 1 : 1;
    for (int i = 0; i < whole; i++) {
        char c = di >= 0 && di < n ? d[di] : '0';
        pos = cx_wfmt_repeat(dst, cap, pos, c, 1);
        di++;
    }
    if (form[6]) pos = cx_wfmt_repeat(dst, cap, pos, '.', 1);
    while (prec > 0 && di < n) {
        char c = di >= 0 ? d[di] : '0';
        pos = cx_wfmt_repeat(dst, cap, pos, c, 1);
        di++;
        prec--;
    }
    pos = cx_wfmt_repeat(dst, cap, pos, '0', prec);
    if (!fixed) pos = cx_wfmt_exponent(dst, cap, pos, exp, (int)form[5]);
    return pos;
}

static long cx_wfmt_field(char *dst, unsigned long cap, char *d, long *form, long style, long prec) {
    int flags = (int)((style >> 8) & 255L);
    long width = (int)(style >> 32);
    int fixed = (int)form[4];
    int exp = (int)form[1];
    int special = (int)form[3];
    int left = (flags & 1) != 0 || width < 0;
    if (width < 0) width = -width;
    int zero = (flags & 2) != 0 && !left && !special;
    char sign = form[2] ? '-' : (flags & 4) ? '+' : (flags & 8) ? ' ' : 0;
    int whole = fixed && exp > 0 ? exp + 1 : 1;
    long span = special ? 3 : whole + form[6] + prec + (fixed ? 0 : 2 + cx_wfmt_exp_len(exp));
    long pad = width - span - (sign != 0);
    if (pad < 0) pad = 0;
    long pos = 0;
    if (!left && !zero) pos = cx_wfmt_repeat(dst, cap, pos, ' ', pad);
    if (sign) pos = cx_wfmt_repeat(dst, cap, pos, sign, 1);
    if (special) {
        int upper = (int)form[5];
        const char *s = special == 2 ? (upper ? "NAN" : "nan") : (upper ? "INF" : "inf");
        for (int i = 0; i < 3; i++) pos = cx_wfmt_repeat(dst, cap, pos, s[i], 1);
    } else {
        if (zero) pos = cx_wfmt_repeat(dst, cap, pos, '0', pad);
        pos = cx_wfmt_number(dst, cap, pos, d, form, prec);
    }
    if (left) pos = cx_wfmt_repeat(dst, cap, pos, ' ', pad);
    if (cap) {
        if ((unsigned long)pos < cap) dst[pos] = 0;
        else dst[cap - 1] = 0;
    }
    return pos;
}

static long cx_wfmt_render(char *dst, unsigned long cap, char *d, long *form, long style, long prec) {
    int sp = (int)(style & 255L);
    int fixed = sp == 'f' || sp == 'F';
    int general = sp == 'g' || sp == 'G';
    int alt = (style & 4096L) != 0;
    int n = (int)form[0];
    int exp = (int)form[1];
    int carried = 0;
    if (!n) { d[0] = '0'; n = 1; }
    if (prec < 0) prec = 6;
    if (general && prec == 0) prec = 1;
    if (!form[3] && (exp || d[0] != '0')) {
        long keep = fixed ? exp + prec + 1 : general ? prec : prec + 1;
        if (keep > n) keep = n;
        if (cx_wfmt_round(d, n, keep)) {
            exp++;
            carried = 1;
            n = keep > 0 ? (int)keep : 1;
        } else if (keep <= 0) {
            d[0] = '0'; n = 1; exp = 0;
        } else n = (int)keep;
    }
    if (general) {
        fixed = exp >= -4 && exp < prec;
        if (!alt) {
            while (n > 1 && d[n - 1] == '0') n--;
            prec = n;
        }
        /* Linux snprintf drops the carried zeros when rounding changes
         * alternate %g from fixed to exponent notation. Keep the point. */
        else if (carried && exp == prec) prec = 1;
        prec -= fixed ? exp + 1 : 1;
        if (prec < 0) prec = 0;
    }
    form[0] = n;
    form[1] = exp;
    form[4] = fixed;
    form[5] = sp >= 'A' && sp <= 'Z';
    form[6] = prec > 0 || alt;
    return cx_wfmt_field(dst, cap, d, form, style, prec);
}

long __tape_wide_fmt(char *dst, unsigned long cap, const unsigned long *bits,
                     long style, long prec, int mode) {
    int sp = (int)(style & 255L);
    if (!mode && (sp == 'a' || sp == 'A')) {
        int ef = (int)(bits[1] & 32767UL);
        if (ef != 32767) {
            long width = (int)(style >> 32);
            int flags = (int)((style >> 8) & 255L);
            if (width < 0) { width = -width; flags |= 1; }
            long pos = cx_fp_write_hex(dst, cap, 0, sp, width, prec, flags, (bits[1] & 32768UL) != 0,
                                       bits[0] >> 60, bits[0] << 4, 15, ef ? ef - 16386 : bits[0] ? -16385 : 0);
            if (cap) dst[(unsigned long)pos < cap ? (unsigned long)pos : cap - 1] = 0;
            return pos;
        }
        sp = sp == 'a' ? 'e' : 'E';
        style = (style & ~255L) | sp;
    }
    if ((mode != 0 && mode != 1) || prec > 2147483647L ||
        (sp != 'e' && sp != 'E' && sp != 'f' && sp != 'F' && sp != 'g' && sp != 'G')) {
        if (cap) dst[0] = 0;
        return -1;
    }
    unsigned long lo = bits[0];
    unsigned long word = bits[1];
    unsigned long hi = 0;
    int ef = (int)((mode ? word >> 48 : word) & 32767UL);
    int e = (ef ? ef : 1) - (mode ? 16495 : 16446);
    int special = 0;
    int neg = (int)((mode ? word >> 63 : word >> 15) & 1UL);
    if (mode) {
        hi = word & 281474976710655UL;
        if (ef == 32767) special = (hi || lo) ? 2 : 1;
        else if (ef) hi |= 281474976710656UL;
    } else if (ef) {
        if ((lo >> 63) == 0) special = 2;
        else if (ef == 32767) special = (lo & 9223372036854775807UL) ? 2 : 1;
    }
    long form[7];
    char d[11600];
    int n = 0;
    int exp = 0;
    if (!special && (lo || hi)) {
        while (e < 0 && (lo & 1UL) == 0) {
            lo = (lo >> 1) | (hi << 63);
            hi >>= 1;
            e++;
        }
        n = cx_wfmt_digits(lo, hi, e, d);
        exp = n - 1 + (e < 0 ? e : 0);
    }
    form[0] = n;
    form[1] = exp;
    form[2] = neg;
    form[3] = special;
    return cx_wfmt_render(dst, cap, d, form, style, prec);
}
