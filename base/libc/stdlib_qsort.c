static void cx_qswap(char *a, char *b, size_t sz) { size_t k = 0; while (k < sz) { char t = a[k]; a[k] = b[k]; b[k] = t; k++; } }
void qsort(void *base, size_t nmemb, size_t size, int (*cmp)(const void *, const void *)) {
  if (!base || nmemb < 2 || size == 0 || !cmp) return;
  char *a = (char *)base; size_t ls[64], hs[64]; int sp = 0;
  ls[sp] = 0; hs[sp] = nmemb - 1; sp++;
  while (sp > 0) {
    sp--; size_t lo = ls[sp], hi = hs[sp];
    while (hi > lo) {
      if (hi - lo < 16) {
        for (size_t i = lo + 1; i <= hi; i++) {
          size_t j = i; while (j > lo && (int)cmp(a+(j-1)*size, a+j*size) > 0) { cx_qswap(a+(j-1)*size, a+j*size, size); j--; }
        }
        break;
      }
      size_t m = lo + (hi - lo) / 2;
      if ((int)cmp(a+m*size, a+lo*size) < 0) cx_qswap(a+m*size, a+lo*size, size);
      if ((int)cmp(a+hi*size, a+lo*size) < 0) cx_qswap(a+hi*size, a+lo*size, size);
      if ((int)cmp(a+m*size, a+hi*size) < 0) cx_qswap(a+m*size, a+hi*size, size);
      char *piv = a + hi * size; size_t i = lo, j = hi;
      while (1) {
        while (i < hi && (int)cmp(a+i*size, piv) < 0) i++;
        while (j > lo && (int)cmp(a+j*size, piv) > 0) j--;
        if (i >= j) break; cx_qswap(a+i*size, a+j*size, size); i++; j--;
      }
      cx_qswap(a+i*size, a+hi*size, size);
      size_t lsz = i > lo ? i - lo : 0, rsz = hi > i ? hi - i : 0;
      if (lsz < rsz) { if (i+1 < hi) { ls[sp]=i+1; hs[sp]=hi; sp++; } if (i > lo) hi=i-1; else break; }
      else { if (i > lo+1) { ls[sp]=lo; hs[sp]=i-1; sp++; } if (i+1 < hi) lo=i+1; else break; }
    }
  }
}
