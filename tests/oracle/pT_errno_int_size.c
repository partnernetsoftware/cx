/* errno is an int: its size, its neighbours when copied by size, and the
 * value kept by every kind of store. */
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
struct Log { int code; int next; };
static struct Log box = { 1, 2 };

static int fail(void) { errno = 0; return close(-1); }
static void put(int *p, int v) { *p = v; }

int main(void) {
    struct Log a = { 1, 2 };
    int row[3] = { 7, 8, 9 }, *p = &errno, old;
    long wide;
    __typeof__(errno) same[2] = { 3, 4 };
    printf("%d %d %d %d ", (int)sizeof errno, (int)sizeof(errno), (int)sizeof(errno + 0), (int)sizeof(errno = 1));
    printf("%d %d %d\n", (int)sizeof(&errno), (int)sizeof(*&errno), (int)sizeof same);
    printf("%d\n", _Generic(errno, int: 1, long: 2, default: 3));
    errno = 5;
    memcpy(&a.code, &errno, sizeof errno);
    memcpy(&row[1], &errno, sizeof errno);
    memcpy(&box.code, &errno, sizeof(errno));
    printf("%d %d %d %d %d %d %d\n", a.code, a.next, row[0], row[1], row[2], box.code, box.next);
    old = 34;
    memcpy(&errno, &old, sizeof errno);
    printf("%d\n", errno);
    memset(&errno, 0, sizeof errno);
    printf("%d\n", errno);
    errno = -1; wide = errno;
    printf("%ld %d %d\n", wide, errno < 0, errno == -1);
    *p = -2; wide = errno;
    printf("%ld %d\n", wide, errno < 0);
    put(&errno, -3);
    printf("%d %d\n", errno, *p);
    wide = 4294967301L; errno = (int)wide;
    printf("%d %d\n", errno, errno == 5);
    old = errno++; printf("%d %d ", old, errno);
    old = --errno; printf("%d %d\n", old, errno);
    errno += 10; errno -= 3; errno *= 4; errno /= 3; errno %= 9; errno <<= 4; errno |= 3; errno ^= 1; errno &= 126; errno >>= 1;
    printf("%d\n", errno);
    errno = 0; errno--; wide = errno; printf("%ld ", wide);
    wide = errno += -1; printf("%ld ", wide);
    wide = errno = -7; printf("%ld ", wide);
    wide = errno ? errno : 1; printf("%ld ", wide);
    wide = (long)errno * 2; printf("%ld %g\n", wide, (double)errno);
    errno = -9;
    old = fail();
    printf("%d %d ", old, errno == EBADF);
    errno = -9;
    old = close(-1);
    printf("%d %d %d\n", old, *p == EBADF, errno > 0);
    { int errno_copy = errno; int saved = errno; errno = 0; errno = saved; printf("%d %d\n", errno == errno_copy, !errno); }
    return 0;
}
