/* Linux x86-64 extended-precision Taylor kernels on [-pi/4, pi/4].
 * Not a promise of correctly rounded libm results in all rounding modes. */

static double cx_trig_eval(double x, int cosine) {
    long bits;
    memcpy(&bits, &x, 8);
    int negative = bits < 0;
    int exp = (int)((bits >> 52) & 2047);
    if (exp == 2047) {
        bits |= 0x8000000000000L;
        memcpy(&x, &bits, 8);
        return x;
    }
    if (exp < 996) {
        if (cosine) return 1.0;
        return x;
    }
    double ax = x;
    if (negative) ax = -ax;
    int quadrant = 0;
    long double r = (long double)ax;
    if (ax > 0.7853981633974483) {
        long words[4];
        quadrant = cx_trig_reduce(bits, exp, words);
        int skip = (int)words[0];
        long double scale = 1.0L;
        for (int i = 0; i < skip; i++) scale = scale * 0.5L;
        long a = words[1], b = words[2];
        r = ((long double)a + (long double)b * 9.31322574615478515625e-10L)
            * 9.31322574615478515625e-10L * scale * 1.57079632679489661923132169163975144L;
        if (words[3]) r = -r;
    }
    int phase = (quadrant + cosine) & 3;
    long double z = r * r;
    long double value = 1.0L;
    long double term = 1.0L;
    int start = 2;
    if (phase % 2 == 0) { value = r; term = r; start = 3; }
    /* Through degree 20 (cos) or 21 (sin); omitted term < 1e-22. */
    for (int k = start; k <= 21; k += 2) {
        long den = k * (k - 1);
        term = -term * z / (long double)den;
        value = value + term;
    }
    if ((phase >= 2) != (negative && !cosine)) value = -value;
    return (double)value;
}
