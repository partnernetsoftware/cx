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

int main(void) {
    void *a = get_ra_after_calls(1, "x");
    void *b = get_ra_with_vla(8, "yz");
    void *c = call_via_helper(3);
    void *d = call_via_helper(4);
    uintptr_t u_main = (uintptr_t)(void *)&main;
    uintptr_t u_helper = (uintptr_t)(void *)&call_via_helper;
    uintptr_t ua = (uintptr_t)a;
    uintptr_t ub = (uintptr_t)b;
    uintptr_t uc = (uintptr_t)c;
    uintptr_t ud = (uintptr_t)d;
    uintptr_t da = ua > u_main ? ua - u_main : u_main - ua;
    uintptr_t db = ub > u_main ? ub - u_main : u_main - ub;
    uintptr_t dc = uc > u_helper ? uc - u_helper : u_helper - uc;
    int in_main = (ua != 0 && ub != 0 && da < 4096 && db < 4096 && ub > ua) ? 1 : 0;
    int in_helper = (uc != 0 && dc < 4096 && uc == ud) ? 1 : 0;
    printf("in_main=%d in_helper=%d diff_caller=%d sink=%d\n",
           in_main, in_helper, (ua != uc && ub != uc) ? 1 : 0, (int)g_sink);
    return 0;
}
