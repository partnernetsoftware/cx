#include <stdio.h>

typedef unsigned char u8;
typedef struct {} empty_s;
struct contains_empty {
    u8 a;
    empty_s empty;
    u8 b;
};

struct contains_empty ce = { { (1) }, (empty_s){}, 022, };

static void tst_void_ptr(void *pv, int i) {
    i ? *pv : *pv;
}

int main(void) {
    int x = 7;
    tst_void_ptr(&x, 0);
    tst_void_ptr(&x, 1);
    printf("%u %u %d\n", (unsigned)ce.a, (unsigned)ce.b, x);
    return 0;
}
