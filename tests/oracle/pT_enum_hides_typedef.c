/* C99 6.2.1p4: an enumeration constant of a block hides the typedef of the same name. */
#include <stdio.h>
typedef short T; typedef struct { char c[5]; } S;
int main(void) { { enum { T = 7 }; printf("%d %d %d %d\n", T, (int)sizeof(T), (T) - 1, -(T)); }
 { enum { S = 3 }; char a[S], b[sizeof(S)]; printf("%d %d %d\n", (int)sizeof a, (int)sizeof b, (S) - 1); }
 { typedef double T; { enum { T = 9 }; printf("%d %d\n", (int)sizeof(T), (T) + 1); { typedef char T; printf("%d\n", (int)sizeof(T)); } printf("%d\n", (int)sizeof(T)); } printf("%d\n", (int)sizeof(T)); }
 printf("%d %d\n", (int)sizeof(T), (int)sizeof(S)); { enum { T = 7 }; printf("%d\n", (T) - 1); printf("%d\n", -(T)); printf("%d\n", (T) + 1); printf("%d\n", (int)sizeof(T)); { int x[sizeof(T)]; printf("%d\n", (int)sizeof x); } }
 return 0; }
