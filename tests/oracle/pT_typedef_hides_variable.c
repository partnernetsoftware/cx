/* C99 6.2.1p4: typedefs, variables and enumeration constants of nested blocks hide each other. */
#include <stdio.h>
typedef short T; typedef short V;
int main(void) {
  { enum { T = 5 }; printf("a %d %d %d\n", (int)sizeof(T), (int)sizeof(T + 1), (int)sizeof T); }
  { enum { V = 5 }; char z[sizeof(V)]; int y[V]; printf("b %d %d\n", (int)sizeof z, (int)sizeof y); }
  { short T = 5; printf("c %d %d %d %d\n", (int)sizeof(T), (int)sizeof(T + 1), (int)sizeof(char[sizeof(T)]), (int)((T) + 2)); }
  { char T = 5; { enum { T = 3 }; printf("d %d %d\n", (int)sizeof(T), (int)sizeof(int[T])); } printf("e %d\n", (int)sizeof(T)); }
  { enum { T = 5 }; { char T = 3; printf("f %d %d\n", (int)sizeof(T), (int)(T)); } printf("g %d\n", (int)sizeof(T)); }
  { typedef double T; { T z[2]; printf("h %d\n", (int)sizeof z); } { short T = 1; printf("i %d\n", (int)sizeof(T)); } printf("j %d\n", (int)sizeof(T)); }
  { enum { T = 5 }; { typedef double T; printf("k %d %d\n", (int)sizeof(T), (int)sizeof(T[3])); } printf("l %d\n", (int)sizeof(T)); }
  { enum { T = 5 }; printf("m %d\n", (int)sizeof(char[sizeof(T)])); { short T = 2; printf("n %d\n", (int)sizeof(char[sizeof(T)])); } }
  { int a = 1; { typedef double a; a z = 2; printf("o %d %d\n", (int)sizeof(a), (int)z); } printf("p %d\n", a); }
  { short a = 1; { static long a = 2; printf("q %d\n", (int)sizeof(a)); } { enum { a = 4 }; printf("r %d\n", (int)sizeof(a)); } printf("s %d\n", (int)sizeof(a)); }
  return 0; }
