/* Exercise Tape fragments, builtins and standard headers in one translation unit.
 * Only report a symbol after observing its result. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <locale.h>
#include <limits.h>
#include <errno.h>
#include <sys/mman.h>

char *strdup(const char *);

static int compare(const void *a, const void *b) {
    return *(const int *)a - *(const int *)b;
}

#define CHECK(name, test) do { if (!(test)) return 1; puts(#name); } while (0)

int main(void) {
    char *end, text[] = "ab:cd", buf[4];
    CHECK(strcspn, strcspn(text, ":") == 2);
    CHECK(strspn, strspn(text, "ba") == 2);
    CHECK(strpbrk, strpbrk(text, "d:") == text + 2 && !strpbrk(text, ""));
    CHECK(atol, atol(" -4294967297") == -4294967297L);
    CHECK(strtol, strtol("-1fx", &end, 16) == -31 && *end == 'x');
    CHECK(strtoul, strtoul("077!", &end, 0) == 63 && *end == '!');
    CHECK(strtod, strtod("1.5x", &end) == 1.5 && *end == 'x');
    char *copy = strdup(text);
    CHECK(strdup, copy && copy != text && !strcmp(copy, text));
    free(copy);
    CHECK(strncpy, strncpy(buf, "hi", 4) == buf && !strcmp(buf, "hi") && !buf[3]);
    CHECK(strtok, sizeof(strtok(text, ":")) == sizeof(char *) &&
          strtok(text, ":") == text && strtok(NULL, ":") == text + 3 && !text[2]);
    int v[] = {1, 3, 5}, key = 3;
    CHECK(bsearch, bsearch(&key, v, 3, sizeof(int), compare) == v + 1);
    v[0] = 7;
    qsort(v, 3, sizeof(int), compare);
    CHECK(qsort, v[0] == 3 && v[1] == 5 && v[2] == 7);
    errno = 0;
    CHECK(mprotect, mprotect((void *)1, 4096, PROT_READ) == -1 && errno == EINVAL);
    errno = 0;
    CHECK(munmap, munmap((void *)1, 4096) == -1 && errno == EINVAL);
    CHECK(imaxabs, imaxabs(-4294967297L) == 4294967297L);
    imaxdiv_t d = imaxdiv(-17, 5);
    CHECK(imaxdiv, d.quot == -3 && d.rem == -2);
    CHECK(strtoimax, strtoimax("-22!", &end, 10) == -22 && *end == '!');
    CHECK(strtoumax, strtoumax("ff?", &end, 16) == 255 && *end == '?');
    CHECK(localeconv, !strcmp(localeconv()->decimal_point, ".") && localeconv()->frac_digits == CHAR_MAX);
    CHECK(setlocale, !strcmp(setlocale(LC_ALL, "C"), "C"));
    return 0;
}
