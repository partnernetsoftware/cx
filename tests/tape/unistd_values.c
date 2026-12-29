#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <unistd.h>

typedef int (*path_fn)(const char *);
static path_fn paths[] = {chdir, &unlink, rmdir};
static int (*const descriptors[])(int) = {&close, fsync};
static int (*const allowed)(const char *, int) = access;
static long (*const input)(int, void *, unsigned long) = read;
static long (*const output)(int, const void *, unsigned long) = write;
static int (*const truncate_to)(int, long) = ftruncate;
static long (*const seek_to)(int, long, int) = lseek;
static int apply(path_fn op) { return op("."); }
int main(void) {
    int (*p)(const char *) = chdir;
    int (*pid)(void) = getpid;
    static path_fn local = &chdir;
    char byte;
    printf("%d %d %d %d\n", p == paths[0], local == p, apply(chdir), allowed(".", 0));
    p = &unlink;
    printf("%d %d %d %d\n", p == paths[1], paths[1] != paths[2], pid() > 0, descriptors[0](-1) == -1);
    printf("%d %d %d %d %d\n", input(-1, &byte, 1) == -1, output(-1, ".", 1) == -1,
           truncate_to == ftruncate, seek_to == lseek, descriptors[1] == fsync);
    return 0;
}
