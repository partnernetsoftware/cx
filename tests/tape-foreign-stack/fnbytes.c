/* Size guard for tools/check-tape-foreign-stack.cx: the distance between two adjacent empty functions is
 * the bytes Tape emits per function (entry, stack check and exit, then the stack check's cold block),
 * pinned per target.  Their values are taken before their bodies, so they keep their own stack check. */
#include <stdio.h>
void cx_empty_a(void);
void cx_empty_b(void);
static long distance(void) { return (long)((char *)(void *)cx_empty_b - (char *)(void *)cx_empty_a); }
void cx_empty_a(void) {}
void cx_empty_b(void) {}
int main(void) {
    printf("%ld\n", distance());
    return 0;
}
