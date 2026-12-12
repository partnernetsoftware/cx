int printf(const char *, ...);
#define L "a\r\nb\t"
#define Q "\"v\""
struct Inner { const char *s; }; struct R { char s[6]; };
int main(void) { static const struct R t[] = {{L},{Q}};
printf("%d ", (int)(sizeof t / sizeof t[0]));
for (int i=0;i<2;i++) { const char *v=t[i].s;
for (int j=0;j<(i?4:6);j++) printf("%d ", (int)(unsigned char)v[j]); }
return 0; }
