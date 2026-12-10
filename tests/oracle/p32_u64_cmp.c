#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

int main(void) {
    unsigned long a = 1;
    unsigned long b = 0;
    b = b - 1;
    size_t sa = 1;
    size_t sb = 0;
    sb = sb - 1;
    uint64_t ua = 1;
    uint64_t ub = 0;
    ub = ub - 1;
    printf("%d %d %d %d %d %d %d %d %d %d %d %d\n",
           a < b, a <= b, a > b, a >= b,
           sa < sb, sa <= sb, sa > sb, sa >= sb,
           ua < ub, ua <= ub, ua > ub, ua >= ub);
    return 0;
}
