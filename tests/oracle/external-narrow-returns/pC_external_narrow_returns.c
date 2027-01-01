/* Linux native differential oracle: call a raw ABI stub through six C prototypes. */
#include <stdio.h>

#ifdef __UNISA__
#define mmap __mmap
#define mprotect __mprotect
#define munmap __munmap
#endif

#ifndef ABI_RETURN_SALT
#define ABI_RETURN_SALT 0x5931cdef55018100ULL
#endif
#ifndef ABI_RETURN_OFFSET
#define ABI_RETURN_OFFSET 0
#endif
#ifndef ABI_RETURN_SIGN
#define ABI_RETURN_SIGN (-1)
#endif

#ifndef __UNISA__
extern void *mmap(void *, unsigned long, int, int, int, long);
extern int mprotect(void *, unsigned long, int);
extern int munmap(void *, unsigned long);
#endif

typedef unsigned long long Bits;
typedef signed int (*ReturnSI)(Bits);
typedef unsigned int (*ReturnUI)(Bits);
typedef signed short (*ReturnSS)(Bits);
typedef unsigned short (*ReturnUS)(Bits);
typedef signed char (*ReturnSC)(Bits);
typedef unsigned char (*ReturnUC)(Bits);

static void *return_stub(void) {
#if defined(__aarch64__)
    /* ret: the argument and return value both occupy x0. */
    const unsigned char code[] = {0xc0, 0x03, 0x5f, 0xd6};
#else
    /* mov %rdi, %rax; ret: copy all 64 bits, regardless of the caller's type. */
    const unsigned char code[] = {0x48, 0x89, 0xf8, 0xc3};
#endif
    unsigned char *entry = (unsigned char *)mmap(0, 4096, 3, 34, -1, 0);
    if ((Bits)entry >= (Bits)-4095) return 0;
    for (int i = 0; i < 4; i++) entry[i] = code[i];
    if (mprotect(entry, 4096, 5)) { munmap(entry, 4096); return 0; }
    return entry;
}

#define WIDTH_MASK(width) ((1ULL << (width)) - 1ULL)
#define DIRTY(width, value) ((ABI_RETURN_SALT & ~WIDTH_MASK(width)) | ((Bits)(value) & WIDTH_MASK(width)))

#define PROBE(tag, Fn, width, expected, slot) do { \
    Fn call = (Fn)entry; \
    int compare = call(DIRTY(width, expected)) == (expected); \
    long long arithmetic = call(DIRTY(width, expected)) + 97LL; \
    long long *address = &center[call(DIRTY(width, slot))]; \
    int subscript = address == &center[slot] && *address == 71 + (slot); \
    printf("%s %d %lld %d\n", tag, compare, arithmetic, subscript); \
    if (!compare || arithmetic != (expected) + 97LL || !subscript) failures++; \
} while (0)

int main(void) {
    void *entry = return_stub();
    if (!entry) { puts("external return stub setup failed"); return 90; }
    long long array[7] = {68, 69, 70, 71, 72, 73, 74};
    long long *center = &array[3];
    int failures = 0;
    PROBE("signed int", ReturnSI, 32, ABI_RETURN_SIGN * (7 + ABI_RETURN_OFFSET), -3);
    PROBE("unsigned int", ReturnUI, 32, 0x80000007U + ABI_RETURN_OFFSET, 3);
    PROBE("signed short", ReturnSS, 16, ABI_RETURN_SIGN * (9 + ABI_RETURN_OFFSET), -2);
    PROBE("unsigned short", ReturnUS, 16, 0x8009U + ABI_RETURN_OFFSET, 2);
    PROBE("signed char", ReturnSC, 8, ABI_RETURN_SIGN * (11 + ABI_RETURN_OFFSET), -1);
    PROBE("unsigned char", ReturnUC, 8, 0x8bU + ABI_RETURN_OFFSET, 1);
    if (munmap(entry, 4096)) return 91;
    return failures;
}
