/* Pointers to pointers to functions, and to arrays of them, are pointers to objects: they can be added to and subtracted. */
int printf(const char *, ...);
typedef int (*callback)(int);
typedef double (*mix)(double, int, float);
struct record { callback (*rows)[3]; callback own[2]; int n; };

static int one(int a) { return a + 1; }
static int two(int a) { return a * 2; }

static double sum(double a, int b, float c) { return a * 100 + b * 10 + c; }
static double sub(double a, int b, float c) { return a - b - c; }
static int above(int k, double a) { return a > k; }

int main(void) {
    callback y[3] = {one, two, one};
    callback (*x[2])[3] = {&y, &y};
    callback (*z)[3] = &y;
    callback *w = y, **ww = &w;
    callback table[2][3] = {{one, one, one}, {two, two, two}};
    callback (*q)[3] = table;
    struct record v = {&y, {one, two}, 3};
    printf("%d %d %d\n", (int)((char *)(&x + 1) - (char *)&x), (int)((char *)(x + 1) - (char *)x), (int)(&x[1] - x));
    printf("%d %d %d\n", (int)((char *)(z + 1) - (char *)z), (int)((char *)(*z + 1) - (char *)z), z + 1 > z);
    printf("%d %d %d\n", (int)((char *)(w + 1) - (char *)w), (int)(&w[2] - w), (int)((char *)(ww + 1) - (char *)ww));
    printf("%d %d %d\n", (int)((char *)(&v.own + 1) - (char *)&v), (int)((char *)(v.rows + 1) - (char *)v.rows), (*(v.own + 1))(7));
    q++;
    printf("%d %d\n", (int)((char *)q - (char *)table), (*q)[2](5));
    q -= 1;
    printf("%d %d\n", (*(q + 1))[0](6), (*q)[2](6));
    int first = (*w++)(3);
    printf("%d %d\n", first, (*w)(3));
    /* What is added has a signature of its own; the call takes the one of the pointer. */
    mix mixes[3] = {sum, sub, sum}, *m = mixes;
    int (*volatile t)(int, double) = above;
    printf("%g %g\n", (*(m + (t != 0)))(1, 2, 3), (*((t != 0) + m))(1, 2, 3));
    printf("%g\n", (*(m += (t != 0)))(1, 2, 3));
    printf("%g\n", (*(m -= (t != 0)))(1, 2, 3));
    return 0;
}
