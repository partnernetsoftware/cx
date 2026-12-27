// covers: C99-6.2.1
/* C99 6.2.1p4: a parameter has the scope of the body, which is one block. */
static int f(int x) { int x = 1; return x; }
int main(void) { return f(0) - 1; }
