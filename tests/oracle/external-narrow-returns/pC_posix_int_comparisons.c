/* An int failure converts to UINT_MAX against unsigned int, but not against
 * unsigned long long. A sign-extended register alone cannot distinguish them. */
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

#define CHECK(name, call) do { \
    int saved = (call); \
    int negative = (call) < 0; \
    int equal = (call) == 4294967295u; \
    int above = 4294967294u < (call); \
    int wide = (call) == 4294967295ULL; \
    printf("%s %d %d %d %d %d\n", name, saved, negative, equal, above, wide); \
    failed += saved != -1 || !negative || !equal || !above || wide; \
} while (0)

int main(void) {
    int failed = 0;
    CHECK("close", close(99));
    CHECK("open", open("", O_RDONLY));
    CHECK("access", access("", 0));
    CHECK("unlink", unlink(""));
    CHECK("chdir", chdir(""));
    CHECK("rmdir", rmdir(""));
#ifndef _WIN32
    CHECK("dup", dup(-1));
    /* Unlike dup, read returns ssize_t: -1 is not UINT_MAX on LP64. */
    char byte;
    if (read(-1, &byte, 1) == 4294967295u) failed++;
#endif
    return failed;
}
