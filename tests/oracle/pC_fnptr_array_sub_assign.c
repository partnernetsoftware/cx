#include <stdio.h>

typedef struct { int a; int b; } Pair;

static int f1(int x) { return x + 10; }
static int f2(int x) { return x * 3; }

static int (*g_fn_arr[4])(int);
static Pair g_s_arr[4];
static int *g_p_arr[4];

int main(void) {
    int i = 0, j = 0, k = 0;
    int v1 = 11, v2 = 22;
    Pair p1 = { 3, 4 };
    Pair p2 = { 7, 8 };

    g_fn_arr[i++] = f1;
    g_fn_arr[i++] = f2;
    g_s_arr[j++] = p1;
    g_s_arr[j++] = p2;
    g_p_arr[k++] = &v1;
    g_p_arr[k++] = &v2;

    printf("%d %d %d %d %d %d %d %d %d\n",
           i, j, k,
           g_fn_arr[0](5), g_fn_arr[1](5),
           g_s_arr[0].a + g_s_arr[1].b,
           g_s_arr[1].a + g_s_arr[0].b,
           *g_p_arr[0], *g_p_arr[1]);
    return 0;
}
