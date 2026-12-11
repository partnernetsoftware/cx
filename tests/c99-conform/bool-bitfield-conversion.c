// covers: C99-6.3.1.2 6.7.2.1
#include <stdio.h>
struct Flags { _Bool on : 1; _Bool off : 1; unsigned rest : 3; };
int main(void) {
    struct Flags f = {.on = -3, .off = 0, .rest = 5};
    int initial = f.on;
    f.on = 0;
    f.off = 2;
    _Bool scalar = -27;
    printf("%d %d %d %d %d\n", initial, f.on, f.off, (int)f.rest, scalar);
    return 0;
}
