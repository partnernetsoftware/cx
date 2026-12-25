/* CX extension, not C99: 7.13.1.1p4 allows setjmp only in the forms of pC_setjmp_standard_forms.c. */
/* Operands wait for setjmp as arguments, as the base of a subscript, in an arm of ?:, above a VLA, in a large frame, and
 * more than 64 words of them. The second return needs the values of the first, and a volatile object its last value. */
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
/* The result goes to an object with a name first: setjmp in a store to an element, a member or through a pointer is refused
 * (tools/check-setjmp-forms.cx). */
#define STORE(x, v) do { int r_ = (v); x = r_; } while (0)
static jmp_buf jb;
static volatile int n, w[8] = {5, 6, 7, 8, 9, 10, 11, 12};
static int a[8] = {10, 11, 12, 13, 14, 15, 16, 17};
struct R { int v[200]; };
static struct R big;
static int mix(int p, int q, int r, int s) { volatile int z[16]; for (int i = 0; i < 16; i++) z[i] = p + i; return p * 1000 + q * 100 + r * 10 + s + z[3] - p - 3; }
/* writes where the operands were, up to three times */
static void back(void) { if (++n < 3) { mix(n + 1, n * (n + (2 - (n + (3 * (4 + (n - mix(1, 2, 3, n))))))), n, 4); longjmp(jb, n); } }
static int two(int p, int q) { return p * 100 + q; }
static int nine(int a, int b, int c, int d, int e, int f, int g, int h, int i) { return (a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7 + h * 8 + i * 9) % 1000; }
static int sum(int c, struct R x, int k, struct R y, int d) { return c * 1000 + x.v[0] * 100 + x.v[199] * 10 + y.v[3] + k * 7 + d; }
#define TEST(name, ...) static int name(int i, int j) { int r = 0; n = 0; __VA_ARGS__ (void)i; (void)j; return r; }
TEST(five, r = w[0] - (w[1] + (w[2] * (w[3] - (i * (w[4] - setjmp(jb)))))); back();)
TEST(four, r = w[i] - (w[j] + (i * (w[i + 1] - setjmp(jb)))); back();)
TEST(last, r = two(i + 1, setjmp(jb)); back();)
TEST(first, r = two(setjmp(jb), i + 1); back();)
TEST(pointer, int (*f)(int, int) = two; r = f(i + 1, setjmp(jb)); back();)
TEST(base, int *p = a; r = p[setjmp(jb)]; back();)
TEST(global, r = a[setjmp(jb)]; back();)
TEST(yes, STORE(a[i], i ? setjmp(jb) + 20 : 7); back(); r = a[i];)
TEST(no, STORE(a[i], i > 1 ? 7 : 30 + setjmp(jb)); back(); r = a[i];)
TEST(arms, r = i + (n ? setjmp(jb) * 2 : j - setjmp(jb)); back();)
TEST(name, r = i + (setjmp)(jb); back();)
TEST(record, big.v[0] = 3; big.v[199] = 4; big.v[3] = 5; r = sum(i, big, setjmp(jb), big, j); back();)
TEST(frame, volatile char q[40000]; q[i] = 3; q[39999] = 4; STORE(a[i], w[j] + setjmp(jb)); back(); r = a[i] + q[i] + q[39999];)
TEST(array, volatile int v[i + 8]; for (int k = 0; k < i + 8; k++) v[k] = k;
    if (setjmp(jb) == 0) { for (int k = 0; k < i + 8; k++) v[k] = 100 + k; mix(1, 2, 3, 4); longjmp(jb, 1); }
    for (int k = 0; k < i + 8; k++) r += v[k] * (k + 1);)
TEST(above, volatile int v[i + 8]; for (int k = 0; k < i + 8; k++) v[k] = k; STORE(a[i], w[j] - (w[i] * setjmp(jb))); v[2] += 5; back();
    r = a[i]; for (int k = 0; k < i + 8; k++) r += v[k] * (k + 1);)
TEST(aligned, _Alignas(64) volatile int q[5]; q[1] = 4; volatile int v[i + 3]; v[0] = 9; STORE(a[i], w[j] - (w[i] * setjmp(jb)));
    v[0]++; q[1]++; back(); r = a[i] + v[0] * 100 + q[1] * 1000;)
#define D4(x) (w[1] - (w[2] - (w[3] - (w[4] - x))))
#define D20(x) D4(D4(D4(D4(D4(x)))))
TEST(deep, r = D20(D20(D20(D20(setjmp(jb))))); back();)
#define C3(x) nine(w[1], w[2], w[3], w[0], w[4], w[5], w[6], w[7], nine(1, 2, 3, 4, 5, 6, 7, 8, nine(w[1], 9, w[3], 8, w[4], 7, w[6], 6, x)))
TEST(calls, r = C3(C3(C3(C3(setjmp(jb))))); back();)
#define A5(x) (y + (y + (y + (y + (y + x)))))
#define A25(x) A5(A5(A5(A5(A5(x)))))
#define D16(x) D4(D4(D4(D4(x))))
TEST(words_64, r = D16(D16(D16(D16(setjmp(jb))))); back();)
TEST(words_65, r = w[1] - D16(D16(D16(D16(setjmp(jb))))); back();)
TEST(doubles, volatile double y = i / 2; y += w[0]; r = A25(A25(A25(A25(setjmp(jb))))); back();)
struct H { long v[2000]; };
static struct H huge;
static int tail(int c, struct H x, int d) { return c * 100 + x.v[1999] * 10 + d; }
TEST(large_record, huge.v[1999] = 7; r = tail(i, huge, setjmp(jb)); back();)
TEST(deep_above, volatile int v[i + 5]; v[1] = 4; r = v[1] + D20(D20(D20(D20(setjmp(jb))))); v[1] = 6; back(); r += v[1] * 10;)
#define RUN(name) printf(#name " %d\n", name(1, 2)); fflush(stdout)
int main(void) {
    RUN(four); RUN(five); RUN(last); RUN(first); RUN(pointer); RUN(base); RUN(global); RUN(yes); RUN(no); RUN(arms); RUN(name);
    RUN(record); RUN(frame); RUN(array); RUN(above); RUN(aligned); RUN(deep); RUN(calls); RUN(deep_above); RUN(words_64); RUN(words_65); RUN(doubles); RUN(large_record);
    return 0;
}
