#include <stdio.h>

typedef double (*clock_fn)(void *ctx);
struct Clock { double now; };
struct Sample { double ts; };
struct Cache { clock_fn tick; void *ctx; struct Sample samples[2]; };

static double fake_tick(void *arg) {
    return ((struct Clock *)arg)->now;
}

static void capture(struct Cache *c, int index) {
    double now;
    now = c->tick(c->ctx);
    double stored = (c->samples[index].ts = c->tick(c->ctx));
    printf("%.6f %.6f %.6f\n", now, stored, c->samples[index].ts);
}

int main(void) {
    struct Clock clock;
    struct Cache cache;
    clock.now = 1000.0;
    cache.tick = fake_tick;
    cache.ctx = &clock;
    capture(&cache, 1);
    clock.now = -0.25;
    capture(&cache, 0);
    return 0;
}
