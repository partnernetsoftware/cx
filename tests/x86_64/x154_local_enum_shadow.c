/* Regression test (X154 r2): function/block-scoped enums must still shadow globals on x86_64 default. */
#include <stdio.h>

int X = 7;

static int fn_enum(void) {
    enum { X = 3 };
    return X;
}

static int blk_enum(void) {
    int a = X;
    int b = 0;
    {
        enum { X = 4 };
        b = X;
    }
    int c = X;
    return a * 100 + b * 10 + c;
}

int main(void) {
    printf("%d %d %d\n", fn_enum(), blk_enum(), X);
    return 0;
}
