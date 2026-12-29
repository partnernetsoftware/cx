/* Headers whose text differs between the back ends when a program is compiled, and macros of the file. */
#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>
#include <errno.h>
#include <fcntl.h>
#include <math.h>
#include <signal.h>
#include <time.h>
#include <wchar.h>
#include <assert.h>
#include "twice.h"
#ifndef STEP
#define STEP 3
#endif
#define SQUARE(x) ((x) * (x))
#ifdef static_assert
int assert_header_has_static_assert;
#endif
int main(void) {
    assert(TWICE(STEP) > STEP);
    printf("%d %d %d\n", SQUARE(STEP), TWICE(STEP), EOF);
    return 0;
}
