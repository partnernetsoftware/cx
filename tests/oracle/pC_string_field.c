#include <stdio.h>

struct Fields { char exact[3]; unsigned char tail[7]; int guard; };
struct Outer { int before; struct Fields value; int after; };

int main(void) {
    struct Outer x = { 11, { "abc", "x\0" "\x79", 23 }, 37 };
    struct Outer y;
    y = x;
    if (y.value.exact[0] != 'a' || y.value.exact[1] != 'b' || y.value.exact[2] != 'c') return 1;
    if (y.value.tail[0] != 'x' || y.value.tail[1] != 0 || y.value.tail[2] != 'y') return 2;
    if (y.value.tail[3] || y.value.tail[4] || y.value.tail[5] || y.value.tail[6]) return 3;
    if (y.before != 11 || y.value.guard != 23 || y.after != 37) return 4;
    printf("STRING_FIELD MATCH\n");
    return 0;
}
