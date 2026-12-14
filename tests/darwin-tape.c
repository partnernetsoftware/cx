#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static unsigned char block[65537];
static int seed = 17;
static int step(int x) { return x * 3 + seed; }
static int (*fn)(int) = step;
static long sum(int n) { return n ? n + sum(n - 1) : 0; }

int main(int argc, char **argv) {
    if (argc != 2 || strcmp(argv[1], "darwin")) return 10;
    if (sizeof(struct stat) != 144 || block[65536] || fn(5) != 32) return 11;
    block[65536] = 73;
    long n = sum(200);
    if (n != 20100 || !getenv("PATH") || getpid() <= 0) return 12;
    printf("tape=%d:%d:%ld:%s\n", fn(5), block[65536], n, argv[1]);
    return 0;
}
