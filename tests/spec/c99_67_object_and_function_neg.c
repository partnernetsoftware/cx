// covers: C99-6.2.2
/* C99 6.2.2, 6.7p4: a function and an object of one name. */
static int f(void) { return 1; }
extern int f;
int main(void) { return 0; }
