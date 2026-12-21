/* q10 default-backend extension test: stack alignas(128) and alignas(256).
 * Tape refuses >64 with CXM-tape-unsupported; default backend supports power-of-two <= 4096
 * on 5/6 targets (win/x86_64 refuses cleanly for SEH unwind). */
#include <stdio.h>
#include <stdint.h>
#include <stdalign.h>

static int check_ext(int d) {
    char vla[d + 1];
    vla[0] = (char)d;
    alignas(128) int i128;
    alignas(256) char b256[19];
    i128 = d * 7 + 1;
    b256[0] = (char)(d + 3);
    if (((uintptr_t)&i128) % 128 != 0) return 1;
    if (((uintptr_t)b256) % 256 != 0) return 2;
    if (d > 0 && check_ext(d - 1) != 0) return 3;
    if (vla[0] != (char)d || i128 != d * 7 + 1 || b256[0] != (char)(d + 3)) return 4;
    return 0;
}

int main(void) {
    for (int d = 0; d < 5; d++) if (check_ext(d) != 0) return 1;
    puts("Q10_EXT_128_256 PASS");
    return 0;
}
