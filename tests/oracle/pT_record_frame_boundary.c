/* Records of about one page by value: as parameters, results and both, on each side of the frame limits. */
#include <stdio.h>

static long long sum(const unsigned char *p, int n) {
    long long r = 0;
    for (int i = 0; i < n; i++) r = (r * 31 + p[i]) & 0xffffffff;
    return r;
}

static void fill(unsigned char *p, int n, int seed) {
    for (int i = 0; i < n; i++) p[i] = (unsigned char)(i * 7 + seed);
}

#define CASE(N) \
struct s##N { unsigned char b[N]; }; \
static int last##N(struct s##N a) { return a.b[N - 1]; } \
static long long scalars##N(int k, struct s##N a, long long m) { a.b[0]++; return sum(a.b, N) + k * m; } \
static struct s##N make##N(int seed) { struct s##N r; fill(r.b, N, seed); return r; } \
static struct s##N both##N(struct s##N a) { a.b[N - 1]++; a.b[0] += 2; return a; } \
static long long two##N(struct s##N a, struct s##N b) { b.b[1] = a.b[1]; return sum(a.b, N) * 3 - sum(b.b, N); } \
static void run##N(void) { \
    static struct s##N x, y; \
    struct s##N (*through)(struct s##N) = both##N; \
    fill(x.b, N, 1); \
    y = make##N(5); \
    printf("%d %d %d %lld\n", N, last##N(x), make##N(9).b[N - 1], sum(y.b, N)); \
    printf("%lld %lld\n", scalars##N(3, x, 1000000007LL), two##N(x, y)); \
    y = both##N(both##N(x)); \
    printf("%lld %lld\n", sum(y.b, N), sum(x.b, N)); \
    y = through(make##N(2)); \
    printf("%lld %lld\n", sum(y.b, N), two##N(both##N(x), make##N(4))); \
}

CASE(4063) CASE(4064) CASE(4071) CASE(4072) CASE(4073) CASE(4080) CASE(4081)
CASE(4087) CASE(4088) CASE(4089) CASE(4095) CASE(4096) CASE(4097) CASE(4104)

int main(void) {
    run4063(); run4064(); run4071(); run4072(); run4073(); run4080(); run4081();
    run4087(); run4088(); run4089(); run4095(); run4096(); run4097(); run4104();
    return 0;
}
