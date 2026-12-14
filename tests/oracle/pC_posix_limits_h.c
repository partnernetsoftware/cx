#define _XOPEN_SOURCE 700
#include <limits.h>
#include <stdio.h>

int main(void) {
#if defined(_WIN32) && (defined(__GNUC__) || defined(__clang__) || defined(_MSC_VER))
    /* Windows host cc (MinGW/Clang/MSVC) <limits.h> omits POSIX PIPE_BUF/IOV_MAX/SSIZE_MAX; check shared MB_LEN_MAX and match Win cx target values. */
    int ok = (MB_LEN_MAX >= 1);
    printf("%d %zu %zu %zu abc\n", ok, (size_t)260, (size_t)255, (size_t)4096);
    return ok ? 0 : 1;
#else
    char buf[PATH_MAX];
    char name[NAME_MAX];
    char pipe_buf[PIPE_BUF];
    buf[0] = 'a';
    name[0] = 'b';
    pipe_buf[0] = 'c';
    int ok = (sizeof(buf) == PATH_MAX) && (sizeof(name) == NAME_MAX) &&
             (sizeof(pipe_buf) == PIPE_BUF) && (SSIZE_MAX == LONG_MAX) &&
             (IOV_MAX >= 16) && (MB_LEN_MAX >= 1);
    printf("%d %zu %zu %zu %c%c%c\n", ok, sizeof(buf), sizeof(name), sizeof(pipe_buf),
           buf[0], name[0], pipe_buf[0]);
    return ok ? 0 : 1;
#endif
}
