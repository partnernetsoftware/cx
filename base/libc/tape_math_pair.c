/* A value as the unevaluated sum of two binary64 numbers. Only + - * / on
 * binary64, so every target computes the same bits; none
 * of them may contract a * b + c. tools/gen-libc-embed.cx puts this text in
 * front of the trigonometric and of the other kernels under their prefix.
 * The functions repeat short sequences: a call costs more than the sequence. */
static double cx_pair_sum(double a, double b, double *low) {
    double s = a + b, t = s - a;
    *low = (a - (s - t)) + (b - t);
    return s;
}

/* a * b - ab, exact unless it underflows */
static double cx_pair_tail(double a, double b, double ab) {
    double ta = 134217729.0 * a, tb = 134217729.0 * b;
    double ah = ta - (ta - a), bh = tb - (tb - b);
    double al = a - ah, bl = b - bh;
    return ((ah * bh - ab) + ah * bl + al * bh) + al * bl;
}

/* for |a| >= |b| */
static double cx_pair_add(double a, double al, double b, double bl, double *low) {
    double s = a + b, e = (b - (s - a)) + (al + bl), r = s + e;
    *low = e - (r - s);
    return r;
}

static double cx_pair_mul(double a, double al, double b, double bl, double *low) {
    double p = a * b, ta = 134217729.0 * a, tb = 134217729.0 * b;
    double ah = ta - (ta - a), bh = tb - (tb - b), at = a - ah, bt = b - bh;
    double e = (((ah * bh - p) + ah * bt + at * bh) + at * bt) + (a * bl + al * b), r = p + e;
    *low = e - (r - p);
    return r;
}

static double cx_pair_div(double a, double al, double b, double bl, double *low) {
    double q = a / b, p = q * b;
    double e = (((a - p) - cx_pair_tail(q, b, p)) + al - q * bl) / b, r = q + e;
    *low = e - (r - q);
    return r;
}
