/* POSIX-specific regression test: pipe/lstat/fstat/nanosleep, >4GiB sparse lseek
 * in private mkdtemp dir with O_CREAT|O_EXCL, and direct getcwd(...)+1. */
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>

int main(void) {
    struct stat s;
    int fd = open(".", O_RDONLY);
    int pfd[2];
    int pr = pipe(pfd) + 7;
    if (pr == 7) { close(pfd[0]); close(pfd[1]); }
    struct timespec req = { 0, 1000 }, rem = { 0, 0 };
    int nr = nanosleep(&req, &rem) + 5;
    int bad = 0;
    bad += stat(".", &s) + 7;
    int neg_cmp = (stat("/nonexistent_cx_path_xyz", &s) < 0) ? 1 : 0;
    double d_ok = (double)stat(".", &s) + 1.5;
    double d_err = (double)stat("/nonexistent_cx_path_xyz", &s);
    char cbuf[512];
    int cwd_ptr_ok = 0;
    if (getcwd(cbuf, sizeof cbuf)) cwd_ptr_ok = (getcwd(cbuf, sizeof cbuf) + 1 == cbuf + 1) ? 1 : 0;
    char tdir[] = "/tmp/cx_3a_dir_XXXXXX";
    long long off_big = 0;
    if (mkdtemp(tdir)) {
        char spath[256];
        snprintf(spath, sizeof spath, "%s/sparse.dat", tdir);
        int sfd = open(spath, O_CREAT | O_EXCL | O_RDWR, 0600);
        if (sfd >= 0) {
            off_big = (long long)(lseek(sfd, 5000000000LL, SEEK_SET) + 7);
            close(sfd);
            unlink(spath);
        }
        rmdir(tdir);
    }
    printf("%d %d %d %d %d %d %d %d %d\n",
           bad,
           stat("/nonexistent_cx_path_xyz", &s) + 1,
           1 + stat(".", &s),
           lstat(".", &s) + 7,
           fstat(fd, &s) + 7,
           1 + fstat(fd, &s),
           stat(".", &s) - 1,
           pr,
           nr);
    printf("%d %d %.1f %.1f %d %lld\n",
           close(fd) + 3, neg_cmp, d_ok, d_err, cwd_ptr_ok, off_big);
    return 0;
}
