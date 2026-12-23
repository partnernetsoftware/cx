/* Arrays in a function without their first size: static ones keep their values,
 * automatic ones start again, and any number of further bounds is allowed. */
#include <stdio.h>
static int counter(void) {
    static int a[][2] = { { 1, 2 }, { 3 } }, extra = 5;
    static double d[][2] = { { 1.5 }, { 2.5, 3.5 } };
    static int cube[][2][2] = { { { 1 }, { 2 } }, { { 3 } } };
    a[1][1]++;
    d[1][1] += 1;
    cube[1][0][0] += 2;
    extra++;
    return a[1][1] * 1000 + (int)d[1][1] * 100 + cube[1][0][0] * 10 + extra;
}
static const char *name(int swap) {
    static const char *t[][2] = { { "a", "b" }, { "c", "d" } };
    if (swap) t[1][1] = t[0][0];
    return t[1][1];
}
static const int *row(int i) {
    static const int t[][3] = { { 1, 2, 3 }, { 4, 5, 6 } };
    return t[i];
}
static int fill(int n) {
    volatile int z[64];
    int i;
    for (i = 0; i < 64; i++) z[i] = n;
    return z[n];
}
static int fresh(int k) {
    int a[][2] = { { k }, { 4, 5 } }, b = 9;
    char s[][2][4] = { { "ab", "c" }, { "d" } };
    float f[][2][2] = { { { 1.5f }, { 2 } } };
    int r = a[0][0] * 100 + a[0][1] + b;
    a[0][1]++;
    printf("%s %s %s %.1f %.1f %d %d %d\n", s[0][0], s[0][1], s[1][0], f[0][0][0], f[0][1][0],
           (int)sizeof a, (int)sizeof s, (int)sizeof f);
    return r;
}
int main(void) {
    const int *p = row(1);
    int first = counter(), second = counter(), third = counter();
    printf("%d %d %d\n", first, second, third);
    printf("%s", name(1));
    printf("%s\n", name(0));
    printf("%d", fill(9));
    printf(" %d %d %d\n", p[0], p[1], p[2]);
    first = fresh(3);
    second = fresh(3);
    printf("%d %d\n", first, second);
    return 0;
}
