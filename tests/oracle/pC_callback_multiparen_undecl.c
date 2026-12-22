/* Regression test: undeclared standard type names inside 2/3-level parentheses
 * must be treated as parameter names (not function types) on x86_64 and ARM64. */
int printf(const char *, ...);

static int f_df(double a, float b) { return (int)(a * 10.0 + b * 2.0f); }
static int f_ff(float a, float b) { return (int)(a * 10.0f + b * 2.0f); }
static int c_dsz(int (*h)(double ((size_t)), float), double a, float b) { return h(a, b); }
static int c_ffile(int (*h)(float (((FILE))), float), float a, float b) { return h(a, b); }
static int c_fip(int (*h)(float ((intptr_t)), float), float a, float b) { return h(a, b); }
static int c_di8(int (*h)(double (((int8_t))), float), double a, float b) { return h(a, b); }

int main(void) {
    printf("%d %d %d %d\n",
        c_dsz(f_df, 1.5, 2.5f),
        c_ffile(f_ff, 1.5f, 2.5f),
        c_fip(f_ff, 1.5f, 2.5f),
        c_di8(f_df, 1.5, 2.5f));
    return 0;
}
