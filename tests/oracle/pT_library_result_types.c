/* A library result has the type of the declaration: size_t wraps around and compares as unsigned, int widens as int
 * and becomes unsigned int beside an unsigned operand. */
#include <stdio.h>
#include <string.h>

static const char *ab = "ab";
static int minus = -1;
static long long wide(long long v) { return v; }

int main(void) {
    /* size_t */
    printf("%d %d\n", strlen(ab) - 3 > 0, strlen(ab) - 3 < 0);
    printf("%d %d\n", minus < strlen(ab), strlen(ab) > minus);
    printf("%d %d\n", -strlen(ab) > 0, ~strlen(ab) > 100);
    printf("%d %d\n", (strlen(ab) - 3) / 2 > 1000, (strlen(ab) - 3) % 10 < 10);
    printf("%d %d\n", (int)((strlen(ab) - 3) >> 63), (double)(strlen(ab) - 3) > 0);
    printf("%d %d\n", strspn(ab, "a") - 2 > 0, strcspn(ab, "b") - 2 > 0);
    char none;
    printf("%d %d\n", fwrite(ab, 1, 0, stdout) - 1 > 0, fread(&none, 1, 0, stdin) - 1 > 0);
    for (size_t i = 0; i < strlen(ab) - 1; i++) printf("%d ", (int)i);
    for (int i = minus; i < strlen(ab); i++) printf("reached %d\n", i);
    puts("");
    if (strlen("") - 1 < 5) puts("small"); else puts("large");
    double real = strlen(ab) - 3;
    printf("%d\n", real > 1);

    /* int */
    int n = 0;
    printf("%lld\n", wide(sscanf("x", "%d", &n) - 1u));
    printf("%lld\n", wide(sscanf("7", "%d", &n) - 2));
    printf("%d %d\n", sscanf("7", "%d", &n) - 2u > 5, 1);
    return 0;
}
