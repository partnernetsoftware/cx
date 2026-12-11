// covers: C99-6.5.15 C99-6.3.2.3
#include <stdio.h>

static int pick(int on) {
    int a[3] = {2, 5, 11};
    const int b[3] = {3, 7, 13};
    const int *p = on ? &a[2] : &b[2];
    return p[-1] * 10 + *p;
}

int main(void) {
    printf("%d %d\n", pick(0), pick(1));
    return 0;
}
