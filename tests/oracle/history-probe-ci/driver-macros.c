#include <stdio.h>

int main(void) {
#ifdef CX_HISTORY_VALUE
    printf("ifdef=1\n");
#else
    printf("ifdef=0\n");
#endif
#ifndef CX_HISTORY_VALUE
    printf("ifndef=1\n");
#else
    printf("ifndef=0\n");
#endif
#ifdef __UNISA__
    printf("builtin=1\n");
#else
    printf("builtin=0\n");
#endif
    return 0;
}
