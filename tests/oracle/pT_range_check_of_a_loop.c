/* The range check of an array index in a loop is done once, in code that the loop calls and that returns by itself.
 * That is not the return of the function: what the function saved stays where it is. */
#include <stdio.h>

static int sum(int n) {
    int a[8], s = 0;
    for (int i = 0; i < 8; i++) a[i] = i * i;
    for (int i = 0; i < n; i++) s += a[i];
    return s;
}
static long long two(unsigned n, int m) {
    long long a[6] = {1, 2, 3, 4, 5, 6}, s = 0;
    short b[5] = {7, 8, 9, 10, 11};
    for (unsigned i = 0; i < n; i++)
        for (int k = 0; k < m; k++) s = s * 3 + a[i] * b[k];
    return s;
}
static int first(const char *text, int n) {
    char a[16];
    for (int i = 0; i < n; i++) a[i] = text[i];
    for (int i = 0; i < n; i++)
        if (a[i] == 'x') return i;
    return -1;
}
static int deep(int n) {
    int a[4];
    for (int i = 0; i <= n; i++) a[i] = n + i;
    return n ? a[n] + deep(n - 1) + a[0] : a[0];
}
static double mean(int n, double a) {
    double v[8];
    for (int i = 0; i < n; i++) v[i] = a + i;
    a = 0;
    for (int i = n - 1; i >= 0; i--) a += v[i];
    return a / n;
}
int main(void) {
    int count[5] = {0}, n = 5;
    for (volatile int k = 0; k < 3; k++)
        for (int i = 0; i < n; i++) count[i] += i + k;
    printf("%d %d %d\n", sum(8), sum(7), sum(0));
    printf("%lld %lld\n", two(6, 5), two(1, 0));
    printf("%d %d\n", first("abcxef", 6), first("abc", 3));
    printf("%d %.2f\n", deep(3), mean(8, 0.5));
    printf("%d %d %d\n", count[0], count[2], count[4]);
    return 0;
}
