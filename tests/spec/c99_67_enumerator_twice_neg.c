// covers: C99-6.7.2.2
/* C99 6.7p3: an enumerator is declared once in a scope; the members of a structure do not make one. */
typedef struct { enum { SAME = 1 } a; enum { SAME = 2 } b; } Pair;
int main(void) { return 0; }
