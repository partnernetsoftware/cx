/* Linux x86-64 binary64 libm. Evaluate reduced series in binary80;
 * results are not promised correctly rounded in every rounding mode.
 * This runtime does not implement math_errhandling. */
static const long double cxm_ln2_hi = 0.6931471805599452862267639829951804131269L;
static const long double cxm_ln2_lo = 2.31904681384629961549485546387548e-17L;
static const long double cxm_pi4 = 0.78539816339744830961566084581987572L;

static unsigned long cxm_bits(double x) {
    unsigned long u;
    memcpy(&u, &x, 8);
    return u;
}
static double cxm_double(unsigned long u) {
    double x;
    memcpy(&x, &u, 8);
    return x;
}
static double cxm_nan(void) { return cxm_double(0xfff8000000000000UL); }
static double cxm_inf(void) { return cxm_double(0x7ff0000000000000UL); }
static double cxm_fabs(double x) { return cxm_double(cxm_bits(x) & 0x7fffffffffffffffUL); }

static long double cxm_scale(int n) {
    long double p = 2.0L, x = 1.0L;
    if (n < 0) { n = -n; p = 0.5L; }
    while (n) {
        if (n & 1) x = x * p;
        n >>= 1;
        if (n) p = p * p;
    }
    return x;
}

/* Represent x as m * 2^e with 1 <= m < 2, including subnormals. */
static long double cxm_frexp(double x, int *e) {
    unsigned long b = cxm_bits(x);
    int n = (int)(b >> 52) - 1023;
    if (n == -1023) {
        b = cxm_bits(x * 18014398509481984.0);
        n = (int)(b >> 52) - 1077;
    }
    *e = n;
    return (long double)cxm_double((b & 0xfffffffffffffUL) | 0x3ff0000000000000UL);
}
static long double cxm_exp80(double hi, double lo) {
    long double x = (long double)hi + (long double)lo;
    if (x > 1500.0L) return (long double)cxm_inf();
    if (x < -1500.0L) return 0.0L;
    long double q = x * 1.44269504088896340735992468100189214L;
    if (q < 0.0L) q = q - 0.5L;
    else q = q + 0.5L;
    int n = (int)(double)q;
    long double k = (long double)n;
    long double r = ((long double)hi - k * cxm_ln2_hi) + ((long double)lo - k * cxm_ln2_lo);
    long double t = 1.0L, s = 1.0L;
    for (int i = 1; i <= 18; i++) {
        t = t * r / (long double)i;
        s = s + t;
    }
    return s * cxm_scale(n);
}
static double cxm_exp(double x) {
    if (x != x) return x + x;
    return (double)cxm_exp80(x, 0.0);
}
static long double cxm_log80(double x) {
    int e;
    long double m = cxm_frexp(x, &e);
    if (m > 1.41421356237309504880168872420969808L) { m = m * 0.5L; e++; }
    long double v = (m - 1.0L) / (m + 1.0L);
    long double z = v * v, t = v, s = v;
    for (int i = 3; i <= 27; i += 2) { t = t * z; s = s + t / (long double)i; }
    long double k = (long double)e;
    return k * cxm_ln2_hi + (s * 2.0L + k * cxm_ln2_lo);
}
static double cxm_log(double x) {
    if (x == 0.0) return -cxm_inf();
    if (x < 0.0) return cxm_nan();
    if (x == cxm_inf() || x != x) return x + x;
    return (double)cxm_log80(x);
}
static double cxm_log10(double x) {
    if (x == 0.0) return -cxm_inf();
    if (x < 0.0) return cxm_nan();
    if (x == cxm_inf() || x != x) return x + x;
    return (double)(cxm_log80(x) * 0.43429448190325182765112891891660508L);
}
static long double cxm_root80(double m) {
    long double x = (long double)m;
    long double y = (x + 1.0L) * 0.5L;
    for (int i = 0; i < 7; i++) y = (y + x / y) * 0.5L;
    return y;
}
static double cxm_sqrt(double x) {
    if (x < 0.0) return cxm_nan();
    if (x == 0.0 || x == cxm_inf() || x != x) return x;
    int e;
    long double m = cxm_frexp(x, &e);
    if (e & 1) { e--; m = m * 2.0L; }
    return (double)(cxm_root80((double)m) * cxm_scale(e / 2));
}
static long double cxm_atan80(double hi, double lo) {
    long double x = (long double)hi + (long double)lo;
    int inverse = x > 1.0L;
    if (inverse) x = 1.0L / x;
    int shift = x > 0.41421356237309504880168872420969808L;
    if (shift) x = (x - 1.0L) / (x + 1.0L);
    long double z = -x * x, t = x, s = x;
    for (int i = 3; i <= 51; i += 2) { t = t * z; s = s + t / (long double)i; }
    if (shift) s = cxm_pi4 + s;
    if (inverse) s = cxm_pi4 * 2.0L - s;
    return s;
}
static double cxm_atan(double x) {
    if (x != x || x == 0.0) return x;
    long double v = cxm_atan80(cxm_fabs(x), 0.0);
    if (x < 0.0) v = -v;
    return (double)v;
}
static double cxm_inverse(double x, int cos_mode) {
    double a = cxm_fabs(x);
    if (a != a) return x + x;
    if (a > 1.0) return cxm_double(0x7ff8000000000000UL);
    if (!cos_mode && x == 0.0) return x;
    long double v = (long double)a;
    long double t;
    if (a <= 0.5) {
        long double zz = (1.0L - v) * (1.0L + v);
        t = v / cxm_root80((double)zz);
        double hi = (double)t;
        t = cxm_atan80(hi, (double)(t - (long double)hi));
        if (x < 0.0) t = -t;
        if (cos_mode) t = 2.0L * cxm_pi4 - t;
    } else {
        long double zz = (1.0L - v) / (1.0L + v);
        t = 0.0L;
        if (a != 1.0) {
            t = (long double)cxm_sqrt((double)zz);
            t = (t + zz / t) * 0.5L;
            double hi = (double)t;
            t = 2.0L * cxm_atan80(hi, (double)(t - (long double)hi));
        }
        if (cos_mode) { if (x < 0.0) t = 4.0L * cxm_pi4 - t; }
        else { t = 2.0L * cxm_pi4 - t; if (x < 0.0) t = -t; }
    }
    return (double)t;
}
static double cxm_asin(double x) { return cxm_inverse(x, 0); }
static double cxm_acos(double x) { return cxm_inverse(x, 1); }
static double cxm_hyperbolic(double x, int mode) {
    if (x != x) return x + x;
    if (mode != 1 && x == 0.0) return x;
    long double a = (long double)cxm_fabs(x);
    long double v;
    if (a < 0.5L) {
        long double z = a * a, t = a, s = a;
        for (int i = 3; i <= 17; i += 2) { t = t * z / (long double)(i * (i - 1)); s = s + t; }
        if (mode != 0) {
            t = 1.0L;
            long double c = t;
            for (int i = 2; i <= 18; i += 2) { t = t * z / (long double)(i * (i - 1)); c = c + t; }
            if (mode == 1) return (double)c;
            s = s / c;
        }
        v = s;
    } else if (mode == 2 && a >= 20.0L) v = 1.0L;
    else {
        long double b = cxm_exp80((double)a, 0.0);
        long double c = 1.0L / b;
        if (mode == 0) v = (b - c) * 0.5L;
        else if (mode == 1) v = (b + c) * 0.5L;
        else v = (b - c) / (b + c);
    }
    if (mode != 1 && x < 0.0) v = -v;
    return (double)v;
}
static double cxm_sinh(double x) { return cxm_hyperbolic(x, 0); }
static double cxm_cosh(double x) { return cxm_hyperbolic(x, 1); }
static double cxm_tanh(double x) { return cxm_hyperbolic(x, 2); }
/* Dekker residual of a * b = ab for normal operands (exact product check) */
static double cxm_product_tail(double a, double b, double ab) {
    double split = 134217729.0;
    double ta = split * a, tb = split * b;
    double ah = ta - (ta - a), bh = tb - (tb - b);
    double al = a - ah, bl = b - bh;
    return ((ah * bh - ab) + ah * bl + al * bh) + al * bl;
}
/* a^y for an integer |y| <= 64 by repeated squaring when every product is exact: x^|y| is then exact and
   the result, or its one reciprocal, correctly rounded (pow of exact powers, 2:cc). */
static int cxm_pow_exact(double a, double y, double *out) {
    if (!(y >= -64.0 && y <= 64.0) || y != (double)(int)y) return 0;
    int n = (int)(y < 0.0 ? -y : y);
    double p = 1.0, b = a;
    while (n) {
        if (n & 1) {
            double q = p * b;
            if (q < 1e-290 || cxm_product_tail(p, b, q) != 0.0) return 0;
            p = q;
        }
        n >>= 1;
        if (n) {
            double s = b * b;
            if (s < 1e-290 || cxm_product_tail(b, b, s) != 0.0) return 0;
            b = s;
        }
    }
    *out = y < 0.0 ? 1.0 / p : p;
    return 1;
}
static double cxm_pow(double x, double y) {
    double a = cxm_fabs(x), b = cxm_fabs(y);
    if (y == 0.0 || x == 1.0) return 1.0;
    if (x != x || y != y) return x + y;
    if (b == cxm_inf()) {
        if (a == 1.0) return 1.0;
        if ((a > 1.0) == (y > 0.0)) return cxm_inf();
        return 0.0;
    }
    int integral = 1, odd = 0;
    if (b < 9007199254740992.0) {
        long k = (long)y;
        integral = (double)k == y;
        odd = integral && (k & 1L);
    }
    int neg = (cxm_bits(x) >> 63) != 0;
    if (a == 0.0 || a == cxm_inf()) {
        double r = 0.0;
        if ((a == 0.0) == (y < 0.0)) r = cxm_inf();
        if (neg && odd) r = -r;
        return r;
    }
    if (neg && !integral) return cxm_nan();
    double exact;
    if (cxm_pow_exact(a, y, &exact)) return neg && odd ? -exact : exact;
    long double z = cxm_log80(a) * (long double)y;
    double hi = (double)z;
    double r;
    if (z > 1500.0L) r = cxm_inf();
    else if (z < -1500.0L) r = 0.0;
    else r = (double)cxm_exp80(hi, (double)(z - (long double)hi));
    if (neg && odd) r = -r;
    return r;
}
static double cxm_rounding(double x, int mode) {
    unsigned long bits = cxm_bits(x);
    unsigned long abs = bits & 0x7fffffffffffffffUL;
    int e = (int)(abs >> 52) - 1023;
    if (!abs || e >= 52) return x;
    unsigned long sign = bits & 0x8000000000000000UL;
    int increase = (mode > 0 && !sign) || (mode < 0 && sign);
    if (e < 0) {
        if (increase || (!mode && e == -1)) sign |= 0x3ff0000000000000UL;
        return cxm_double(sign);
    }
    unsigned long step = 1UL << (52 - e);
    unsigned long tail = bits & (step - 1);
    if (tail && (increase || (!mode && tail >= step / 2))) bits += step;
    return cxm_double(bits & ~(step - 1));
}
static double cxm_round(double x) { return cxm_rounding(x, 0); }
static double cxm_ceil(double x) { return cxm_rounding(x, 1); }
static double cxm_floor(double x) { return cxm_rounding(x, -1); }
static double cxm_tan(double x) {
    return cx_trig_eval(x, 0) / cx_trig_eval(x, 1);
}
