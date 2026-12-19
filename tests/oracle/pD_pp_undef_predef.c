#include <stdio.h>

/* C99 6.10.3.5: #undef removes any macro except those of 6.10.8, so a program may
   undefine the implementation's target and architecture macros and define them
   again. Each row counts a macro still defined after its #undef (expected 0), then
   a redefinition must take the new value. */
static int still;
#define STILL(n) (still |= 1 << (n))

int main(void) {
#undef __APPLE__
#ifdef __APPLE__
    STILL(0);
#endif
#undef __MACH__
#ifdef __MACH__
    STILL(1);
#endif
#undef __linux__
#ifdef __linux__
    STILL(2);
#endif
#undef __linux
#ifdef __linux
    STILL(3);
#endif
#undef _WIN32
#ifdef _WIN32
    STILL(4);
#endif
#undef _WIN64
#ifdef _WIN64
    STILL(5);
#endif
#undef __x86_64__
#ifdef __x86_64__
    STILL(6);
#endif
#undef __x86_64
#ifdef __x86_64
    STILL(7);
#endif
#undef __aarch64__
#ifdef __aarch64__
    STILL(8);
#endif
#undef __arm64__
#ifdef __arm64__
    STILL(9);
#endif
#undef __LP64__
#ifdef __LP64__
    STILL(10);
#endif
#undef __unix__
#ifdef __unix__
    STILL(11);
#endif
#undef __unix
#ifdef __unix
    STILL(12);
#endif
#undef unix
#ifdef unix
    STILL(13);
#endif
#undef linux
#ifdef linux
    STILL(14);
#endif
#if defined(__APPLE__) || defined(__linux__) || defined(_WIN32) || defined(__x86_64__) || defined(__aarch64__)
    STILL(15);
#endif
#define __APPLE__ 7
#define _WIN32 8
#if __APPLE__ + _WIN32 != 15
    STILL(16);
#endif
#undef __APPLE__
#undef _WIN32
#if defined __APPLE__ || defined _WIN32
    STILL(17);
#endif
    printf("%d\n", still);
    return 0;
}
