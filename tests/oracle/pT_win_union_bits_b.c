/* The unnamed int contributes its full size but no alignment under Microsoft layout.
 * cl 19.52.37032 x64, run 52132986455, union B: 4 1. MinGW GCC: 4 4. */
#include <stdio.h>
union U { signed char f : 2; int : 7; char c; };
int main(void) {
    union U u;
    u.f = 1;
    printf("%d\n", (int)u.f);
    printf("%d %d\n", (int)sizeof(union U), (int)_Alignof(union U));
    return 0;
}
