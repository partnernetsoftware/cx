/* Binary64 conversion for the x86-64 emitter's word-based format ABI.
 * The input is the IEEE bit pattern, not an integer conversion of the value.
 * Convert the exact significand times 2^e; round once in decimal, ties to even. */
static int cx_fp_digits(unsigned long m, int e, char *d, long *limb) {
    int n = 0;
    unsigned long base = 1000000000UL;
    do { limb[n++] = m % base; m = m / base; } while (m);
    int factor = e < 0 ? 5 : 2;
    int steps = e < 0 ? -e : e;
    for (int k = 0; k < steps; k++) {
        long carry = 0;
        for (int i = 0; i < n; i++) {
            long v = limb[i] * factor + carry;
            carry = v / base;
            limb[i] = v - carry * base;
        }
        if (carry) { limb[n] = carry; n++; }
    }
    int len = 0;
    for (int i = n - 1; i >= 0; i--) {
        long v = limb[i];
        int div = 100000000;
        while (div > 0) {
            int a = (int)(v / div);
            if (len || a || div == 1 || i != n - 1) { d[len] = (char)('0' + a); len++; }
            v -= (long)a * div;
            div /= 10;
        }
    }
    return len;
}

static int cx_f64_round(char *d, int n, long keep) {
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

static long cx_f64_repeat(char *dst, size_t cap, long pos, char ch, long count) {
    long end = pos + count;
    while (pos < end && pos + 1 < (long)cap) { dst[pos] = ch; pos++; }
    return end;
}

static long cx_fp_write_digits(char *dst, size_t cap, long pos, char sp, long width,
                               long prec, int flags, int neg, int special, int nan,
                               char *d, int n, int exp) {
    int upper = sp >= 'A' && sp <= 'Z';
    char sign = neg ? '-' : (flags & 4) ? '+' : (flags & 8) ? ' ' : 0;
    int fixed = sp == 'f' || sp == 'F';
    int general = sp == 'g' || sp == 'G';
    int left = (flags & 1) != 0;
    int zero = (flags & 2) != 0 && !left;
    int alt = (flags & 16) != 0;
    if (!n) { d[0] = '0'; n = 1; }
    if (prec < 0) prec = 6;
    if (general && prec == 0) prec = 1;
    if (!special && (exp || d[0] != '0')) {
        long keep = fixed ? exp + prec + 1 : general ? prec : prec + 1;
        if (keep > n) keep = n;
        if (cx_f64_round(d, n, keep)) {
            exp++;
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
        prec -= fixed ? exp + 1 : 1;
        if (prec < 0) prec = 0;
    }
    int whole = fixed && exp > 0 ? exp + 1 : 1;
    int abs_exp = exp < 0 ? -exp : exp;
    int exp_len = abs_exp >= 1000 ? 4 : abs_exp >= 100 ? 3 : 2;
    int dot = prec > 0 || alt;
    long span = special ? 3 : whole + dot + prec + (fixed ? 0 : 2 + exp_len);
    long pad = width - span - (sign != 0);
    if (pad < 0) pad = 0;
    if (!left && (!zero || special)) pos = cx_f64_repeat(dst, cap, pos, ' ', pad);
    if (sign) pos = cx_f64_repeat(dst, cap, pos, sign, 1);
    if (special) {
        const char *s = nan ? (upper ? "NAN" : "nan") : (upper ? "INF" : "inf");
        for (int i = 0; i < 3; i++) pos = cx_f64_repeat(dst, cap, pos, s[i], 1);
    } else {
        if (zero) pos = cx_f64_repeat(dst, cap, pos, '0', pad);
        int di = fixed && exp < 0 ? exp : 0;
        for (int i = 0; i < whole; i++) {
            char c = di >= 0 && di < n ? d[di] : '0';
            pos = cx_f64_repeat(dst, cap, pos, c, 1); di++;
        }
        if (dot) pos = cx_f64_repeat(dst, cap, pos, '.', 1);
        while (prec > 0 && di < n) {
            char c = di >= 0 ? d[di] : '0';
            pos = cx_f64_repeat(dst, cap, pos, c, 1); di++; prec--;
        }
        pos = cx_f64_repeat(dst, cap, pos, '0', prec);
        if (!fixed) {
            pos = cx_f64_repeat(dst, cap, pos, upper ? 'E' : 'e', 1);
            pos = cx_f64_repeat(dst, cap, pos, exp < 0 ? '-' : '+', 1);
            if (exp_len == 4) pos = cx_f64_repeat(dst, cap, pos, (char)('0' + abs_exp / 1000), 1);
            if (exp_len >= 3) pos = cx_f64_repeat(dst, cap, pos, (char)('0' + (abs_exp / 100) % 10), 1);
            pos = cx_f64_repeat(dst, cap, pos, (char)('0' + (abs_exp / 10) % 10), 1);
            pos = cx_f64_repeat(dst, cap, pos, (char)('0' + abs_exp % 10), 1);
        }
    }
    if (left) pos = cx_f64_repeat(dst, cap, pos, ' ', pad);
    return pos;
}

static long cx_f64_write(char *dst, size_t cap, long pos, long bits, char sp, long width, long prec, int flags) {
    int ef = (int)((bits >> 52) & 2047);
    unsigned long m = bits & 4503599627370495L;
    char d[775];
    long limb[86];
    int n = 0, exp = 0;
    if (ef != 2047 && (m || ef)) {
        int e = ef ? ef - 1075 : -1074;
        if (ef) m += 4503599627370496L;
        while (e < 0 && (m & 1) == 0) { m = m >> 1; e++; }
        n = cx_fp_digits(m, e, d, limb);
        exp = n - 1 + (e < 0 ? e : 0);
    }
    return cx_fp_write_digits(dst, cap, pos, sp, width, prec, flags,
                              bits < 0, ef == 2047, m != 0, d, n, exp);
}

/* x87 extended: 64 explicit significand bits, then sign and 15 exponent bits. */
static long cx_f80_write(char *dst, size_t cap, long pos, const unsigned long *bits,
                         char sp, long width, long prec, int flags) {
    unsigned long m = bits[0];
    unsigned long flags_word = bits[1] & 65535UL;
    int ef = (int)(flags_word & 32767UL);
    int neg = (flags_word & 32768UL) != 0;
    char d[11530];
    long limb[1282]; /* A 64-bit significand times 5^16445 fits in 11529 digits. */
    int n = 0, exp = 0;
    if (ef != 32767 && m) {
        int e = (ef ? ef : 1) - 16446;
        while (e < 0 && (m & 1) == 0) { m = m >> 1; e++; }
        n = cx_fp_digits(m, e, d, limb);
        exp = n - 1 + (e < 0 ? e : 0);
    }
    return cx_fp_write_digits(dst, cap, pos, sp, width, prec, flags, neg,
                              ef == 32767, (m & 0x7fffffffffffffffUL) != 0, d, n, exp);
}
