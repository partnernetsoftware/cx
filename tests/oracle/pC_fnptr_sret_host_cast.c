#include <stdio.h>

/* A record result through a pointer that arrives as void *, the way GetProcAddress hands a host function
   over.  On win/x86_64 a 24-byte result travels through the MS hidden pointer (rcx in, rax out). */
struct R24 { unsigned long long a, b, c; };
typedef struct R24 (*Make24)(int, double);

static struct R24 make24(int k, double d) {
    struct R24 r = {(unsigned long long)k * 3, (unsigned long long)(d * 4), 0x1122334455667788ULL};
    return r;
}

int main(void) {
    void *v = (void *)make24;
    Make24 m = (Make24)v;
    struct R24 r = m(5, 2.5);
    printf("%llu %llu %llx\n", r.a, r.b, r.c);
    return 0;
}
