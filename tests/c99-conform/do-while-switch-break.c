// covers: C99-6.8
#include <stdio.h>

int main(void) {
    int i = 0, checks = 0, n = 0;
    do {
        switch (++i) {
        case 1: n += 1; break;
        case 2: n += 2; continue;
        default: n += 4; break;
        }
        n += 8;
        if (i == 3) break;
    } while (++checks < 5);
    printf("%d %d %d\n", i, checks, n);
    return 0;
}
