/* Host-compiler-only ABI bridge. Tape does not import MapViewOfFile or
 * sigaction. Invoke the CX function in place from its RX file mapping.
 * Supply the two arguments in both native CX and Tape register banks;
 * preserve the host ABI (including LR, Win64 RDI/RSI and the Tape bank).
 * No tested operation is implemented in this bridge. */
#ifdef __APPLE__
#define ENTRY "_stress_call"
#else
#define ENTRY "stress_call"
#endif
extern void stress_call(const void *entry, struct Stress *page, int id, void *frame);

#if defined(__aarch64__) || defined(_M_ARM64)
#define STRESS_ARCH "arm64"
#define STRESS_ISA "exclusive"
__asm__(".text\n.p2align 2\n.globl " ENTRY "\n" ENTRY ":\n"
        "stp x29,x30,[sp,#-96]!\n"
        "stp x19,x20,[sp,#16]\n"
        "stp x21,x22,[sp,#32]\n"
        "stp x23,x24,[sp,#48]\n"
        "stp x25,x26,[sp,#64]\n"
        "stp x27,x28,[sp,#80]\n"
        "mov x16,x0\nmov x0,x1\nmov x1,x2\n"
#ifdef _WIN32
        "mov x26,x3\n"
#elif defined(__APPLE__)
        "mov x28,x3\n"
#endif
        "mov x19,x0\nmov x20,x1\nblr x16\n"
        "ldp x27,x28,[sp,#80]\n"
        "ldp x25,x26,[sp,#64]\n"
        "ldp x23,x24,[sp,#48]\n"
        "ldp x21,x22,[sp,#32]\n"
        "ldp x19,x20,[sp,#16]\n"
        "ldp x29,x30,[sp],#96\nret\n");
#elif defined(__x86_64__) || defined(_M_X64)
#define STRESS_ARCH "x86_64"
#define STRESS_ISA "lock"
__asm__(".text\n.globl " ENTRY "\n" ENTRY ":\n"
#ifdef _WIN32
        ".att_syntax prefix\n"
#endif
        "push %rbp\n push %rbx\n push %rsi\n push %rdi\n"
        "push %r12\n push %r13\n push %r14\n push %r15\n sub $40,%rsp\n"
#ifdef _WIN32
        "mov %rcx,%r11\n mov %rdx,%rdi\n mov %r8d,%esi\n"
#else
        "mov %rdi,%r11\n mov %rsi,%rdi\n mov %edx,%esi\n"
#endif
        "mov %rdi,%rax\n mov %rsi,%rcx\n call *%r11\n"
        "add $40,%rsp\n pop %r15\n pop %r14\n pop %r13\n pop %r12\n"
        "pop %rdi\n pop %rsi\n pop %rbx\n pop %rbp\n ret\n");
#else
#error Unsupported native stress target
#endif
