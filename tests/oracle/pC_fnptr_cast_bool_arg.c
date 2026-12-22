#include <stdio.h>

static int take_bool(_Bool b) { return b ? 1 : 0; }
static int take_u64(unsigned long long u) { return u > 9223372036854775807ULL ? 1 : 0; }

int main(void) {
    void *p1 = (void *)take_bool;
    void *p2 = (void *)take_u64;
    printf("%d %d %d %d\n",
           ((int (*)(_Bool))p1)(0.5),
           ((int (*)(_Bool))p1)(0.0),
           ((int (*)(_Bool))p1)(256),
           ((int (*)(unsigned long long))p2)(1e19));
    return 0;
}
