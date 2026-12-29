// covers: C99-6.2.2
/* GNU C: an object with an alignment, used in front of its definition and through an asm label. The room of each takes 8
 * bytes more than a multiple of 64, so at most one of three is aligned by chance. */
#include <stdio.h>
#if defined(__clang__) && defined(__APPLE__)
#define LABEL(name) __asm__("_" name) /* the name of a C object in a Mach-O file */
#else
#define LABEL(name) __asm__(name)
#endif
extern int one, two, three;
extern int by_one LABEL("one"), by_two LABEL("two"), by_three LABEL("three");
static int before(void) { return one * 100 + two * 10 + three; }
static int labels(void) { return by_one * 100 + by_two * 10 + by_three; }
__attribute__((aligned(64))) int one = 1;
__attribute__((aligned(64))) int two = 2;
__attribute__((aligned(64))) int three = 3;
int main(void) { printf("%d %d %d%d%d\n", before(), labels(), one, two, three); return 0; }
