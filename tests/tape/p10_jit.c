#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
int main(void) {
    void *mf = (void *)(-1L);
    void *bad = mmap(0, 0, PROT_READ, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (bad != mf) return 1;
    void *p = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (p == mf) return 2;
    /* x86_64: mov eax, 42; ret */
    unsigned char code[6] = { 0xb8, 0x2a, 0x00, 0x00, 0x00, 0xc3 };
    memcpy(p, code, 6);
    if (mprotect(p, 4096, PROT_READ | PROT_EXEC) != 0) return 3;
    int (*fn)(void) = (int (*)(void))p;
    int v = fn();
    if (munmap(p, 4096) != 0) return 4;
    return v == 42 ? 0 : 5;
}
