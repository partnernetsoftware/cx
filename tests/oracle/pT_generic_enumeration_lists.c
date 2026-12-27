/* Two associations for different enumerations are two types (C99 6.7.2.2p4, C11 6.5.1.1p2). */
#include <stdio.h>
enum e { A, B }; enum g { C, D }; enum e v, *p;
int main(void) {
    printf("%d %d\n", _Generic(p, enum g *: 1, enum e *: 2, int *: 3), _Generic(v, enum g: 1, enum e: 2, default: 3));
    return 0; }
