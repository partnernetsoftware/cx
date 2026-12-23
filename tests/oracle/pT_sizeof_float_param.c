/* sizeof a float parameter is 4 whatever its position, so copying it by size
 * leaves the next member alone. */
#include <stdio.h>
#include <string.h>
typedef float F;
struct P { float v; int tag; };
static int first(struct P *p, float x) {
    char room[sizeof x];
    memcpy(&p->v, &x, sizeof x);
    return (int)sizeof x * 100 + (int)sizeof(x) * 10 + (int)sizeof room;
}
static int alias(int k, const F x, double d) {
    float t[4] = { 1, 2, 3, 4 };
    return (int)(sizeof t / sizeof x) * 100 + (int)sizeof d * 10 + k + (int)x;
}
static int tenth(float a, float b, float c, float d, float e, float f, float g, float h, float i, float x) {
    struct P q = { 0, 7 };
    memcpy(&q.v, &x, sizeof(x));
    return (int)(a + b + c + d + e + f + g + h + i) + (int)(q.v * 10) + q.tag + (int)sizeof x * 100;
}
static int after_ints(int a, int b, int c, int d, int e, int f, int g, float x) {
    return a + b + c + d + e + f + g + (int)sizeof x * 100 + (int)sizeof(x + 1) * 10 + (int)x;
}
int main(void) {
    struct P p = { 0, 42 };
    int r = first(&p, 1.5f);
    printf("%d %.2f %d\n", r, p.v, p.tag);
    printf("%d\n", alias(1, 2.5f, 3.5));
    printf("%d\n", tenth(1, 1, 1, 1, 1, 1, 1, 1, 1, 2.5f));
    printf("%d\n", after_ints(1, 1, 1, 1, 1, 1, 1, 3.5f));
    return 0;
}
