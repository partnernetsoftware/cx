static char **__cx_env_owned;
static char *__cx_env_empty[1];
static char **__cx_envp(void) { return environ ? environ : __cx_env_empty; }
static unsigned long __cx_env_pos(char **e, const char *n, unsigned long len) {
 unsigned long i = 0; while (e[i]) { unsigned long j = 0;
 while (j < len && e[i][j] == n[j]) j++;
 if (j == len && e[i][j] == '=') break; i++; } return i; }
char *getenv(const char *n) { unsigned long len = strlen(n); char **e = __cx_envp();
 char *s = e[__cx_env_pos(e, n, len)]; if (s) return s + len + 1; return 0; }
static int __cx_env_check(const char *n) {
 if (n && *n) { while (*n && *n != '=') n++; if (!*n) return 0; }
 errno = 22; return -1; }
int setenv(const char *n, const char *v, int overwrite) {
 if (__cx_env_check(n)) return -1;
 unsigned long len = strlen(n), val = strlen(v); char **e = __cx_envp();
 unsigned long i = __cx_env_pos(e, n, len); if (e[i] && !overwrite) return 0;
 if (val > (unsigned long)-1 - len - 2) { errno = 12; return -1; }
 char *s = malloc(len + val + 2); if (!s) return -1;
 memcpy(s, n, len); s[len] = '='; memcpy(s + len + 1, v, val + 1);
 if (!e[i]) { char **q = calloc(i + 2, sizeof(char *)); if (!q) { free(s); return -1; }
 memcpy(q, e, i * sizeof(char *)); free(__cx_env_owned); __cx_env_owned = q; environ = e = q; }
 e[i] = s; return 0; }
int unsetenv(const char *n) { if (__cx_env_check(n)) return -1;
 unsigned long len = strlen(n); char **e = __cx_envp(); unsigned long i = __cx_env_pos(e,n,len);
 while (e[i]) { unsigned long j = i; do { e[j] = e[j + 1]; j++; } while (e[j - 1]);
 i += __cx_env_pos(e + i,n,len); } return 0; }
int execv(const char *p, char **a) { return execve(p, a, __cx_envp()); }
