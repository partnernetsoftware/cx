/* Library functions as values where the program itself declares them, without the header. */
typedef unsigned long size;
int printf(const char *, ...);
int puts(const char *);
int strcmp(const char *, const char *);
void *memset(void *, int, size);
int snprintf(char *, size, const char *, ...);
char *strstr(const char *, const char *);
long long strtoll(const char *, char **, int);
void *malloc(size);
void free(void *);
static int (*const order[])(const char *, const char *) = {strcmp};
static struct { void *(*get)(size); void (*give)(void *); } heap = {malloc, free};
int own(int);
int main(void) {
    int (*say)(const char *) = puts;
    int (*format)(const char *, ...) = printf;
    int (*into)(char *, size, const char *, ...) = snprintf;
    void *(*fill)(void *, int, size) = memset;
    char *(*find)(const char *, const char *) = strstr;
    long long (*number)(const char *, char **, int) = strtoll;
    int (*mine)(int) = own;
    char *p = heap.get(16);
    fill(p, 'x', 3);
    p[3] = 0;
    say(p);
    int n = into(p, 16, "%d-%s", 42, "ab");
    format("%d %s %s %lld %d %d\n", n, p, find(p, "-"), number("-77z", 0, 10), order[0]("b", "a") > 0, mine(4));
    heap.give(p);
    printf("%d %d\n", strcmp("a", "a"), order[0] == strcmp);
    return 0;
}
int own(int a) { return a + 1; }
