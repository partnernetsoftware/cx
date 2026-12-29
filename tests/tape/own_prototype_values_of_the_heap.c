/* The heap functions as values where the program itself declares them, without the header: in a static initializer, in a
 * local, as an argument and in a comparison, beside direct calls of the same names. */
typedef unsigned long size;
int printf(const char *, ...);
int strcmp(const char *, const char *);
void *malloc(size);
void *calloc(size, size);
void *realloc(void *, size);
void free(void *);
static struct { void *(*get)(size); void *(*zero)(size, size); void *(*more)(void *, size); void (*give)(void *); }
    heap = {malloc, calloc, realloc, free};
static void *twice(void *(*get)(size), size n) { char *p = get(2 * n); if (p) p[2 * n - 1] = 7; return p; }

int main(void) {
    void *(*get)(size) = malloc;
    void (*give)(void *) = free;
    char *a = heap.get(16), *b = heap.zero(4, 4), *c = malloc(8), *d = twice(get, 9), *e = calloc(2, 3);
    int sum = 0;
    for (int i = 0; i < 16; i++) { a[i] = (char)i; sum += b[i]; }
    a = heap.more(a, 4000);
    a[3999] = 1;
    c[7] = 5;
    c = realloc(c, 600);
    printf("%d %d %d %d %d\n", sum, a[15], c[7], d[17], e[5]);
    printf("%d %d %d\n", get == malloc, heap.give == give, heap.get == get);
    heap.give(a);
    give(b);
    free(c);
    free(d);
    heap.give(e);
    return 0;
}
