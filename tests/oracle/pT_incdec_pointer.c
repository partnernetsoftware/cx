/* ++p and --p on a pointer variable: *++p reads one element of the type p points to, and the step is one
 * element for every element type, also a float * parameter and a file-scope pointer inside an expression. */
#include <stdio.h>

static const char text[] = "hello";
static int ints[6] = {1, -2, 3, -4, 5, 6};
static float floats[6] = {1, 2, 3, 4, 5, 6};
static int *file_ints;

static int next(const char *s) { return *++s; }
static long next_int(const int *p) { return *++p; }
static int paren(const char *s) { return *(++s); }

static int width(const char *fmt) {
    int c = *fmt, w = c - '0';
    while ((c = *++fmt) >= '0' && c <= '9') w = w * 10 + c - '0';
    return w;
}

static float sum(const float *p, int n) {
    float s = 0;
    for (; n > 0; n--, p++) s += *p;
    return s;
}

static float back(float *p, int n) {
    float s = 0;
    while (n--) s = s * 10 + *--p;
    return s;
}

static float second(float *p) {
    ++p;
    return *p;
}

static long distance(const int *p) { return ++p - ints; }

int main(void) {
    const char *s = text;
    int n = 0, *p = ints;
    while (*++s) n++;
    printf("%d %d ", n, *--s == 'o');
    s = text;
    switch (*++s) {
    case 'e': printf("e "); break;
    default: printf("other ");
    }
    s = text;
    printf("%d %d %d %d\n", next(s), paren(s), next_int(ints) < 0, width("123d"));

    long long wide = *++p;
    double real = *++p;
    printf("%lld %.0f ", wide, real);
    printf("%d ", ints[*--p + 4]);
    const int *same = ++p;
    printf("%d %d %ld\n", same == ints + 2, ++p == ints + 3, distance(ints + 1));

    static short halves[4] = {1, -2, 3, 4};
    static unsigned char bytes[3] = {200, 201, 0};
    short *h = halves;
    unsigned char *b = bytes;
    printf("%d ", *++h);
    printf("%d ", *++b);
    printf("%d\n", !*++b);

    printf("%g %g %g\n", sum(floats, 3), back(floats + 6, 3), second(floats));

    file_ints = ints;
    printf("%d ", *(++file_ints + 1));
    *++file_ints = 9;
    printf("%d %d %d\n", ints[1], ints[2], ints[3]);
    return 0;
}
