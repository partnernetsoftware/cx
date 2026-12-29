/* A failing POSIX call returns the int -1; converted to long, long long or unsigned long it
   must keep its value (C11 6.3.1.3).  On Windows these calls go through UCRT imports whose
   32-bit result leaves the high register half unspecified.  Every failure here is an ordinary
   error return (missing path, existing directory), never an invalid descriptor, so no UCRT
   invalid-parameter handler runs. */
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

static int g_fail;

static void ck(const char *name, long v, long long vv, unsigned long uv) {
    if (v == -1 && vv == -1 && uv == (unsigned long)-1 && v < 0) return;
    printf("FAIL %s long=%ld long_long=%lld unsigned_long=%lu\n", name, v, vv, uv);
    g_fail++;
}

int main(void) {
    const char *missing = "cx-import-ret-missing.tmp";
    const char *dir = "cx-import-ret-dir.tmp";
    struct stat st;
    long v; long long vv; unsigned long uv;

    v = open(missing, O_RDONLY); vv = open(missing, O_RDONLY); uv = open(missing, O_RDONLY);
    ck("open", v, vv, uv);
    v = open(missing, O_WRONLY, 0); vv = open(missing, O_WRONLY, 0); uv = open(missing, O_WRONLY, 0);
    ck("open-wronly", v, vv, uv);
    v = unlink(missing); vv = unlink(missing); uv = unlink(missing);
    ck("unlink", v, vv, uv);
    v = rmdir(missing); vv = rmdir(missing); uv = rmdir(missing);
    ck("rmdir", v, vv, uv);
    v = chdir(missing); vv = chdir(missing); uv = chdir(missing);
    ck("chdir", v, vv, uv);
    v = access(missing, 0); vv = access(missing, 0); uv = access(missing, 0);
    ck("access", v, vv, uv);
    v = stat(missing, &st); vv = stat(missing, &st); uv = stat(missing, &st);
    ck("stat", v, vv, uv);
    v = rename(missing, dir); vv = rename(missing, dir); uv = rename(missing, dir);
    ck("rename", v, vv, uv);
    v = chmod(missing, 0644); vv = chmod(missing, 0644); uv = chmod(missing, 0644);
    ck("chmod", v, vv, uv);

    rmdir(dir);
    if (mkdir(dir, 0755) != 0) { printf("FAIL mkdir-setup\n"); return 1; }
    v = mkdir(dir, 0755); vv = mkdir(dir, 0755); uv = mkdir(dir, 0755);
    ck("mkdir-existing", v, vv, uv);
    v = rmdir(dir);
    if (v != 0) { printf("FAIL rmdir-cleanup long=%ld\n", v); g_fail++; }

    /* a successful int result stays exact too */
    int fd = open(dir, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    v = fd;
    if (fd < 0 || v != (long)fd) { printf("FAIL open-success fd=%d long=%ld\n", fd, v); g_fail++; }
    if (fd >= 0) {
        v = write(fd, "ab", 2);
        if (v != 2) { printf("FAIL write long=%ld\n", v); g_fail++; }
        v = isatty(fd); vv = isatty(fd); uv = isatty(fd);
        if (v || vv || uv) { printf("FAIL isatty long=%ld long_long=%lld unsigned_long=%lu\n", v, vv, uv); g_fail++; }
        v = close(fd);
        if (v != 0) { printf("FAIL close long=%ld\n", v); g_fail++; }
    }
    unlink(dir);

    if (g_fail) { printf("IMPORT_RET_SEXT FAIL failed=%d\n", g_fail); return 1; }
    puts("IMPORT_RET_SEXT PASS");
    return 0;
}
