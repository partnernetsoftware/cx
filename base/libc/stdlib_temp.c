static int __cx_temp(char *p, int directory) { unsigned long n = strlen(p);
 if (n < 6 || strcmp(p+n-6,"XXXXXX")) { errno = 22; return -1; }
 char *end = p+n-6; int saved = errno; for (int try = 0; try < 238328; try++) {
 unsigned char b[6]; int used = 0; while (used < 6) { long r = __cx_rng(b+used,6-used,0);
 if (r < 0) { if (errno == 4) continue; return -1; } used += r; }
 for (int i = 0; i < 6; i++) end[i] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"[b[i]%62];
 int rc = directory ? mkdir(p,0700) : open(p,0302,0600);
 if (rc >= 0) { errno = saved; return rc; } if (errno != 17) return -1; }
 return -1; }
char *mkdtemp(char *p) { return __cx_temp(p,1) < 0 ? (char *)0 : p; }
int mkstemp(char *p) { return __cx_temp(p,0); }
