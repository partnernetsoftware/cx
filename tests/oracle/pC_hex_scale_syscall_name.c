// covers: C99-6.4.4.2 C99-6.3.1.4 C99-6.5.2.2
#include <stdio.h>

double scale = 0x1.8p+0;
static const double ds = 0X3P-1;
static const float fs = 0x1.8p+0F;

static int truncate(double v);
static int getuid(void) { return 73; }

static void report(void) {
    const double dl = 0x1.4p+1;
    const float fl = -0X1.4P+1f;
    static const double saved = 0x1.8p+1;
    static const float stored = -0x1.8p+1F;
    printf("%d %d %d %d %d %d\n", truncate(dl), truncate(fl),
           (int)(saved * scale), (int)(stored * fs), (int)(ds * fl), getuid());
}

static int truncate(double v) { return (int)(v * ds); }

int main(void) {
    report();
    return 0;
}
