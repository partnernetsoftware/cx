/* This file includes the headers, so each name is a type: in `int (name *)` it is that of a parameter of a function. */
#include <sys/types.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <setjmp.h>
#include <wchar.h>
#include <time.h>
#include <inttypes.h>
#include <stdatomic.h>
#include <stddef.h>
#include <dirent.h>
#ifndef _WIN32
#include <poll.h>
#endif
typedef int own_t;

#define TYPE(name) \
    int direct_##name(int (name *), int); \
    _Static_assert(_Generic(&direct_##name, int (*)(int (*)(name *), int): 1, default: 0), #name); \
    static int id_##name(name *x) { return x == 0; } \
    static int take_##name(int f(name *), int b) { return f(0) + b; }
#define NAMES(X) \
    X(off_t) X(pid_t) X(mode_t) X(ssize_t) X(size_t) X(time_t) X(clock_t) X(div_t) X(ldiv_t) X(lldiv_t) X(imaxdiv_t) \
    X(jmp_buf) X(wchar_t) X(wint_t) X(va_list) X(FILE) X(fpos_t) X(ptrdiff_t) X(int8_t) X(uint8_t) X(int16_t) X(uint16_t) \
    X(int32_t) X(uint32_t) X(int64_t) X(uint64_t) X(intptr_t) X(uintptr_t) X(intmax_t) X(uintmax_t) X(memory_order) \
    X(atomic_int) X(atomic_flag) X(DIR) X(own_t)
NAMES(TYPE)
/* without a star: a function that takes the type */
int value_off(int (off_t), int), value_time(int (time_t), int), value_wide(int (wchar_t), int), value_div(int (div_t), int);
_Static_assert(_Generic(&value_off, int (*)(int (*)(off_t), int): 1, default: 0), "off_t");
_Static_assert(_Generic(&value_time, int (*)(int (*)(time_t), int): 1, default: 0), "time_t");
_Static_assert(_Generic(&value_wide, int (*)(int (*)(wchar_t), int): 1, default: 0), "wchar_t");
_Static_assert(_Generic(&value_div, int (*)(int (*)(div_t), int): 1, default: 0), "div_t");

int header_side(void) {
    int bad = 0;
#define RUN(name) if (take_##name(id_##name, 41) != 42) bad = 1;
    NAMES(RUN)
    return bad ? 0 : 42;
}
