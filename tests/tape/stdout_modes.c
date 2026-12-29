/* C99 7.19.5.6: standard output without a buffer and by lines, seen in the file it goes to. */
#include <stdio.h>
#include <unistd.h>

static long now(void) { return lseek(1, 0, SEEK_CUR); }

static void run(int mode, long *at) {
    setvbuf(stdout, 0, mode, 0);
    printf("ab");
    at[0] = now();
    putchar('c');
    at[1] = now();
    printf("d\ne");
    at[2] = now();
    fflush(stdout);
    at[3] = now();
}

int main(void) {
    char name[64];
    long none[4], rest[4];
    int fd = dup(1);
    snprintf(name, sizeof name, "cx_stdout_modes_%d.txt", getpid());
    if (freopen(name, "w", stdout) != stdout) return 1;
    run(_IONBF, none);
    freopen(name, "w", stdout);
    setbuf(stdout, 0);
    fputs("xyz", stdout);
    rest[0] = now();
    remove(name);
    fflush(stdout);
    dup2(fd, 1);
    printf("%ld %ld %ld %ld %ld\n", none[0], none[1], none[2], none[3], rest[0]);
    return 0;
}
