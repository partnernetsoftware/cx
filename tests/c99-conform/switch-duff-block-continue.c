// covers: C99-6.8
#include <stdio.h>

static int consume(int n) {
    int total = 0;
    int rounds = (n + 1) / 2;
    switch (n % 2) {
        case 0:
            do {
                total += 2;
                {
        case 1:     total += 3;
                    if (total == 3) continue;
                    total += 5;
                }
            } while (--rounds > 0);
    }
    return total;
}

int main(void) {
    printf("%d %d %d\n", consume(1), consume(3), consume(4));
    return 0;
}
