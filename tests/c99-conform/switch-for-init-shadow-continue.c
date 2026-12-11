// covers: C99-6.8
#include <stdio.h>

int main(void) {
    int i = 40;
    int total = 0;
    for (int i = 0; i < 4; ++i) {
        switch (i) {
            case 1: continue;
            case 2: { int i = 7; total += i; break; }
            default: total += 10 * i; break;
        }
        total += i;
    }
    printf("%d %d\n", i, total);
    return 0;
}
