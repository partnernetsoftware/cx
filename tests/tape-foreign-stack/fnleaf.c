/* Size guard for tools/check-tape-foreign-stack.cx: cx_leaf_m is an empty leaf whose value is never
 * taken, so it is exempt from the stack check.  It sits between two empty functions whose values are
 * taken before their bodies (they keep their check, pinned by fnbytes.c), so the distance printed is
 * the checked function's bytes plus the exempt leaf's bytes, pinned per target. */
#include <stdio.h>
void cx_leaf_a(void);
void cx_leaf_c(void);
static long distance(void) { return (long)((char *)(void *)cx_leaf_c - (char *)(void *)cx_leaf_a); }
void cx_leaf_a(void) {}
void cx_leaf_m(void) {}
void cx_leaf_c(void) {}
int main(void) {
    cx_leaf_m();
    printf("%ld\n", distance());
    return 0;
}
