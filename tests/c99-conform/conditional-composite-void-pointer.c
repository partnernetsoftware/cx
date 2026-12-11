// covers: C99-6.5.15 6.3.2.3
#include <stddef.h>
#include <stdio.h>

static const int *pick(int flag, int *p, const void *q)
{
    const void *v = flag ? p : q;
    return v;
}

int main(void)
{
    int a = 13;
    const int b = 29;
    const int *none = 0 ? &b : NULL;
    printf("%d %d %d %d\n", *pick(1, &a, &b), *pick(0, &a, &b),
           pick(0, &a, NULL) == NULL, none == NULL);
    return 0;
}
