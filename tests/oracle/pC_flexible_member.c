/* C99 flexible array member, including one inside a nested access path. */
#include <stdio.h>
#include <stdlib.h>
struct Vec { int n; double x[]; };
struct Row { char tag; struct Vec *v; };
int main(void) {
    struct Vec *v = malloc(sizeof(struct Vec) + 6 * sizeof(double));
    v->n = 6;
    for (int i = 0; i < v->n; i++) v->x[i] = i * 1.5;
    struct Row r = {'r', v};
    double s = 0;
    for (int i = 0; i < r.v->n; i++) s += r.v->x[i];
    printf("%d %c %.2f %.2f\n", (int)sizeof(struct Vec), r.tag, r.v->x[5], s);
    free(v);
    return 0;
}
