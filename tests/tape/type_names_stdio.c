/* This file includes <stdio.h> only: what that header declares is a type here, the types of other headers are not. */
#include <stdio.h>
int is_off(int (off_t), int), is_size(int (size_t), int), is_position(int (fpos_t), int), is_list(int (va_list), int);
_Static_assert(_Generic(&is_off, int (*)(int (*)(off_t), int): 1, default: 0), "off_t");
_Static_assert(_Generic(&is_size, int (*)(int (*)(size_t), int): 1, default: 0), "size_t");
_Static_assert(_Generic(&is_position, int (*)(int (*)(fpos_t), int): 1, default: 0), "fpos_t");
_Static_assert(_Generic(&is_list, int (*)(int (*)(va_list), int): 1, default: 0), "va_list");
int no_div(int (div_t), int), no_jump(int (jmp_buf), int), no_directory(int (DIR), int), no_own(int (own_t), int);
_Static_assert(_Generic(&no_div, int (*)(int, int): 1, default: 0), "div_t");
_Static_assert(_Generic(&no_jump, int (*)(int, int): 1, default: 0), "jmp_buf");
_Static_assert(_Generic(&no_directory, int (*)(int, int): 1, default: 0), "DIR");
_Static_assert(_Generic(&no_own, int (*)(int, int): 1, default: 0), "own_t");
#ifndef _WIN32
int no_time(int (time_t), int);
_Static_assert(_Generic(&no_time, int (*)(int, int): 1, default: 0), "time_t");
#endif
static int seven(int (div_t)) { return div_t; }
int stdio_side(void) { return seven(7); }
