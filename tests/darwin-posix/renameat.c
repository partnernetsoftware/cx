#define _POSIX_C_SOURCE 200809L
#include <fcntl.h>
#include <stdio.h>

/* Descriptor 3 denotes an open directory. */

int main(void) {
    return renameat(3, "item", 3, "renamed");
}
