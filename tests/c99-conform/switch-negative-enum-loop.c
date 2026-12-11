// covers: C99-6.7.2.2 C99-6.8.4.2
#include <stdio.h>

enum Tag { first = -3, second = -2, last = 1 };

int main(void) {
    int n = 0;
    for (int i = -3; i <= 1; i++) {
        switch ((enum Tag)i) {
        case first: n += 1;
        case second:
            switch (i + 1) {
            case -2: n += 4; break;
            default: n += 8;
            }
            break;
        case last: n += 16; break;
        default: n += 32;
        }
    }
    printf("%d\n", n);
    return 0;
}
