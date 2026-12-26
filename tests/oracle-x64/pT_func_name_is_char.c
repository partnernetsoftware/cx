/* __func__ is a static const char array (C99 6.4.2.2): its size, its element and its pointer. */
#if defined(__clang__)
#pragma clang diagnostic ignored "-Wunknown-warning-option"
#pragma clang diagnostic ignored "-Wpredefined-identifier-outside-function"
#pragma clang diagnostic ignored "-Wsizeof-array-decay"
#endif
#include <stdio.h>
#define SEE(tag) printf("%s %d %d %d %d %d %d %d\n", tag, (int)sizeof __func__, (int)sizeof(__func__), (int)sizeof(__func__[0]), \
    (int)sizeof *__func__, (int)sizeof(&__func__), (int)sizeof(__func__ + 1), (int)sizeof(__func__[0] + 1))
static int even(void) { char own[sizeof __func__]; SEE("even"); return (int)sizeof own; }
static int odd(void) { char own[sizeof(__func__)]; static char kept[2][sizeof __func__]; SEE("odd"); return (int)sizeof own * 100 + (int)sizeof kept; }
#if defined(__APPLE__) && !defined(__cx__) /* clang takes __func__ inside a record for the name of no function */
#define IN_RECORD 1
#else
#define IN_RECORD 0
#endif
static int f(void) { struct { char text[sizeof __func__]; char after; } s; SEE("f"); return (int)sizeof s + IN_RECORD; }
static int element(void) {
    const char *p = __func__;
    return _Generic(__func__[0], char: 1, short: 2, default: 3) * 100 + _Generic(&__func__[1], const char *: 1, char *: 2, default: 3) * 10 +
        (int)(&__func__[3] - &__func__[1]) + (p[1] == 'l') + (__func__[6] == 't') + (*(__func__ + 2) == 'e');
}
int main(void) {
    int a = even(), b = odd(), c = f();
    printf("%d %d %d %d\n", a, b, c, element());
    return 0;
}
