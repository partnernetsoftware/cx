// covers: C99-6.5.2.3
/* The left side of . is a structure, not an array of structures (C99 6.5.2.3p1). */
struct s { int a, b; } row[2];
int *q = &row.b;
int main(void) { return q == &row[0].b ? 0 : 1; }
