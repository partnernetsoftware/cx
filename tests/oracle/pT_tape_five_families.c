#include <stdio.h>

typedef unsigned char my_u8;
typedef int my_i32;

enum outer_e { E_BASE = 10, E_NEXT, E_THIRD };
enum wide_e { W_BIG = 3000000000ULL };

struct bf_s {
    unsigned int u32 : 32;
    int s16 : 16;
};

static int test_types(void) {
    _Bool b = 1;
    signed char c = 3;
    struct bf_s bf = { 42u, -5 };
    int r1 = _Generic(+b, int: 1, default: 0);
    int r2 = _Generic(+c, int: 2, default: 0);
    int r3 = _Generic(bf.u32 + 0, unsigned int: 3, int: 9, default: 0);
    int r4 = _Generic(1ULL + 1.0f, float: 4, int: 9, default: 0);
    return r1 * 1000 + r2 * 100 + r3 * 10 + r4;
}

static int test_enum(void) {
    int a = E_NEXT;
    int b = E_THIRD;
    int arr[E_NEXT];
    int c = (int)sizeof(arr) / (int)sizeof(arr[0]);
    int d = _Generic(W_BIG, unsigned long: 1, unsigned int: 2, int: 3, default: 4);
    int inner_val = 0;
    {
        enum { E_NEXT = 99 };
        int arr2[E_NEXT];
        inner_val = (int)sizeof(arr2) / (int)sizeof(arr2[0]);
    }
    int after_val = E_NEXT;
    return a + b * 10 + c * 100 + d * 1000 + inner_val * 10000 + after_val * 1000000;
}

static int test_typedef(void) {
    int outer1 = (int)sizeof(my_i32);
    int inner_sz = 0;
    {
        typedef long long my_i32;
        inner_sz = (int)sizeof(my_i32);
    }
    int outer2 = (int)sizeof(my_i32);
    return outer1 * 1000 + inner_sz * 10000 + outer2 * 100000;
}

static int test_scope(void) {
    int v = 5;
    int inner = 0;
    {
        int v = 77;
        inner = v;
    }
    int after = v;
    return inner * 100 + after;
}

static int test_conv(void) {
    int s = -1;
    unsigned int u = 1u;
    int r1 = (s < u) ? 1 : 0; /* usual arith conv: s becomes unsigned -> 0 */
    long long ll = 10000000000LL;
    int r2 = ((int)1 + ll > 5000000000LL) ? 1 : 0;
    volatile int big = 0x1234;
    int r3 = (int)(my_u8)big; /* truncated to 0x34 = 52 */
    return r1 * 10000 + r2 * 1000 + r3;
}

int main(void) {
    printf("types=%d\n", test_types());
    printf("enum=%d\n", test_enum());
    printf("typedef=%d\n", test_typedef());
    printf("scope=%d\n", test_scope());
    printf("conv=%d\n", test_conv());
    return 0;
}
