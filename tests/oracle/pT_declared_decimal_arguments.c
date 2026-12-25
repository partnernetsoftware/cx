/* strtod and atof declared by the program: one call keeps the caller's locals, and three calls in one
 * argument list keep each other's results. */
int printf(const char *, ...);
double strtod(const char *, char **);
double atof(const char *);

static int count(void) {
    int k = 5;
    double a = strtod("1", 0);
    return k + (int)a;
}

static double sum(const char *const *s, int n) {
    double total = 0;
    int guard = 0;
    for (int i = 0; i < n && guard < 100; i++, guard++) total += i % 2 ? atof(s[i]) : strtod(s[i], 0);
    return total + 1000 * guard;
}

int main(void) {
    static const char *const list[] = {"1", "2", "3", "4", "5"};
    int x = 7;
    long long v[3] = {1, 2, 3};
    printf("%d %g\n", count(), sum(list, 5));
    printf("%d %g %g %g\n", 7, strtod("1", 0), strtod("2", 0), strtod("3", 0));
    printf("%s %g %g %g %d\n", "text", atof("4"), atof("5"), atof("6"), x);
    double (*volatile p)(const char *, char **) = strtod;
    printf("%d %g %g %g\n", 8, p("1", 0), p("2", 0), p("3", 0));
    printf("%d %lld %lld %lld\n", x, v[0], v[1], v[2]);
    return 0;
}
