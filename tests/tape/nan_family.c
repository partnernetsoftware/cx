/* The sign of the NaN that a function gives outside its domain. C leaves it open, so this is for Tape only: it follows
 * the C library of each system. SIGNS has one letter for each call in order: '-' and '+' are what the library gives,
 * '?' only asks for a NaN. macOS ARM64 and x86_64 (under Rosetta) are from Apple clang 21 on macOS 26.5.1, the log with
 * SHA256 9ef897a3e370c07dabc2420b6224d534560b7bd6d5bca1db474875c7ab4f0025; Linux from GCC with glibc. log10 has
 * another sign in glibc on x86_64, and Windows has no reference yet. The last line tells how many signs were compared. */
#include <math.h>
#include <stdio.h>

#if defined(__APPLE__) && defined(__aarch64__)
#define SIGNS "++-+-+" "++++++" "++++" "++++++"
#elif defined(__APPLE__)
#define SIGNS "--+-+-" "------" "++++" "------"
#elif defined(__linux__) && defined(__aarch64__)
#define SIGNS "++++++" "++++++" "++++" "++++++"
#elif defined(__linux__)
#define SIGNS "++++++" "--?---" "----" "------"
#else
#define SIGNS "??????" "??????" "????" "??????"
#endif

static int cases, signs, bad;

static void want(const char *call, double x) {
    char sign = SIGNS[cases++];
    signs += sign != '?';
    if (x != x && (sign == '?' || !signbit(x) == (sign == '+'))) return;
    bad++;
    printf("NAN_FAMILY FAIL %s nan=%d negative=%d want=%c\n", call, x != x, !!signbit(x), sign);
}

#define WANT(call) want(#call, call)

int main(void) {
    volatile double one = 1.0, two = 2.0, half = 0.5, zero = 0.0, inf = INFINITY;
    WANT(acos(-two)); WANT(acos(two));
    WANT(asin(-two)); WANT(asin(two)); WANT(asin(-inf)); WANT(asin(inf));
    WANT(log(-one)); WANT(log(-inf)); WANT(log10(-one));
    WANT(sqrt(-one)); WANT(sqrt(-inf)); WANT(pow(-two, half));
    WANT(fmod(one, zero)); WANT(fmod(-one, zero)); WANT(fmod(inf, one)); WANT(fmod(-inf, one));
    WANT(sin(inf)); WANT(sin(-inf)); WANT(cos(inf)); WANT(cos(-inf)); WANT(tan(inf)); WANT(tan(-inf));
    if (asin(-half) != -asin(half) || fmod(-5.5 * one, two) != -1.5) { bad++; puts("NAN_FAMILY FAIL a value in the domain"); }
    printf("NAN_FAMILY %s cases=%d signs=%d bad=%d\n", bad ? "FAIL" : "PASS", cases, signs, bad);
    return bad != 0;
}
