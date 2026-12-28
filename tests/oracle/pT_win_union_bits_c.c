/* A zero-width field following a nonzero field contributes its unit under Microsoft layout.
 * cl 19.52.37032 x64, run 52132986455, union C: 8 1. MinGW GCC: 1 1. */
#include <stdio.h>
union U { char f : 4; unsigned long long : 0; };
int main(void) {
    union U u;
    u.f = 1;
    printf("%d\n", (int)u.f);
    printf("%d %d\n", (int)sizeof(union U), (int)_Alignof(union U));
    return 0;
}
