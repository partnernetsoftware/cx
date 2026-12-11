#include <stdio.h>

_Alignas(32) int cell = 5;
_Alignas(64) int other = 7;
int touches;

static int __attribute__((noinline)) picked(int n) { touches += n; return n; }

int main(void) {
    int value = _Generic(picked(99), int: picked(3), long: picked(9), default: picked(12));
    const char *p = "p";
    char *const q = "q";
    __typeof__(1LL) wide = 12;
    _Alignas(16) int local = 17;
    _Alignas(double) char bytes[3];
    bytes[1] = 'A';
    printf("%d %d %d %d %d %d\n", value, touches,
           _Generic(p, const char *: 1, char *: 2),
           _Generic(q, const char *: 1, char *: 2),
           _Generic(wide, long: 1, long long: 2), (int)bytes[1]);
    printf("%zu %zu %zu %zu %lu %lu %lu %lu %d %d %d\n",
           _Alignof(int), _Alignof(long double) >= 8 ? (size_t)1 : (size_t)0,
           __alignof__(local), __alignof__(bytes), (unsigned long)&cell % 32,
           (unsigned long)&other % 64, (unsigned long)&local % 16,
           (unsigned long)&bytes[0] % 8, cell, other, local);
    return 0;
}
