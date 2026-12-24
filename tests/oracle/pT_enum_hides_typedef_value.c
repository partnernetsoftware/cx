/* C99 6.2.1p4: sizeof reads the enumeration constant of the block, not the typedef of the same name. */
#include <stdio.h>
typedef short T;
typedef struct { char c[5]; } S;
static int p(short T) { { enum { T = 6 }; return (int)sizeof(T); } }
int main(void) {
  { enum { T = 7 }; char b[sizeof(T)]; printf("%d %d %d\n", T, (int)sizeof(T), (int)sizeof b); }
  { enum { S = 3 }; char a[S], b[sizeof(S)]; printf("%d %d %d\n", (int)sizeof(S), (int)sizeof a, (int)sizeof b); }
  { typedef double T; { enum { T = 9 }; printf("%d\n", (int)sizeof(T)); { typedef char T; printf("%d\n", (int)sizeof(T)); } printf("%d\n", (int)sizeof(T)); } printf("%d\n", (int)sizeof(T)); }
  printf("%d %d %d\n", (int)sizeof(T), (int)sizeof(S), p(1));
  return 0;
}
