#include <stdio.h>

struct Widths {
    signed char s[3];
    unsigned char u[3];
    short h[3];
    unsigned short w[3];
    unsigned int i[3];
};
static struct Widths global;

int main(void) {
    struct Widths local;
    struct Widths *p = &global;
    int n = 0;
    local.s[0] = -1; local.s[1] = 23;
    local.u[0] = 250; local.u[1] = 24;
    local.h[0] = -30000; local.h[1] = 25;
    local.w[0] = 60000; local.w[1] = 26;
    local.i[0] = 4000000000U; local.i[1] = 27U;
    p->s[n++] = local.s[0];
    p->u[0] = local.u[0];
    p->h[0] = local.h[0];
    p->w[0] = local.w[0];
    p->i[0] = local.i[0];
    if (p->s[0] != -1 || p->u[0] != 250 || p->h[0] != -30000 ||
        p->w[0] != 60000 || p->i[0] != 4000000000U || n != 1) return 1;
    if (local.s[1] != 23 || local.u[1] != 24 || local.h[1] != 25 ||
        local.w[1] != 26 || local.i[1] != 27U) return 2;
    p->u[2] = 250;
    p->u[2] += 50;
    if (p->u[2] != 44) return 3;
    if ((p->u[2] = (unsigned int)(p->w[0] / 200)) != 44) return 4;
    printf("WIDTH MATCH\n");
    return 0;
}
