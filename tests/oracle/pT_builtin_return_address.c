/* Verify __builtin_return_address(0) reads the saved frame slot
 * (x64 [rbp+8], arm64 [x29+8]; Tape Win64 [rsp] for both arena=0/1,
 * Tape Unix x64 [[r9-16]], Tape arm64 x30 preserved across every call)
 * and lands inside the caller's code range. On osx/arm64 cx targets
 * plain arm64 (not arm64e), so return addresses carry no PAC bits and
 * need no PAC strip. */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

static volatile int g_sink = 0;

static void clobber_lr(int x) {
    g_sink += x;
}

static void *get_ra_after_calls(int x, const char *s) {
    clobber_lr(x);
    g_sink += (int)strlen(s);
    return __builtin_return_address(0);
}

static void *get_ra_with_vla(int n, const char *s) {
    char buf[n + 16];
    buf[0] = s[0];
    clobber_lr((int)buf[0]);
    g_sink += (int)strlen(s);
    return __builtin_return_address(0);
}

static void *call_via_helper(int x) {
    void *ra = get_ra_after_calls(x, "ab");
    clobber_lr(1);
    return ra;
}

/* The value of a function's address may be an entry stub far from the code (Tape on macOS and Windows), and C
   does not say how far it is from a return address.  So: two calls of one function return close to each other and
   in the order of the calls, and every return address is in the image, which holds the functions, not in the stack. */
static uintptr_t apart(uintptr_t a, uintptr_t b) { return a > b ? a - b : b - a; }

static int in_image(uintptr_t ra) {
    char here = 0;
    return apart(ra, (uintptr_t)(void *)&call_via_helper) < (16u << 20) && apart(ra, (uintptr_t)(void *)&here) > (16u << 20);
}

int main(void) {
    void *a = get_ra_after_calls(1, "x");
    void *b = get_ra_with_vla(8, "yz");
    void *c = call_via_helper(3);
    void *d = call_via_helper(4);
    uintptr_t ua = (uintptr_t)a, ub = (uintptr_t)b, uc = (uintptr_t)c, ud = (uintptr_t)d;
    int in_main = in_image(ua) && in_image(ub) && ub > ua && ub - ua < 4096;
    int in_helper = in_image(uc) && uc == ud;
    printf("in_main=%d in_helper=%d diff_caller=%d sink=%d\n",
           in_main, in_helper, (ua != uc && ub != uc) ? 1 : 0, (int)g_sink);
    return 0;
}
