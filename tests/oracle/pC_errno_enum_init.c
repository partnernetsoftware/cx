/* errno names as enumerator initializers (cx-pkgs proxy.ss): every name must resolve on Tape, including
 * ETIME, which the Tape errno table lacked. */
#include <errno.h>
#include <stdio.h>

enum {
    ERR_NONE = 0,
    ERR_BAD = -EBADMSG,
    ERR_REPLAY = -EEXIST,
    ERR_CLOCK_SKEW = -ETIME,
    ERR_OVERFLOW = -EOVERFLOW
};

int main(void) {
    printf("%d %d %d %d %d\n", ERR_NONE, ERR_BAD, ERR_REPLAY, ERR_CLOCK_SKEW, ERR_OVERFLOW);
    return 0;
}
