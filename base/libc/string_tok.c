/* A set of up to two bytes is compared directly; a longer one is looked up in a
 * 256-byte table built once per call, so the time does not grow with the set. */
unsigned long strspn(const char *s, const char *set) {
 const unsigned char *p = (const unsigned char *)s, *a = (const unsigned char *)set;
 int x = a[0], y, c;
 if (!x) return 0;
 y = a[1];
 if (!y) while (*p == x) p++;
 else if (!a[2]) while ((c = *p) == x || c == y) p++;
 else {
  unsigned char in[256] = {0};
  while (*a) in[*a++] = 1;
  while (in[*p]) p++;
 }
 return (unsigned long)((const char *)p - s); }
unsigned long strcspn(const char *s, const char *set) {
 const unsigned char *p = (const unsigned char *)s, *a = (const unsigned char *)set;
 int x = a[0], y = x ? a[1] : 0, c;
 if (!y) while (*p && *p != x) p++;
 else if (!a[2]) while ((c = *p) != 0 && c != x && c != y) p++;
 else {
  unsigned char stop[256] = {0};
  stop[0] = 1;
  while (*a) stop[*a++] = 1;
  while (!stop[*p]) p++;
 }
 return (unsigned long)((const char *)p - s); }
char *strtok(char *s, const char *set) {
 static char *next;
 if (!s) s = next;
 if (!s) return 0;
 s += strspn(s, set);
 if (!*s) { next = 0; return 0; }
 next = s + strcspn(s, set);
 if (*next) *next++ = 0; else next = 0;
 return s; }
char *strpbrk(const char *s, const char *accept) {
 s += strcspn(s, accept);
 return *s ? (char *)s : 0; }
