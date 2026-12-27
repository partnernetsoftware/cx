// covers: C99-6.2.1
// covers: C99-6.7.2.3
/* C99 6.7.2.3p7: `struct S;` in a block declares a new tag there; a definition in a block never
   completes an incomplete tag of an outer scope. */
#include <stdio.h>

struct S { int x[5]; };
struct Late;
struct Late *late;
struct B { char y[70]; };

static int hides(void) {
    struct S;
    struct S *p;
    struct S { short h[3]; };
    p = 0;
    return sizeof *p * 100 + sizeof(struct S);
}

static int hides_kind(void) {
    union S;
    union S *p;
    union S { char c[2]; double z; } u;
    p = &u;
    u.z = 2.5;
    return (int)(p->z * 100) + sizeof *p;
}

static int inner_late(void) {
    struct Late { char a, b; } v = {1, 2};
    return v.b * 10 + sizeof v;
}
struct Late { long a, b; };

static int mutual(void) {
    struct B;
    struct A { struct B *b; int v; };
    struct B { long w; int z; };
    struct B arr[2] = {{1, 2}, {3, 4}};
    struct A a = {arr, 5};
    a.b++;
    return a.b->z * 100 + sizeof *a.b;
}

static int through_static(void) {
    struct S;
    static struct S *last;
    struct S { long a, b; };
    static struct S v[2] = {{1, 2}, {3, 4}};
    last = v;
    last++;
    return (int)last->b;
}

static int in_statements(void) {
    int sum = 0;
    for (int i = 0; i < 2; i++) {
        struct B;
        struct B *p;
        struct B { char c[3]; } z = {{1, 2, 0}};
        z.c[2] = (char)i;
        p = &z;
        sum += p->c[2] + (int)sizeof *p;
    }
    if (sum) {
        struct B;
        struct B { short s; };
        sum = sum * 10 + (int)sizeof(struct B);
    }
    switch (sum) {
    default: {
        struct B;
        struct B { int s[3]; };
        sum = sum * 100 + (int)sizeof(struct B);
    }
    }
    return sum;
}

static int alias(void) {
    struct S;
    typedef struct S *Ptr;
    struct S { char pad[8]; short b; };
    struct S v = {{0}, 77};
    Ptr p = &v;
    return p->b * 100 + (int)sizeof *p;
}

static int same_scope(struct S *p) {
    struct S v = {{1, 2, 3, 4, 5}};
    p = &v; /* no `struct S;` here: the file tag stays visible */
    return p->x[4] * 100 + (int)sizeof *p;
}

int main(void) {
    struct Late v[2] = {{1, 2}, {3, 4}};
    late = v;
    late++;
    printf("hides=%d kind=%d inner=%d mutual=%d\n", hides(), hides_kind(), inner_late(), mutual());
    printf("static=%d statements=%d alias=%d same=%d\n", through_static(), in_statements(), alias(), same_scope(0));
    printf("late=%d,%d,%d file=%d,%d\n", (int)late->b, (int)sizeof *late, (int)(late - v),
           (int)sizeof(struct S), (int)sizeof(struct B));
    return 0;
}
