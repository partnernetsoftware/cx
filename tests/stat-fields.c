/* Compare the same file and synthetic high bits with the target system compiler. */
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

static long uid_field(struct stat *p) { return p->st_uid; }
static long mode_field(struct stat *p) { return p->st_mode; }
static void report(struct stat *p) {
    printf("%ld %ld %ld %ld %ld %ld %ld\n", mode_field(p), uid_field(p),
           (long)p->st_gid, (long)p->st_nlink, (long)p->st_size,
           (long)p->st_blksize, (long)p->st_blocks);
}

int main(void) {
    struct stat s;
    int fd = open("tests/stat-fields.c", O_RDONLY);
    if (fd < 0 || fstat(fd, &s) != 0 || close(fd) != 0) return 2;
    report(&s);
    printf("%d %d %ld %ld\n", s.st_uid == geteuid(), S_ISREG(s.st_mode) != 0,
           (long)s.st_uid, (long)s.st_mode);
    memset(&s, 0, sizeof s);
    s.st_mode = 0x8180u;
    s.st_uid = 0x80000001u;
    s.st_gid = 0;
    report(&s);
    s.st_gid = 0xffffffffu;
    s.st_nlink = 0x8001u;
    s.st_size = -2;
    s.st_blksize = -3;
    s.st_blocks = -4;
    report(&s);
    printf("%ld %ld %ld\n", (long)s.st_uid, (long)s.st_gid, (long)s.st_mode);
    return 0;
}
