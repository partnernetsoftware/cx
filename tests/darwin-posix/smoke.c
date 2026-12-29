/* Run in a fresh directory. Each failing operation has a distinct exit status. */
#include <dirent.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

int main(void) {
    int dir = open(".", O_RDONLY | O_DIRECTORY);
    if (dir < 0) return 1;
    int fd = openat(dir, "item", O_CREAT | O_EXCL | O_WRONLY, 0600);
    if (fd < 0) return 2;
    if (close(fd)) return 3;
    if (faccessat(dir, "item", F_OK, 0)) return 4;
    if (fchmodat(dir, "item", 0644, 0)) return 5;
    if (linkat(dir, "item", dir, "hardlink", 0)) return 6;
    if (symlinkat("item", dir, "link")) return 7;
    char dest[16];
    if (readlinkat(dir, "link", dest, sizeof dest) != 4) return 8;
    if (dest[0] != 'i' || dest[1] != 't' || dest[2] != 'e' || dest[3] != 'm') return 9;
    char entries[4096];
    long base = 0;
    long n = getdirentries64(dir, entries, sizeof entries, &base);
    if (n <= 0 || n > (long)sizeof entries) return 10;
    if (unlinkat(dir, "link", 0) || unlinkat(dir, "hardlink", 0) || unlinkat(dir, "item", 0)) return 11;
    return close(dir) ? 12 : 0;
}
