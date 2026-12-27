/* Shared by the gptr_*.c cases. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define GP_CAT2(a, b) a##b
#define GP_CAT(a, b) GP_CAT2(a, b)
#define GP_STR2(a) #a
#define GP_STR(a) GP_STR2(a)
static int gp_k[3] = {0, 1, 2};
static unsigned gp_h;
static void gp_mix(const void *p, int n) {
    const unsigned char *b = (const unsigned char *)p;
    for (int i = 0; i < n; i++) gp_h = (gp_h ^ b[i]) * 16777619u;
}
