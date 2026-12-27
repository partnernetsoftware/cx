// covers: C99-6.8.6.4
/* C99 6.8.6.4p3, 6.5.16.1p1: a scalar is not converted to the returned structure. */
struct R { int a; };
static struct R f(void) { return 1; }
int main(void) { return f().a - 1; }
