#include <stdio.h>
#include <stdbool.h>

/* Family B: callee return narrowing for signed/unsigned char, short, and _Bool. */

static short ret_s_u(void) { return 4000000000u; }
static short ret_s_l(long long x) { return x; }
static unsigned short ret_us_l(long long x) { return x; }
static signed char ret_sc_l(long long x) { return x; }
static unsigned char ret_uc_l(long long x) { return x; }
static _Bool ret_b_l(long long x) { return x; }

int main(void) {
    printf("narrow: %d %d %u %d %u %d %d\n",
           (int)ret_s_u(),
           (int)ret_s_l(5000000123LL),
           (unsigned)ret_us_l(5000000123LL),
           (int)ret_sc_l(5000000123LL),
           (unsigned)ret_uc_l(5000000123LL),
           (int)ret_b_l(0x100000000LL),
           (int)ret_b_l(0LL));
    return 0;
}
