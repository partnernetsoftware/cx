/* A block that declares size_t, FILE or struct stat again does not change the type of a library function. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include <sys/stat.h>
typedef int (*Compare)(const void *, const void *);
typedef struct tm Calendar;
typedef struct stat Status;
typedef FILE Stream;
static int order(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
static int inner(void) {
  typedef double size_t; typedef char FILE; typedef float ssize_t; typedef short time_t;
  struct tm { double own; }; struct stat { int own; };
  struct tm own = {2.5};
  size_t half = 0.5;
  int v[3] = {3, 1, 2};
  void (*sort)(void *, unsigned long, unsigned long, Compare) = &qsort;
  void *(*copy)(void *, const void *, unsigned long) = memcpy;
  int w[3];
  printf("%d", _Generic(&qsort, void (*)(void *, unsigned long, unsigned long, Compare): 1, default: 0));
  printf("%d", _Generic(malloc, void *(*)(unsigned long): 1, default: 0));
  printf("%d", _Generic(&strlen, unsigned long (*)(const char *): 1, default: 0));
  printf("%d", _Generic(&memcpy, void *(*)(void *, const void *, unsigned long): 1, void *(*)(void *, const void *, size_t): 2, default: 0));
  printf("%d", _Generic(&fclose, int (*)(Stream *): 1, int (*)(FILE *): 2, default: 0));
  printf("%d", _Generic(&fread, unsigned long (*)(void *, unsigned long, unsigned long, Stream *): 1, default: 0));
  printf("%d", _Generic(&gmtime, Calendar *(*)(const long *): 1, default: 0));
  printf("%d", _Generic(&mktime, long (*)(Calendar *): 1, long (*)(struct tm *): 2, default: 0));
  printf("%d", _Generic(&stat, int (*)(const char *, Status *): 1, int (*)(const char *, struct stat *): 2, default: 0));
  printf("%d", _Generic(&read, long (*)(int, void *, unsigned long): 1, default: 0));
  printf(" %d %d\n", _Generic(half, double: 1, default: 0), (int)(half * 2 + own.own * 2));
  sort(v, 3, sizeof v[0], order);
  copy(w, v, sizeof v);
  printf("%d%d%d %d\n", w[0], w[1], w[2], (int)strlen("four"));
  return 0;
}
int main(void) {
  printf("%d\n", _Generic(&qsort, void (*)(void *, size_t, size_t, Compare): 1, default: 0));
  { enum { size_t = 7 }; printf("%d %d\n", size_t, _Generic(&strlen, unsigned long (*)(const char *): 1, default: 0)); }
  { int size_t = 9; printf("%d %d\n", size_t, _Generic(&malloc, void *(*)(unsigned long): 1, default: 0)); }
  return inner();
}
