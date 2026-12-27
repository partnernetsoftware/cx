/* __typeof__ as the type name of a generic association and in its operands: qualifiers in front of the word belong to
 * the type, and (void *)(__typeof__(n))0 is a null pointer constant (C99 6.3.2.3p3). */
#include <stdio.h>
struct r { int m; char c[3]; };
static int n = 1;
static const int limit = 2;
static float real = 1;
static _Bool flag;
static unsigned char byte;
static int row[3];
static const char *text = "y";
static struct r record = { 7, "a" };
static void f(void) {}
int main(void) {
    int *ip = &n;
    void *vp = ip;
    printf("%d %d", _Generic(&n, const __typeof__(n) *: 1, default: 2), _Generic(&limit, const __typeof__(n) *: 1, default: 2));
    printf(" %d %d", _Generic(&n, volatile __typeof__(n) *: 1, default: 2), _Generic(&limit, volatile __typeof__(limit) *: 1, default: 2));
    printf(" %d %d", _Generic((int *const *)0, const __typeof__(&n) *: 1, default: 2),
           _Generic((const int **)0, const __typeof__(&n) *: 1, default: 2));
    printf(" %d %d", _Generic(text, const __typeof__(*text) *: 1, default: 2), _Generic(row, const __typeof__(*row) *: 1, default: 2));
    printf(" %d %d\n", _Generic(&record.m, const __typeof__(record.m) *: 1, default: 2),
           _Generic((const void *)0, const __typeof__(f()) *: 1, default: 2));
    printf("%d %d", _Generic(1 ? ip : (void *)(__typeof__(n))0, int *: 1, void *: 2),
           _Generic(1 ? ip : (void *)(const __typeof__(n))0, int *: 1, void *: 2));
    printf(" %d %d", _Generic(1 ? ip : (void *)(__typeof__(n))1, int *: 1, void *: 2),
           _Generic(1 ? ip : (void *)(__typeof__(byte))256, int *: 1, void *: 2));
    printf(" %d %d", _Generic(1 ? ip : (void *)(__typeof__(flag))2, int *: 1, void *: 2),
           _Generic(1 ? ip : (void *)(__typeof__(vp))0, int *: 1, void *: 2));
    printf(" %d\n", _Generic(1 ? ip : (void *)(__typeof__(ip))0, int *: 1, void *: 2));
    printf("%d %d", _Generic(real, __typeof__(1.0): 1, __typeof__(1.0f): 2, default: 3),
           _Generic(byte, __typeof__(flag): 1, __typeof__(byte): 2, default: 3));
    printf(" %d %d", _Generic(vp, __typeof__(f()) *: 1, default: 2),
           _Generic((__typeof__(_Generic(n, int: 1.0f, default: 2.0)))0, float: 1, double: 2));
    printf(" %d %d\n", _Generic(n, __typeof__(n): record, default: record).m, _Generic(n, int: ((__typeof__(f()))1, 4), default: 2));
    return 0;
}
