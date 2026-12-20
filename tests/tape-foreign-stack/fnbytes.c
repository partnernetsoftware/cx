/* Size guard for tools/check-tape-foreign-stack.cx: the distance between two adjacent empty functions is
 * the bytes Tape emits per function (prologue, stack check, cold block), pinned per target. */
#include <stdio.h>
void cx_empty_a(void) {}
void cx_empty_b(void) {}
int main(void) {
    printf("%ld\n", (long)((char *)(void *)cx_empty_b - (char *)(void *)cx_empty_a));
    return 0;
}
