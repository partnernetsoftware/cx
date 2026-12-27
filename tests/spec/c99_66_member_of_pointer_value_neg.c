// covers: C99-6.6
/* The value of a pointer object is no constant expression (C99 6.6p9). */
struct s { int a, b; } o, *p = &o;
int *q = &p->b;
int main(void) { return q == &o.b ? 0 : 1; }
