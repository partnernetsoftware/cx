/* Starts itself as the child of cx_runv_timeout; run by tools/check-runv-native.cx. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

static int fail(const char *what, int rc, size_t n) {
    printf("RUNV_SELF FAIL %s rc=%d n=%d\n", what, rc, (int)n);
    return 1;
}

int main(int argc, char **argv) {
    if (argc > 1) {
        if (!strcmp(argv[1], "out")) { printf("one two\n"); return 7; }
        if (!strcmp(argv[1], "err")) { fprintf(stderr, "to stderr\n"); return 0; }
        if (!strcmp(argv[1], "tail")) {
            char block[1024];
            memset(block, 'x', sizeof block);
            for (int i = 0; i < 200; i++)
                if (fwrite(block, 1, sizeof block, stdout) != sizeof block) return 4;
            printf("\nFAIL\n");
            return 7;
        }
        if (!strcmp(argv[1], "slow")) { struct timespec d = {8, 0}; nanosleep(&d, 0); return 0; }
        return 3;
    }
    char *out = 0;
    size_t n = 0;
    char *a[] = {argv[0], "out", 0};
    int rc = cx_runv_timeout(a, 10, &out, &n);
    if (rc != 7 || n != 8 || !out || strcmp(out, "one two\n")) return fail("out", rc, n);
    free(out);
    char *b[] = {argv[0], "err", 0};
    rc = cx_runv_timeout(b, 0, &out, &n);
    if (rc || n != 10 || !out || strcmp(out, "to stderr\n")) return fail("err", rc, n);
    free(out);
    char *tail[] = {argv[0], "tail", 0};
    rc = cx_runv_timeout(tail, 10, &out, &n);
    if (rc != 7 || !out || n != 204806 || strcmp(out + 204800, "\nFAIL\n"))
        return fail("tail", rc, n);
    for (size_t i = 0; i < 204800; i++)
        if (out[i] != 'x') return fail("prefix", rc, i);
    free(out);
    char *c[] = {argv[0], "slow", 0};
    long t0 = (long)time(0);
    rc = cx_runv_timeout(c, 1, &out, &n);
    long took = (long)time(0) - t0;
    if (rc != 124 || took > 6) return fail("limit", rc, (size_t)took);
    free(out);
    rc = cx_runv_timeout(a, 10, 0, 0);
    if (rc != 7) return fail("no-capture", rc, 0);
    rc = cx_runv_timeout(0, 1, &out, &n);
    if (rc != -1 || out || n) return fail("no-argv", rc, n);
    printf("RUNV_SELF PASS\n");
    return 0;
}
