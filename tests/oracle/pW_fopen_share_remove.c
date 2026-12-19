#include <stdio.h>
#include <string.h>
#include <errno.h>
#ifdef _WIN32
unsigned long GetLastError(void);
#define LE() ((unsigned long)GetLastError())
#else
#define LE() 0ul
#endif

/* Base conformance: fopen share semantics + remove on an open name.
   Sequence (matches MSVC/UCRT results; gcc on Linux is the oracle for the
   non-Windows rows):
   1 r+b on missing file fails (ENOENT)
   2 w+b creates it
   3 rb while the first handle is still open succeeds
   4 remove while handles are open: report result, do not assert it
   5 fseek/ftell size, reopen w+b truncates
   Raw GetLastError is printed next to errno at every failing step. */
static int fails;
static void ck(const char *step, int ok) {
  printf("%s %s\n", step, ok ? "ok" : "FAIL");
  if (!ok) fails++;
}
static void err(const char *step, int e, unsigned long le) {
  fprintf(stderr, "  %s errno=%d lasterr=%lu\n", step, e, le);
}

int main(void) {
  const char *p = "pW_fopen_share.tmp";
  remove(p);

  errno = 0;
  FILE *a = fopen(p, "r+b");
  int e1 = errno; unsigned long l1 = LE();
  ck("r+b-missing-fails", a == 0 && e1 == ENOENT);
  if (a) { fclose(a); remove(p); }
  if (!a) err("r+b-missing", e1, l1);

  a = fopen(p, "w+b");
  ck("w+b-creates", a != 0);
  if (!a) { err("w+b", errno, LE()); return 1; }
  fwrite("hello", 1, 5, a);
  fflush(a);

  errno = 0;
  FILE *b = fopen(p, "rb");
  int e3 = errno; unsigned long l3 = LE();
  ck("rb-while-open", b != 0);
  if (!b) err("rb-while-open", e3, l3);
  if (b) {
    char buf[8] = {0};
    size_t n = fread(buf, 1, 5, b);
    ck("rb-reads-hello", n == 5 && memcmp(buf, "hello", 5) == 0);
    fclose(b);
  }

  errno = 0;
  FILE *c = fopen(p, "r+b");
  int e4 = errno; unsigned long l4 = LE();
  ck("r+b-while-open", c != 0);
  if (!c) err("r+b-while-open", e4, l4);
  if (c) fclose(c);

  fseek(a, 0, SEEK_END);
  ck("size-5", ftell(a) == 5);
  fclose(a);

  /* remove on a name that is still open by another handle */
  FILE *d = fopen(p, "rb");
  ck("reopen-rb", d != 0);
  errno = 0;
  int rr = remove(p);
  unsigned long l5 = LE();
  fprintf(stderr, "remove-open rc=%d (platform-defined: POSIX 0, Windows -1/lasterr 32 unless FILE_SHARE_DELETE)\n", rr);
  if (rr != 0) err("remove-open", errno, l5);
  if (d) fclose(d);
  if (rr != 0) remove(p);

  FILE *w = fopen(p, "w+b");
  ck("w+b-recreate", w != 0);
  if (w) {
    fseek(w, 0, SEEK_END);
    ck("recreated-empty", ftell(w) == 0);
    fclose(w);
  }
  remove(p);
  ck("remove-closed", fopen(p, "rb") == 0);
  printf("pW_fopen_share_remove fails=%d\n", fails);
  return fails != 0;
}
