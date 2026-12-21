/* Two large record locals and a few scalars (cx-pkgs ctr.ctreg): Tape filled its 4 KiB frame with the
 * records and stopped parsing at the next call, which had no slot left for its arguments. */
#include <stdio.h>
#include <string.h>

struct Req { char b[2020]; };

static int fill(char *o, long cap) {
    memset(o, 1, (size_t)cap);
    return (int)cap;
}

int main(void) {
    struct Req q, r;
    const char *p1 = "a", *p2 = "b", *p3 = "c";
    int n1 = 1, n2 = 2;
    char herr[256];
    q.b[0] = 3;
    r.b[2019] = 4;
    if (fill(herr, sizeof herr) != 256) return 1;
    printf("%d %d %c%c%c %d %d\n", q.b[0], r.b[2019], *p1, *p2, *p3, n1 + n2, herr[255]);
    return 0;
}
