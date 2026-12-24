/* fchown, chown and lchown, and pread and pwrite: success, the unchanged file offset, and errno. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static void show(const char *what, int rc) { printf("%s %d %d\n", what, rc, rc ? errno : 0); }

int main(void) {
    char path[64], link[64], b[8];
    struct stat st;
    unsigned int uid = getuid(), gid = getgid();
    long long n;
    int fd, i;
    snprintf(path, sizeof path, "cx_oracle_fd_owner_%d.dat", (int)getpid());
    snprintf(link, sizeof link, "%s.link", path);
    fd = open(path, O_RDWR | O_CREAT | O_TRUNC, 0600);
    if (fd < 0) { puts("OPEN_FAIL"); return 1; }

    n = pwrite(fd, "0123456789", 10, 0);
    printf("pwrite %lld", n);
    n = pwrite(fd, "xy", 2, 4);
    printf(" %lld", n);
    n = lseek(fd, 0, SEEK_CUR);
    printf(" at %lld\n", n);
    for (i = 0; i < 3; i++) {
        static const int at[] = {3, 8, 100};
        memset(b, 0, sizeof b);
        n = pread(fd, b, 5, at[i]);
        printf("pread %lld [%s]", n, b);
        n = lseek(fd, 0, SEEK_CUR);
        printf(" at %lld\n", n);
    }
    n = pwrite(fd, "end", 3, 5000000000LL);
    memset(b, 0, sizeof b);
    printf("far %lld", n);
    n = pread(fd, b, 7, 4999999999LL);
    printf(" %lld %d [%s]\n", n, b[0], b + 1);
    n = pread(fd, b, 1, -1);
    printf("negative %lld %d\n", n, errno == EINVAL);
    n = pread(-1, b, 1, 0);
    printf("closed %lld %d", n, errno == EBADF);
    n = pwrite(-1, b, 1, 0);
    printf(" %lld %d\n", n, errno == EBADF);

    show("fchown", fchown(fd, uid, gid));
    show("fchown keep", fchown(fd, -1, -1));
    show("chown", chown(path, uid, -1));
    show("symlink", symlink("cx-no-such-file", link));
    show("lchown", lchown(link, -1, gid));
    i = chown(link, uid, gid);
    printf("chown follows %d %d\n", i, errno == ENOENT);
    i = fchown(-1, 0, 0);
    printf("fchown closed %d %d\n", i, errno == EBADF);
    i = lchown("cx-no-such-file", uid, gid);
    printf("lchown missing %d %d\n", i, errno == ENOENT);
    if (fstat(fd, &st)) return 2;
    printf("owner %d %d\n", st.st_uid == uid, st.st_gid == gid);
    close(fd);
    unlink(link);
    unlink(path);
    return 0;
}
