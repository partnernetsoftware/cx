/* Regression test: Tape __section__(".text") + signal() on Linux x86_64 and ARM64 (no dlopen/dlsym). */
#include <stdio.h>
#include <signal.h>
#include <string.h>

static volatile int sig_hits;
static void on_sig(int s) { sig_hits += s; }

#if defined(__aarch64__)
__attribute__((__section__(".text"))) static const unsigned int add3_code[] = {
    0x8b010000u, /* add x0, x0, x1 */
    0x8b020000u, /* add x0, x0, x2 */
    0xd65f03c0u  /* ret */
};
extern const unsigned int add3_after[];
#else
__attribute__((__section__(".text"))) static const unsigned char add3_code[] = {
    0x48, 0x8d, 0x04, 0x37, /* lea (%rdi,%rsi,1), %rax */
    0x48, 0x01, 0xd0,       /* add %rdx, %rax */
    0xc3                    /* ret */
};
extern const unsigned char add3_after[];
#endif

typedef long (*f3_t)(long, long, long);

int main(void) {
    signal(SIGUSR1, on_sig);
    raise(SIGUSR1);
    raise(SIGUSR1);
    long r1 = ((f3_t)(void *)add3_code)(1, 20, 300);
    long r2 = ((f3_t)(void *)add3_after)(2, 30, 400);
    if (r1 != 321 || r2 != 432 || sig_hits != 2 * SIGUSR1) {
        fprintf(stderr, "FAIL r1=%ld r2=%ld sig_hits=%d\n", r1, r2, sig_hits);
        return 1;
    }
    puts("TAPE_SECTION_TEXT_SIGNAL PASS cases=3");
    return 0;
}

#if defined(__aarch64__)
__attribute__((__section__(".text"))) const unsigned int add3_after[] = {
    0x8b010000u, /* add x0, x0, x1 */
    0x8b020000u, /* add x0, x0, x2 */
    0xd65f03c0u  /* ret */
};
#else
__attribute__((__section__(".text"))) const unsigned char add3_after[] = {
    0x48, 0x8d, 0x04, 0x37, /* lea (%rdi,%rsi,1), %rax */
    0x48, 0x01, 0xd0,       /* add %rdx, %rax */
    0xc3                    /* ret */
};
#endif
