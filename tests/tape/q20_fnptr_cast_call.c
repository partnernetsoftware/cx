#include <stdint.h>
#include <string.h>
static int add2(int a, int b) { return a + b; }
int main(void) {
    size_t (*sl)(const char *) = (size_t (*)(const char *))(void *)strlen;
    if (sl("abc") != 3 || sl("") != 0) return 1;
    uintptr_t u = (uintptr_t)(void *)add2;
    int (*fn)(int, int) = (int (*)(int, int))(void *)u;
    if (fn(19, 23) != 42) return 2;
    return 0;
}
