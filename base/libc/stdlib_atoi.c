long atol(const char *s) {
 while (isspace((unsigned char)*s)) s++;
 int neg = *s == '-'; if (neg || *s == '+') s++;
 unsigned long n = 0; while (isdigit((unsigned char)*s)) { n = n * 10 + (*s - '0'); s++; }
 return (long)(neg ? 0UL - n : n); }
int atoi(const char *s) { return (int)atol(s); }
