#include <stdio.h>

struct Node { const char *name; int val; struct Node *next; };
typedef struct Node Node;
union Val { int i; long l; };

int main(void) {
    struct Node b = {"b", 22, 0};
    struct Node a = {"a", 11, &b};
    struct Node *empty = 0;
    int s1 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0;

    for (struct Node *p = empty; p; p = p->next) s1 += p->val;
    for (const struct Node *p = &a; p; p = p->next) s2 += p->val;
    for (Node *p = &a; p; p = p->next) s3 += p->val;
    for (Node *p = empty; p; p = p->next) s3 += 100;

    union Val u = {42};
    union Val *up0 = 0;
    for (union Val *u0 = up0; u0; u0 = 0) s4 += 100;
    for (union Val *u1 = &u; u1; u1 = 0) s4 += u1->i;

    struct Node *arr[3];
    arr[0] = &a; arr[1] = &b; arr[2] = 0;
    for (struct Node **pp = arr; *pp; pp++) s5 += (*pp)->val;

    int nums[3] = {3, 4, 0};
    for (int *ip = nums; *ip; ip++) s6 += *ip;

    const char *str = "hi";
    for (const char *cp = str; *cp; cp++) s7 += *cp;

    void *vp0 = 0;
    for (void *vp = vp0; vp; vp = 0) s8 += 100;
    for (void *vp = &u; vp; vp = 0) s8 += 7;

    printf("%d %d %d %d %d %d %d %d\n", s1, s2, s3, s4, s5, s6, s7, s8);
    return 0;
}
