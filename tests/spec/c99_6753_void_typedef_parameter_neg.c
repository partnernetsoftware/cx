// covers: C99-6.7.5.3
/* C99 6.7.5.3p4: a parameter of a function definition has a complete type; a typedef of void is none. */
typedef void V;
static int f(V z) { return 1; }
int main(void) { return f(1); }
