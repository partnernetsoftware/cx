/* mkdtemp, mkstemp, opendir/readdir/closedir, symlink and lstat, with their errno values. The program owns
 * functions named like the Windows calls below the library, which must not reach them. */
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

static int bad, own;
#define CHECK(c) do { if (!(c)) { bad++; printf("line %d errno %d\n", __LINE__, errno); } } while (0)

int FindFirstFileW(int a) { return own += a; }
int FindClose(int a) { return own += a; }
int GetFileAttributesW(int a) { return own += a; }
int CreateFileW(int a) { return own += a; }
int CreateSymbolicLinkW(int a) { return own += a; }

static char root[] = "cxdlXXXXXX";
static char path[8][400];

static char *at(int i, const char *name) {
    snprintf(path[i], sizeof path[i], "%s/%s", root, name);
    return path[i];
}

static int put(const char *name, const char *text) {
    int fd = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (fd < 0) return -1;
    int n = (int)write(fd, text, strlen(text));
    return close(fd) ? -1 : n;
}

struct seen { int dots, files, dirs, links, longest, sum; };

static int scan(const char *name, struct seen *s) {
    DIR *d = opendir(name);
    struct dirent *e;
    memset(s, 0, sizeof *s);
    if (!d) return -1;
    errno = 0;
    while ((e = readdir(d))) {
        int n = (int)strlen(e->d_name);
        if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) { s->dots++; continue; }
        if (e->d_type == 4) s->dirs++;
        else if (e->d_type == 10) s->links++;
        else if (e->d_type == 8) s->files++;
        if (n > s->longest) s->longest = n;
        if (e->d_name[0] == 'n') s->sum += atoi(e->d_name + 1);
    }
    CHECK(errno == 0);
    return closedir(d);
}

int main(void) {
    struct seen s;
    struct stat a, b;
    char name[260], t1[64], t2[64];
    int fd, fd2, i, rc;
    DIR *d;

    CHECK(mkdtemp(root) == root);
    CHECK(!strncmp(root, "cxdl", 4) && strlen(root) == 10 && strcmp(root + 4, "XXXXXX"));
    CHECK(stat(root, &a) == 0 && S_ISDIR(a.st_mode));
    CHECK(scan(root, &s) == 0 && s.dots == 2 && s.files + s.dirs + s.links == 0);

    snprintf(t1, sizeof t1, "%s/t_XXXXXX", root);
    strcpy(t2, t1);
    fd = mkstemp(t1);
    fd2 = mkstemp(t2);
    CHECK(fd >= 0 && fd2 >= 0 && fd != fd2 && strcmp(t1, t2));
    CHECK(write(fd, "a\nb", 3) == 3 && lseek(fd, 0, SEEK_SET) == 0 && read(fd, name, 8) == 3 && name[1] == '\n');
    CHECK(close(fd) == 0 && close(fd2) == 0);
    CHECK(stat(t1, &a) == 0 && a.st_size == 3 && stat(t2, &a) == 0 && a.st_size == 0);
    CHECK(unlink(t1) == 0 && unlink(t2) == 0);
    errno = 0;
    fd = mkstemp(at(0, "none/XXXXXX"));
    CHECK(fd == -1 && errno == ENOENT);

    for (i = 1; i <= 40; i++) {
        snprintf(name, sizeof name, "n%d", i);
        CHECK(put(at(0, name), "x") == 1);
    }
    memset(name, 'l', 200);
    name[200] = 0;
    CHECK(put(at(1, name), "long") == 4);
    CHECK(put(at(2, "\xc3\xa9t\xc3\xa9 1"), "utf8!") == 5);
    CHECK(mkdir(at(3, "sub"), 0700) == 0);
    CHECK(put(at(4, "sub/in"), "1234567") == 7);
    CHECK(symlink("sub", at(5, "todir")) == 0);
    CHECK(symlink("sub/in", at(6, "tofile")) == 0);
    CHECK(symlink("none", at(7, "broken")) == 0);
    CHECK(scan(root, &s) == 0);
    CHECK(s.dots == 2 && s.files == 42 && s.dirs == 1 && s.links == 3 && s.longest == 200 && s.sum == 820);
    CHECK(scan(at(0, "sub/"), &s) == 0 && s.files == 1);
    CHECK(scan(path[5], &s) == 0 && s.files == 1);

    CHECK(lstat(path[5], &a) == 0 && S_ISLNK(a.st_mode) && !S_ISDIR(a.st_mode));
    CHECK(stat(path[5], &b) == 0 && S_ISDIR(b.st_mode) && a.st_dev == b.st_dev);
    CHECK(lstat(path[6], &a) == 0 && S_ISLNK(a.st_mode) && a.st_nlink == 1);
    CHECK(a.st_mtime > 1500000000 && a.st_mtime <= time(0) + 2 && a.st_mtime >= time(0) - 600);
    rc = stat(path[6], &b);
    if (rc || !S_ISREG(b.st_mode) || b.st_size != 7)
        printf("stat tofile rc=%d errno=%d mode=%o size=%lld\n", rc, errno,
               rc ? 0u : (unsigned)b.st_mode, rc ? -1LL : (long long)b.st_size);
    CHECK(rc == 0 && S_ISREG(b.st_mode) && b.st_size == 7);
    CHECK(symlink("tofile", at(0, "chain")) == 0);
    CHECK(lstat(path[0], &a) == 0 && S_ISLNK(a.st_mode));
    CHECK(stat(path[0], &b) == 0 && S_ISREG(b.st_mode) && b.st_size == 7);
    CHECK(put(path[4], "") == 0);
    CHECK(stat(path[0], &b) == 0 && S_ISREG(b.st_mode) && b.st_size == 0);
    CHECK(put(path[4], "1234567") == 7);
    CHECK(unlink(path[0]) == 0);
    CHECK(lstat(path[7], &a) == 0 && S_ISLNK(a.st_mode));
    errno = 0;
    CHECK(stat(path[7], &a) == -1 && errno == ENOENT);
    CHECK(lstat(path[4], &a) == 0 && S_ISREG(a.st_mode) && a.st_size == 7);
    CHECK(lstat(path[3], &a) == 0 && S_ISDIR(a.st_mode));
    errno = 0;
    CHECK(lstat(at(0, "none"), &a) == -1 && errno == ENOENT);
    errno = 0;
    CHECK(symlink("sub", path[5]) == -1 && errno == EEXIST);
    errno = 0;
    CHECK(symlink("sub", at(0, "none/x")) == -1 && errno == ENOENT);

    errno = 0;
    d = opendir(at(0, "none"));
    CHECK(!d && errno == ENOENT);
    errno = 0;
    d = opendir(path[4]);
    CHECK(!d && errno == ENOTDIR);
    errno = 0;
    d = opendir("");
    CHECK(!d && errno == ENOENT);

    for (i = 1; i <= 40; i++) {
        snprintf(name, sizeof name, "n%d", i);
        CHECK(unlink(at(0, name)) == 0);
    }
    CHECK(unlink(path[1]) == 0 && unlink(path[2]) == 0 && unlink(path[4]) == 0);
    CHECK(unlink(path[6]) == 0 && unlink(path[7]) == 0);
    rc = unlink(path[5]);
    if (rc) rc = rmdir(path[5]); /* Windows removes a directory link as a directory */
    CHECK(rc == 0);
    CHECK(rmdir(path[3]) == 0 && rmdir(root) == 0);
    CHECK(own == 0);
    CHECK(FindFirstFileW(1) + FindClose(1) + GetFileAttributesW(1) + CreateFileW(1) + CreateSymbolicLinkW(1) == 15);
    printf("dir link family failed %d\n", bad);
    return bad != 0;
}
