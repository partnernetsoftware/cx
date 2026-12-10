#include <stdio.h>

struct zero_struct {};

static struct zero_struct make_zero(void) {
    struct zero_struct ret;
    return ret;
}

int main(void) {
    struct zero_struct z = make_zero();
    (void)z;
    printf("ok\n");
    return 0;
}
