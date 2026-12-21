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
void *memchr(const void *p, int c, unsigned long n) {
 const unsigned char *s = p; unsigned char ch = (unsigned char)c;
 for (unsigned long i = 0; i < n; i++) if (s[i] == ch) return (void *)(s + i); return 0; }
void *memmove(void *p, const void *q, unsigned long n) {
 unsigned char *d = p; const unsigned char *s = q;
 if ((unsigned long)d > (unsigned long)s && (unsigned long)d - (unsigned long)s < n) {
  while (n) { --n; d[n] = s[n]; }
 } else for (unsigned long i = 0; i < n; i++) d[i] = s[i]; return p; }
