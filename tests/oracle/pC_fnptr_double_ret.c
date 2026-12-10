#include <stdio.h>

typedef struct {
    double now;
} Ctx;

typedef double (*now_fn_t)(void *);

typedef struct {
    now_fn_t now_fn;
    void *ctx;
} Cache;

static double fake_now(void *p) {
    return ((Ctx *)p)->now;
}

int main(void) {
    Ctx ctx;
    ctx.now = 1000.0;
    Cache c;
    c.now_fn = fake_now;
    c.ctx = &ctx;
    double ts = c.now_fn(c.ctx);
    ctx.now = 1010.0;
    double now = c.now_fn(c.ctx);
    double d_from_int = 42;
    printf("%.1f %.1f %.1f %d\n", ts, now, d_from_int, (now - ts > 2.0) ? 1 : 0);
    return 0;
}
