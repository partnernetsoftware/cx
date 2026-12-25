/* fchown, chown and lchown, and pread and pwrite: success, the unchanged file offset, and errno. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static void show(const char *what, int rc) { printf("%s %d %d\n", what, rc, rc ? errno : 0); }

int main(void) {
    const char *tmp = getenv("TMPDIR");
    if (!tmp || !*tmp) tmp = "/tmp";
    char dir[512], path[544], link[544], missing[544], b[8];
    int len = snprintf(dir, sizeof dir, "%s/cx-fd-owner-%d", tmp, (int)getpid());
    if (len < 0 || len >= (int)sizeof dir || mkdir(dir, 0700)) {
        puts("OPEN_FAIL");
        return 125; /* oracle infrastructure failure, never matching output */
    }
    snprintf(path, sizeof path, "%s/data", dir);
    snprintf(link, sizeof link, "%s/link", dir);
    snprintf(missing, sizeof missing, "%s/cx-no-such-file", dir);
    struct stat st;
    unsigned int uid = getuid(), gid = getgid();
    long long n;
    int fd = open(path, O_RDWR | O_CREAT | O_TRUNC, 0600), i;
    if (fd < 0) { rmdir(dir); puts("OPEN_FAIL"); return 125; }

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
    i = lchown(missing, uid, gid);
    printf("lchown missing %d %d\n", i, errno == ENOENT);
    int failed = fstat(fd, &st);
    if (!failed) printf("owner %d %d\n", st.st_uid == uid, st.st_gid == gid);
    int cleanup = close(fd);
    if (unlink(link)) cleanup = 1;
    if (unlink(path)) cleanup = 1;
    if (rmdir(dir)) cleanup = 1;
    return cleanup ? 125 : failed ? 2 : 0;
}
