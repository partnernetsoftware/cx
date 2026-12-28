#define _POSIX_C_SOURCE 200809L
#include <fcntl.h>
#include <unistd.h>

/* Descriptor 3 denotes an open directory. */

int main(void) {
    char buf[256];
    return readlinkat(3, "link", buf, sizeof buf) < 0;
}
