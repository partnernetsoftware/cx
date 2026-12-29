/* mktime and time give time_t itself, whichever integer type of eight bytes that is, also behind an operator. */
#include <stdio.h>
#include <time.h>
#define IS_TIME(e) printf("%d %d %s\n", (int)sizeof(e), _Generic((e), time_t: 1, default: 0), #e)
int main(void) {
    IS_TIME(mktime(0));
    IS_TIME(mktime(0) + 1);
    IS_TIME(-mktime(0));
    IS_TIME((0, mktime(0)));
    IS_TIME(1 ? 0 : mktime(0));
    IS_TIME(time(0));
    IS_TIME(-time(0));
    return 0;
}
