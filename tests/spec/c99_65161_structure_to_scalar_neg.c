// covers: C99-6.5.16.1
/* C99 6.5.16.1p1: a structure is not assigned to a scalar. */
struct R { int a; } r = {3};
int main(void) { int x = 0; x = r; return x - 3; }
