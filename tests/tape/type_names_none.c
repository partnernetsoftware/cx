/* C99 6.7.5.3p11: in `double (name)` the name is that of a parameter unless it is a type in this file. This file includes no
 * standard header, so none of these names is a type here, whatever the other files of the program include. */
#include <type_names_own.h>
int printf(const char *, ...);
int header_side(void), stdio_side(void);

typedef double Pair(double, double);
#define PLAIN(name) \
    double one_##name(double (name), double), two_##name(double ((name)), double), of_##name(double (name)[2], double); \
    _Static_assert(_Generic(&one_##name, Pair *: 1, default: 0), #name); \
    _Static_assert(_Generic(&two_##name, Pair *: 1, default: 0), #name); \
    _Static_assert(_Generic(&of_##name, double (*)(double *, double): 1, default: 0), #name); \
    static double old_##name(name, b) double name, b; { return name * 10 + b; } \
    static double new_##name(double (name), double b) { return name * 10 + b; } \
    double (*call_##name)(double (name), double) = new_##name;
#define NAMES(X) \
    X(off_t) X(pid_t) X(mode_t) X(uid_t) X(gid_t) X(dev_t) X(ino_t) X(ssize_t) X(size_t) X(time_t) X(clock_t) X(clockid_t) \
    X(div_t) X(ldiv_t) X(lldiv_t) X(imaxdiv_t) X(jmp_buf) X(wchar_t) X(wint_t) X(va_list) X(FILE) X(fpos_t) X(ptrdiff_t) \
    X(int8_t) X(uint8_t) X(int16_t) X(uint16_t) X(int32_t) X(uint32_t) X(int64_t) X(uint64_t) X(intptr_t) X(uintptr_t) \
    X(intmax_t) X(uintmax_t) X(memory_order) X(atomic_int) X(atomic_flag) X(DIR) X(nfds_t) X(own_t)
NAMES(PLAIN)

/* an object, a member and a label with the name of a type of another file */
double off_t = 1.5;
static struct { double div_t; } record = {2.5};
static double body(void) {
    double jmp_buf = 3.5;
    goto time_t;
time_t:
    return off_t + record.div_t + jmp_buf;
}

int main(void) {
    int bad = body() != 7.5;
#define RUN(name) if (call_##name(3, 4) != 34 || old_##name(5.0, 6.0) != 56) { printf("%s\n", #name); bad = 1; }
    NAMES(RUN)
    if (bad || header_side() != 42 || stdio_side() != 7) return 1;
    printf("type names ok\n");
    return 0;
}
