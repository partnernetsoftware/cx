/* Records of up to 64 KiB by value through function pointers that follow the platform convention: the section
 * attribute below gives pointers that convention on Linux, and macOS always uses it.  Sizes on both sides of 4 KiB,
 * two records with a scalar and a double between them, three records whose copies together pass 4 KiB. */
#include <stdio.h>
#if defined(__APPLE__) && defined(__clang__)
#define CODE_SECTION "__TEXT,__const"
#else
#define CODE_SECTION ".text"
#endif

__attribute__((section(CODE_SECTION))) static const unsigned char machine[4] = {1, 2, 3, 4};

#define REC(N) typedef struct { unsigned char b[N]; } R##N; \
    static R##N turn##N(R##N a, int k, R##N c, double d) { \
        for (int i = 0; i < N; i++) a.b[i] = (unsigned char)(a.b[i] * 3 + c.b[N - 1 - i] + k + (int)d); \
        c.b[0] = 0; return a; } \
    static int three##N(R##N a, R##N b, R##N c, int k) { \
        int s = k; for (int i = 0; i < N; i++) s = (s * 31 + a.b[i] + b.b[i] * 3 + c.b[i] * 5) % 65521; \
        a.b[0] = b.b[N - 1] = c.b[1] = 0; return s; } \
    static void run##N(void) { \
        R##N a, b; \
        for (int i = 0; i < N; i++) { a.b[i] = (unsigned char)(i * 7); b.b[i] = (unsigned char)(i * 5 + 1); } \
        R##N (*volatile turn)(R##N, int, R##N, double) = turn##N; \
        int (*volatile three)(R##N, R##N, R##N, int) = three##N; \
        for (int j = 0; j < 3; j++) a = turn(turn(a, j, b, 2.5), 1, a, 3.5); \
        printf("%d %d %d\n", N, three(a, b, a, 9), three(b, a, turn(a, 4, b, 5.0), a.b[N - 1])); }

REC(24) REC(1500) REC(3000) REC(4095) REC(4096) REC(4099) REC(9001) REC(65535)

int main(int argc, char **argv) {
    (void)argv;
    if (argc > 5) printf("%d\n", machine[1]);
    run24(); run1500(); run3000(); run4095(); run4096(); run4099(); run9001(); run65535();
    return 0;
}
