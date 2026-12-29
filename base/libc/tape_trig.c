/* Binary64 sin (mode 0), cos (1) and tan (2) for every target of Tape:
 * integer argument reduction, then Taylor series on [-pi/4, pi/4] whose
 * leading terms are pairs. The error before the last rounding is below 2^-62
 * of the result; that is not a promise of correct rounding. */
static double cx_trig_sine(double r, double rl, double z, double zl, double *low) {
    double p = -1.9572941063391263e-20 * z + 8.22063524662433e-18;
    p = p * z - 2.8114572543455206e-15;
    p = p * z + 7.647163731819816e-13;
    p = p * z - 1.6059043836821613e-10;
    p = p * z + 2.505210838544172e-08;
    p = p * z - 2.7557319223985893e-06;
    p = p * z + 0.0001984126984126984;
    double l, h = cx_trig_add(0.008333333333333333, 1.1564823173178714e-19, -z * p, 0.0, &l);
    h = cx_trig_mul(z, zl, h, l, &l);
    h = cx_trig_add(0.16666666666666666, 9.25185853854297e-18, -h, -l, &l);
    h = cx_trig_mul(z, zl, h, l, &l);
    h = cx_trig_mul(r, rl, h, l, &l);
    return cx_trig_add(r, rl, -h, -l, low);
}

static double cx_trig_cosine(double z, double zl, double *low) {
    double p = -8.896791392450574e-22 * z + 4.110317623312165e-19;
    p = p * z - 1.5619206968586225e-16;
    p = p * z + 4.779477332387385e-14;
    p = p * z - 1.1470745597729725e-11;
    p = p * z + 2.08767569878681e-09;
    p = p * z - 2.755731922398589e-07;
    p = p * z + 2.48015873015873e-05;
    double l, h = cx_trig_add(0.001388888888888889, -5.300543954373577e-20, -z * p, 0.0, &l);
    h = cx_trig_mul(z, zl, h, l, &l);
    h = cx_trig_add(0.041666666666666664, 2.3129646346357427e-18, -h, -l, &l);
    h = cx_trig_mul(z, zl, h, l, &l);
    h = cx_trig_add(0.5, 0.0, -h, -l, &l);
    h = cx_trig_mul(z, zl, h, l, &l);
    return cx_trig_add(1.0, 0.0, -h, -l, low);
}

static double cx_trig_eval(double x, int mode) {
    long bits;
    memcpy(&bits, &x, 8);
    int negative = bits < 0;
    int exp = (int)((bits >> 52) & 2047);
    if (exp == 2047) return x - x; /* quiet a NaN or produce the target's invalid result */
    if (exp < 996) {
        if (mode == 1) return 1.0;
        return x;
    }
    double r = x, rl = 0.0;
    if (negative) r = -r;
    int quadrant = 0;
    if (r > 1e6) {
        long words[5];
        quadrant = cx_trig_reduce(bits, exp, words);
        double scale = 9.31322574615478515625e-10;
        r = cx_trig_sum((double)words[1], (double)words[2] * scale, &rl);
        rl += (double)words[3] * scale * scale;
        r = cx_trig_mul(r, rl, 1.5707963267948966, 6.123233995736766e-17, &rl);
        for (int skip = (int)words[0]; skip > 0; skip--) scale *= 0.5;
        if (words[4]) scale = -scale;
        r *= scale;
        rl *= scale;
    } else if (r > 0.7853981633974483) {
        /* pi/2 in parts of 33, 33, 33 and 53 bits: n < 2^20 times one of the
         * first three is exact, and so is the first difference. */
        quadrant = (int)(r * 0.6366197723675814 + 0.5);
        double n = quadrant, e;
        r = cx_trig_sum(r - n * 1.5707963267341256, n * -6.077100506303966e-11, &rl);
        r = cx_trig_sum(r, n * -2.0222662487111665e-21, &e);
        rl = (rl + e) - n * 8.4784276603689e-32;
        r = cx_trig_sum(r, rl, &rl);
        quadrant &= 3;
    }
    double zl, z = cx_trig_mul(r, rl, r, rl, &zl);
    double s, sl, c, cl;
    if (mode == 2) {
        s = cx_trig_sine(r, rl, z, zl, &sl);
        c = cx_trig_cosine(z, zl, &cl);
        if (quadrant & 1) s = cx_trig_div(-c, -cl, s, sl, &sl);
        else s = cx_trig_div(s, sl, c, cl, &sl);
        if (negative) s = -s;
        return s;
    }
    int phase = (quadrant + mode) & 3;
    if (phase & 1) s = cx_trig_cosine(z, zl, &sl);
    else s = cx_trig_sine(r, rl, z, zl, &sl);
    if ((phase >= 2) != (negative && !mode)) s = -s;
    return s;
}
static double __cx_arm_sin(double x) { return cx_trig_eval(x, 0); }
static double __cx_arm_cos(double x) { return cx_trig_eval(x, 1); }
static double __cx_arm_tan(double x) { return cx_trig_eval(x, 2); }
