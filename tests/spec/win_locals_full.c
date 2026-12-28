/* A recursion uses up the space that Tape has for large locals. On Windows this is a stack overflow: the filter of the
 * program is asked, with that code, and may end the process. Built and run by tools/check-win-host-calls.cx. */
#include <stdio.h>

void *SetUnhandledExceptionFilter(long (*filter)(unsigned int **));
void ExitProcess(unsigned int code);

static long asked(unsigned int **about) {
    ExitProcess(about[0][0] == 0xC00000FDu ? 42 : 43);
    return 0;
}

static int deep(int n) {
    volatile char block[4096];
    block[0] = (char)n;
    return n < 0 ? 0 : deep(n + 1) + block[0];
}

int main(void) {
    SetUnhandledExceptionFilter(asked);
    printf("%d\n", deep(0));
    return 0;
}
