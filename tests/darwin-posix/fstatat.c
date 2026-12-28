#define _POSIX_C_SOURCE 200809L
#include <fcntl.h>
#include <sys/stat.h>

/* Descriptor 3 denotes an open directory. */

int main(void) {
    struct stat st;
    return fstatat(3, "item", &st, 0);
}
