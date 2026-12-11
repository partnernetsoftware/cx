/* Whole-family 4-byte IEEE-754 float & ABI struct-layout oracle test:
 * Verifies sizeof(float)==4, _Alignof(float)==4, struct/union layout
 * (sizeof, offsetof, _Alignof), 4-byte float array stride & pointer diff,
 * raw-byte IEEE-754 binary32 memcpy (1.5f == 0x3fc00000), pass-by-value
 * float args, and variadic float->double default promotion.
 */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdarg.h>

struct Inner { int32_t x; int32_t y; };
union Mix { uint32_t u; int32_t s; };

struct State {
    struct Inner in;
    union Mix mx;
    float fl;
    double d;
    unsigned bf1 : 5;
    unsigned bf2 : 7;
};

struct FloatPack {
    char c;
    float f;
    short s;
    float f2;
    double d;
};

struct BitCross {
    unsigned a : 20;
    unsigned b : 20;
    float fl;
    unsigned c : 5;
};

static struct State g_st = { { 11, -22 }, { 33u }, 1.5f, 2.25, 9u, 41u };
static float g_f = -2.25f;

static float add_f32(float a, float b) {
    return a + b * 2.0f;
}

static double sum_va_f32(int n, ...) {
    va_list ap;
    va_start(ap, n);
    double s = 0.0;
    for (int i = 0; i < n; i++) s += va_arg(ap, double);
    va_end(ap);
    return s;
}

int main(void) {
    struct State s0;
    struct FloatPack fp0;
    struct BitCross bc0;
    printf("float sz=%zu al=%zu\n", sizeof(float), _Alignof(float));
    printf("State sz=%zu al=%zu in=%zu mx=%zu fl=%zu d=%zu\n",
           sizeof(struct State), _Alignof(struct State),
           (size_t)((char *)&s0.in - (char *)&s0),
           (size_t)((char *)&s0.mx - (char *)&s0),
           (size_t)((char *)&s0.fl - (char *)&s0),
           (size_t)((char *)&s0.d - (char *)&s0));
    printf("FloatPack sz=%zu al=%zu c=%zu f=%zu s=%zu f2=%zu d=%zu\n",
           sizeof(struct FloatPack), _Alignof(struct FloatPack),
           (size_t)((char *)&fp0.c - (char *)&fp0),
           (size_t)((char *)&fp0.f - (char *)&fp0),
           (size_t)((char *)&fp0.s - (char *)&fp0),
           (size_t)((char *)&fp0.f2 - (char *)&fp0),
           (size_t)((char *)&fp0.d - (char *)&fp0));
    printf("BitCross sz=%zu al=%zu fl=%zu\n",
           sizeof(struct BitCross), _Alignof(struct BitCross),
           (size_t)((char *)&bc0.fl - (char *)&bc0));

    /* Raw-byte IEEE-754 binary32 verification */
    float lf = 1.5f;
    uint32_t b_lf = 0, b_gf = 0, b_mf = 0;
    memcpy(&b_lf, &lf, 4);
    memcpy(&b_gf, &g_f, 4);
    memcpy(&b_mf, &g_st.fl, 4);
    printf("raw %08x %08x %08x\n", b_lf, b_gf, b_mf);

    /* 4-byte float array stride & pointer arithmetic */
    float fa[4];
    fa[0] = 1.0f; fa[1] = 2.5f; fa[2] = 4.0f; fa[3] = 8.5f;
    float *fp1 = &fa[0];
    float *fp2 = &fa[3];
    fp1++;
    printf("stride sz=%zu diff=%lld elem=%.2f\n",
           sizeof(fa), (long long)(fp2 - fp1), (double)*fp1);

    /* Pass-by-value float & variadic float->double promotion */
    float pbv = add_f32(lf, 2.25f);
    double va = sum_va_f32(3, lf, g_f, pbv);
    printf("call %.2f va %.2f\n", (double)pbv, va);

    /* Struct array & pointer member updates */
    struct State loc = { { 3, 4 }, { 5u }, 2.5f, 6.5, 7u, 13u };
    struct State arr[2];
    arr[0] = g_st;
    arr[1] = loc;
    struct State *p = &arr[1];
    p->fl += 1.0f;
    p->d += 0.5;
    p->bf1 = 15u;
    printf("vals %d %d %u %.2f %.2f %u %u | %.2f %.2f %u %zu\n",
           arr[0].in.x, arr[0].in.y, arr[0].mx.u,
           (double)arr[0].fl, arr[0].d, arr[0].bf1, arr[0].bf2,
           (double)p->fl, p->d, p->bf1, sizeof(arr));
    return 0;
}
