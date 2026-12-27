/* __typeof__ of a table that a block declares again has its extent. */
#include <stdio.h>
typedef int (*PF)(int);
static int add(int x) { return x + 1; }
PF n[2];
int main(void) {
    extern PF n[2];
    __typeof__(n) m;
    m[1] = add;
    printf("%d %d %d\n", (int)(sizeof m == sizeof n), (int)(&m[1] - m), m[1](2));
    return 0;
}
