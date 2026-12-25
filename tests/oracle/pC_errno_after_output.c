// covers: C99-7.19
/* Output that succeeds leaves errno alone, the first one too: the message comes before the reason. */
#include <errno.h>
#include <stdio.h>

int main(void) {
    errno = 0;
    FILE *f = fopen("pC_errno_after_output.none", "r");
    printf("open: %s\n", f ? "yes" : "no");
    int first = errno;
    puts("reason:");
    printf("%d %d\n", first == ENOENT, errno == ENOENT);
    return 0;
}
