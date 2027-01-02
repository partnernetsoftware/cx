/* On arm64 a branch over more than 1 MiB takes a word more. The objects with section(".text") behind it keep their
 * alignment and their values. */
int printf(const char *, ...);
#if defined(__APPLE__) && defined(__clang__)
#define CODE(n) __attribute__((section("__TEXT,__text"), aligned(n)))
#else
#define CODE(n) __attribute__((section(".text"), aligned(n)))
#endif
extern const int later[2];
#if defined(__clang__) /* it ignores an alignment that comes after the definition */
extern const int later[2] __attribute__((aligned(64)));
#endif
CODE(32) const int first[2] = {12, 13};
CODE(16) const int later[2] = {22, 23};
extern const int later[2] __attribute__((aligned(64)));
CODE(256) const int last[2] = {32, 33};
#define A(x) x x x x x x x x
volatile int v = 1, w;
int far(int n) {
    /* Two conditions cross the same long body. With just one, the final
     * layout can already be aligned even without the relaxation padding. */
    if (n && v) { A(A(A(A(A(w += v;))))) }
    return n + 1;
}
int off(const void *p, int n) { return (int)((unsigned long long)p % (unsigned)n); }
int main(void) {
    int none = far(0), all = far(1);
    printf("%d %d %d\n", none, all, w);
    printf("%d %d %d %d %d %d\n", first[0], first[1], later[0], later[1], last[0], last[1]);
    printf("%d %d %d\n", off(first, 32), off(later, 64), off(last, 256));
    return 0;
}
