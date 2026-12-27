/* C99 6.4.5p5: a string literal is an array. sizeof and typeof see the array, with or without parentheses, and
 * everywhere else it is a pointer to its first character (6.3.2.1p3). */
#include <stdio.h>
#include <stddef.h>

#define UNITS(e) ((int)(sizeof(e) / sizeof(wchar_t)))
#define POINTER(e) (sizeof(e) == sizeof(char *))

static __typeof__("abcd") file_text = "file";
static __typeof__((L"ab")) file_wide = L"ab";

int main(void) {
    int c = 1;
    static __typeof__("abcd") kept = "wxyz";
    static __typeof__((L"ab")) wide = {120, 121, 0};
    printf("%d %d %d %d %d\n", (int)sizeof("abcd"), (int)sizeof(("abcd")), (int)sizeof((("a" "bc"))), (int)sizeof(""),
           (int)sizeof(("a\0b")));
    printf("%d %d %d\n", UNITS(L"abc"), UNITS((L"abc")), UNITS(((L"a" L"b"))));
    printf("%d %d %d %d\n", POINTER(&"abcd"[1]), POINTER(c ? "abcd" : "ab"),
           POINTER(&*"abcd"), POINTER(&L"ab"[1]));
    printf("%d %d %d %d\n", (int)sizeof("abcd"[1]), (int)sizeof(*"abcd"), (int)sizeof(*&"abcd"[1]),
           (int)sizeof(char[sizeof(("abc"))]));
    printf("%d %d %d\n", (int)sizeof(_Generic(c, int: "abcdef")), (int)sizeof((_Generic(c, int: ("abcdef")))),
           (int)sizeof(_Generic(c, long long: "a", default: L"abc")) == (int)(4 * sizeof(wchar_t)));

    __typeof__("abcd") own = {'p', 'q', 'r', 0};
    __typeof__(("ab" "cd")) grouped = {'s', 't', 'u', 0};
    __typeof__(&"ab"[1]) moved = "a wider text";
    __typeof__(c ? "ab" : "cde") chosen = "another";
    __typeof__(_Generic(c, int: "abcdefg")) selected = {'s', 'e', 'l', 0};
    __typeof__(((void)0, "ab")) after = "comma";
    __typeof__("ab"[0]) one = 'k';
    printf("%d %d %d %d %d\n", (int)sizeof own, (int)sizeof grouped, (int)sizeof selected, (int)sizeof kept,
           (int)(sizeof wide / sizeof wide[0]));
    printf("%s %d %d %d\n", file_text, (int)file_wide[1], (int)sizeof file_text, UNITS(file_wide));
    printf("%d %d %d %d\n", POINTER(moved), POINTER(chosen), POINTER(after), (int)sizeof one);
    own[3] = '!';
    printf("%.4s %s %s %s %s %s %c %s %d\n", own, grouped, moved, chosen, after, selected, one, kept, (int)wide[1]);
    /* the value of a literal has not changed */
    const char *p = c ? ("first") : "second";
    printf("%s %c %c %d\n", p, "abc"[1], *&"abc"[2], (int)(L"abc"[2] == L'c'));
    return 0;
}
