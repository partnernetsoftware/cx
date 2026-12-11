// covers: C99-6.7.8
#include <stdio.h>

struct Pair { short counts[2]; double measure; };
static int accumulate(int step) {
    static struct Pair s = { .counts = { [1] = -3 }, .measure = 0x1.4p+1 };
    s.counts[0] += step;
    s.counts[1] -= 1;
    return 100 * s.counts[0] + 10 * s.counts[1] + (int)(s.measure * 2.0);
}

int main(void) {
    int first = accumulate(2);
    int second = accumulate(-1);
    printf("%d %d\n", first, second);
    return 0;
}
