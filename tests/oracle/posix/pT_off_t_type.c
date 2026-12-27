/* POSIX: off_t is long on Linux and long long on macOS. The type of lseek, of the members that have it and of its
 * pointers is the same one, with and without a declaration, evaluated or not. */
#include <stdio.h>
#ifndef _WIN32 /* Windows has another off_t */
#include <fcntl.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#define KIND(e) _Generic((e), int: 1, long: 2, long long: 3, unsigned long: 4, unsigned long long: 5, default: 9)
#define SAME(e) _Generic((e), off_t: 1, default: 0)

static off_t twice(off_t n) { return n * 2; }

int main(void) {
    struct stat s;
    struct flock lock;
    off_t at = 5, *p = &at, row[2] = {1, 2};
    __typeof__(lseek(0, 0, SEEK_CUR)) copy = 7;
    printf("%d %d %d %d\n", KIND(at), KIND(at + 1), KIND((off_t)1), KIND(-at));
    printf("%d %d %d %d\n", KIND(*p), KIND(row[1]), KIND(twice(at)), KIND(1 ? 0 : at));
    printf("%d %d %d\n", KIND(lseek(0, 0, SEEK_CUR)), KIND(lseek(0, 0, SEEK_CUR) + 1), KIND(copy));
    printf("%d %d %d %d\n", SAME(lseek(0, 0, SEEK_CUR)), SAME(s.st_size), SAME(lock.l_start), SAME(lock.l_len));
    printf("%d %d\n", _Generic(p, off_t *: 1, default: 0), _Generic(&s.st_size, off_t *: 1, default: 0));
    printf("%d %d %d\n", KIND(atoll("1")), KIND(strtoll("1", 0, 0)), KIND(strtoull("1", 0, 0)));

    char name[] = "/tmp/cx-off-t.XXXXXX";
    int fd = mkstemp(name);
    if (fd < 0 || write(fd, "0123456789", 10) != 10) return 1;
    unlink(name);
    at = lseek(fd, -3, SEEK_CUR);
    printf("%lld %lld %d\n", (long long)at, (long long)lseek(fd, 5000000000, SEEK_SET), lseek(fd, -1, SEEK_SET) == -1);
    if (fstat(fd, &s)) return 1;
    printf("%lld %lld\n", (long long)s.st_size, (long long)twice(copy));
    return 0;
}
#else
int main(void) { return 0; }
#endif
