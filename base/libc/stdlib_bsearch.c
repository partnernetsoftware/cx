static void *bsearch(const void *key, const void *base, unsigned long nmemb, unsigned long size, int (*cmp)(const void *, const void *)) {
  unsigned long lo = 0, hi = nmemb;
  const char *b = (const char *)base;
  while (lo < hi) {
    unsigned long mid = lo + (hi - lo) / 2;
    const void *p = (const void *)(b + mid * size);
    int c = cmp(key, p);
    if (c == 0) return (void *)p;
    if (c < 0) hi = mid; else lo = mid + 1;
  }
  return 0;
}
