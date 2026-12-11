// covers: C99-6.5.17 C99-6.8.5.3
#include <stdio.h>

int main(void) {
    int a, b, score = 0, calls = 0;
    for (a = 1, b = 8; ++calls, a < b; a += 2, --b) {
        score += (b += 1, b - a);
    }
    int end = (score += 2, score + calls);
    printf("%d %d %d %d %d\n", a, b, score, calls, end);
    return 0;
}
