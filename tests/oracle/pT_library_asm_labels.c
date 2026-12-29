/* A declaration whose label names a library function is that function: called, called through a pointer, in an initializer,
 * with the header of the function and without it. */
#include <stdio.h>
#include <string.h>

#if defined(__APPLE__) && defined(__clang__) /* names in the object file begin with _ there */
#define LABEL(n) "_" n
#else
#define LABEL(n) n
#endif
int my_puts(const char *) __asm__(LABEL("puts"));
int my_printf(const char *, ...) __asm__(LABEL("printf"));
int my_abs(int) __asm__(LABEL("abs"));
long my_strtol(const char *, char **, int) __asm__(LABEL("strtol"));
void *my_malloc(unsigned long) __asm__(LABEL("malloc"));
void my_free(void *) __asm__(LABEL("free"));
char *my_getenv(const char *) __asm__(LABEL("getenv"));
unsigned long my_strlen(const char *) __asm__(LABEL("strlen"));
void *my_memcpy(void *, const void *, unsigned long) __asm__(LABEL("memcpy"));
int my_strcmp(const char *, const char *) __asm__(LABEL("strcmp"));
int my_snprintf(char *, unsigned long, const char *, ...) __asm__(LABEL("snprintf"));
void my_qsort(void *, unsigned long, unsigned long, int (*)(const void *, const void *)) __asm__(LABEL("qsort"));
int my_atoi(const char *) __asm__(LABEL("atoi"));
int my_toupper(int) __asm__(LABEL("toupper"));
double my_fabs(double) __asm__(LABEL("fabs"));
double my_pow(double, double) __asm__(LABEL("pow"));

/* the program has these itself: a definition before the use and one after it */
static int own_calls;
int own_first(int x) { own_calls++; return x + 100; }
int to_first(int) __asm__(LABEL("own_first"));
int own_last(int);
int to_last(int) __asm__(LABEL("own_last"));

static unsigned long (*const length)(const char *) = my_strlen;
static int (*table[2])(const char *) = {my_puts, my_atoi};

static int down(const void *a, const void *b) { return *(const int *)b - *(const int *)a; }

int main(void) {
    int puts_calls = 1, numbers[4] = {3, 9, 1, 7};
    char *copy = my_malloc(16), text[32];
    my_memcpy(copy, "a copy", 7);
    my_puts(copy);
    my_printf("%s %d %.2f %lu\n", copy, my_abs(-5), my_fabs(-2.5), my_strlen(copy));
    my_printf("%d %ld %d %c\n", my_atoi("42"), my_strtol("ff", 0, 16), my_strcmp("a", "a"), my_toupper('q'));
    my_printf("%.1f %d %d\n", my_pow(2.0, 10.0), my_getenv("NO_SUCH_NAME_HERE") == 0, puts_calls);
    my_free(copy);
    my_qsort(numbers, 4, sizeof *numbers, down);
    my_printf("%d %d %d %d\n", numbers[0], numbers[1], numbers[2], numbers[3]);
    my_printf("%d\n", my_snprintf(text, sizeof text, "%05d|%s", 42, "end"));
    (my_puts)(text);
    table[0]("through a table");
    my_printf("%d %lu\n", table[1]("17"), length("four"));
    int (*compare)(const char *, const char *) = my_strcmp;
    my_printf("%d\n", compare("b", "b"));
    my_printf("%d\n", to_first(1));
    my_printf("%d\n", to_last(2));
    my_printf("%d\n", own_calls);
    my_printf("%d\n", (int)sizeof my_abs(1));
    return 0;
}

int own_last(int x) { own_calls++; return x + 200; }
