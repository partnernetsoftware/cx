/* readlinkat: a whole and a short read, a directory descriptor, errno, and the function as a value. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

typedef ssize_t (*Reader)(int, const char *, char *, size_t);
static Reader table[] = {readlinkat, &readlinkat};

static void show(const char *what, ssize_t n, const char *b) {
    printf("%s %ld %d %.*s\n", what, (long)n, n < 0 ? errno : 0, n < 0 ? 0 : (int)n, b);
}

int main(void) {
    char b[32];
    char link[32];
    snprintf(link, sizeof link, "readlinkat-%d.tmp", (int)getpid());
    memset(b, '#', sizeof b);
    if (symlink("some/target", link)) return 1;
    show("whole", readlinkat(AT_FDCWD, link, b, sizeof b), b);
    printf("after %c\n", b[11]);
    memset(b, '#', sizeof b);
    show("short", readlinkat(AT_FDCWD, link, b, 4), b);
    printf("after %c\n", b[4]);
    int dir = open(".", O_RDONLY | O_DIRECTORY);
    show("in a directory", readlinkat(dir, link, b, sizeof b), b);
    close(dir);
    for (int i = 0; i < 2; i++) show("by address", table[i](AT_FDCWD, link, b, sizeof b), b);
    Reader local = readlinkat;
    show("no such name", local(AT_FDCWD, "no-such-name", b, sizeof b), b);
    show("closed directory", readlinkat(dir, link, b, sizeof b), b);
    show("not a link", readlinkat(AT_FDCWD, ".", b, sizeof b), b);
    unlink(link);
    printf("%d %d\n", (int)sizeof(readlinkat(AT_FDCWD, link, b, 1)), (1 ? readlinkat(AT_FDCWD, link, b, 1) : 0u) < 0);
    return 0;
}
