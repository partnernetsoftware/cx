/* __builtin_return_address in a program that calls nothing through a pointer: it has no thunks. */
#include <stdio.h>

static int inside(int n) {
    char row[n * 8];
    row[0] = (char)n;
    return row[0] == n && __builtin_return_address(0) != 0 && __builtin_frame_address(0) != 0;
}

int main(void) {
    printf("%d %d\n", inside(3), __builtin_return_address(0) != 0);
    return 0;
}
