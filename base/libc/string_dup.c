char *strdup(const char *s) { unsigned long n = strlen(s) + 1; char *p = malloc(n);
 if (p) memcpy(p, s, n); return p; }
