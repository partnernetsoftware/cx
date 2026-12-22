#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _MSC_VER
#include <process.h>
#define bp_getpid _getpid
#else
#include <unistd.h>
#define bp_getpid getpid
#endif
int main(void) {
    int pid_ok = (bp_getpid() > 0) ? 1 : 0;
    const char *missing = getenv("CX_BASE_PROBE_UNSET_9999");
    char buf[64];
    int n = snprintf(buf, sizeof buf, "base=%d %s", 8, "ok");
    printf("%d %d %d %s\n", pid_ok, missing == 0 ? 1 : 0, n, buf);
    return (pid_ok && missing == 0 && n == 9 && strcmp(buf, "base=8 ok") == 0) ? 0 : 1;
}
