#include <stdio.h>

typedef struct js_val {
    int kind;
    struct js_val **items;
} js_val;

int main(void) {
    js_val child1, child2;
    child1.kind = 42; child1.items = 0;
    child2.kind = 99; child2.items = 0;
    js_val *arr[2];
    arr[0] = &child1;
    arr[1] = &child2;
    js_val root;
    root.kind = 1;
    root.items = arr;
    js_val *models = &root;
    printf("%d %d\n", models->items[0]->kind, models->items[1]->kind);
    return 0;
}
