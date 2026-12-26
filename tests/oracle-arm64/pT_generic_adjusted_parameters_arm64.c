/* A parameter written as an array or a function is a pointer, and keeps the qualifiers behind it. */
#include <stdio.h>
const char *cb0(void) { return "x"; } typedef const char *FP(void);
int (*a)(const char *(*)(void)); int (*b)(const char *cb(void)); int (*c)(FP); int (*d)(const int *); int (*e)(const int x[3]); int (*f)(int x[]);
int g(const char *cb(void), FP h, const char *(*k)(void), const int x[2]) {
  printf("%d %d %d %d\n", _Generic(cb, const char *(*)(void): 1, default: 0), _Generic(h, const char *(*)(void): 1, default: 0), _Generic(k, const char *(*)(void): 1, default: 0), _Generic(x, const int *: 1, default: 0));
  printf("%d %d %d\n", _Generic(cb, char *(*)(void): 1, default: 0), _Generic(h, char *(*)(void): 1, default: 0), _Generic(x, int *: 1, default: 0));
  printf("%d %d %d\n", _Generic(cb(), const char *: 1, default: 0), _Generic(h(), char *: 1, default: 0), _Generic(k(), const char *: 1, default: 0));
  return cb()[0] + h()[0] + k()[0] + x[1]; }
int main(void) {
  int x[2] = {1, 2};
  printf("%d %d %d\n", _Generic(b, int (*)(const char *(*)(void)): 1, default: 0), _Generic(a, int (*)(const char *(void)): 1, default: 0), _Generic(c, int (*)(const char *(*)(void)): 1, default: 0));
  printf("%d %d %d\n", _Generic(b, int (*)(char *(*)(void)): 1, default: 0), _Generic(a, int (*)(char *(void)): 1, default: 0), _Generic(c, int (*)(char *(*)(void)): 1, default: 0));
  printf("%d %d %d %d\n", _Generic(d, int (*)(const int[]): 1, default: 0), _Generic(e, int (*)(const int *): 1, default: 0), _Generic(e, int (*)(int *): 1, default: 0), _Generic(f, int (*)(int *): 1, default: 0));
  printf("%d %d %d\n", _Generic(cb0, const char *(*)(void): 1, default: 0), _Generic(&cb0, const char *(*)(void): 1, default: 0), _Generic(&cb0, char *(*)(void): 1, default: 0));
  printf("%d\n", g(cb0, cb0, cb0, x));
  return 0; }
