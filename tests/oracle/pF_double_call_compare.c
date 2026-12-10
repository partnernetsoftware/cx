#include <stdio.h>
static double get_ttl(void) { return 8.0; }
static double forward(void);
int main(void) {
    printf("neq=%d eq=%d forward=%d format=%.1f\n", get_ttl() != 8.0, get_ttl() == 8.0, 1.5 == forward(), get_ttl());
    double nan = 0.0 / 0.0;
    printf("unordered=%d %d %d %d\n", nan == get_ttl(), nan != 8.0, nan < 8.0, nan <= 8.0);
    return 0;
}
static double forward(void) { return 1.5; }
