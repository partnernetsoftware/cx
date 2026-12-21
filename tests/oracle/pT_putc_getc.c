/* ISO C putc / getc oracle: return value (unsigned char -> int, including 0xff),
 * plain calls BEFORE #undef (testing macro/plain form) and #undef function-form
 * single evaluation, actual bytes written/read in isolated cwd (wb/rb), and EOF
 * on read-only stream. */
#include <stdio.h>

static int test_plain(const char *path) {
  FILE *w = fopen(path, "wb");
  if (!w) return 1;
  int p0 = putc('A', w);
  int p1 = putc(0x00, w);
  fclose(w);
  printf("putc_plain=%d,%d\n", p0, p1);

  FILE *r = fopen(path, "rb");
  if (!r) { remove(path); return 2; }
  int g0 = getc(r);
  int g1 = getc(r);
  int g2 = getc(r);
  int err_ret = putc('X', r);
  int flush_ret = fflush(r);
  fclose(r);
  remove(path);
  printf("getc_plain=%d,%d eof=%d\n", g0, g1, g2 == EOF ? 1 : 0);
  printf("putc_ro_eof=%d\n", (err_ret == EOF || flush_ret == EOF) ? 1 : 0);
  return 0;
}

#undef putc
#undef getc

static int test_func_form(const char *path) {
  FILE *w = fopen(path, "wb");
  if (!w) return 3;
  int chars[2] = { 0xff, -1 };
  FILE *fps[2] = { w, w };
  int ci = 0, fi = 0;
  int p2 = putc(chars[ci++], fps[fi++]);
  int p3 = putc(chars[ci++], fps[fi++]);
  fclose(w);
  printf("putc_fn=%d,%d eval=%d,%d\n", p2, p3, ci, fi);

  FILE *r = fopen(path, "rb");
  if (!r) { remove(path); return 4; }
  FILE *rfps[3] = { r, r, r };
  int gi = 0;
  int g2 = getc(rfps[gi++]);
  int g3 = getc(rfps[gi++]);
  int g4 = getc(rfps[gi++]);
  fclose(r);
  remove(path);
  printf("getc_fn=%d,%d eof=%d eval=%d\n", g2, g3, g4 == EOF ? 1 : 0, gi);
  return 0;
}

int main(void) {
  const char *path = "cx_putc_getc_oracle.bin";
  if (test_plain(path) != 0) return 1;
  if (test_func_form(path) != 0) return 2;
  return 0;
}
