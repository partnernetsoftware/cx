/* C99 6.2.1p4, 6.6: the enumeration constant of a block, not the file-scope object, gives the size in an extent and a case label. */
#include <stdio.h>
static short X;
static double Y;
static int extent(void) { enum { X = 3 }; char ok[sizeof(X) == 4 ? 5 : -1]; return (int)sizeof ok; }
static int label(int k) { enum { X = 3 }; switch (k) { case sizeof(X): return 1; case 2: return 2; } return 0; }
static int object(int k) { switch (k) { case sizeof(X): return 1; case sizeof(Y): return 2; } return 0; }
int main(void) { printf("%d %d %d %d %d %d\n", extent(), label(4), label(2), object(2), object(8), object(4)); return 0; }
