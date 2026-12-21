/* Tape code on a coroutine stack from malloc, entered and left through a machine-code context switch
 * placed with section(".text") (probe a09).  The switch takes two arguments by the platform convention
 * and returns into a Tape function's entry.  tools/check-tape-foreign-stack.cx. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* sw(void **save_sp, void *new_sp): save the callee-saved registers, switch stacks, restore, return */
#if defined(__aarch64__)
__attribute__((section(".text"))) static const unsigned int sw_code[] = {
    0xa9b653f3u, 0xa9015bf5u, 0xa90263f7u, 0xa9036bf9u, 0xa90473fbu, 0xa9057bfdu, 0x6d0627e8u, 0x6d072feau,
    0x6d0837ecu, 0x6d093feeu, 0x910003e2u, 0xf9000002u, 0x9100003fu, 0x6d493feeu, 0x6d4837ecu, 0x6d472feau,
    0x6d4627e8u, 0xa9457bfdu, 0xa94473fbu, 0xa9436bf9u, 0xa94263f7u, 0xa9415bf5u, 0xa8ca53f3u, 0xd65f03c0u};
enum { FRAME_WORDS = 20, RET_WORD = 11 };   /* x19..x30 and d8..d15; x30 at +88 */
#else
__attribute__((section(".text"))) static const unsigned char sw_code[] = {
    0x55, 0x53, 0x41, 0x54, 0x41, 0x55, 0x41, 0x56, 0x41, 0x57,  /* push rbp rbx r12-r15 */
    0x48, 0x89, 0x27,                                            /* mov [rdi], rsp */
    0x48, 0x89, 0xf4,                                            /* mov rsp, rsi */
    0x41, 0x5f, 0x41, 0x5e, 0x41, 0x5d, 0x41, 0x5c, 0x5b, 0x5d,  /* pop r15-r12 rbx rbp */
    0xc3};
enum { FRAME_WORDS = 8, RET_WORD = 6 };     /* six saves, the return address, a pad word */
#endif
typedef void (*Sw)(void **, void *);
static void *main_sp, *co_sp;
static int step;
static void co(void) {
    Sw sw = (Sw)(void *)sw_code;
    char big[2000];
    big[0] = 1; big[1999] = 2;
    for (int i = 0; i < 3; i++) { step += big[0] + big[1999]; printf("co %d\n", i); sw(&co_sp, main_sp); }
    for (;;) sw(&co_sp, main_sp);
}
int main(void) {
    Sw sw = (Sw)(void *)sw_code;
    unsigned long *stk = malloc(65536), *sp = stk + 65536 / 8;
    sp = (unsigned long *)((unsigned long)sp & ~15UL) - FRAME_WORDS;
    memset(sp, 0, FRAME_WORDS * sizeof *sp);
    sp[RET_WORD] = (unsigned long)co;
    co_sp = sp;
    for (int i = 0; i < 3; i++) { sw(&main_sp, co_sp); printf("main %d\n", i); }
    printf("step=%d\n", step);
    return step != 9;
}
