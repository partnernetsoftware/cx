// covers: C11-6.5.1.1
#include <stdio.h>

typedef int (*IntCall)(int);
typedef int (*LongCall)(long);
typedef void (*VoidCall)(int);

static int on_int(int x) { return x; }
static int on_long(long x) { return (int)x; }
static void on_void(int x) { (void)x; }

#define CALLBACK(x) _Generic(x, LongCall: 2, VoidCall: 3, IntCall: 1)
#define QUALIFIED(x) _Generic(x, char *: 1, const signed char *: 2, const char *: 3)

int main(void) {
    const char *p = "p";
    char *const q = "q";
    int side_effect = 0;
    printf("%d %d %d %d %d %d\n", QUALIFIED(p), QUALIFIED(q), QUALIFIED(""),
           CALLBACK(on_int), CALLBACK(on_long), CALLBACK(on_void));
    printf("%d %d %d %d %d\n",
           _Generic((int)side_effect++ + 1.0, int: 1, double: 2),
           _Generic(1LL, long: 1, long long: 2),
           _Generic(1 ? (int (*)[4])0 : (int (*)[])0, int (*)[5]: 1, int (*)[4]: 2),
           _Generic(1 ? (char *)0 : (const char *)0, char *: 1, const char *: 2),
           side_effect);
    return 0;
}
