#define _POSIX_C_SOURCE 200809L
#include <fcntl.h>
#include <unistd.h>

/* Descriptor 3 denotes an open directory. */

int main(void) {
    return linkat(3, "item", 3, "hardlink", 0);
}
