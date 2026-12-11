// covers: C99-6.10.3 6.10.3.1 6.10.3.4
#include <stdio.h>
#define CONTENT (2 + 5), (3 * 4)
#define FORWARD(...) INNER(__VA_ARGS__)
#define INNER(a, b, ...) printf("%d %d %d\n", (a), (b), (__VA_ARGS__))
int main(void) {
    FORWARD(CONTENT, 21);
    return 0;
}
