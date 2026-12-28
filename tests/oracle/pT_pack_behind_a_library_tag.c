// covers: C99-6.7.2.1
/* The alignment that #pragma pack sets holds behind the first use of the tag of a library record, also where a block
 * further on has a structure of that tag of its own. */
#include <stdio.h>
#include <time.h>

#pragma pack(1)
struct user { char c; struct timespec *t; };
struct after { char c; long long l; };
#pragma pack(2)
struct even { char c; long long l; };
#pragma pack()
struct plain { char c; long long l; };

int main(void) {
    struct timespec { char c; short n; } own = {1, 2};
    printf("%d %d %d %d %d\n", (int)sizeof(struct user), (int)sizeof(struct after), (int)sizeof(struct even),
           (int)sizeof(struct plain), (int)sizeof own);
    return 0;
}
