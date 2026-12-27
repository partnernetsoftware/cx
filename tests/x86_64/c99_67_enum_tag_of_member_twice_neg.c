// covers: C99-6.7.2.3
/* C99 6.7.2.3p1: the content of a tag is defined once in a scope; the members of a structure do not make one. */
typedef struct { enum tag { ONE = 1 } a; enum tag { TWO = 2 } b; } Pair;
int main(void) { return 0; }
