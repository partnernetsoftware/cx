// covers: C99-6.8
#include <stdio.h>

static int route(int value) {
    int score = 1;
    switch (value) {
        case 0: {
            score += 2;
            {
                case 1: score *= 3;
            }
            score += 7;
        }
        /* fall through */
        case 2: score *= 2; break;
        default: score = -4; break;
    }
    return score;
}

int main(void) {
    printf("%d %d %d %d\n", route(0), route(1), route(2), route(3));
    return 0;
}
