// covers: C99-6.8
#include <stdio.h>

int main(void) {
    int sum = 0;
    for (int i = 0; i < 4; ++i) {
        switch (i) {
        case 0: continue;
        case 1: {
            int entry = 7;
            sum += entry;
            goto next;
        }
        case 2: break;
        default: goto done;
        }
        sum += 40;
    next: {
            int step = i + 2;
            sum += step;
        }
    }
    sum = -1;
 done:
    printf("%d\n", sum);
    return 0;
}
