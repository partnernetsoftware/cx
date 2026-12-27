/* oracle: readlinkat returns ssize_t.  Only the default arm64 back end for Linux has it; the others print the same. */
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

#if defined(__aarch64__) && defined(__linux__) && !defined(__CX_LINUX_TAPE__)
#define CALL readlinkat(AT_FDCWD, "no-such", b, 8)
#else
#define CALL ((ssize_t)-1)
#endif

int main(void) {
    char b[8] = "";
    printf("%d\n", (int)sizeof(CALL));
    printf("%d\n", (1 ? CALL : 0u) < 0);
    return b[0];
}
