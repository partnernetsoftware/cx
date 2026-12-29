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

int main(int argc, char **argv) {
    int is_tape = argc >= 2 && strcmp(argv[1], "tape") == 0;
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

    /* An extended \\?\ path of more than 1023 characters is created, written, renamed, read back and removed, as in the C
     * runtime (ENAMETOOLONG is refused). */
    int long_checked = 0;
    if (tmp[0] && tmp[1] == ':') {
        char base[1400];
        snprintf(base, sizeof base, "\\\\?\\%s", tmp);
        for (size_t i = 4; base[i]; i++) if (base[i] == '/') base[i] = '\\';
        char seg[185];
        memset(seg, 'd', 180);
        seg[180] = 0;
        char dirs[6][1400];
        int ndirs = 0;
        for (int i = 0; i < 6; i++) {
            size_t bl = strlen(base);
            if (bl + 182 >= sizeof base) break;
            snprintf(base + bl, sizeof base - bl, "\\%s%d", seg, i);
            strcpy(dirs[ndirs], base);
            if (mkdir(dirs[ndirs], 0777) == 0) ndirs++;
            else break;
        }
        if (ndirs == 6) {
            char lpath[1500];
            snprintf(lpath, sizeof lpath, "%s\\f.tmp", base);
            if (strlen(lpath) > 1024) {
                errno = 0;
                int lfd = open(lpath, O_CREAT | O_TRUNC | O_RDWR, 0666);
                if (lfd < 0) {
                    int le = errno;
                    for (int i = ndirs - 1; i >= 0; i--) rmdir(dirs[i]);
                    errno = le;
                    return fail(14);
                }
                write(lfd, "longok", 6);
                close(lfd);
                char lnew[1500];
                snprintf(lnew, sizeof lnew, "%s\\g.tmp", base);
                if (rename(lpath, lnew) != 0) {
                    int le = errno;
                    remove(lpath);
                    for (int i = ndirs - 1; i >= 0; i--) rmdir(dirs[i]);
                    errno = le;
                    return fail(15);
                }
                strcpy(lpath, lnew);
                int rfd = open(lpath, O_RDONLY, 0);
                char lbuf[16] = {0};
                if (rfd < 0 || read(rfd, lbuf, 6) != 6 || strcmp(lbuf, "longok") != 0) {
                    if (rfd >= 0) close(rfd);
                    remove(lpath);
                    for (int i = ndirs - 1; i >= 0; i--) rmdir(dirs[i]);
                    return fail(13);
                }
                close(rfd);
                if (remove(lpath) != 0 || access(lpath, 0) == 0) return fail(17);
                FILE *lf = fopen(lpath, "wb");
                if (!lf || fclose(lf) || unlink(lpath) != 0) return fail(18);
                long_checked = 1;
            }
        }
        for (int i = ndirs - 1; i >= 0; i--) rmdir(dirs[i]);
    }
    if (!long_checked) return fail(16);

    printf("WIN_SHARE_DELETE PASS long_checked=%d mode=%s\n", long_checked, is_tape ? "tape" : "default");
    return 0;
}
