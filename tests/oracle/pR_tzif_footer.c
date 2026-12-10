#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

/* Both TZif blocks have an EST type and one transition at the Unix epoch;
   only the footer describes dates after it. */
static int block(int fd, int wide) {
    unsigned char header[44] = {0};
    unsigned char body[21] = {0};
    int size = wide ? 9 : 5;
    header[0] = 'T'; header[1] = 'Z'; header[2] = 'i'; header[3] = 'f'; header[4] = '3';
    header[23] = 1; header[27] = 1;
    header[35] = 1; header[39] = 1; header[43] = 4;
    body[size] = 255; body[size + 1] = 255;
    body[size + 2] = 185; body[size + 3] = 176;
    body[size + 6] = 'E'; body[size + 7] = 'S'; body[size + 8] = 'T';
    return write(fd, header, 44) == 44 && write(fd, body, size + 12) == size + 12;
}

static int show(const char *label, const char *footer, const long *stamp, int count, char *out_path) {
    char path[] = "/tmp/cx-tzif-XXXXXX";
    int fd = mkstemp(path);
    if (fd < 0) return 1;
    strcpy(out_path, path);
    long n = (long)strlen(footer);
    int ok = block(fd, 0) && block(fd, 1) && write(fd, footer, n) == n;
    if (close(fd) != 0) ok = 0;
    if (ok && setenv("TZ", path, 1) == 0) {
        struct tm refresh = {0};
        refresh.tm_year = 140;
        refresh.tm_mday = 15;
        refresh.tm_isdst = -1;
        mktime(&refresh); /* Refresh libc TZ state before localtime_r. */
        for (int i = 0; i < count; i++) {
            struct tm local;
            time_t t = stamp[i];
            if (!localtime_r(&t, &local)) { ok = 0; break; }
            printf("%s %ld %d-%02d-%02d %02d:%02d:%02d dst=%d\n", label, stamp[i],
                   local.tm_year + 1900, local.tm_mon + 1, local.tm_mday,
                   local.tm_hour, local.tm_min, local.tm_sec, local.tm_isdst);
        }
    } else ok = 0;
    return !ok;
}

int main(void) {
    long north[6] = {-1, 0, 2215061999L, 2215062000L, 2235621599L, 2235621600L};
    long seasons[2] = {2210241600L, 2224756800L};
    long days[2] = {2214129600L, 2214216000L};
    long extended[4] = {2208985200L, 2209003200L, 2209183199L, 2209186800L};
    char paths[8][32];
    int rc = 0;
    for (int i = 0; i < 8; i++) paths[i][0] = 0;
    rc |= show("north", "\nEST5EDT,M3.2.0,M11.1.0\n", north, 6, paths[0]);
    rc |= show("south", "\n<+10>-10<+11>,M10.1.0,M4.1.0/3\n", seasons, 2, paths[1]);
    rc |= show("julian", "\nEST5EDT4,J60/0,J300/0\n", days, 2, paths[2]);
    rc |= show("ordinal", "\nEST5EDT4,59/0,300/0\n", days, 2, paths[3]);
    rc |= show("extended", "\nEST5EDT4,J1/-2,J2/26\n", extended, 4, paths[4]);
    rc |= show("permanent", "\nEST5EDT,0/0,J365/25\n", seasons, 2, paths[5]);
    rc |= show("fixed", "\nUTC0\n", seasons, 2, paths[6]);
    rc |= show("empty", "\n\n", seasons, 2, paths[7]);
    /* Keep all 8 temp files alive until all show() calls finish to avoid glibc __tzfile_read
       (st_dev, st_ino, second-resolution st_mtime) cache collisions on same-second inode reuse. */
    for (int i = 0; i < 8; i++) {
        if (paths[i][0] && unlink(paths[i]) != 0) rc |= 1;
    }
    return rc;
}
