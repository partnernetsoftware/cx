#include <stdio.h>
#include <stdint.h>

/* Pointer casts in static initializers: null and integer constants cast to
   a pointer, and address constants cast to another pointer type. */
typedef struct DB DB;
struct DB { int x; };
typedef unsigned short u16;
struct C { int a, b; } cfg = {5, 6};
static int arr[4] = {1, 2, 3, 4};
static void fn(void) {}
struct F { short n; void *u; const char *s; void (*x)(void); };
static struct F t[] = {
    {1, (void *)&cfg, "a", fn},
    {2, (void *)0, "b", 0},
    {3, (void *)arr, "c", fn},
    {4, (char *)&arr[2], "d", 0},
    {5, ((void *)(7)), "e", 0},
    {6, (void *)(intptr_t)(9), "f", 0},
    {7, (DB *)0, "g", 0},
};
static void *gp = (void *)42;
static const char *z = (char *)0;
typedef struct M { union { double r; long long i; } u; char *z; int n; u16 flags; DB *db; int sz; } M;

static int local_static(int k) {
    static const M nullm = { {0}, (char *)0, (int)0, (u16)1, (DB *)0, (int)0 };
    return k + nullm.flags + (nullm.db == 0) + nullm.n + (nullm.z == 0);
}

int main(void) {
    printf("%d %d %d %d\n", ((struct C *)t[0].u)->b, t[1].u == 0, ((int *)t[2].u)[3], *(int *)t[3].u);
    printf("%d %d %d %d\n", (int)(intptr_t)t[4].u, (int)(intptr_t)t[5].u, t[6].u == 0, t[2].x == fn);
    printf("%d %d %d %d\n", (int)(intptr_t)gp, z == 0, local_static(3), (int)(sizeof t / sizeof *t));
    return 0;
}
