#include <stdint.h>
static void *child_fp(void) { return __builtin_frame_address(0); }
int main(void) {
    if (sizeof(__builtin_frame_address(0)) != sizeof(void *)) return 1;
    void *p = __builtin_frame_address(0);
    void *c = child_fp();
    if (!p || !c || p == c) return 2;
    return 0;
}
