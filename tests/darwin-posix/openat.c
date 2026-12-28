#define _POSIX_C_SOURCE 200809L
#include <fcntl.h>

/* Descriptor 3 denotes an open directory. */

int main(void) {
    return openat(3, "item", O_RDONLY) < 0;
}
