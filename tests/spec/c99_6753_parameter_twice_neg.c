// covers: C99-6.7.5.3
/* C99 6.7.5.3: two parameters of one name. */
static int f(int a, int a) { return a; }
int main(void) { return f(0, 0); }
