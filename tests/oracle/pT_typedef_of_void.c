/* A typedef of void is void: what points to it is void *, not char *. */
#include <stdio.h>
#define NAME(e) _Generic((e), void *: "void *", const void *: "const void *", void **: "void **", char *: "char *", char **: "char **", default: "other")
typedef void V; typedef V W; typedef const V C;
int n = 7, a[2] = {1, 2}; V *p; V **pp; W *w; C *c = &n; static V *start = a; extern V *later; struct { V *in; const V *read; } s = {&n, &n};
static int take(V *x, const V *y, V **z) { printf("%s, %s, %s\n", NAME(x), NAME(y), NAME(z)); return *(int *)x; }
static V *give(V *x) { return x; }
static V set(int x) { if (x < 0) return; n = x; }
static int call(V (*f)(int), int x) { f(x); return n; }
int main(void) {
    V *local = &n; static V *kept = a; int *back = local;
    printf("%s, %s, %s, %s\n", NAME(p), NAME(pp), NAME(w), NAME(c));
    printf("%s, %s, %s, %s\n", NAME(local), NAME(kept), NAME(s.in), NAME(s.read));
    printf("%s, %s, %s\n", NAME(give(p)), NAME((V *)a), NAME(later));
    printf("%d %d %d\n", take(&n, &n, &p), *(int *)start, *(int *)kept);
    printf("%d %d %d\n", start == a, *(const int *)c, *back);
    set(-1); printf("%d\n", n); printf("%d\n", call(set, 9)); (V)n;
    printf("%d %d %d\n", (int)sizeof(V *), *(int *)later, ((int *)give(a))[1]);
    return 0;
}
V *later = &n;
