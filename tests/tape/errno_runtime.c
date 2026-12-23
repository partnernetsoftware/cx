/* The runtime writes errno in the middle of its own work: the value, the result and the end pointer of each
   function must all survive the way errno is found (on macOS a call of __error at each use). */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static int cases, bad;
static void is(const char *what, int got, int want) {
    cases++;
    if (got != want) { bad++; printf("FAIL %s got=%d want=%d\n", what, got, want); }
}

int main(void) {
    int out = dup(1), err = dup(2), r, e;
    char *end, small[4];
    is("start", errno, 0);
    long v = strtol("99999999999999999999x", &end, 10);
    is("strtol", errno, ERANGE);
    is("strtol-value", v == 0x7fffffffffffffffL, 1);
    is("strtol-end", *end, 'x');
    errno = 0;
    strtol("1", 0, 99);
    is("strtol-base", errno, EINVAL);
    errno = 0;
    double d = strtod("1e999x", &end);
    is("strtod", errno, ERANGE);
    is("strtod-value", d > 1e300, 1);
    is("strtod-end", *end, 'x');
    errno = 0;
    is("snprintf", snprintf(small, sizeof small, "%2147483647d%d", 1, 22), -1);
    is("snprintf-errno", errno, EOVERFLOW);
    errno = 0;
    is("close", close(-1), -1);
    is("close-errno", errno, EBADF);
    int null = open("/dev/null", O_RDONLY), sink = open("/dev/null", O_WRONLY);
    dup2(sink, 2);
    errno = 7;
    perror("errno_runtime");
    is("perror", errno, 7);
    dup2(err, 2);
    errno = 5;
    fflush(stdout);
    is("flush-keeps", errno, 5);
    dup2(null, 1); /* open for reading only: the write fails */
    errno = 0;
    printf("x");
    r = fflush(stdout);
    e = errno;
    dup2(out, 1);
    clearerr(stdout);
    is("flush-fails", r, -1);
    is("flush-errno", e, EBADF);
    printf("ERRNO_RUNTIME %s cases=%d\n", bad ? "FAIL" : "PASS", cases);
    return bad != 0;
}
