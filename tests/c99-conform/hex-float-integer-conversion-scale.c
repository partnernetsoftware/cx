// covers: C99-6.4.4.2 C99-6.3.1.4
#include <stdio.h>

static const double scale = 0X3P-1;
static int truncate(double v) { return (int)(v * scale); }

int main(void) {
    printf("%d %d %d %d\n", truncate(0x1.8p+1), truncate(-0x1.8p+1F),
           (int)(0x10p-4 * 0xEp-1), (unsigned)(0x1p+5 + 0x1p-1) == 32u);
    return 0;
}
