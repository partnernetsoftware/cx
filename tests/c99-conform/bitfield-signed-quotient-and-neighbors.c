// covers: C99-6.3.1.1 C99-6.7.2.1
#include <stdio.h>

struct Bits { unsigned int lo : 3; signed int mid : 5; unsigned int hi : 4; };
static int fold(struct Bits *p) {
    int before = p->mid / 3;
    p->mid += 7;
    return 100 * before + 10 * p->mid + (p->lo == 6u && p->hi == 9u);
}

int main(void) {
    struct Bits bits = {6u, -13, 9u};
    int a = fold(&bits);
    int b = fold(&bits);
    printf("%d %d %d\n", a, b, bits.mid);
    return 0;
}
