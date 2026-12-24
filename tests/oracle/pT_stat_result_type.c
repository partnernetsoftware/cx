/* oracle: stat returns int: a negative result meets an unsigned operand as a large unsigned int. */
#include <stdio.h>
#include <sys/stat.h>

int main(void) {
    struct stat st;
    printf("%d\n", (1 ? stat("no-such-file", &st) : 0u) > 0u);
    printf("%d\n", (stat("no-such-file", &st) + 0u) / 2u == 2147483647u);
    long long wide = stat("no-such-file", &st);
    printf("%d %d\n", wide == -1, stat("no-such-file", &st) < 0);
    return 0;
}
