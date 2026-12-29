/* oracle: a write that the system refuses is reported and ends.  The descriptor under each stream is closed, so no
 * byte is written: the call that writes or the fflush after it fails.  The exit status counts the calls that lost
 * the failure, as standard output is one of the streams. */
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define NAME "cx_refused_write_ends.tmp"

static char block[20000];

static int lost(FILE *f, int failed) {
    int flushed = fflush(f);
    clearerr(f);
    return !(failed || flushed < 0);
}

/* The descriptors below 64 that are open on a file, one bit for each. */
static unsigned long long opened(void) {
    unsigned long long set = 0;
    for (int fd = 0; fd < 64; fd++) if (lseek(fd, 0, SEEK_CUR) >= 0) set |= 1ULL << fd;
    return set;
}

int main(void) {
    unsigned long long before = opened();
    FILE *f = fopen(NAME, "wb");
    int n = 0;
    if (!f) return 100;
    unsigned long long added = opened() ^ before;
    int fd = 0;
    if (!added) return 101;
    while (!(added >> fd & 1)) fd++;
    if (close(fd)) return 102;
    if (opened() != before) return 103;    /* fd was not the descriptor of f */
    memset(block, 'x', sizeof block);
    n += lost(f, fputs("text", f) < 0);
    n += lost(f, fputc('t', f) < 0);
    n += lost(f, fwrite(block, 1, sizeof block, f) != sizeof block);
    remove(NAME);
    printf("%d\n", n);
    fflush(stdout);
    if (close(1)) return 104;
    n += lost(stdout, puts("text") < 0);
    return n;
}
