/* Native win/x86_64: ms_abi function pointers with 4/6/7/8/10/12 args + CreateFileA (7 args). */
#include <stdint.h>
#include <stdio.h>
#include <windows.h>

typedef uint64_t (__attribute__((ms_abi)) *F4)(
    uint64_t, uint64_t, uint64_t, uint64_t);
typedef uint64_t (__attribute__((ms_abi)) *F6)(
    uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
typedef uint64_t (__attribute__((ms_abi)) *F7)(
    uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
typedef uint64_t (__attribute__((ms_abi)) *F8)(
    uint64_t, uint64_t, uint64_t, uint64_t,
    uint64_t, uint64_t, uint64_t, uint64_t);
typedef uint64_t (__attribute__((ms_abi)) *F10)(
    uint64_t, uint64_t, uint64_t, uint64_t, uint64_t,
    uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
typedef uint64_t (__attribute__((ms_abi)) *F12)(
    uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t,
    uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

typedef void *(__attribute__((ms_abi)) *CreateFileAFn)(
    const char *, uint32_t, uint32_t, void *, uint32_t, uint32_t, void *);
typedef int (__attribute__((ms_abi)) *CloseHandleFn)(void *);

#ifdef CX_BAD_13
typedef uint64_t (__attribute__((ms_abi)) *F13)(
    uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t,
    uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
#endif

static uint64_t __attribute__((ms_abi)) fn4(
    uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3) {
    return a0 * 1ULL + a1 * 2ULL + a2 * 3ULL + a3 * 4ULL;
}

static uint64_t __attribute__((ms_abi)) fn6(
    uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3,
    uint64_t a4, uint64_t a5) {
    return a0 * 1ULL + a1 * 2ULL + a2 * 3ULL + a3 * 4ULL +
           a4 * 5ULL + a5 * 6ULL;
}

static uint64_t __attribute__((ms_abi)) fn7(
    uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3,
    uint64_t a4, uint64_t a5, uint64_t a6) {
    return a0 * 1ULL + a1 * 2ULL + a2 * 3ULL + a3 * 4ULL +
           a4 * 5ULL + a5 * 6ULL + a6 * 7ULL;
}

static uint64_t __attribute__((ms_abi)) fn8(
    uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3,
    uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7) {
    return a0 * 1ULL + a1 * 2ULL + a2 * 3ULL + a3 * 4ULL +
           a4 * 5ULL + a5 * 6ULL + a6 * 7ULL + a7 * 8ULL;
}

static uint64_t __attribute__((ms_abi)) fn10(
    uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4,
    uint64_t a5, uint64_t a6, uint64_t a7, uint64_t a8, uint64_t a9) {
    return a0 * 1ULL + a1 * 2ULL + a2 * 3ULL + a3 * 4ULL + a4 * 5ULL +
           a5 * 6ULL + a6 * 7ULL + a7 * 8ULL + a8 * 9ULL + a9 * 10ULL;
}

static uint64_t __attribute__((ms_abi)) fn12(
    uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5,
    uint64_t a6, uint64_t a7, uint64_t a8, uint64_t a9, uint64_t a10, uint64_t a11) {
    return a0 * 1ULL + a1 * 2ULL + a2 * 3ULL + a3 * 4ULL + a4 * 5ULL + a5 * 6ULL +
           a6 * 7ULL + a7 * 8ULL + a8 * 9ULL + a9 * 10ULL + a10 * 11ULL + a11 * 12ULL;
}

#ifdef CX_BAD_13
static uint64_t __attribute__((ms_abi)) fn13(
    uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
    uint64_t a7, uint64_t a8, uint64_t a9, uint64_t a10, uint64_t a11, uint64_t a12) {
    return fn12(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11) + a12 * 13ULL;
}
#endif

int main(void) {
    F4 p4 = fn4;
    F6 p6 = fn6;
    F7 p7 = fn7;
    F8 p8 = fn8;
    F10 p10 = fn10;
    F12 p12 = fn12;

    if (p4(11, 22, 33, 44) != 11*1 + 22*2 + 33*3 + 44*4) return 1;
    if (p6(11, 22, 33, 44, 55, 66) != 11*1 + 22*2 + 33*3 + 44*4 + 55*5 + 66*6) return 2;
    if (p7(11, 22, 33, 44, 55, 66, 77) != 11*1 + 22*2 + 33*3 + 44*4 + 55*5 + 66*6 + 77*7) return 3;
    if (p8(11, 22, 33, 44, 55, 66, 77, 88) !=
        11*1 + 22*2 + 33*3 + 44*4 + 55*5 + 66*6 + 77*7 + 88*8) return 4;
    if (p10(11, 22, 33, 44, 55, 66, 77, 88, 99, 110) !=
        11*1 + 22*2 + 33*3 + 44*4 + 55*5 + 66*6 + 77*7 + 88*8 + 99*9 + 110*10) return 5;
    if (p12(11, 22, 33, 44, 55, 66, 77, 88, 99, 110, 121, 132) !=
        11*1 + 22*2 + 33*3 + 44*4 + 55*5 + 66*6 +
        77*7 + 88*8 + 99*9 + 110*10 + 121*11 + 132*12) return 6;
#ifdef CX_BAD_13
    F13 p13 = fn13;
    if (p13(11, 22, 33, 44, 55, 66, 77, 88, 99, 110, 121, 132, 143) !=
        11*1 + 22*2 + 33*3 + 44*4 + 55*5 + 66*6 +
        77*7 + 88*8 + 99*9 + 110*10 + 121*11 + 132*12 + 143*13) return 13;
#endif

    extern void *LoadLibraryA(const char *);
    extern void *GetProcAddress(void *, const char *);
    void *k32 = LoadLibraryA("kernel32.dll");
    if (!k32) return 7;
    CreateFileAFn cf = (CreateFileAFn)GetProcAddress(k32, "CreateFileA");
    CloseHandleFn ch = (CloseHandleFn)GetProcAddress(k32, "CloseHandle");
    if (!cf || !ch) return 8;
    void *h = cf("NUL", 0x40000000u, 3u, (void *)0, 3u, 0x80u, (void *)0);
    if (h == (void *)-1 || h == (void *)0) return 9;
    if (!ch(h)) return 10;

    puts("WIN_MSABI12 PASS");
    return 0;
}
