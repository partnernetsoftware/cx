/* The size of a row makes the compiler add a type of its own. That type must not take the name of a typedef whose
 * extent has a sizeof; the size of the typedef name was 8 then. */
#include <stdio.h>
#ifdef __clang__
#pragma clang diagnostic ignored "-Wtypedef-redefinition"
#endif
static float grid[3][4];
static unsigned before = sizeof(*grid);
static short cube[2][3][5];
typedef short planes[1 + sizeof(*cube)][2];
typedef char extent[sizeof(int)];
typedef char extent[sizeof(int)];
static struct { extent name; char last; } record;
int main(void) {
    extent copy;
    printf("%u %d %d\n", before, (int)sizeof(extent), (int)sizeof(copy));
    printf("%d %d\n", (int)sizeof(planes), (int)sizeof(record));
    return 0;
}
