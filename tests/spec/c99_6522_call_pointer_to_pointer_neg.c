// covers: C99-6.5.2.2
/* Negative C99-6.5.2.2 fixture: a pointer to a pointer to function is not a function; its call MUST be refused. */
typedef int (*callback)(int);
static int next(int x) { return x + 1; }
static callback direct = next, *indirect = &direct;
int main(void) { return indirect(1); }
