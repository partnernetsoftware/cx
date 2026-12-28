/* No loader imports. Exercise a call before the section declaration, a
 * pointer store, a floating-point return and a callback into the program. */
typedef long (*Store)(long *, long);
typedef double (*Twice)(double);
typedef long (*Callback)(long);
typedef long (*Dispatch)(Callback, long);
static long bias = 7;
static long add(long x) { return bias + x; }
static int invoke(Store store, Twice twice, Dispatch dispatch) {
    long result = 0;
    if (store(&result, 37) != 37 || result != 37) return 1;
    if (twice(3.25) != 6.5) return 2;
    if (dispatch(add, 35) != 42) return 3;
    return 0;
}
#ifdef __aarch64__
/* str x1,[x0]; mov x0,x1; ret. fadd d0,d0,d0; ret.
 * mov x16,x0; mov x0,x1; br x16. */
static const unsigned blob[] __attribute__((__section__(".text"))) = {
    0xf9000001u, 0xaa0103e0u, 0xd65f03c0u,
    0x1e602800u, 0xd65f03c0u,
    0xaa0003f0u, 0xaa0103e0u, 0xd61f0200u
};
#else
/* Store rsi through rdi and return it, double xmm0, tail-call rdi(rsi). */
static const unsigned char blob[] __attribute__((section(".text"))) = {
    0x48,0x89,0x37, 0x48,0x89,0xf0, 0xc3, 0x90,0x90,0x90,0x90,0x90,
    0xf2,0x0f,0x58,0xc0, 0xc3, 0x90,0x90,0x90,
    0x48,0x89,0xf8, 0x48,0x89,0xf7, 0xff,0xe0
};
#endif
int main(void) {
    const unsigned char *p = (const unsigned char *)blob;
    return invoke((Store)p, (Twice)(p + 12), (Dispatch)(p + 20));
}
