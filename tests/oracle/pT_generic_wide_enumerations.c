/* An enumeration with values outside int and unsigned int is long, or unsigned long without a negative one, and such an
 * enumerator has its type (GCC). */
#include <stdio.h>
#define IS(e, T) _Generic((e), T: 1, default: 0)
enum w { WIDE = 5000000000 }; enum mixed { LOW = -1, HIGH = 5000000000 };
int main(void) {
    printf("%d%d%d ", IS(WIDE, unsigned long), IS(WIDE, enum w), IS(WIDE, long));
    printf("%d%d %d%d%d\n", IS(HIGH, long), IS(HIGH, enum mixed), WIDE - 6000000000 > 0, (enum w)0 - 1 > 0, HIGH - 6000000000 > 0);
    return 0; }
