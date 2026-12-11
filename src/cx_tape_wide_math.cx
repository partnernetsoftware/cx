/* Linux LP64 Tape runtime. A finite nonzero work value is m * 2^(e-126),
 * with bit 126 set. The spare high bit holds an addition carry; the low
 * bits beyond target precision carry guard/round/sticky information. */
/* The caller selects mode 0 (x87) or 1 (AArch64 binary128). */
typedef unsigned long __tape_wm_word;

/* Keep operand classes outside even the intermediate exponent range. */
enum {
    __TAPE_WM_ZERO = -100000,
    __TAPE_WM_INF = 100000,
    __TAPE_WM_NAN = 100001
};

static int __tape_wm_sign(const __tape_wm_word *a, int mode) {
    if (mode == 0) return (int)((a[1] >> 15) & 1);
    return (int)(a[1] >> 63);
}

static void __tape_wm_shl1(__tape_wm_word *m) {
    m[1] = (m[1] << 1) | (m[0] >> 63);
    m[0] <<= 1;
}

/* Right shift, collecting the entire discarded tail in the low bit. */
static void __tape_wm_jam(__tape_wm_word *m, int n) {
    if (n <= 0) return;
    __tape_wm_word lo = m[0];
    __tape_wm_word hi = m[1];
    if (n < 64) {
        m[0] = (lo >> n) | (hi << (64 - n)) | ((lo << (64 - n)) != 0);
        m[1] = hi >> n;
    } else if (n == 64) {
        m[0] = hi | (lo != 0);
        m[1] = 0;
    } else if (n < 128) {
        m[0] = (hi >> (n - 64)) | ((lo != 0) || ((hi << (128 - n)) != 0));
        m[1] = 0;
    } else {
        m[0] = (lo | hi) != 0;
        m[1] = 0;
    }
}

static int __tape_wm_norm(__tape_wm_word *m, int e) {
    if (m[1] & (1UL << 63)) {
        __tape_wm_jam(m, 1);
        return e + 1;
    }
    if (!m[1]) {
        if (!m[0]) return __TAPE_WM_ZERO;
        m[1] = m[0] >> 1;
        m[0] <<= 63;
        e -= 63;
    }
    while (!(m[1] & (1UL << 62))) {
        __tape_wm_shl1(m);
        e--;
    }
    return e;
}

static int __tape_wm_unpack(__tape_wm_word *m, const __tape_wm_word *a, int mode) {
    __tape_wm_word lo = a[0];
    __tape_wm_word hi = a[1];
    int field;
    if (mode == 0) {
        field = (int)(hi & 32767);
        m[1] = lo >> 1;
        m[0] = lo << 63;
        /* Unnormals and pseudo-specials are invalid x87 operands. */
        if (field && !(lo & (1UL << 63))) {
            m[1] = 3UL << 61;
            m[0] = 0;
            return __TAPE_WM_NAN;
        }
        if (field == 32767) {
            if (lo == (1UL << 63)) return __TAPE_WM_INF;
            return __TAPE_WM_NAN;
        }
    } else {
        field = (int)((hi >> 48) & 32767);
        hi &= 0xffffffffffffUL;
        m[1] = (hi << 14) | (lo >> 50);
        m[0] = lo << 14;
        if (field) m[1] |= 1UL << 62;
        if (field == 32767) {
            if (!(hi | lo)) return __TAPE_WM_INF;
            return __TAPE_WM_NAN;
        }
    }
    if (field) return field - 16383;
    return __tape_wm_norm(m, -16382);
}

static int __tape_wm_bit(const __tape_wm_word *m, int n) {
    if (n < 64) return (int)((m[0] >> n) & 1);
    return (int)((m[1] >> (n - 64)) & 1);
}

/* Cut at the target's quantum (including gradual underflow) and round
 * once. Returns the biased exponent field; on overflow returns infinity. */
static int __tape_wm_round(__tape_wm_word *m, int e, int frac, int min) {
    int base = e;
    if (base < min) base = min;
    int drop = 126 - frac + base - e;
    __tape_wm_jam(m, drop - 2);
    int tail = (int)(m[0] & 7);
    m[0] = (m[0] >> 2) | (m[1] << 62);
    m[1] >>= 2;
    if ((tail & 2) && (tail & 5)) {
        m[0]++;
        if (!m[0]) m[1]++;
    }
    if (__tape_wm_bit(m, frac + 1)) {
        m[0] = (m[0] >> 1) | (m[1] << 63);
        m[1] >>= 1;
        base++;
    }
    if (base > 1 - min) return 3 - 2 * min;
    if (!__tape_wm_bit(m, frac)) return 0;
    return base - min + 1;
}

static void __tape_wm_pack(__tape_wm_word *out, __tape_wm_word *m, int e, int neg, int mode) {
    __tape_wm_word lo = 0;
    __tape_wm_word hi = 0;
    int field = 0;
    if (e == __TAPE_WM_NAN) {
        field = 32767;
        m[1] |= 1UL << 61;
        if (mode == 0) lo = (m[1] << 1) | (m[0] >> 63) | (1UL << 63);
        else {
            lo = (m[0] >> 14) | (m[1] << 50);
            hi = (m[1] >> 14) & 0xffffffffffffUL;
        }
    } else if (e == __TAPE_WM_INF) {
        field = 32767;
    } else if (e != __TAPE_WM_ZERO) {
        int frac = 112;
        if (mode == 0) frac = 63;
        field = __tape_wm_round(m, e, frac, -16382);
        if (field != 32767) {
            lo = m[0];
            hi = m[1] & 0xffffffffffffUL;
        }
    }
    if (mode == 0) {
        if (field == 32767) lo |= 1UL << 63;
        hi = (unsigned long)field | ((unsigned long)neg << 15);
    } else {
        hi |= ((unsigned long)field << 48) | ((unsigned long)neg << 63);
    }
    out[0] = lo;
    out[1] = hi;
}

static int __tape_wm_cmpmag(const __tape_wm_word *a, const __tape_wm_word *b) {
    if (a[1] != b[1]) {
        if (a[1] < b[1]) return -1;
        return 1;
    }
    if (a[0] != b[0]) {
        if (a[0] < b[0]) return -1;
        return 1;
    }
    return 0;
}

static void __tape_wm_sub(__tape_wm_word *a, const __tape_wm_word *b) {
    int borrow = a[0] < b[0];
    a[0] -= b[0];
    a[1] = a[1] - b[1] - (unsigned long)borrow;
}

static void __tape_wm_add(__tape_wm_word *a, const __tape_wm_word *b) {
    a[0] += b[0];
    a[1] = a[1] + b[1] + (unsigned long)(a[0] < b[0]);
}

static __tape_wm_word __tape_wm_digit(const __tape_wm_word *a, int i) {
    return (a[i >> 1] >> ((i & 1) * 32)) & 0xffffffffUL;
}

/* Exact schoolbook 256-bit product, followed by one right shift with jam.
 * Each digit product + result digit + carry fits in one 64-bit word. */
static int __tape_wm_mul(__tape_wm_word *a, const __tape_wm_word *b, int e) {
    __tape_wm_word p[8];
    int i;
    int j;
    for (i = 0; i < 8; i++) p[i] = 0;
    for (i = 0; i < 4; i++) {
        __tape_wm_word d = __tape_wm_digit(a, i);
        if (!d) continue;
        __tape_wm_word carry = 0;
        for (j = 0; j < 4; j++) {
            __tape_wm_word v = d * __tape_wm_digit(b, j) + p[i + j] + carry;
            p[i + j] = v & 0xffffffffUL;
            carry = v >> 32;
        }
        p[i + 4] = carry;
    }
    a[0] = (p[3] >> 30) | (p[4] << 2) | (p[5] << 34);
    if ((p[3] & 0x3fffffffUL) | p[2] | p[1] | p[0]) a[0] |= 1;
    a[1] = (p[5] >> 30) | (p[6] << 2) | (p[7] << 34);
    return __tape_wm_norm(a, e);
}

/* Restoring division. Retain through the guard bit for this mode, with
 * every lower quotient bit represented by the nonzero remainder. */
static int __tape_wm_div(__tape_wm_word *a, const __tape_wm_word *b, int e, int mode) {
    __tape_wm_word q[2];
    q[0] = 0;
    q[1] = 0;
    if (__tape_wm_cmpmag(a, b) < 0) {
        __tape_wm_shl1(a);
        e--;
    }
    int stop = 13;
    if (mode == 0) stop = 62;
    int i;
    for (i = 126; i >= stop; i--) {
        if (__tape_wm_cmpmag(a, b) >= 0) {
            __tape_wm_sub(a, b);
            if (i < 64) q[0] |= 1UL << i;
            else q[1] |= 1UL << (i - 64);
        }
        if (!(a[0] | a[1])) break;
        if (i != stop) __tape_wm_shl1(a);
    }
    if (a[0] | a[1]) q[0] |= 1;
    a[0] = q[0];
    a[1] = q[1];
    return e;
}

static void __tape_wm_invalid(__tape_wm_word *out, int mode) {
    __tape_wm_word m[2];
    /* Native default NaNs: x87 indefinite and AArch64 libgcc binary128. */
    if (mode == 0) {
        m[0] = 0;
        m[1] = 1UL << 62;
    } else {
        m[0] = ~0UL;
        m[1] = (1UL << 63) - 1;
    }
    __tape_wm_pack(out, m, __TAPE_WM_NAN, mode == 0, mode);
}

void __tape_wide_binary(unsigned long *out, const unsigned long *a, const unsigned long *b, int op, int mode) {
    __tape_wm_word x[2];
    __tape_wm_word y[2];
    int xe = __tape_wm_unpack(x, a, mode);
    int ye = __tape_wm_unpack(y, b, mode);
    int xs = __tape_wm_sign(a, mode);
    int ys = __tape_wm_sign(b, mode);
    if (xe == __TAPE_WM_NAN) {
        __tape_wm_pack(out, x, xe, xs, mode);
        return;
    }
    if (ye == __TAPE_WM_NAN) {
        __tape_wm_pack(out, y, ye, ys, mode);
        return;
    }
    if (op == 2) {
        if ((xe == __TAPE_WM_INF && ye == __TAPE_WM_ZERO) || (ye == __TAPE_WM_INF && xe == __TAPE_WM_ZERO)) {
            __tape_wm_invalid(out, mode);
            return;
        }
        if (xe == __TAPE_WM_INF || ye == __TAPE_WM_INF) xe = __TAPE_WM_INF;
        else if (xe == __TAPE_WM_ZERO || ye == __TAPE_WM_ZERO) xe = __TAPE_WM_ZERO;
        else xe = __tape_wm_mul(x, y, xe + ye);
        __tape_wm_pack(out, x, xe, xs ^ ys, mode);
        return;
    }
    if (op == 3) {
        if ((xe == __TAPE_WM_INF && ye == __TAPE_WM_INF) || (xe == __TAPE_WM_ZERO && ye == __TAPE_WM_ZERO)) {
            __tape_wm_invalid(out, mode);
            return;
        }
        if (xe == __TAPE_WM_INF || ye == __TAPE_WM_ZERO) xe = __TAPE_WM_INF;
        else if (xe == __TAPE_WM_ZERO || ye == __TAPE_WM_INF) xe = __TAPE_WM_ZERO;
        else xe = __tape_wm_div(x, y, xe - ye, mode);
        __tape_wm_pack(out, x, xe, xs ^ ys, mode);
        return;
    }
    if (op != 0 && op != 1) {
        __tape_wm_invalid(out, mode);
        return;
    }
    if (op == 1) ys ^= 1;
    if (xe == __TAPE_WM_INF && ye == __TAPE_WM_INF && xs != ys) {
        __tape_wm_invalid(out, mode);
        return;
    }
    if (xe == __TAPE_WM_ZERO && ye == __TAPE_WM_ZERO) {
        __tape_wm_pack(out, x, xe, xs & ys, mode);
        return;
    }
    if (xe == __TAPE_WM_ZERO || ye == __TAPE_WM_INF) {
        __tape_wm_pack(out, y, ye, ys, mode);
        return;
    }
    if (ye == __TAPE_WM_ZERO || xe == __TAPE_WM_INF) {
        __tape_wm_pack(out, x, xe, xs, mode);
        return;
    }
    __tape_wm_word *larger = x;
    __tape_wm_word *smaller = y;
    if (xe < ye || (xe == ye && __tape_wm_cmpmag(x, y) < 0)) {
        larger = y;
        smaller = x;
        int t = xe;
        xe = ye;
        ye = t;
        t = xs;
        xs = ys;
        ys = t;
    }
    __tape_wm_jam(smaller, xe - ye);
    if (xs == ys) __tape_wm_add(larger, smaller);
    else __tape_wm_sub(larger, smaller);
    xe = __tape_wm_norm(larger, xe);
    if (xe == __TAPE_WM_ZERO) xs = 0;
    __tape_wm_pack(out, larger, xe, xs, mode);
}

int __tape_wide_cmp(const unsigned long *a, const unsigned long *b, int mode) {
    __tape_wm_word x[2];
    __tape_wm_word y[2];
    int xe = __tape_wm_unpack(x, a, mode);
    int ye = __tape_wm_unpack(y, b, mode);
    if (xe == __TAPE_WM_NAN || ye == __TAPE_WM_NAN) return 2;
    if (xe == __TAPE_WM_ZERO && ye == __TAPE_WM_ZERO) return 0;
    int xs = __tape_wm_sign(a, mode);
    int ys = __tape_wm_sign(b, mode);
    if (xs != ys) {
        if (xs) return -1;
        return 1;
    }
    int order;
    if (xe < ye) order = -1;
    else if (xe > ye) order = 1;
    else order = __tape_wm_cmpmag(x, y);
    if (xs) return -order;
    return order;
}

void __tape_wide_from(unsigned long *out, unsigned long bits, int kind, int mode) {
    __tape_wm_word m[2];
    int e = 63;
    int neg = 0;
    if (kind == 0) {
        int field = (int)((bits >> 52) & 2047);
        neg = (int)(bits >> 63);
        bits &= (1UL << 52) - 1;
        m[0] = 0;
        m[1] = bits << 10;
        if (field == 2047) {
            e = __TAPE_WM_INF;
            if (bits) e = __TAPE_WM_NAN;
        } else if (field) {
            m[1] |= 1UL << 62;
            e = field - 1023;
        } else {
            e = __tape_wm_norm(m, -1022);
        }
    } else if (kind == 1 || kind == 2) {
        if (kind == 1 && (bits & (1UL << 63))) {
            neg = 1;
            bits = 0UL - bits;
        }
        m[1] = bits >> 1;
        m[0] = bits << 63;
        e = __tape_wm_norm(m, e);
    } else {
        __tape_wm_invalid(out, mode);
        return;
    }
    __tape_wm_pack(out, m, e, neg, mode);
}

unsigned long __tape_wide_to(const unsigned long *a, int kind, int mode) {
    __tape_wm_word m[2];
    int e = __tape_wm_unpack(m, a, mode);
    int neg = __tape_wm_sign(a, mode);
    if (kind == 0 || kind == 3) {
        int frac = 52;
        int min = -1022;
        if (kind == 3) {
            frac = 23;
            min = -126;
        }
        int inf = 3 - 2 * min;
        int field = 0;
        unsigned long f = 0;
        if (e == __TAPE_WM_NAN) {
            field = inf;
            f = (m[1] >> (62 - frac)) | (1UL << (frac - 1));
        } else if (e == __TAPE_WM_INF) {
            field = inf;
        } else if (e != __TAPE_WM_ZERO) {
            field = __tape_wm_round(m, e, frac, min);
            if (field != inf) f = m[0];
        }
        f &= (1UL << frac) - 1;
        return ((unsigned long)neg << (frac + (kind == 0 ? 11 : 8))) | ((unsigned long)field << frac) | f;
    }
    /* C leaves out-of-range float-to-integer conversions undefined.
     * Use the integer-indefinite word, except negative unsigned -> zero. */
    if (e < 0) return 0;
    if (kind == 2 && neg) return 0;
    if (e > 63) return 1UL << 63;
    __tape_wm_jam(m, 125 - e);
    unsigned long n = (m[0] >> 1) | (m[1] << 63);
    if (kind == 1 && (n & (1UL << 63))) return 1UL << 63;
    if (neg) return 0UL - n;
    return n;
}
