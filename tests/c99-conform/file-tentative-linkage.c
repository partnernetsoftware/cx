// covers: C99-6.2.2 C99-6.9.2
#include <stdio.h>

static int internal;
extern int external;
int external;
static int internal = 5;
extern int internal;
int values[];
int values[3];
static int *find_internal(void) { extern int internal; return &internal; }

int main(void) {
    external += 3;
    *find_internal() += 4;
    printf("%d %d %d %d\n", internal, external, values[2], (int)(sizeof values / sizeof values[0]));
    return 0;
}
