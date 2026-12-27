/* No declaration in scope gives the extent: the array has elements, but nobody knows how many (C99 6.7.5.2p4). */
#include <stdio.h>

struct pair { int left, right; };
int late[];
struct pair pairs[];
extern int other[];

static int nth(int i) { extern int late[]; return late[i]; }
static int second(void) { extern int late[]; return late[1]; }
static int last(void) { extern int late[]; int *p = late; return p[4] + *(late + 3); }
static int right(int i) { extern struct pair pairs[]; return pairs[i].right + pairs[1].left; }
static int foreign(int i) { extern int other[]; return other[i] + other[1]; }
static int unseen(int i) { extern short only[]; return only[i] + only[1]; }

int late[5] = {1, 2, 3, 4, 5};
struct pair pairs[3] = {{1, 2}, {3, 4}, {5, 6}};
int other[3] = {10, 20, 30};
short only[3] = {100, 200, 300};

int main(void) {
    printf("%d %d %d\n", nth(4), second(), last());
    printf("%d %d %d\n", right(2), foreign(2), unseen(2));
    return 0;
}
