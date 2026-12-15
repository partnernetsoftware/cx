#include <stdio.h>

/* Regression for v0.5.129 Batch 1:
 * 1) File-scope scalar pointer arithmetic (g_sp + expr, g_sp - expr).
 * 2) Comma-separated file-scope char arrays with string initializers,
 *    braced integer arrays (including trailing comma and scalar-first decls).
 */

static long long g_pool[8] = { 10, 20, 30, 40, 50, 60, 70, 80 };
static long long *g_sp;
static int g_nkey = 1;

static int g_ipool[6] = { 3, 6, 9, 12, 15, 18 };
static int *g_ip;

static unsigned long long g_upool[4] = { 100, 200, 300, 400 };
static unsigned long long *g_up;

static char g_a[8] = "x", g_b[8] = "y", g_c[] = "hi";
static int g_nums1[3] = { 1, 2, 3, }, g_nums2[3] = { 4, 5, 6, }, g_tail = 9;
static int g_s1 = 1, g_arr1[3] = { 7 };
static int g_s2, g_arr2[3] = { 8 };
static char g_ch, g_str[] = "ok";

static long long pick_long(long long x) {
    const long long *s = g_sp + x * 2 * g_nkey;
    const long long *prev = (g_sp + 5) - 2;
    return s[0] + prev[0];
}

static int pick_int(int k) {
    int *p = g_ip + k;
    int *q = (g_ip + 4) - 1;
    return p[0] + q[0];
}

static unsigned long long pick_ulong(int k) {
    unsigned long long *p = g_up + k;
    return p[0];
}

int main(void) {
    g_sp = g_pool;
    g_ip = g_ipool;
    g_up = g_upool;
    long long r1 = pick_long(2);
    int r2 = pick_int(2);
    unsigned long long r3 = pick_ulong(3);
    int r4 = g_a[0] + g_b[0] + g_c[0] + g_c[1] + g_c[2];
    int r5 = g_nums1[1] + g_nums2[2] + g_tail;
    int r6 = g_s1 + g_arr1[0] + g_arr1[1] + g_s2 + g_arr2[0] + g_ch + g_str[0] + g_str[1] + g_str[2];
    printf("%lld %d %llu %d %d %d\n", r1, r2, r3, r4, r5, r6);
    return 0;
}
