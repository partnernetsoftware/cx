static void cx_qswap(char *a, char *b, size_t sz) {
  if (a == b) return;
  size_t k = 0;
  while (k < sz) { char t = a[k]; a[k] = b[k]; b[k] = t; k++; }
}
static void cx_qheap_sift(char *a, size_t root, size_t n, size_t sz, int (*cmp)(const void *, const void *)) {
  while (1) {
    size_t child = root * 2 + 1;
    if (child >= n) break;
    if (child + 1 < n && (int)cmp(a + child * sz, a + (child + 1) * sz) < 0) child++;
    if ((int)cmp(a + root * sz, a + child * sz) >= 0) break;
    cx_qswap(a + root * sz, a + child * sz, sz);
    root = child;
  }
}
static void cx_qheapsort(char *a, size_t n, size_t sz, int (*cmp)(const void *, const void *)) {
  if (n < 2) return;
  size_t start = n / 2;
  while (start > 0) { start--; cx_qheap_sift(a, start, n, sz, cmp); }
  size_t end = n;
  while (end > 1) {
    end--;
    cx_qswap(a, a + end * sz, sz);
    cx_qheap_sift(a, 0, end, sz, cmp);
  }
}
static int cx_qlog2(size_t n) {
  int r = 0;
  while (n > 1) { n >>= 1; r++; }
  return r;
}
void qsort(void *base, size_t nmemb, size_t size, int (*cmp)(const void *, const void *)) {
  if (!base || nmemb < 2 || size == 0 || !cmp) return;
  char *a = (char *)base;
  size_t ls[64], hs[64];
  int ds[64];
  int sp = 0;
  ls[sp] = 0; hs[sp] = nmemb - 1; ds[sp] = 2 * cx_qlog2(nmemb); sp++;
  while (sp > 0) {
    sp--;
    size_t lo = ls[sp], hi = hs[sp];
    int depth = ds[sp];
    while (hi > lo) {
      if (hi - lo < 16) {
        char *first = a + lo * size, *last = a + hi * size;
        for (char *p = first + size; p <= last; p += size)
          for (char *q = p, *o; q > first && (int)cmp(o = q - size, q) > 0; q = o) cx_qswap(o, q, size);
        break;
      }
      if (depth <= 0) {
        cx_qheapsort(a + lo * size, hi - lo + 1, size, cmp);
        break;
      }
      depth--;
      size_t m = lo + (hi - lo) / 2;
      if ((int)cmp(a + m * size, a + lo * size) < 0) cx_qswap(a + m * size, a + lo * size, size);
      if ((int)cmp(a + hi * size, a + lo * size) < 0) cx_qswap(a + hi * size, a + lo * size, size);
      if ((int)cmp(a + hi * size, a + m * size) < 0) cx_qswap(a + hi * size, a + m * size, size);
      cx_qswap(a + m * size, a + (hi - 1) * size, size);
      char *piv = a + (hi - 1) * size;
      char *first = a + lo * size, *l = first, *r = piv;
      while (1) {
        for (l += size; (int)cmp(l, piv) < 0; l += size) if (l == piv) break;
        for (r -= size; (int)cmp(r, piv) > 0; r -= size) if (r == first) break;
        if (l >= r) break;
        cx_qswap(l, r, size);
      }
      cx_qswap(l, piv, size);
      size_t i = lo + (size_t)(l - first) / size;
      size_t lsz = i - lo, rsz = hi - i;
      if (lsz < rsz) {
        if (i + 1 < hi) { ls[sp] = i + 1; hs[sp] = hi; ds[sp] = depth; sp++; }
        if (i > lo) hi = i - 1; else break;
      } else {
        if (i > lo + 1) { ls[sp] = lo; hs[sp] = i - 1; ds[sp] = depth; sp++; }
        if (i + 1 < hi) lo = i + 1; else break;
      }
    }
  }
}
