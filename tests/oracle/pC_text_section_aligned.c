/* Objects with section(".text") stand at their alignment: each keeps its own values and the address is a multiple. */
int printf(const char *, ...);
#if defined(__APPLE__) && defined(__clang__)
#define CODE(n) __attribute__((section("__TEXT,__text"), aligned(n)))
#else
#define CODE(n) __attribute__((section(".text"), aligned(n)))
#endif
CODE(32) const int a32[2] = {12, 13};
CODE(32) const int b32[2] = {22, 23};
CODE(64) const int a64[2] = {32, 33};
CODE(64) const unsigned char b64[5] = {42, 43, 44, 45, 46};
static CODE(128) const short a128[3] = {52, 53, 54};
CODE(256) const long long a256 = 62;
CODE(4096) const int a4096[2] = {72, 73};
CODE(16) const int a16[1] = {82};
CODE(1) const unsigned char a1[3] = {92, 93, 94};
CODE(512) const int last[2] = {102, 103};
const int *const table[2] = {b32, a4096 + 1};
int off(const void *p, int n) { return (int)((unsigned long long)p % (unsigned)n); }
int main(void) {
    printf("%d %d %d %d\n", a32[0], a32[1], b32[0], b32[1]);
    printf("%d %d %d %d\n", a64[0], a64[1], b64[0], b64[4]);
    printf("%d %d %d %d %d\n", a128[0], a128[2], (int)a256, a4096[0], a4096[1]);
    printf("%d %d %d %d %d\n", a16[0], a1[0], a1[2], last[0], last[1]);
    printf("%d %d %d %d\n", off(a32, 32), off(b32, 32), off(a64, 64), off(b64, 64));
    printf("%d %d %d %d %d\n", off(a128, 128), off(&a256, 256), off(a4096, 4096), off(a16, 16), off(last, 512));
    printf("%d %d\n", *table[0], *table[1]);
    return 0;
}
