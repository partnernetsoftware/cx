#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

/* remove(), rename() over an existing file, and ftruncate(): the file-system calls an embedded
   database needs to delete, replace and shrink its files. The reference build and every cx
   backend and target must print the same lines. */
static const char *a = "pT_frt_a.tmp", *b = "pT_frt_b.tmp";

static long size_of(const char *p) {
    FILE *f = fopen(p, "rb");
    if (!f) return -1;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fclose(f);
    return n;
}

static void put(const char *p, const char *s) {
    FILE *f = fopen(p, "wb");
    if (f) { fputs(s, f); fclose(f); }
}

int main(void) {
    remove(a); remove(b);
    put(a, "hello");
    printf("remove=%d\n", remove(a));
    errno = 0;
    printf("gone=%d\n", fopen(a, "rb") == 0);
    printf("fopen-missing-enoent=%d\n", errno == ENOENT);
    errno = 0;
    printf("remove-missing=%d\n", remove(a) != 0);
    printf("remove-missing-enoent=%d\n", errno == ENOENT);
    errno = 0;
    printf("rename-missing=%d\n", rename(a, b) != 0);
    printf("rename-missing-enoent=%d\n", errno == ENOENT);

    put(a, "new contents");
    put(b, "old");
    printf("rename=%d\n", rename(a, b));
    printf("src-gone=%d\n", fopen(a, "rb") == 0);
    printf("dst-size=%ld\n", size_of(b));

    int fd = open(b, O_RDWR);
    printf("open=%d\n", fd >= 0);
    printf("ftruncate=%d\n", ftruncate(fd, 5));
    close(fd);
    printf("size-after=%ld\n", size_of(b));
    fd = open(b, O_RDWR);
    printf("grow=%d\n", ftruncate(fd, 9));
    close(fd);
    printf("size-grown=%ld\n", size_of(b));
    remove(b);
    printf("cleanup=%d\n", fopen(b, "rb") == 0);
    return 0;
}
