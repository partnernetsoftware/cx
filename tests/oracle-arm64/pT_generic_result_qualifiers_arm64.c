/* The qualifiers of the value that a function returns do not count; those behind a returned pointer do. */
#include <stdio.h>
struct R { int a; }; typedef const unsigned CU; typedef const int *PCI; typedef const int (*FC)(void); typedef int FI(void); typedef const int FCI(void);
const unsigned (*r)(void); CU (*r2)(int); const char *(*s)(void); char *(*s2)(void); char *const (*s3)(void); volatile int (*v)(int);
const unsigned (*arr[2])(void); const unsigned (**pp)(void); unsigned (*const *pc)(void); const struct R (*st)(void); PCI (*pi)(void); FC fc; FI *fi; FCI *fci;
int (*cb)(const int (*)(void)); const int cf(void); struct S { const int (*m)(void); const char *(*n)(void); } o;
int main(void) {
  const int (*l)(void) = 0; static const int (*sl)(void);
  printf("%d %d\n", _Generic(r, unsigned (*)(void): 1, default: 0), _Generic(r, const unsigned (*)(void): 1, default: 0));
  printf("%d %d\n", _Generic(r2, unsigned (*)(int): 1, default: 0), _Generic(r2, CU (*)(int): 1, default: 0));
  printf("%d %d\n", _Generic(s, char *(*)(void): 1, default: 0), _Generic(s, const char *(*)(void): 1, default: 0));
  printf("%d %d\n", _Generic(s2, char *(*)(void): 1, default: 0), _Generic(s2, const char *(*)(void): 1, default: 0));
  printf("%d %d\n", _Generic(s3, char *(*)(void): 1, default: 0), _Generic(s3, const char *(*)(void): 1, default: 0));
  printf("%d %d\n", _Generic(v, int (*)(int): 1, default: 0), _Generic(arr[1], unsigned (*)(void): 1, default: 0));
  printf("%d %d\n", _Generic(pp, unsigned (**)(void): 1, default: 0), _Generic(pc, unsigned (**)(void): 1, default: 0));
  printf("%d %d\n", _Generic(st, struct R (*)(void): 1, default: 0), _Generic(pi, const int *(*)(void): 1, default: 0));
  printf("%d %d %d\n", _Generic(fc, int (*)(void): 1, default: 0), _Generic(fi, const int (*)(void): 1, default: 0), _Generic(fci, int (*)(void): 1, default: 0));
  printf("%d %d\n", _Generic(cb, int (*)(int (*)(void)): 1, default: 0), _Generic(cf, int (*)(void): 1, default: 0));
  printf("%d %d %d\n", _Generic(o.m, int (*)(void): 1, default: 0), _Generic(o.n, const char *(*)(void): 1, default: 0), _Generic(o.n, char *(*)(void): 1, default: 0));
  printf("%d %d\n", _Generic(l, int (*)(void): 1, default: 0), _Generic(sl, int (*)(void): 1, default: 0));
  return 0; }
