#include <stdalign.h>
#include <stdint.h>
#include <stdio.h>

/* Object alignment requests crossed with where the object lives: C11 _Alignas and the
 * <stdalign.h> spellings, and GNU aligned attributes after the declarator (which never
 * lower the natural alignment). */
#define MIS(p, a) ((int)(((uintptr_t)(p)) % (a)))

char pad0 = 1;
int g_attr __attribute__((aligned(64)));
char pad1 = 2;
int g_attr_init __attribute__((aligned(32))) = 5;
static char g_buf[40] __attribute__((aligned(32)));
static long g_arr[3] __attribute__((aligned(64))) = { 1, 2, 3 };
static long g_weak __attribute__((aligned(2))) = 7;
static int g_default __attribute__((aligned));
alignas(64) static int g_alignas;
_Alignas(32) double g_dbl = 2.5;
struct S { char c; alignas(16) int x; };

int main(void) {
    char c = 3;
    int l_attr __attribute__((aligned(16))) = 4;
    char l_buf[20] __attribute__((aligned(16)));
    short l_weak __attribute__((aligned(1))) = 6;
    alignas(16) char l_alignas[24];
    static int s_attr __attribute__((aligned(64)));
    static _Alignas(64) int s_alignas = 8;
    struct S s = { 1, 2 };
    l_buf[0] = c;
    l_alignas[0] = c;
    printf("%d %d %d %d %d %d %d %d\n", MIS(&g_attr, 64), MIS(&g_attr_init, 32), MIS(g_buf, 32),
           MIS(g_arr, 64), MIS(&g_weak, 8), MIS(&g_default, 16), MIS(&g_alignas, 64), MIS(&g_dbl, 32));
    printf("%d %d %d %d %d %d %d\n", MIS(&l_attr, 16), MIS(l_buf, 16), MIS(&l_weak, 2), MIS(l_alignas, 16),
           MIS(&s_attr, 64), MIS(&s_alignas, 64), MIS(&s.x, 16));
    printf("%d %ld %ld %.1f %d %d %d %d %d\n", g_attr_init, g_arr[2], g_weak, g_dbl, l_attr, l_weak,
           s_alignas, s.x, pad0 + pad1 + l_buf[0] + l_alignas[0]);
    printf("%d %d %d %d %d %d\n", (int)alignof(char), (int)alignof(double), (int)_Alignof(long),
           (int)alignof(struct S), (int)sizeof(struct S), __alignas_is_defined + __alignof_is_defined);
    return 0;
}
