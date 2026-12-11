// covers: C99-6.10.3 C99-6.10.8
#include <stdio.h>
#include <string.h>
#define VALUE 17
static int prior(void) { return VALUE; }
#undef VALUE
#define VALUE 23
#define LOC __LINE__
#line 400 "fixture.c"
int main(void) {
    int line = LOC;
    printf("%d %d %d %d %ld %d\n", prior(), VALUE, line, __STDC__,
           (long)__STDC_VERSION__, strcmp(__FILE__, "fixture.c") == 0);
    return 0;
}
