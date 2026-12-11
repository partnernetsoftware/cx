// covers: C99-6.5.3
#include <stdio.h>

struct Inner { char bytes[96]; int matrix[3][4]; };
union Store { struct Inner inner; short words[19]; };
struct Report {
    struct Inner inner;
    union Store store;
    char previous[96];
    int (*row_pointer)[4];
    int *pointers[5];
};

static struct Report global;
static int constant_size = sizeof(((struct Report *)0)->previous);

int main(void) {
    struct Report s;
    struct Report *p = 0;
    union Store *u = 0;
    int index = 0;
    printf("base=%d,%d,%d,%d,%d,%d\n", constant_size,
           (int)sizeof(((struct Report *)0)->previous), (int)sizeof(p->previous),
           (int)sizeof(s.previous), (int)sizeof((s.previous)), (int)sizeof global.previous);
    printf("nested=%d,%d,%d,%d\n",
           (int)sizeof(s.inner.bytes), (int)sizeof(p->store.inner.bytes),
           (int)sizeof(u->words), (int)sizeof(((union Store *)0)->words));
    printf("matrix=%d,%d,%d,%d index=%d\n",
           (int)sizeof(p->inner.matrix), (int)sizeof(p->inner.matrix[index++]),
           (int)sizeof(s.inner.matrix[1][2]), (int)sizeof((p->inner.matrix)[1]), index);
    printf("pointer=%d,%d,%d,%d,%d,%d,%d\n",
           (int)sizeof(p->row_pointer), (int)sizeof(p->row_pointer[0]), (int)sizeof(*p->row_pointer),
           (int)sizeof(p->pointers), (int)sizeof(p->pointers[0]),
           (int)sizeof(*p->pointers), (int)sizeof(p->pointers + 0));
    printf("converted=%d,%d,%d\n", (int)sizeof(++index, p->previous),
           (int)sizeof((void *)p->previous), (int)sizeof((p->previous) + 0));
    return index != 0;
}
