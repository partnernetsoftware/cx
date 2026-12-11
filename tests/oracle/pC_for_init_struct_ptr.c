#include <stdio.h>
#include <string.h>

struct Node { const char *name; int val; struct Node *next; };
static struct Node *empty_head;

static struct Node *find_node(struct Node *head, const char *key) {
    for (struct Node *p = head; p; p = p->next) {
        if (strcmp(p->name, key) == 0) return p;
    }
    return 0;
}

int main(void) {
    struct Node b = {"b", 22, 0};
    struct Node a = {"a", 11, &b};
    struct Node *r0 = find_node(empty_head, "a");
    struct Node *r1 = find_node(&a, "b");
    struct Node *r2 = find_node(&a, "z");
    printf("%d %d %d\n", r0 != 0, r1 ? r1->val : -1, r2 != 0);
    return 0;
}
