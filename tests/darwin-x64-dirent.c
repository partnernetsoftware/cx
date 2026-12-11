/* A real directory spanning multiple XNU getdirentries64 buffers. */
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    DIR *dir = opendir("tests/oracle");
    if (!dir) { fprintf(stderr, "DARWIN_X64_DIRENT FAIL open errno=%d\n", errno); return 1; }
    int count = 0, lenmods = 0, enums = 0;
    errno = 0;
    struct dirent *entry;
    while ((entry = readdir(dir))) {
        const char *name = entry->d_name;
        size_t len = strlen(name);
        if (len != entry->d_namlen || entry->d_reclen <= len + 21) return 2;
        if (len > 2 && name[len - 2] == '.' && name[len - 1] == 'c') count++;
        if (!strcmp(name, "p08_lenmods.c")) lenmods++;
        if (!strcmp(name, "pC_enum_sizeof.c")) enums++;
    }
    if (errno != 0 || closedir(dir) != 0 || count < 100 || lenmods != 1 || enums != 1) {
        fprintf(stderr, "DARWIN_X64_DIRENT FAIL scan count=%d errno=%d\n", count, errno);
        return 3;
    }
    errno = 0;
    if (opendir("tests/oracle/p08_lenmods.c") || errno != ENOTDIR) return 4;
    printf("DARWIN_X64_DIRENT PASS cases=%d\n", count);
    return 0;
}
