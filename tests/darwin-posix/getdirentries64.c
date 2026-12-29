#define _GNU_SOURCE 1
#include <sys/types.h>
#include <dirent.h>

/* Descriptor 3 denotes an open directory. */

int main(void) {
    char buf[4096];
    long base = 0; /* off64_t on the LP64 reference host. */
    return getdirentries64(3, buf, sizeof buf, &base) < 0;
}
