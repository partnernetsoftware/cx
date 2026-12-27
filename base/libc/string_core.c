char *strstr(const char *text, const char *needle) {
 char first = *needle;
 if (!first) return (char *)text;
 for (;; text++) {
  while (*text != first) {
   if (!*text) return (char *)0;
   text++;
  }
  const char *a = text + 1, *b = needle + 1;
  while (*b && *a == *b) { a++; b++; }
  if (!*b) return (char *)text;
 }
}
int strncmp(const char *a, const char *b, unsigned long n) {
 while (n) {
  int x = (unsigned char)*a++, y = (unsigned char)*b++;
  if (x != y || !x) return x - y;
  n--;
 }
 return 0;
}
char *strchr(const char *s, int c) { unsigned char ch = (unsigned char)c;
 while ((unsigned char)*s != ch) { if (!*s) return 0; s++; } return (char *)s; }
char *strrchr(const char *s, int c) { unsigned char ch = (unsigned char)c; const char *last = 0;
 do { if ((unsigned char)*s == ch) last = s; } while (*s++); return (char *)last; }
char *strncpy(char *d, const char *s, unsigned long n) {
 unsigned long i = 0; while (i < n && *s) d[i++] = *s++;
 while (i < n) d[i++] = 0; return d; }
/* Aligned 8-byte word read under cx Tape flat memory model (no TBAA).
 * memchr only calls this when n >= 8, so it never reads past [p, p + n). */
static unsigned long __cx_memchr_u64(const unsigned char *p) {
 return *(const unsigned long *)p;
}
void *memchr(const void *p, int c, unsigned long n) {
 const unsigned char *s = p; unsigned char ch = (unsigned char)c;
 while (n && ((unsigned long)s & 7UL)) {
  if (*s == ch) return (void *)s;
  s++; n--;
 }
 if (n >= 8) {
  unsigned long ones = 0x0101010101010101UL;
  unsigned long highs = 0x8080808080808080UL;
  unsigned long mask = ones * (unsigned long)ch;
  while (n >= 8) {
   unsigned long w = __cx_memchr_u64(s) ^ mask;
   if (((w - ones) & ~w & highs) != 0) break;
   s += 8; n -= 8;
  }
 }
 while (n) {
  if (*s == ch) return (void *)s;
  s++; n--;
 }
 return 0;
}
void *memcpy(void *p, const void *q, unsigned long n);
/* Blocks that do not overlap go to memcpy. Overlapping ones are moved away from the overlap
 * (upward target: from the top down) in pieces that are each a copy between blocks that do not
 * overlap: pieces as long as the distance when that is 256 bytes or more, else 256-byte pieces
 * by way of a buffer of this function. Nothing here needs memcpy to copy in a given order. */
void *memmove(void *p, const void *q, unsigned long n) {
 unsigned char *d = p; const unsigned char *s = q; unsigned char t[256];
 unsigned long k, i = 0;
 if ((unsigned long)d > (unsigned long)s) {
  k = (unsigned long)d - (unsigned long)s;
  if (k >= n) { memcpy(d, s, n); return p; }
  if (k >= 256) {
   while (n >= k) { n -= k; memcpy(d + n, s + n, k); }
   memcpy(d, s, n);
  } else {
   while (n >= 256) { n -= 256; memcpy(t, s + n, 256); memcpy(d + n, t, 256); }
   memcpy(t, s, n); memcpy(d, t, n);
  }
 } else if ((unsigned long)d < (unsigned long)s) {
  k = (unsigned long)s - (unsigned long)d;
  if (k >= n) { memcpy(d, s, n); return p; }
  if (k >= 256) {
   while (n - i >= k) { memcpy(d + i, s + i, k); i += k; }
   memcpy(d + i, s + i, n - i);
  } else {
   while (n - i >= 256) { memcpy(t, s + i, 256); memcpy(d + i, t, 256); i += 256; }
   memcpy(t, s + i, n - i); memcpy(d + i, t, n - i);
  }
 }
 return p; }
