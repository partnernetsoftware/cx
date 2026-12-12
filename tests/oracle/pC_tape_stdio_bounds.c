#include <stddef.h>
#include <stdio.h>
#include <string.h>

char shared[24] = { 'X' };
static size_t buffer_limit(size_t n) { return n; }

int main(void) {
    char buf[8];
    char one[1];
    int total = snprintf(buf, buffer_limit(sizeof buf), "%zu:%s", sizeof buf, "abcdef");
    int empty = snprintf(NULL, 0, "%.2s %x", "abcdef", 31u);
    int zero = snprintf(one, buffer_limit(sizeof one), "%s", "gone");
    signed char val = (signed char)257;
    int copied = sprintf(buf + 3, "%hhd", val);
    if (copied != 1 || one[0] || empty != 5 || zero != 4 || total != 8) return 1;
    if (strcmp(buf, "8:a1") || strlen(buf) != 4) return 2;
    int written = printf("%s %d %d\n", buf, total, zero);
    if (written != 9 || fflush(stdout)) return 3;
    if (fprintf(stderr, "%.2s\n", "ok!") != 3) return 4;
    if (shared[0] != 'X' || shared[1] != 0) return 6;
    if (snprintf(shared, sizeof shared, "%ld", -9223372036854775807L - 1) != 20) return 7;
    if (strcmp(shared, "-9223372036854775808") || shared[20] != 0) return 8;
    return putchar('!') == '!' ? 0 : 5;
}
