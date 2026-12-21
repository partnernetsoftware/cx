/* Dedicated Tape vs gcc Duff's device switch test (arm64 default refuses nested case). */
#include <stdio.h>

static int sw_duff(int count) {
    int sum = 0;
    int n = (count + 7) / 8;
    switch (count % 8) {
        case 0: do { sum += 1;
        case 7:      sum += 1;
        case 6:      sum += 1;
        case 5:      sum += 1;
        case 4:      sum += 1;
        case 3:      sum += 1;
        case 2:      sum += 1;
        case 1:      sum += 1;
                } while (--n > 0);
    }
    return sum;
}

int main(void) {
    printf("duff=%d,%d,%d\n", sw_duff(1), sw_duff(8), sw_duff(23));
    return (sw_duff(1)==1 && sw_duff(8)==8 && sw_duff(23)==23) ? 0 : 1;
}
