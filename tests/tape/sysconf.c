#include <errno.h>
#include <stdio.h>
#include <unistd.h>

static long (*config)(int) = sysconf;

int main(void) {
    errno = EDOM;
    long page = sysconf(_SC_PAGESIZE);
    if (page <= 0 || (page & (page - 1)) || config(_SC_PAGE_SIZE) != page || errno != EDOM) return 1;
    long online = config(_SC_NPROCESSORS_ONLN);
    long configured = sysconf(_SC_NPROCESSORS_CONF);
    long ticks = config(_SC_CLK_TCK);
    long open_max = config(_SC_OPEN_MAX);
    if (online < 1 || configured < online || ticks < 1 || open_max < 1 || errno != EDOM) return 2;
    errno = 0;
    if (config(-1) != -1 || errno != EINVAL) return 3;
    errno = 0;
    if (sysconf(0x7fffffff) != -1 || errno != EINVAL) return 4;
    printf("%ld %ld %ld %ld %ld\n", page, online, configured, ticks, open_max);
    return 0;
}
