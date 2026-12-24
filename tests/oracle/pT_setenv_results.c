/* setenv and unsetenv report success, keep or replace a value and refuse a bad name.  An empty value is not
   tested: the C library of Windows removes such a variable. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int bad;

static void show(const char *what, int result, const char *want) {
    const char *v = getenv("CX_SETENV_T");
    printf("%s %d %s\n", what, result, v ? v : "(null)");
    if (result || strcmp(v ? v : "(null)", want)) bad = 1;
}

int main(void) {
    show("start", 0, "(null)");
    show("new", setenv("CX_SETENV_T", "one", 0), "one");
    show("keep", setenv("CX_SETENV_T", "two", 0), "one");
    show("replace", setenv("CX_SETENV_T", "three = 3", 1), "three = 3");
    show("other", setenv("CX_SETENV_T2", "x", 1), "three = 3");
    show("remove", unsetenv("CX_SETENV_T"), "(null)");
    show("again", unsetenv("CX_SETENV_T"), "(null)");
    show("back", setenv("CX_SETENV_T", "four", 0), "four");
    const char *other = getenv("CX_SETENV_T2");
    int empty = setenv("", "x", 1), none = unsetenv("");
    printf("%s %d %d\n", other ? other : "(null)", empty, none);
    return bad || !other || strcmp(other, "x") || empty != -1 || none != -1;
}
