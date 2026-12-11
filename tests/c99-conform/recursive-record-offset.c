// covers: C99-6.7.2.3 C99-7.17
#include <stddef.h>
#include <stdio.h>

struct Node {
    struct Node *next;
    struct Payload { char label; int value[2]; } data;
};
static int sum(const struct Node *p) {
    return p ? p->data.value[1] + sum(p->next) : 0;
}
int main(void) {
    struct Node tail = {0, {'T', {2, 5}}};
    struct Node head = {&tail, {'H', {3, 7}}};
    size_t off = offsetof(struct Node, data.value[1]);
    size_t real = (size_t)((unsigned char *)&head.data.value[1] - (unsigned char *)&head);
    printf("%d %d %d %d\n", sum(&head), (int)(off == real),
           head.next->data.label, (int)offsetof(struct Node, next));
    return 0;
}
