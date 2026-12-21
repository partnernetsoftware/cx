/* __builtin___clear_cache(begin, end) evaluates each bound once and yields void.
 * x86 needs no flush; arm64 flushes on every target. */
#include <stdio.h>

#define CLEAR(b, e) __builtin___clear_cache(b, e)

static char g_buf[300];
static int g_calls;

static char *at(int off) {
    g_calls++;
    return g_buf + off;
}

static int with_vla(int n) {
    char buf[n * 8];
    buf[0] = 7;
    void *fa = __builtin_frame_address(0);
    void *ra = __builtin_return_address(0);
    CLEAR((char *)buf, (char *)buf + 1);
    return fa != 0 && ra != 0 && buf[0] == 7;
}

int main(void) {
    int i;
    for (i = 0; i < 300; i++) g_buf[i] = (char)i;
    CLEAR(at(3), at(259));
    CLEAR(at(5), at(5));
    for (i = 0; i < 2; i++) CLEAR(g_buf + i, g_buf + 300);
    if (i == 2) CLEAR(&g_buf[0], &g_buf[64]); else g_calls = 99;
    int sum = 0;
    for (i = 0; i < 300; i++) sum += (unsigned char)g_buf[i];
    printf("calls=%d vla=%d sum=%d\n", g_calls, with_vla(3), sum);
    return 0;
}
