/* errno after a failed call is the one of that call, also when stdio finds the error later, and formatted
 * output that is too long reports the target's EOVERFLOW.  Windows Tape gave 1 for every failed stdio write
 * and 75 (Linux' number) for EOVERFLOW, which is 132 there. */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    char *end;
    errno = 0;
    int r = (int)write(77, "x", 1);
    printf("write %d %d\n", r, errno == EBADF);
    errno = 0;
    r = snprintf(0, 0, "%2147483647d%d", 1, 22);
    printf("overflow %d %d\n", r, errno == EOVERFLOW);
    errno = 0;
    unsigned long v = strtoul("99999999999999999999999z", &end, 10);
    printf("range %d %d %c\n", v == (unsigned long)-1, errno == ERANGE, *end);
    errno = 0;
    double d = strtod("1e999k", &end);
    printf("range %d %d %c\n", d > 1e300, errno == ERANGE, *end);
    int *p = &errno;
    *p = 5;
    errno++;
    printf("%d\n", *p == 6 && errno == 6);
    fflush(stdout);
    close(1); /* the last check: only the exit code can tell */
    errno = 0;
    r = printf("lost"); /* the call that writes reports the error: this one or fflush */
    if (r >= 0) r = fflush(stdout);
    return r < 0 && errno == EBADF ? 0 : 1;
}
