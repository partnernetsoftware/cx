#include <stdio.h>

struct Input { short *seq; short **alias; };

static int check(const struct Input *in) {
    int first = (*in->seq)++;
    int next = ++*in->seq;
    int prev = (*in->seq)--;
    if (first != -12 || next != -10 || prev != -10) return 1;
    (**in->alias)++;
    int n = --**in->alias;
    return n == -11 ? 0 : 2;
}

int main(void) {
    short a[3] = {71, -12, 93};
    short *value = a + 1;
    struct Input s[2];
    s[0].seq = value;
    s[0].alias = &value;
    if (check(&s[0])) return 1;
    int i = 0;
    (*s[i++].seq) += 20;
    int old = (**s[0].alias)--;
    if (old != 9 || *value != 8 || i != 1 || a[0] != 71 || a[2] != 93) return 2;
    printf("MEMBER_POINTEE MATCH %d %d\n", old, *value);
    return 0;
}
