#include <unistd.h>

int faccessat(int fd, const char *path, int mode, int flags) {
    return fd + path[0] + mode + flags;
}

int main(void) { return faccessat(3, "A", 2, 1) != 71; }
