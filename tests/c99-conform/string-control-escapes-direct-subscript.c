// covers: C99-6.4.5
#include <stdio.h>

static int extract(unsigned i) { return (unsigned char)"\a\b\f\r\t\v\\\"\?"[i]; }
int main(void) {
    printf("%d %d %d %d %d %d\n", extract(0), extract(2), extract(4),
           extract(6), extract(7), extract(8));
    return 0;
}
