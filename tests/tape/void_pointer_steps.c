/* GNU C: arithmetic on a pointer to void, or to a function, has the step 1. */
int printf(const char *, ...);
static char text[16];
static void *shared = text;
static void *placed = (void *)text + 3;
struct Holder { int pad; void *at; const void *all[3]; };
static void *pick(int n) { return text + n; }
static int one(void) { return 1; }
#define AT(p) (int)((const char *)(p) - text)
int main(void) {
  void *p = text; const void *c = text + 9; long n = 4; unsigned char small = 2;
  void *old = p++; printf("%d %d\n", AT(old), AT(p));
  old = ++p; printf("%d %d\n", AT(old), AT(p));
  old = p--; printf("%d %d\n", AT(old), AT(p));
  old = --p; printf("%d %d\n", AT(old), AT(p));
  p += 5; p -= 2; p += n; p -= small; p += -1; printf("%d\n", AT(p));
  c--; c -= 3; printf("%d %d %d\n", AT(c), AT(c + 2), AT(2 + c));
  printf("%d %d %d\n", (int)(c - p), (int)(p - c), (int)((p + 1) - p));
  shared++; ++shared; shared += 3; shared--; printf("%d %d\n", AT(shared), AT(placed));
  struct Holder h = {0, text + 1, {text, text + 1, text + 2}}, *to = &h;
  h.at++; to->at += 2; --to->at; to->all[1]++; h.all[2] -= 2; printf("%d %d %d\n", AT(h.at), AT(h.all[1]), AT(h.all[2]));
  void **step = &p; (*step)++; ++*step; *step += 2; printf("%d\n", AT(p));
  void *volatile v = text; v++; v += 2; printf("%d\n", AT(v));
  printf("%d %d\n", AT(pick(3) + 1), AT(n ? p - 1 : p));
  int count = 0; for (void *q = text; q < (void *)(text + 7); q += 2) count++; printf("%d\n", count);
  printf("%d %d %d\n", _Generic(p + 1, void *: 1, default: 0), _Generic(c - 1, const void *: 1, default: 0), _Generic(p - p, long: 1, default: 0));
  printf("%d %d\n", (int)sizeof(p + 1), (int)sizeof(*p));
  int (*f)(void) = one; char *was = (char *)f; f++; printf("%d\n", (int)((char *)f - was));
  _Atomic(void *) a = text; a++; ++a; a += 3; a--; printf("%d\n", AT(a));
  return 0;
}
