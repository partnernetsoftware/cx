/* Every string and character function is called by name, through a pointer and as an argument.  The three calls must
 * agree with the answer.  tools/check-win-host-calls.cx compares the names with the table of the Tape front end. */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int (*int_int)(int);
typedef int (*text_int)(const char *);
typedef long (*text_long)(const char *);
typedef char *(*find_char)(const char *, int);
typedef char *(*find_text)(const char *, const char *);
typedef size_t (*span)(const char *, const char *);
typedef char *(*join)(char *, const char *);
typedef char *(*join_count)(char *, const char *, size_t);
typedef int (*compare_count)(const char *, const char *, size_t);
typedef void *(*find_byte)(const void *, int, size_t);
typedef void *(*move)(void *, const void *, size_t);

static const char text[] = "hello, tape";
static char room[3][32];
static int wrong;

static void report(const char *name, int direct, int pointer, int argument) {
    if (direct && pointer && argument) return;
    wrong++;
    printf("%s: direct %d pointer %d argument %d\n", name, direct, pointer, argument);
}

static int char_class(int_int f, int yes, int no) { return f(yes) != 0 && f(no) == 0; }
static int letter(int_int f, int in, int out) { return f(in) == out && f(out) == out; }
static int number(text_int f) { return f(" -417x") == -417; }
static int long_number(text_long f) { /* the text must be a value that long can represent */
    if (sizeof(long) >= 8) return (long long)f("-9000000017x") == -9000000017LL;
    return (long long)f("-2000000017x") == -2000000017LL;
}
static int found_char(find_char f, int c, int at) { return f(text, c) == text + at && f(text, 'z') == 0; }
static int found_text(find_text f, const char *what, int at) { return f(text, what) == text + at && f(text, "z") == 0; }
static int spanned(span f, const char *set, int n) { return f(text, set) == (size_t)n; }
static int joined(join f, char *to) { strcpy(to, "ab"); return f(to, "cd") == to && !strcmp(to, "abcd"); }
static int split(join f, char *to) {
    strcpy(to, "one two");
    char *first = f(to, " "), *second = f(0, " ");
    return first == to && second == to + 4 && !strcmp(first, "one") && !strcmp(second, "two") && f(0, " ") == 0;
}
static int counted(join_count f, char *to, size_t n, const char *want) {
    strcpy(to, "vwxyz");
    return f(to, "abc", n) == to && !strcmp(to, want);
}
static int compared(compare_count f) { return f("abcX", "abcY", 3) == 0 && f("abcX", "abcY", 4) < 0 && f("b", "a", 1) > 0; }
static int found_byte(find_byte f) { return f(text, 'o', 11) == (void *)(text + 4) && f(text, 'o', 4) == 0; }
static int moved(move f, char *to) { strcpy(to, "abcdef"); return f(to + 1, to, 4) == to + 1 && !strcmp(to, "aabcdf"); }

#define CLASS(name, yes, no) { int_int p = name; report(#name, name(yes) != 0 && name(no) == 0, p(yes) != 0 && p(no) == 0, char_class(name, yes, no)); }
#define LETTER(name, in, out) { int_int p = name; report(#name, name(in) == out && name(out) == out, p(in) == out && p(out) == out, letter(name, in, out)); }

int main(void) {
    char *a = room[0], *b = room[1], *c = room[2];
    CLASS(isdigit, '7', 'a') CLASS(isalpha, 'a', '7') CLASS(isalnum, '7', '-') CLASS(isspace, '\t', 'a')
    CLASS(isxdigit, 'F', 'g') CLASS(isupper, 'A', 'a') CLASS(islower, 'a', 'A') CLASS(isblank, ' ', '\n')
    CLASS(iscntrl, '\n', ' ') CLASS(isprint, ' ', '\n') CLASS(isgraph, '!', ' ') CLASS(ispunct, '!', 'a')
    LETTER(tolower, 'Q', 'q') LETTER(toupper, 'q', 'Q')
    { text_int p = atoi; report("atoi", atoi(" -417x") == -417, p(" -417x") == -417, number(atoi)); }
    { text_long p = atol; report("atol", atol("-417x") == -417, p("-417x") == -417, long_number(atol)); }
    { find_char p = strchr; report("strchr", strchr(text, 'e') == text + 1, p(text, 'e') == text + 1, found_char(strchr, 'e', 1)); }
    { find_char p = strrchr; report("strrchr", strrchr(text, 'e') == text + 10, p(text, 'e') == text + 10, found_char(strrchr, 'e', 10)); }
    { find_text p = strstr; report("strstr", strstr(text, "ta") == text + 7, p(text, "ta") == text + 7, found_text(strstr, "ta", 7)); }
    { find_text p = strpbrk; report("strpbrk", strpbrk(text, "pl") == text + 2, p(text, "pl") == text + 2, found_text(strpbrk, "pl", 2)); }
    { span p = strspn; report("strspn", strspn(text, "ehl") == 4, p(text, "ehl") == 4, spanned(strspn, "ehl", 4)); }
    { span p = strcspn; report("strcspn", strcspn(text, " ,") == 5, p(text, " ,") == 5, spanned(strcspn, " ,", 5)); }
    { join p = strcat; strcpy(a, "x"); strcpy(b, "x"); strcat(a, "yz"); p(b, "yz");
      report("strcat", !strcmp(a, "xyz"), !strcmp(b, "xyz"), joined(strcat, c)); }
    { join p = strtok; strcpy(a, "p q"); strcpy(b, "p q");
      int direct = !strcmp(strtok(a, " "), "p") && !strcmp(strtok(0, " "), "q");
      char *first = p(b, " "), *second = p(0, " ");
      report("strtok", direct, first == b && second == b + 2 && !b[1], split(strtok, c)); }
    { join_count p = strncpy; strcpy(a, "vwxyz"); strcpy(b, "vwxyz"); strncpy(a, "abc", 2); p(b, "abc", 2);
      report("strncpy", !strcmp(a, "abxyz"), !strcmp(b, "abxyz"), counted(strncpy, c, 2, "abxyz")); }
    { join_count p = strncat; strcpy(a, "x"); strcpy(b, "x"); strncat(a, "abc", 2); p(b, "abc", 2);
      report("strncat", !strcmp(a, "xab"), !strcmp(b, "xab"), counted(strncat, c, 2, "vwxyzab")); }
    { compare_count p = strncmp; report("strncmp", strncmp("abX", "abY", 2) == 0 && strncmp("abX", "abY", 3) < 0,
        p("abX", "abY", 2) == 0 && p("abX", "abY", 3) < 0, compared(strncmp)); }
    { find_byte p = memchr; report("memchr", memchr(text, 'o', 11) == (void *)(text + 4), p(text, 'o', 11) == (void *)(text + 4), found_byte(memchr)); }
    { move p = memmove; strcpy(a, "abcdef"); strcpy(b, "abcdef"); memmove(a + 1, a, 4); p(b + 1, b, 4);
      report("memmove", !strcmp(a, "aabcdf"), !strcmp(b, "aabcdf"), moved(memmove, c)); }
    printf("string function values: %d wrong\n", wrong);
    return wrong != 0;
}
