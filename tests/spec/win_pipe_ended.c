/* An int result of -1 from the C library of Windows fails and returns; nothing may start again.
 *   - a pipe whose reader has ended: the command of popen ends at once, so one of the writes finds the pipe closed;
 *     errno is 22 (EINVAL), which the C library of Windows makes of ERROR_NO_DATA; pclose still gives the exit code;
 *   - a closed and an invalid descriptor for read, write and close;
 *   - strncmp below zero, as a wider integer;
 *   - standard output whose reader has ended: this program again, with the argument "out", on a pipe closed at once.
 *     It exits with 9 when a write fails. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int out(void) {
    usleep(500000);
    for (int i = 0; i < 20000; i++) if (printf("line %d\n", i) < 0) return 9;
    return fflush(stdout) ? 9 : 0;
}

int main(int argc, char **argv) {
    if (argc > 1 && !strcmp(argv[1], "out")) return out();
    int alone = argc > 1 && !strcmp(argv[1], "alone"), fail = 0;
    FILE *f = popen("exit 3", "w");
    if (!f) return 1;
    int put = 0, tries = 0;
    while (tries < 100 && put >= 0) {
        usleep(100000);
        errno = 0;
        put = fputs("line\n", f);
        tries++;
    }
    int why = errno, bad = ferror(f) != 0, rc = pclose(f);
    if (put >= 0 || why != 22 || !bad || rc != 3) { fail++; printf("pipe put=%d errno=%d ferror=%d close=%d\n", put, why, bad, rc); }

    char c = 0;
    int fd = open(argv[0], O_RDONLY);
    if (fd < 0 || close(fd)) { fail++; puts("open"); }
    long long r[5] = {read(fd, &c, 1), write(fd, &c, 1), close(fd), read(999, &c, 1), close(999)};
    for (int i = 0; i < 5; i++) if (r[i] != -1) { fail++; printf("descriptor %d: %lld\n", i, r[i]); }

    long long below = strncmp(argc ? "a" : "b", "b", 1);
    if (below >= 0) { fail++; printf("strncmp: %lld\n", below); }

    if (!alone) {
        char command[1024];
        snprintf(command, sizeof command, "\"%s\" out", argv[0]);
        if (!(f = popen(command, "r"))) return 1;
        rc = pclose(f);
        if (rc != 9) { fail++; printf("standard output close=%d\n", rc); }
    }
    printf("WIN_PIPE_ENDED %s put=%d errno=%d\n", fail ? "FAIL" : "PASS", put, why);
    return fail != 0;
}
