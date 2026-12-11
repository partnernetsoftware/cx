// covers: CX-S-2
#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    char small[8];
    memset(small, '!', sizeof small);
    int measure = snprintf(0, 0, "%.2f:%.*s:%%", 1.25, 3, "abcd");
    int zero = snprintf(small, 0, "%08x", 0x3aU);
    int untouched = small[0] == '!';
    int trunc = snprintf(small, 5, "%.2f:%.*s:%%", 1.25, 3, "abcd");
    printf("size %d %d %d %d [%s] tail=%c\n", measure, zero, untouched, trunc, small, small[5]);
    int one = snprintf(small, 1, "abc");
    printf("one %d %d\n", one, (int)small[0]);
    int empty = snprintf(small, sizeof small, "%s", "");
    printf("empty %d %d\n", empty, (int)small[0]);
    printf("wide %zu %zx %td %jd %ju\n", (size_t)0x100000001UL, (size_t)0x100000002UL,
           (ptrdiff_t)-4294967297L, (intmax_t)LONG_MIN, (uintmax_t)ULONG_MAX);
    printf("ll %lld %llu %llx\n", LLONG_MIN, ULLONG_MAX, 0xFEDCBA9876543210ULL);
    printf("text [%08x][%-6s][%.*s][%.2f][%%]\n", 0x3aU, "xy", 3, "abcd", 1.25);
    printf("pointer [%p][%p][%018p]\n", (void *)(uintptr_t)0x1234, (void *)0, (void *)(uintptr_t)0x1234);
    printf("precision [%08.4x][%.0d][%#.0o][%#.0x][%08.*d][%.*s]\n", 0x3aU, 0, 0U, 0U, 4, 12, -1, "abc");
    printf("flags [%+08d][% 06d][%#08o][%#08x][%0*d]\n", -12, 12, 8U, 0x3aU, -6, 12);
    const char *too_wide = "%2147483648d";
    errno = 0;
    int over = snprintf(0, 0, too_wide, 1);
    int format_errno = errno;
    printf("overflow %d %d\n", over, format_errno == EOVERFLOW);
    int large = printf("%05000d\n", 7);
    printf("stream count %d\n", large);
    return 0;
}
