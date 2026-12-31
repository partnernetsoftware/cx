/* Calls into mapped code use the platform ABI, not the Tape ABI. */
#if defined(__aarch64__)
#define STRESS_ARCH "arm64"
#define STRESS_ISA "exclusive"
#elif defined(__x86_64__)
#define STRESS_ARCH "x86_64"
#define STRESS_ISA "lock"
#else
#error Unsupported native stress target
#endif

/* Save the host's nonvolatile registers, pass page and id in both
 * register banks, and call the mapped worker without any host callback. */
#if defined(__aarch64__)
__attribute__((section(".text"), aligned(4))) static const unsigned int bridge[] = {
    0xa9ba7bfd, 0xa90153f3, 0xa9025bf5, 0xa90363f7, 0xa9046bf9, 0xa90573fb,
    0xaa0003f0, 0xaa0103e0, 0xaa0203e1, /* x16=entry, x0=page, x1=id */
#ifdef _WIN32
    0xaa0303fa, /* x26=frame */
#elif defined(__APPLE__)
    0xaa0303fc, /* x28=GOT */
#endif
    0xaa0003f3, 0xaa0103f4, 0xd63f0200, /* x19=page, x20=id; blr x16 */
    0xa94573fb, 0xa9446bf9, 0xa94363f7, 0xa9425bf5, 0xa94153f3, 0xa8c67bfd, 0xd65f03c0
};
#else
__attribute__((section(".text"))) static const unsigned char bridge[] = {
        0x55,0x53,0x56,0x57,0x41,0x54,0x41,0x55,0x41,0x56,0x41,0x57,
        0x48,0x83,0xec,0x28, /* save registers, align stack */
#ifdef _WIN32
        0x49,0x89,0xcb,0x48,0x89,0xd7,0x44,0x89,0xc6, /* r11=entry, rdi=page, esi=id; keep r9 */
#else
        0x49,0x89,0xfb,0x48,0x89,0xf7,0x89,0xd6, /* r11=entry, rdi=page, esi=id */
#endif
        0x48,0x89,0xf8,0x48,0x89,0xf1,0x41,0xff,0xd3, /* rax=page, rcx=id; call r11 */
        0x48,0x83,0xc4,0x28,
        0x41,0x5f,0x41,0x5e,0x41,0x5d,0x41,0x5c,0x5f,0x5e,0x5b,0x5d,0xc3
};
#endif

typedef void (*StressCall)(const void *, struct Stress *, int, void *);
#define stress_call ((StressCall)bridge)
