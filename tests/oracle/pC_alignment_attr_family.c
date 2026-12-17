#include <stdalign.h>
#include <stdint.h>

/* Object alignment requests crossed with where the object lives: C11 _Alignas and the
 * <stdalign.h> spellings, and GNU aligned attributes after the declarator (which never
 * lower the natural alignment). */
#define MIS(p, a) ((int)(((uintptr_t)(p)) % (a)))

char pad0 = 1;
int g_attr __attribute__((aligned(64)));
char pad1 = 2;
int g_attr_init __attribute__((aligned(32))) = 5;
static char g_buf[40] __attribute__((aligned(32)));
/* Keep the reference on the same 64-bit type under both LP64 and LLP64. */
static long long g_arr[3] __attribute__((aligned(64))) = { 1, 2, 3 };
static long long g_weak __attribute__((aligned(2))) = 7;
static int g_default __attribute__((aligned));
alignas(64) static int g_alignas;
_Alignas(32) double g_dbl = 2.5;
struct S { char c; alignas(16) int x; };

/* Read through the object address, independently of the direct-global load path. */
static long long value_at(const long long *p) { return *p; }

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
    if (MIS(&g_attr, 64) || MIS(&g_attr_init, 32) || MIS(g_buf, 32) || MIS(g_arr, 64) ||
        MIS(&g_weak, 8) || MIS(&g_default, 16) || MIS(&g_alignas, 64) || MIS(&g_dbl, 32)) return 11;
    if (MIS(&l_attr, 16) || MIS(l_buf, 16) || MIS(&l_weak, 2) || MIS(l_alignas, 16) ||
        MIS(&s_attr, 64) || MIS(&s_alignas, 64) || MIS(&s.x, 16)) return 12;
    if (g_attr_init != 5 || value_at(&g_arr[2]) != 3 || value_at(&g_weak) != 7 || g_dbl != 2.5 ||
        l_attr != 4 || l_weak != 6 || s_alignas != 8 || s.x != 2 ||
        pad0 + pad1 + l_buf[0] + l_alignas[0] != 9) return 13;
    if (alignof(char) != 1 || alignof(double) != 8 || _Alignof(long long) != 8 ||
        alignof(struct S) != 16 || sizeof(struct S) != 32) return 14;
    /* C23 makes alignas and alignof keywords and removes the C11 marker macros. */
#if __STDC_VERSION__ <= 201710L
    if (__alignas_is_defined != 1 || __alignof_is_defined != 1) return 15;
#endif
    return 0;
}
