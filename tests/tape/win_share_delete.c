#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    const char *tmp = getenv("TEMP");
    if (!tmp || !tmp[0]) tmp = getenv("TMP");
    if (!tmp || !tmp[0]) tmp = ".";
    char p1[256], p2[256], p3[256];
    snprintf(p1, sizeof p1, "%s/cx_share_del_a.tmp", tmp);
    snprintf(p2, sizeof p2, "%s/cx_share_del_b.tmp", tmp);
    snprintf(p3, sizeof p3, "%s/cx_share_del_missing_dir/nofile.tmp", tmp);

    errno = 0;
    if (open(p3, O_RDONLY, 0) != -1 || errno != ENOENT) return 5;

    FILE *f = fopen(p1, "wb");
    if (!f) return 1;
    fputs("abc", f);
    fflush(f);
    errno = 0;
    if (open(p1, O_CREAT | O_EXCL | O_RDWR, 0666) != -1 || errno != EEXIST) {
        fclose(f);
        remove(p1);
        return 6;
    }
    int r1 = rename(p1, p2);
    fclose(f);
    remove(p2);
    remove(p1);
    if (r1 != 0) return 2;

    int fd = open(p1, O_CREAT | O_TRUNC | O_RDWR, 0666);
    if (fd < 0) return 3;
    write(fd, "xyz", 3);
    int r2 = rename(p1, p2);
    close(fd);
    remove(p2);
    remove(p1);
    if (r2 != 0) return 4;

    puts("WIN_SHARE_DELETE PASS");
    return 0;
}
