static double proto_dbl(double x);
static int (*g_fn)(int);
static double (*g_df)(double);
int main(void) {
    g_fn = later_fn;
    if (g_fn(21) != 42) return 1;
    g_df = later_dbl;
    double (*pf)(double) = proto_dbl;
    if (g_df(4.0) != 10.0 || pf(4.0) != 10.0) return 2;
    return 0;
}
static int later_fn(int x) { return x * 2; }
static double later_dbl(double x) { return x * 2.5; }
static double proto_dbl(double x) { return x * 2.5; }
