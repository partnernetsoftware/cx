/* Without <stdbool.h>, bool is an ordinary name that the program may define.
   covers: C99-6.7.7 */
#include <stdio.h>

typedef int bool;
typedef bool Row[3];
struct flags { bool on; char c; bool off; };
static bool keep(bool x) { return x; }
bool shared = 300;

int main(void) {
    bool x = 70;
    bool *p = &x;
    Row row = {256, 512, -5};
    struct flags f = {1000, 1, -7};
    _Bool real = 70;
    printf("%d %d %d %d\n", x, *p, keep(4096), shared);
    printf("%d %d %d\n", row[0], row[1], row[2]);
    printf("%d %d %d\n", f.on, f.off, (bool)258);
    printf("%d %d %d %d\n", (int)sizeof(bool), (int)sizeof row, (int)sizeof f, real);
    return 0;
}
