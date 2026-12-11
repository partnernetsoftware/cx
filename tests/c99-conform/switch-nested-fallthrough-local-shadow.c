// covers: C99-6.8
#include <stdio.h>

static int classify(int mode) {
    int n = 5;
    int result = 0;
    switch (mode) {
        case 0:
            for (int n = 0; n < 3; ++n) {
                switch (n) {
                    case 0: result += 2; /* fall through */
                    case 1: result += 3; break;
                    default: result += 6; break;
                }
            }
            break;
        default: result = -3; break;
    }
    return result + n;
}

int main(void) {
    printf("%d %d\n", classify(0), classify(1));
    return 0;
}
