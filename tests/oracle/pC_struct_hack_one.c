/* C89 struct hack: a trailing one-element array indexed past its declared size. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Name { int len; char text[1]; };
struct Words { short n; long w[1]; };
static struct Name *make(const char *s) {
    size_t n = strlen(s);
    struct Name *p = malloc(sizeof(struct Name) + n);
    p->len = (int)n;
    for (size_t i = 0; i <= n; i++) p->text[i] = s[i];
    return p;
}
int main(void) {
    struct Name *a = make("struct hack");
    struct Words *w = malloc(sizeof(struct Words) + 7 * sizeof(long));
    w->n = 8;
    for (int i = 0; i < w->n; i++) w->w[i] = (long)i * i - 3;
    long sum = 0;
    for (int i = 0; i < w->n; i++) sum += w->w[i];
    printf("%d %s %c %ld %ld\n", a->len, a->text, a->text[7], w->w[7], sum);
    free(a); free(w);
    return 0;
}
