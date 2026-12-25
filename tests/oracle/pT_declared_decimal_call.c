/* strtod and atof declared by the program: a call keeps the caller's arguments and locals. */
int printf(const char *, ...);
double strtod(const char *, char **);
double atof(const char *);
double frexp(double, int *);
double ldexp(double, int);

struct point { double x, y; long long tag; };
static double (*parse)(const char *, char **) = strtod;
static double (*const simple[])(const char *) = {atof, atof};

static double sum3(double a, double b, double c) { return a + 10 * b + 100 * c; }

static double apply(double (*f)(const char *, char **), const char *s, int keep) {
    char *end = 0;
    double d = f(s, &end);
    return keep == 5 ? d + (*end == ';') : -1;
}

static double nest(int n) {
    int before[4] = {n, n + 1, n + 2, n + 3};
    double d = strtod("0.5", 0);
    double rest = n ? nest(n - 1) : 0;
    return d + rest + (before[0] + before[3] - 2 * n - 3);
}

static struct point make(const char *s) {
    struct point p = {1, 2, 3};
    char *end;
    p.x = strtod(s, &end);
    p.y = atof(end + 1);
    return p;
}

int main(void) {
    int x = 7;
    long long table[6] = {11, 12, 13, 14, 15, 16};
    char text[] = "local text";
    float f = 0.75f;
    struct point p = {0.5, 0.25, 99};
    char *end = text;
    double one = strtod("1.5e3;", &end);
    printf("%g %c %d %s %g %g %g %lld\n", one, *end, x, text, (double)f, p.x, p.y, p.tag);
    for (int i = 0; i < 6; i++) printf("%lld ", table[i]);
    printf("\n");

    printf("%g\n", strtod("1", 0));
    printf("%g %g\n", strtod("1", 0), atof("2"));
    printf("%d %g %g %g\n", 7, strtod("1", 0), strtod("2", 0), strtod("3", 0));
    printf("%g %g %g %g\n", atof("1"), atof("2"), atof("3"), atof("4"));
    printf("%g %s %g %d %g %g %g\n", atof("1"), text, strtod("2", 0), x, (double)f, atof("4"), strtod("5", 0));
    printf("%g %g %g %g %g %g\n", strtod("1", 0), strtod("2", 0), strtod("3", 0), strtod("4", 0), strtod("5", 0),
           strtod("6", 0));

    printf("%g\n", sum3(strtod("1", 0), sum3(atof("2"), strtod("3", 0), 4), atof("5")));
    printf("%g\n", 1000 * atof("1") + (100 * atof("2") + (10 * strtod("3", 0) + strtod("4", 0))));
    double list[4] = {atof("1"), strtod("2", 0), atof("3"), strtod("4", 0)};
    printf("%g %g %g %g\n", list[0], list[1], list[2], list[3]);

    double (*volatile local)(const char *, char **) = strtod;
    printf("%d %g %g %g %g\n", x, local("1", 0), parse("2", 0), simple[1]("3"), local("4", 0));
    printf("%g %g %g\n", apply(strtod, "6;", 5), apply(parse, "7,", 5), apply(local, "8;", 5));
    printf("%g\n", nest(200));

    struct point q = make("2.5:3.5"), r = make("4:5");
    printf("%g %g %lld %g %g %lld\n", q.x, q.y, q.tag, r.x, r.y, r.tag);

    int ea, eb, ec;
    double m = frexp(24.0, &ea) + frexp(3.0, &eb) + frexp(0.125, &ec);
    printf("%g %d %d %d %g %g %g %d\n", m, ea, eb, ec, ldexp(1.5, 4), ldexp(1.5, 5), ldexp(1.5, 6), x);
    return 0;
}
