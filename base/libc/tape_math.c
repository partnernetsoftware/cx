/* Binary64 exp, log, pow, hyperbolic and inverse trigonometric functions of Tape, on the pairs of
 * tape_math_pair.c. The error before the last rounding is below 2^-62 of the result; that is no promise of
 * correct rounding, of errno or of the fenv flags. The other back ends have kernels of their own. */
static unsigned long cx_arm_math_bits(double x) {
    unsigned long bits;
    memcpy(&bits, &x, 8);
    return bits;
}

static double cx_arm_math_value(unsigned long bits) {
    double x;
    memcpy(&x, &bits, 8);
    return x;
}

static double cx_arm_math_pow2(int n) {
    return cx_arm_math_value((unsigned long)(n + 1023) << 52);
}

/* Made on the target: the sign of a new NaN is that of its processor. */
static double cx_arm_math_invalid(void) {
    double zero = 0.0;
    return zero / zero;
}

/* exp(x + low) = (result + *tail) * 2^*k for |x| < 1100 and |low| < 2^-40 */
static double cx_arm_exp_pair(double x, double low, double *tail, int *k) {
    double q = x * 1.4426950408889634;
    int n = (int)(q + (q < 0.0 ? -0.5 : 0.5));
    double d = n, a = d * 5.497923018708371e-14, l;
    /* the high part of ln 2 has 42 bits, so this difference is exact */
    double r = cx_arm_sum(x - d * 0.6931471805598903, -a, &l);
    r = cx_arm_add(r, l, low - cx_arm_tail(d, 5.497923018708371e-14, a), 0.0, &l);
    double p = 2.8114572543455206e-15 * r + 4.779477332387385e-14;
    p = p * r + 7.647163731819816e-13;
    p = p * r + 1.1470745597729725e-11;
    p = p * r + 1.6059043836821613e-10;
    p = p * r + 2.08767569878681e-09;
    p = p * r + 2.505210838544172e-08;
    p = p * r + 2.755731922398589e-07;
    p = p * r + 2.7557319223985893e-06;
    p = p * r + 2.48015873015873e-05;
    p = p * r + 0.0001984126984126984;
    p = p * r + 0.001388888888888889;
    p = p * r + 0.008333333333333333;
    double sl, s = cx_arm_add(0.041666666666666664, 2.3129646346357427e-18, r * p, 0.0, &sl);
    s = cx_arm_mul(r, l, s, sl, &sl);
    s = cx_arm_add(0.16666666666666666, 9.25185853854297e-18, s, sl, &sl);
    s = cx_arm_mul(r, l, s, sl, &sl);
    s = cx_arm_add(0.5, 0.0, s, sl, &sl);
    s = cx_arm_mul(r, l, s, sl, &sl);
    s = cx_arm_add(1.0, 0.0, s, sl, &sl);
    s = cx_arm_mul(r, l, s, sl, &sl);
    *k = n;
    return cx_arm_add(1.0, 0.0, s, sl, tail);
}

/* (x + low) * 2^k with one rounding, 1/2 < x < 4 */
static double cx_arm_exp_scale(double x, double low, int k) {
    if (k > 1023) return (x + low) * 2.0 * cx_arm_math_pow2(1023) * (k > 1024 ? 2.0 : 1.0);
    if (k < -1022 || (k == -1022 && x < 1.0)) {
        /* Round at the last bit of a subnormal: it is the last bit of unit. */
        double e, unit = cx_arm_math_pow2(-1022 - k), s = cx_arm_sum(unit, x, &e);
        s = s + (e + low);
        return (s - unit) * cx_arm_math_pow2(k + 1000) * cx_arm_math_pow2(-1000);
    }
    return (x + low) * cx_arm_math_pow2(k);
}

static double cx_arm_exp_sum(double x, double low) {
    if (x >= 711.0) return cx_arm_math_value(0x7ff0000000000000UL);
    if (x <= -746.0) return 0.0;
    int k;
    double l, h = cx_arm_exp_pair(x, low, &l, &k);
    return cx_arm_exp_scale(h, l, k);
}

static double __cx_arm_exp(double x) {
    if (x != x) return x + x;
    return cx_arm_exp_sum(x, 0.0);
}

/* sinh a for a < 1/2 from its series: the difference of two exponentials would cancel. */
static double cx_arm_sinh_small(double a, double *low) {
    double zl, z = cx_arm_mul(a, 0.0, a, 0.0, &zl);
    double p = 8.22063524662433e-18 * z + 2.8114572543455206e-15;
    p = p * z + 7.647163731819816e-13;
    p = p * z + 1.6059043836821613e-10;
    p = p * z + 2.505210838544172e-08;
    p = p * z + 2.7557319223985893e-06;
    p = p * z + 0.0001984126984126984;
    double l, h = cx_arm_add(0.008333333333333333, 1.1564823173178714e-19, z * p, 0.0, &l);
    h = cx_arm_mul(z, zl, h, l, &l);
    h = cx_arm_add(0.16666666666666666, 9.25185853854297e-18, h, l, &l);
    h = cx_arm_mul(z, zl, h, l, &l);
    h = cx_arm_mul(a, 0.0, h, l, &l);
    return cx_arm_add(a, 0.0, h, l, low);
}

/* sinh (mode 0), cosh (1), tanh (2) */
static double cx_arm_hyperbolic(double x, int mode) {
    if (x != x) return x + x;
    double a = cx_arm_math_value(cx_arm_math_bits(x) & 0x7fffffffffffffffUL), v, s = 0.0, sl = 0.0;
    if (a < 3.7252902984619140625e-9) { /* 2^-28: the next term is below half a bit */
        if (mode == 1) return 1.0;
        return x;
    }
    if (a < 0.5) s = cx_arm_sinh_small(a, &sl);
    if (a >= 711.0) v = mode == 2 ? 1.0 : cx_arm_math_value(0x7ff0000000000000UL);
    else if (a < 0.5 && !mode) v = s;
    else {
        /* 2 cosh a = e + 1/e and 2 sinh a = e - 1/e, all over 2^k */
        int k;
        double el, e = cx_arm_exp_pair(a, 0.0, &el, &k);
        double cl, il = 0.0, i = 0.0;
        if (a < 40.0) i = cx_arm_div(cx_arm_math_pow2(-2 * k), 0.0, e, el, &il);
        double c = cx_arm_add(e, el, i, il, &cl);
        if (a < 0.5) {
            double scale = cx_arm_math_pow2(1 - k);
            s *= scale;
            sl *= scale;
        } else s = cx_arm_add(e, el, -i, -il, &sl);
        if (mode == 2) v = cx_arm_div(s, sl, c, cl, &sl);
        else if (mode) v = cx_arm_exp_scale(c, cl, k - 1);
        else v = cx_arm_exp_scale(s, sl, k - 1);
    }
    if (mode != 1 && x < 0.0) v = -v;
    return v;
}

static double __cx_arm_sinh(double x) { return cx_arm_hyperbolic(x, 0); }
static double __cx_arm_cosh(double x) { return cx_arm_hyperbolic(x, 1); }
static double __cx_arm_tanh(double x) { return cx_arm_hyperbolic(x, 2); }

/* log x for finite x > 0; the error is below 2^-74, which pow multiplies by up to 2^10 */
static double cx_arm_log_pair(double x, double *low) {
    unsigned long u = cx_arm_math_bits(x);
    int k = 0;
    if (u < 0x10000000000000UL) {
        u = cx_arm_math_bits(x * 18014398509481984.0);
        k = -54;
    }
    k += (int)(u >> 52) - 1023;
    u = (u & 0xfffffffffffffUL) | 0x3ff0000000000000UL;
    if (u > 0x3ff6a09e667f3bcdUL) { u -= 0x10000000000000UL; k++; }
    /* log m = 2 atanh s, s = (m - 1) / (m + 1), |s| < 0.1716 */
    double f = cx_arm_math_value(u) - 1.0, dl, d = cx_arm_sum(2.0, f, &dl);
    double sl, s = cx_arm_div(f, 0.0, d, dl, &sl);
    double zl, z = cx_arm_mul(s, sl, s, sl, &zl);
    double p = 0.03225806451612903 * z + 0.034482758620689655;
    p = p * z + 0.037037037037037035;
    p = p * z + 0.04;
    p = p * z + 0.043478260869565216;
    p = p * z + 0.047619047619047616;
    p = p * z + 0.05263157894736842;
    p = p * z + 0.058823529411764705;
    p = p * z + 0.06666666666666667;
    p = p * z + 0.07692307692307693;
    p = p * z + 0.09090909090909091;
    p = p * z + 0.1111111111111111;
    double l, h = cx_arm_add(0.14285714285714285, 7.93016446160826e-18, z * p, 0.0, &l);
    h = cx_arm_mul(z, zl, h, l, &l);
    h = cx_arm_add(0.2, -1.1102230246251566e-17, h, l, &l);
    h = cx_arm_mul(z, zl, h, l, &l);
    h = cx_arm_add(0.3333333333333333, 1.850371707708594e-17, h, l, &l);
    h = cx_arm_mul(z, zl, h, l, &l);
    h = cx_arm_mul(s, sl, h, l, &l);
    h = cx_arm_add(s, sl, h, l, &l);
    double e, n = k;
    h = cx_arm_sum(n * 0.6931471805598903, 2.0 * h, &e);
    return cx_arm_add(h, e, 2.0 * l + n * 5.497923018708371e-14, 0.0, low);
}

/* The logarithm to base e, or to base 10 */
static double cx_arm_log_base(double x, int ten) {
    unsigned long u = cx_arm_math_bits(x), a = u & 0x7fffffffffffffffUL;
    if (a > 0x7ff0000000000000UL) return x + x;
    if (!a) return cx_arm_math_value(0xfff0000000000000UL);
    if (u >> 63) return cx_arm_math_invalid();
    if (a == 0x7ff0000000000000UL) return x;
    double l, h = cx_arm_log_pair(x, &l);
    if (ten) h = cx_arm_mul(h, l, 0.4342944819032518, 1.098319650216765e-17, &l);
    return h;
}

static double __cx_arm_log(double x) { return cx_arm_log_base(x, 0); }
static double __cx_arm_log10(double x) { return cx_arm_log_base(x, 1); }

/* atan(j / 8) */
static const double cx_arm_atan_table[18] = {
    0.0, 0.0,
    0.12435499454676144, -3.1253241424539383e-18,
    0.24497866312686414, 1.0698755618734451e-17,
    0.35877067027057225, -2.4623815582638635e-17,
    0.4636476090008061, 2.2698777452961687e-17,
    0.5585993153435624, -5.4556305485916264e-18,
    0.6435011087932844, 1.5834785051444286e-17,
    0.7188299996216245, -2.1478388444456983e-17,
    0.7853981633974483, 3.061616997868383e-17
};

/* The angle of the point (x + xl, y + yl) for x, y >= 0, not both 0, between 2^-70 and 2 */
static double cx_arm_angle(double y, double yl, double x, double xl, double *low) {
    int swap = y > x;
    double t, l, h;
    if (swap) { t = y; y = x; x = t; t = yl; yl = xl; xl = t; }
    int j = (int)(y / x * 8.0 + 0.5);
    double r, rl;
    if (j) {
        /* atan(y/x) = atan c + atan((y - c x) / (x + c y)) */
        double c = j * 0.125, nl, dl;
        t = cx_arm_mul(x, xl, c, 0.0, &l);
        double n = cx_arm_add(y, yl, -t, -l, &nl);
        t = cx_arm_mul(y, yl, c, 0.0, &l);
        double d = cx_arm_add(x, xl, t, l, &dl);
        r = cx_arm_div(n, nl, d, dl, &rl);
    } else r = cx_arm_div(y, yl, x, xl, &rl);
    double zl, z = cx_arm_mul(r, rl, r, rl, &zl);
    double p = 0.06666666666666667 - 0.058823529411764705 * z;
    p = 0.07692307692307693 - p * z;
    p = 0.09090909090909091 - p * z;
    p = 0.1111111111111111 - p * z;
    p = 0.14285714285714285 - p * z;
    p = 0.2 - p * z;
    h = cx_arm_add(0.3333333333333333, 1.850371707708594e-17, -z * p, 0.0, &l);
    h = cx_arm_mul(z, zl, h, l, &l);
    h = cx_arm_mul(r, rl, h, l, &l);
    h = cx_arm_add(r, rl, -h, -l, &l);
    if (j) h = cx_arm_add(cx_arm_atan_table[2 * j], cx_arm_atan_table[2 * j + 1], h, l, &l);
    if (swap) h = cx_arm_add(1.5707963267948966, 6.123233995736766e-17, -h, -l, &l);
    *low = l;
    return h;
}

static double __cx_arm_atan2(double y, double x) {
    unsigned long ub = cx_arm_math_bits(y), vb = cx_arm_math_bits(x), inf = 0x7ff0000000000000UL;
    unsigned long ay = ub & 0x7fffffffffffffffUL, ax = vb & 0x7fffffffffffffffUL;
    int neg_y = (int)(ub >> 63), neg_x = (int)(vb >> 63);
    double z;
    if (ay > inf || ax > inf) return x + y;
    if (!ay || ax == inf) {
        if (ay == inf) z = neg_x ? 2.35619449019234492885 : 0.78539816339744830962;
        else z = neg_x ? 3.14159265358979311600 : 0.0;
    } else if (!ax || ay == inf) z = 1.57079632679489661923;
    else {
        double a = cx_arm_math_value(ay), b = cx_arm_math_value(ax), l = 0.0;
        int e = 0;
        if (ay < 0x10000000000000UL) { ay = cx_arm_math_bits(a * 18014398509481984.0); e = -54; }
        if (ax < 0x10000000000000UL) { ax = cx_arm_math_bits(b * 18014398509481984.0); e += 54; }
        e += (int)(ay >> 52) - (int)(ax >> 52);
        if (e < -60 && !neg_x) z = a / b; /* the next term is 2^-120 of this one */
        else {
            /* Only the quotient counts: bring both next to 1, the smaller by at most 2^-64. */
            if (e > 64) e = 64;
            if (e < -64) e = -64;
            a = cx_arm_math_value((ay & 0xfffffffffffffUL) | 0x3ff0000000000000UL);
            b = cx_arm_math_value((ax & 0xfffffffffffffUL) | 0x3ff0000000000000UL);
            if (e > 0) b *= cx_arm_math_pow2(-e);
            else a *= cx_arm_math_pow2(e);
            z = cx_arm_angle(a, 0.0, b, 0.0, &l);
            if (neg_x) z = cx_arm_add(3.141592653589793, 1.2246467991473532e-16, -z, -l, &l);
        }
    }
    if (neg_y) z = -z;
    return z;
}

static double __cx_arm_atan(double x) { return __cx_arm_atan2(x, 1.0); }

/* asin x is the angle of (sqrt(1 - x^2), x), acos x that of (x, sqrt(1 - x^2)). */
static double cx_arm_arc(double x, int cosine) {
    double a = cx_arm_math_value(cx_arm_math_bits(x) & 0x7fffffffffffffffUL), l, h;
    if (x != x) return x + x;
    if (a < 7.450580596923828125e-9 && !cosine) return x; /* 2^-27 */
    double ml, m = cx_arm_sum(1.0, -a, &ml);
    double pl, p = cx_arm_sum(1.0, a, &pl);
    double wl, w = cx_arm_mul(m, ml, p, pl, &wl);
    double sl = 0.0, s = 0.0;
    if (w > 0.0) {
        /* four Newton steps from a 5-bit estimate, then one on the pair */
        s = cx_arm_math_value((cx_arm_math_bits(w) >> 1) + 0x1ff8000000000000UL);
        for (int i = 0; i < 4; i++) s = 0.5 * (s + w / s);
        p = s * s;
        s = cx_arm_add(s, 0.0, ((w - p) - cx_arm_tail(s, s, p) + wl) / (2.0 * s), 0.0, &sl);
    }
    if (!cosine) {
        h = cx_arm_angle(a, 0.0, s, sl, &l);
        return x < 0.0 ? -h : h;
    }
    h = cx_arm_angle(s, sl, a, 0.0, &l);
    if (x < 0.0) h = cx_arm_add(3.141592653589793, 1.2246467991473532e-16, -h, -l, &l);
    return h;
}

static double __cx_arm_asin(double x) {
    if (x > 1.0 || x < -1.0) return cx_arm_math_value(0x7ff8000000000000UL);
    return cx_arm_arc(x, 0);
}
static double __cx_arm_acos(double x) {
    if (x > 1.0 || x < -1.0) return cx_arm_math_value(0x7ff8000000000000UL);
    return cx_arm_arc(x, 1);
}

/* x^y for an integer |y| <= 64 by repeated squaring when every factor is exact (zero residual,
 * no underflow): the one rounding is that of the last product, or of the reciprocal. pow of exact
 * powers (2^53, 10^15, 3^20) and of ties must not depend on the log/exp pair (2:cc). */
static int cx_arm_pow_exact(double a, double y, double *out) {
    if (!(y >= -64.0 && y <= 64.0) || y != (double)(int)y) return 0;
    int n = (int)(y < 0.0 ? -y : y);
    double p = 1.0, b = a;
    while (n) {
        if (n & 1) {
            double q = p * b;
            if (q < 1e-290 || ((n > 1 || y < 0.0) && cx_arm_tail(p, b, q) != 0.0)) return 0;
            p = q;
        }
        n >>= 1;
        if (n) {
            double s = b * b;
            if (s < 1e-290 || cx_arm_tail(b, b, s) != 0.0) return 0;
            b = s;
        }
    }
    *out = y < 0.0 ? 1.0 / p : p;
    return 1;
}

/* 0: non-integer, 1: odd integer, 2: even integer. Absolute finite y. */
static int cx_arm_pow_parity(unsigned long y) {
    int e = (int)(y >> 52) - 1023;
    if (e < 0) return 0;
    if (e > 52) return 2;
    unsigned long unit = 1UL << (52 - e);
    if (y & (unit - 1)) return 0;
    if (e == 0 || (y & unit)) return 1;
    return 2;
}

static double __cx_arm_pow(double x, double y) {
    unsigned long ux = cx_arm_math_bits(x), uy = cx_arm_math_bits(y);
    unsigned long ax = ux & 0x7fffffffffffffffUL, ay = uy & 0x7fffffffffffffffUL;
    unsigned long inf = 0x7ff0000000000000UL, one = 0x3ff0000000000000UL;
    int neg = (int)(ux >> 63), inv = (int)(uy >> 63);
    if (!ay || ux == one) return 1.0;
    if (ax > inf || ay > inf) return x + y;
    if (ay == inf || (ay >= 0x43f0000000000000UL && ax && ax < inf)) {
        if (ax == one) return 1.0;
        if ((ax > one) != inv) return cx_arm_math_value(inf);
        return 0.0;
    }
    int parity = neg ? cx_arm_pow_parity(ay) : 0;
    unsigned long sign = 0;
    if (parity == 1) sign = 0x8000000000000000UL;
    if (!ax || ax == inf) {
        if ((ax == inf) != inv) return cx_arm_math_value(sign | inf);
        return cx_arm_math_value(sign);
    }
    if (neg && !parity) return cx_arm_math_invalid();
    if (ax == one) return cx_arm_math_value(sign | one);
    if (y == 1.0) return x;
    if (y == -1.0) return 1.0 / x;
    if (y == 2.0) return x * x;
    double exact;
    if (cx_arm_pow_exact(cx_arm_math_value(ax), y, &exact)) return sign ? -exact : exact;
    double lo, hi = cx_arm_log_pair(cx_arm_math_value(ax), &lo);
    double prod = y * hi, value;
    if (prod >= 711.0) value = cx_arm_math_value(inf);
    else if (prod <= -746.0) value = 0.0;
    else value = cx_arm_exp_sum(prod, cx_arm_tail(y, hi, prod) + y * lo);
    if (sign) value = -value;
    return value;
}

static double __cx_arm_fmod(double x, double y) {
    unsigned long xb = cx_arm_math_bits(x), yb = cx_arm_math_bits(y);
    unsigned long sign = xb & 0x8000000000000000UL;
    xb &= 0x7fffffffffffffffUL;
    yb &= 0x7fffffffffffffffUL;
    if (xb > 0x7ff0000000000000UL || yb > 0x7ff0000000000000UL) return x + y;
    if (xb == 0x7ff0000000000000UL || !yb) return cx_arm_math_invalid();
    if (xb <= yb) {
        if (xb == yb) return cx_arm_math_value(sign);
        return x;
    }
    int ex = (int)(xb >> 52), ey = (int)(yb >> 52);
    unsigned long mx = xb & 0xfffffffffffffUL, my = yb & 0xfffffffffffffUL;
    if (ex) mx |= 0x10000000000000UL;
    else {
        ex = 1;
        while (mx < 0x10000000000000UL) { mx <<= 1; ex--; }
    }
    if (ey) my |= 0x10000000000000UL;
    else {
        ey = 1;
        while (my < 0x10000000000000UL) { my <<= 1; ey--; }
    }
    while (ex > ey) {
        if (mx >= my) mx -= my;
        if (!mx) return cx_arm_math_value(sign);
        mx <<= 1;
        ex--;
    }
    if (mx >= my) mx -= my;
    if (!mx) return cx_arm_math_value(sign);
    while (ex > 1 && mx < 0x10000000000000UL) { mx <<= 1; ex--; }
    if (ex < 1) mx >>= 1 - ex;
    else if (mx >= 0x10000000000000UL) mx = (mx & 0xfffffffffffffUL) | ((unsigned long)ex << 52);
    return cx_arm_math_value(sign | mx);
}

static double __cx_arm_ldexp(double x, int n) {
    unsigned long u = cx_arm_math_bits(x);
    int e = (int)((u >> 52) & 2047);
    if (e == 2047 || !(u & 0x7fffffffffffffffUL)) return x + x;
    if (n > 2200) n = 2200;
    if (n < -2200) n = -2200;
    if (!e) {
        u = cx_arm_math_bits(x * 18014398509481984.0);
        e = (int)((u >> 52) & 2047) - 54;
    }
    e += n;
    unsigned long sign = u & 0x8000000000000000UL;
    if (e >= 2047) return cx_arm_math_value(sign | 0x7ff0000000000000UL);
    if (e < -52) return cx_arm_math_value(sign);
    u &= 0x800fffffffffffffUL;
    if (e > 0) return cx_arm_math_value(u | ((unsigned long)e << 52));
    return cx_arm_math_value(u | ((unsigned long)(e + 54) << 52)) * cx_arm_math_pow2(-54);
}

static double __cx_arm_frexp(double x, int *exponent) {
    unsigned long u = cx_arm_math_bits(x);
    int e = (int)((u >> 52) & 2047);
    if (e == 2047 || !(u & 0x7fffffffffffffffUL)) {
        *exponent = 0;
        return x + x;
    }
    int adjust = 0;
    if (!e) {
        u = cx_arm_math_bits(x * 18014398509481984.0);
        e = (int)((u >> 52) & 2047);
        adjust = -54;
    }
    *exponent = e - 1022 + adjust;
    return cx_arm_math_value((u & 0x800fffffffffffffUL) | 0x3fe0000000000000UL);
}
