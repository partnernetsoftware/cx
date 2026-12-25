// covers: C99-6.7.5.2 C99-6.5.3.4
/* As pC_void_pointer_table_sizes.c, for tables with file scope. */
#include <stdio.h>

typedef void *any;
#define SHAPE(name, x) printf(name " %d %d %d\n", (int)sizeof(x), (int)sizeof((x)[0]), (int)(sizeof(x) / sizeof((x)[0])))

void *plain[2][2];
void **deep[2][2];
const void *readonly[2][1];
static any named[2][1];
void *narrow[2][1];

int main(void) {
    SHAPE("plain", plain);
    SHAPE("deep", deep);
    SHAPE("readonly", readonly);
    SHAPE("named", named);
    SHAPE("narrow", narrow);
    return 0;
}
