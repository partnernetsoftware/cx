/* GNU case ranges in switches over every integer type, dense and sparse, with single values and fallthrough. */
#include <stdio.h>

#define BIG 5000000000LL

static int on_char(char c) {
    switch (c) {
    case 'a' ... 'z': return 1;
    case 'A' ... 'Z': return 2;
    case '0' ... '9': return 3;
    case '_': return 4;
    default: return 0;
    }
}
static int on_schar(signed char c) {
    switch (c) { case -128 ... -100: return 1; case -99 ... -1: return 2; case 0: return 3; case 1 ... 127: return 4; }
    return 9;
}
static int on_uchar(unsigned char c) {
    switch (c) { case 0 ... 15: return 1; case 200 ... 255: return 2; }
    return 9;
}
static int on_short(short s) {
    switch (s) { case -32768 ... -2: return 1; case -1 ... 1: return 2; case 1000 ... 32767: return 3; default: return 0; }
}
static int on_int(int x) {
    int r = 0;
    switch (x) {
    case -2147483647 - 1 ... -1000: r = 1; break;
    case -5 ... 5: r = 10; /* fall through */
    case 7: r += 2; break;
    case 100 ... 100: r = 3; break;
    case 2147483000 ... 2147483647: r = 4; break;
    default: r = 5;
    }
    return r;
}
static int on_uint(unsigned x) {
    switch (x) { case 0 ... 9: return 1; case 2147483647u ... 2147483649u: return 2; case 4294967290u ... 4294967295u: return 3; }
    return 0;
}
static int on_ll(long long x) {
    switch (x) {
    case -9223372036854775807LL - 1 ... -BIG: return 1;
    case -BIG + 1 ... -1: return 2;
    case 0 ... BIG: return 3;
    case BIG + 1: return 4;
    case BIG + 2 ... 9223372036854775807LL: return 5;
    }
    return 0;
}
static int on_ull(unsigned long long x) {
    switch (x) {
    case 1 ... 9223372036854775807ULL: return 1;
    case 9223372036854775808ULL ... 18446744073709551614ULL: return 2;
    case 18446744073709551615ULL: return 3;
    default: return 0;
    }
}
enum color { RED, GREEN, BLUE, BLACK = 50, WHITE = 60 };
static int on_enum(enum color c) {
    switch (c) { case RED ... BLUE: return 1; case BLACK ... WHITE: return 2; }
    return 0;
}
/* many single values (a jump table) next to ranges, ranges before and after the default */
static int mixed(int x) {
    int n = 0;
    for (int i = 0; i < 2; i++)
        switch (x + i) {
        case 20 ... 29: n += 200; continue;
        case 0: n += 1; break;
        case 1: n += 2; break;
        case 2: n += 3; break;
        case 3: n += 4; break;
        case 4: n += 5; break;
        case 5: n += 6; break;
        case 6: n += 7; break;
        case 7: n += 8; break;
        case 8: n += 9; break;
        default: n += 1000; break;
        case 30 ... 0x3f: { switch (x & 1) { case 0 ... 0: n += 5000; break; case 1: n += 7000; } }
        }
    return n;
}

int main(void) {
    const char *s = "aMz09_ -~";
    for (int i = 0; s[i]; i++) printf("%d ", on_char(s[i]));
    printf("\n");
    for (int i = -128; i < 128; i += 17) printf("%d ", on_schar((signed char)i));
    printf("%d %d %d\n", on_schar(-100), on_schar(-99), on_schar(0));
    printf("%d %d %d %d %d\n", on_uchar(0), on_uchar(15), on_uchar(16), on_uchar(200), on_uchar(255));
    printf("%d %d %d %d %d\n", on_short(-32768), on_short(-2), on_short(-1), on_short(999), on_short(32767));
    int xs[] = {-2147483647 - 1, -1000, -999, -5, 5, 6, 7, 8, 9, 99, 100, 101, 2147482999, 2147483000, 2147483647};
    for (unsigned i = 0; i < sizeof xs / sizeof xs[0]; i++) printf("%d ", on_int(xs[i]));
    printf("\n");
    unsigned us[] = {0, 9, 10, 2147483646u, 2147483647u, 2147483649u, 2147483650u, 4294967289u, 4294967290u, 4294967295u};
    for (unsigned i = 0; i < sizeof us / sizeof us[0]; i++) printf("%d ", on_uint(us[i]));
    printf("\n");
    long long ls[] = {-9223372036854775807LL - 1, -BIG, -BIG + 1, -1, 0, 4294967296LL, BIG, BIG + 1, BIG + 2, 9223372036854775807LL};
    for (unsigned i = 0; i < sizeof ls / sizeof ls[0]; i++) printf("%d ", on_ll(ls[i]));
    printf("\n");
    printf("%d %d %d %d %d\n", on_ull(0), on_ull(1), on_ull(9223372036854775807ULL), on_ull(9223372036854775808ULL),
           on_ull(18446744073709551615ULL));
    printf("%d %d %d %d\n", on_enum(GREEN), on_enum(BLACK), on_enum((enum color)55), on_enum((enum color)3));
    for (int i = -1; i < 66; i += 3) printf("%d ", mixed(i));
    printf("\n");
    return 0;
}
