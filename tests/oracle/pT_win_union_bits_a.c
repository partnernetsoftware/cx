/* A bit-field contributes size but no alignment under Microsoft layout.
 * cl 19.52.37032 x64, run 52132986455, union A: 4 1. MinGW GCC: 4 4. */
#include <stdio.h>
union U { int flag : 3; };
int main(void) {
    union U u;
    u.flag = 1;
    printf("%d\n", (int)u.flag);
    printf("%d %d\n", (int)sizeof(union U), (int)_Alignof(union U));
    return 0;
}
