// covers: C99-6.2.2
/* C99 6.7p3: a second declaration of an object without linkage in one scope. */
int main(void) { int x = 1; int x = 2; return x - 2; }
