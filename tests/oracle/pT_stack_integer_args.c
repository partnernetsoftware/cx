static long sum13(long a, long b, long c, long d, long e, long f, long g, long h,
                  int i, long j, int k, long l, const long *m) {
    return a + 2*b + 3*c + 4*d + 5*e + 6*f + 7*g + 8*h +
           9*i + 10*j + 11*k + 12*l + 13*(*m);
}

static long sum20(long a, long b, long c, long d, long e, long f, long g, long h,
                  long i, long j, long k, long l, long m, long n, long o, long p,
                  long q, long r, long s, const long *t) {
    return a + 2*b + 3*c + 4*d + 5*e + 6*f + 7*g + 8*h + 9*i + 10*j +
           11*k + 12*l + 13*m + 14*n + 15*o + 16*p + 17*q + 18*r + 19*s + 20*(*t);
}

int main(void) {
    long last = 20;
    long (*call)(long, long, long, long, long, long, long, long,
                 int, long, int, long, const long *) = sum13;
    long direct = sum13(1, 2, 3, 4, 5, 6, 7, 8, -9, 10, 11, 12, &last);
    long indirect = call(1, 2, 3, 4, 5, 6, 7, 8, -9, 10, 11, 12, &last);
    long nested = sum20(1, 2, 3, 4, 5, 6, 7, 8,
                        sum13(1, 2, 3, 4, 5, 6, 7, 8, -9, 10, 11, 12, &last),
                        10, 11, 12, 13, 14, 15, 16, 17, 18, 19, &last);
    if (direct != 748 || indirect != direct || nested != 9521 || last != 20) return 1;
    return 0;
}
