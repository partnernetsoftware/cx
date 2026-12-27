// covers: C11-6.5.1.1
/* Negative C11-6.5.1.1 fixture: no association has the type of the controlling expression, whose parameter points to a
 * volatile int. A compiler that does not know the qualifiers of a member in typeof MUST refuse, not guess. */
struct { volatile int *p; } seen;
static int f(int a, __typeof__(seen.p) p) { return a + *p; }
int main(void) { return _Generic(f, int (*)(int, int *): 1); }
