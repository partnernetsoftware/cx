/* Library functions and system calls that the program declares itself, without a header: each is the library's one. */
typedef unsigned long size_t;
int printf(const char *, ...);
char *strcpy(char *, const char *);
char *strncpy(char *, const char *, size_t);
char *strcat(char *, const char *);
char *strncat(char *, const char *, size_t);
char *strchr(const char *, int);
char *strrchr(const char *, int);
char *strstr(const char *, const char *);
char *strpbrk(const char *, const char *);
char *strtok(char *, const char *);
char *strdup(const char *);
size_t strlen(const char *);
size_t strspn(const char *, const char *);
size_t strcspn(const char *, const char *);
int strcmp(const char *, const char *);
int strncmp(const char *, const char *, size_t);
int memcmp(const void *, const void *, size_t);
void *memcpy(void *, const void *, size_t);
void *memset(void *, int, size_t);
void *memmove(void *, const void *, size_t);
void *memchr(const void *, int, size_t);
int atoi(const char *);
int atexit(void (*)(void));
long atol(const char *);
long strtol(const char *, char **, int);
void *malloc(size_t);
void *calloc(size_t, size_t);
void *realloc(void *, size_t);
void free(void *);
void exit(int);
void qsort(void *, size_t, size_t, int (*)(const void *, const void *));
void *bsearch(const void *, const void *, size_t, size_t, int (*)(const void *, const void *));
int isalnum(int);
int isalpha(int);
int isblank(int);
int iscntrl(int);
int isdigit(int);
int isgraph(int);
int islower(int);
int isprint(int);
int ispunct(int);
int isspace(int);
int isupper(int);
int isxdigit(int);
int tolower(int);
int toupper(int);
int sprintf(char *, const char *, ...);
int snprintf(char *, size_t, const char *, ...);
int sscanf(const char *, const char *, ...);
int putchar(int);
struct file;
struct file *fopen(const char *, const char *);
int fclose(struct file *);
int fgetc(struct file *);
int ungetc(int, struct file *);
int feof(struct file *);
int ferror(struct file *);
int fputc(int, struct file *);
int fseek(struct file *, long, int);
size_t fread(void *, size_t, size_t, struct file *);
size_t fwrite(const void *, size_t, size_t, struct file *);
char *fgets(char *, int, struct file *);
long ftell(struct file *);
void rewind(struct file *);
int open(const char *, int, ...);
int close(int);
int unlink(const char *);
int rename(const char *, const char *);
int remove(const char *);
long read(int, void *, size_t);
long lseek(int, long, int);
int getpid(void);

static const char one[] = "library_without_headers.1", two[] = "library_without_headers.2";

static int up(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
static void last(void) { printf("last\n"); }

static void text(void) {
    char a[40], b[40] = "ab,cd;ef", *p;
    strcpy(a, "hello"); strcat(a, " wor"); strncat(a, "ldXX", 2);
    printf("%s %d %s %s %s\n", a, (int)strlen(a), strchr(a, 'o'), strrchr(a, 'o'), strstr(a, "lo"));
    strncpy(a, "abcdef", 3);
    printf("%.5s %s %d %d\n", a, strpbrk(b, ";,"), (int)strspn(b, "ba"), (int)strcspn(b, ";"));
    for (p = strtok(b, ",;"); p; p = strtok(0, ",;")) printf("[%s]", p);
    p = strdup("copy");
    printf(" %s %d %d %d\n", p, strcmp("a", "b") < 0, strncmp("abc", "abd", 2), memcmp("abc", "abc", 3));
    free(p);
    memset(a, 'x', 8); memcpy(a + 1, "123", 3); memmove(a + 2, a + 1, 3);
    printf("%.8s %d\n", a, (int)((char *)memchr(a, '3', 8) - a));
}

static void classes(void) {
    static const char probe[] = "aZ5 \t_.\x01g";
    for (const char *p = probe; *p; p++) {
        int c = *p;
        printf("%d%d%d%d%d%d%d%d%d%d%d%d:%d,%d ", !!isalnum(c), !!isalpha(c), !!isblank(c), !!iscntrl(c), !!isdigit(c), !!isgraph(c),
               !!islower(c), !!isprint(c), !!ispunct(c), !!isspace(c), !!isupper(c), !!isxdigit(c), tolower(c), toupper(c));
    }
    putchar('\n');
}

static void numbers(void) {
    int v[] = {5, -3, 9, 0, 2}, key = 9, n = 0, m = 0;
    char *end, b[32];
    qsort(v, 5, sizeof *v, up);
    int *at = bsearch(&key, v, 5, sizeof *v, up);
    printf("%d %d %d %d %d at %d\n", v[0], v[1], v[2], v[3], v[4], at ? (int)(at - v) : -1);
    long hex = strtol("7fz", &end, 16);
    printf("%d %ld %ld%s\n", atoi("-42x"), atol("123456789012"), hex, end);
    int *p = calloc(2, sizeof *p), *q = malloc(4);
    p = realloc(p, 8 * sizeof *p);
    printf("%d %d\n", p[0] | p[1], q != 0);
    free(p); free(q);
    sprintf(b, "%d-%d", 12, 34);
    int got = sscanf(b, "%d-%d", &n, &m), need = snprintf(b, 4, "abcdef");
    printf("%d %d %d %d %s\n", got, n, m, need, b);
}

static void files(void) {
    char b[40];
    struct file *f = fopen(one, "wb");
    if (!f) { printf("no file\n"); return; }
    int wrote = (int)fwrite("line one\nline two\n", 1, 18, f);
    int put = fputc('z', f), closed = fclose(f), moved = rename(one, two), gone = open(one, 0);
    printf("%d %d %d %d %d\n", wrote, put, closed, moved, gone);
    f = fopen(two, "rb");
    if (!f) { printf("no second file\n"); return; }
    printf("%s", fgets(b, sizeof b, f));
    int c = fgetc(f);
    ungetc(c, f);
    printf("%c %ld ", c, ftell(f));
    printf("%d ", fseek(f, -2, 2));
    printf("%d ", (int)fread(b, 1, 9, f));
    printf("%d %d ", !!feof(f), !!ferror(f));
    rewind(f);
    c = fgetc(f);
    closed = fclose(f);
    printf("%c %d\n", c, closed);
    int d = open(two, 0);
    long at = lseek(d, 5, 0), n = read(d, b, 3);
    closed = close(d);
    printf("%ld %ld %.3s %d\n", at, n, b, closed);
    int first = unlink(two), again = remove(two);
    printf("%d %d %d\n", first, again != 0, getpid() > 0);
}

int main(void) {
    atexit(last);
    text();
    classes();
    numbers();
    files();
    exit(0);
}
