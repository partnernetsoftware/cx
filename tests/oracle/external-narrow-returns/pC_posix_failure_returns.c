#include <fcntl.h>
#include <stdio.h>
#ifndef _WIN32
#include <poll.h>
#include <sys/wait.h>
#endif

#define CHECK_FAILURE(name, call) do { \
    int result = (call); \
    int assigned_lt = 0, direct_lt = 0, direct_eq = 0; \
    if (result < 0) assigned_lt = 1; \
    if ((call) < 0) direct_lt = 1; \
    if ((call) == -1) direct_eq = 1; \
    printf("%s assigned_lt=%d direct_lt=%d direct_eq=%d\n", name, assigned_lt, direct_lt, direct_eq); \
    failed += !assigned_lt + !direct_lt + !direct_eq; \
} while (0)

int main(void) {
    int failed = 0;
    CHECK_FAILURE("open", open("", O_RDONLY));
#ifndef _WIN32
    /* This process never creates a child. WNOHANG also bounds the probe. */
    int status;
    CHECK_FAILURE("waitpid", waitpid(-1, &status, WNOHANG));
    struct pollfd *missing = 0;
    CHECK_FAILURE("poll", poll(missing, 1, 0));
#endif
    return failed;
}
