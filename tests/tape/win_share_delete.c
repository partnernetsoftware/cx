#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int fail(int code) {
    fprintf(stderr, "WIN_SHARE_DELETE FAIL code=%d errno=%d\n", code, errno);
    return code;
}

int main(void) {
    const char *tmp = getenv("TEMP");
    if (!tmp || !tmp[0]) tmp = getenv("TMP");
    if (!tmp || !tmp[0]) tmp = ".";
    char p1[256], p2[256], p3[256];
    snprintf(p1, sizeof p1, "%s/cx_share_del_a.tmp", tmp);
    snprintf(p2, sizeof p2, "%s/cx_share_del_b.tmp", tmp);
    snprintf(p3, sizeof p3, "%s/cx_share_del_missing_dir/nofile.tmp", tmp);
    remove(p1);
    remove(p2);

    errno = 0;
    if (open(p3, O_RDONLY, 0) != -1 || errno != ENOENT) return fail(5);
    errno = 0;
    if (fopen(p1, "z") != 0 || errno != EINVAL) return fail(7);

    FILE *f = fopen(p1, "wb");
    if (!f) return fail(1);
    fputs("abc", f);
    fflush(f);
    errno = 0;
    if (open(p1, O_CREAT | O_EXCL | O_RDWR, 0666) != -1 || errno != EEXIST) {
        int e = errno; fclose(f); remove(p1); errno = e; return fail(6);
    }
    int r1 = rename(p1, p2);
    int e1 = errno;
    fclose(f);
    remove(p2);
    remove(p1);
    if (r1 != 0) { errno = e1; return fail(2); }

    int fd = open(p1, O_CREAT | O_TRUNC | O_RDWR, 0666);
    if (fd < 0) return fail(3);
    write(fd, "xyz", 3);
    int r2 = rename(p1, p2);
    int e2 = errno;
    close(fd);
    if (r2 != 0) { remove(p2); remove(p1); errno = e2; return fail(4); }

    FILE *fa = fopen(p2, "ab");
    if (!fa) { remove(p2); return fail(8); }
    fputs("123", fa);
    fflush(fa);
    int r3 = rename(p2, p1);
    int e3 = errno;
    fclose(fa);
    if (r3 != 0) { remove(p2); remove(p1); errno = e3; return fail(9); }

    FILE *fr = fopen(p1, "r+b");
    if (!fr) { remove(p1); return fail(10); }
    char buf[16];
    size_t nr = fread(buf, 1, 6, fr);
    buf[nr] = 0;
    int r4 = rename(p1, p2);
    int e4 = errno;
    fclose(fr);
    remove(p2);
    remove(p1);
    if (nr != 6 || strcmp(buf, "xyz123") != 0) return fail(11);
    if (r4 != 0) { errno = e4; return fail(12); }

    puts("WIN_SHARE_DELETE PASS");
    return 0;
}
