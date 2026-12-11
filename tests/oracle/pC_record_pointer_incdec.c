#include <stdio.h>
struct Node { int v[3]; };
static struct Node *global_cursor;
static int forward(struct Node *p) {
    int a = (p++)->v[2];
    int b = (++p)->v[1];
    return a + b;
}
int main(void) {
    struct Node arr[3] = {{{1, 2, 3}}, {{4, 5, 6}}, {{7, 8, 9}}};
    struct Node *p = &arr[2];
    int x = (p--)->v[2]++;
    int y = (--p)->v[0]--;
    global_cursor = arr;
    int g = (global_cursor++)->v[1];
    int h = (++global_cursor)->v[2];
    printf("%d %d %d %d %d; %d %d\n", forward(arr), x, y, g, h, arr[0].v[0], arr[2].v[2]);
    return 0;
}
