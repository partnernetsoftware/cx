// covers: C99-6.5.2.2
#include <stdio.h>

struct State { int total; int steps; };
static struct State step(struct State s, int n) {
    if (n == 0) return s;
    struct State next = {s.total + n, s.steps + 1};
    struct State tail = step(next, n - 1);
    tail.total += s.steps;
    return tail;
}

int main(void) {
    struct State initial = {2, 1};
    struct State result = step(initial, 4);
    printf("%d %d %d %d\n", result.total, result.steps, initial.total, initial.steps);
    return 0;
}
