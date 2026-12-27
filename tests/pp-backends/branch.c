/* The two internal names of the Tape on Linux: -E takes the branch that the compiler takes. */
#include <stdio.h>
#ifdef __CX_LINUX_TAPE__
#define TAPE 1
#else
#define TAPE 0
#endif
int main(void) {
    printf("tape=%d", TAPE);
#ifdef __CX_CONTEXT_TABLE__
    puts(" contexts=1");
#else
    puts(" contexts=0");
#endif
    return 0;
}
