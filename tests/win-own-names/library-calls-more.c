/* KI-154-N6, N7 for the other names the library used: a program may define any of them for itself,
 * and the library's own calls must not reach them.  Tape only (win default has no ftruncate).
 * Exit 0 on success. */
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>

static int hits;
long _lseeki64(int fd, long off, int w) { (void)fd; (void)off; (void)w; hits++; return 0; }
int _chsize_s(int fd, long n) { (void)fd; (void)n; hits++; return 0; }
int _commit(int fd) { (void)fd; hits++; return 0; }
long _spawnv(int mode, const char *p, char **a) { (void)mode; (void)p; (void)a; hits++; return 3; }
int _wrmdir(const void *p) { (void)p; hits++; return 0; }
long _time64(long *p) { (void)p; hits++; return 0; }
int _wopen(const void *p, int flags, int mode) { (void)p; (void)flags; (void)mode; hits++; return -1; }

int main(void) {
    char b[8];
    int fd = open("own-more.tmp", O_CREAT | O_RDWR | O_TRUNC, 0644);
    if (fd < 0 || write(fd, "abcd", 4) != 4) return 1;
    if (lseek(fd, 1, SEEK_SET) != 1) return 2;
    if (ftruncate(fd, 2) != 0 || lseek(fd, 0, SEEK_END) != 2) return 3;
    if (fsync(fd) != 0) return 4;
    errno = 0;
    if (fsync(9999) != -1) return 5; /* Wine leaves errno alone here */
    if (close(fd) != 0 || unlink("own-more.tmp") != 0) return 6;
    errno = 0;
    if (rmdir("no/such/dir") != -1 || errno != ENOENT) return 7;
    if (time(0) < 1000000000L) return 8;
    FILE *t = tmpfile();
    if (!t || fputs("x", t) < 0 || fseek(t, 0, SEEK_SET) || fread(b, 1, 1, t) != 1 || fclose(t)) return 9;
    char *av[] = {"nothing", 0};
    errno = 0;
    if (execv("no/such.exe", av) != -1 || errno != ENOENT) return 10;
    return hits ? 11 : 0;
}
