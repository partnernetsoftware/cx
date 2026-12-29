/* A variable with an empty value is there: getenv gives "", not a null pointer.  The C library of Windows removes a
 * variable that is set to "", so setenv has to do more there.  Only unsetenv removes one. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int bad;
static void step(const char *what, int result, const char *want) {
    const char *v = getenv("CX_EMPTY_T");
    int good = !result && (want ? v && !strcmp(v, want) : !v);
    printf("%s %d %s%s%s %s\n", what, result, v ? "[" : "", v ? v : "none", v ? "]" : "", good ? "ok" : "WRONG");
    if (!good) bad++;
}

int main(void) {
    char empty[1] = {0};
    step("start", 0, 0);
    step("new", setenv("CX_EMPTY_T", "", 1), "");
    step("keep the empty one", setenv("CX_EMPTY_T", "x", 0), "");
    step("empty again", setenv("CX_EMPTY_T", empty, 1), "");
    step("empty to text", setenv("CX_EMPTY_T", "text", 1), "text");
    step("keep the text", setenv("CX_EMPTY_T", "", 0), "text");
    step("text to empty", setenv("CX_EMPTY_T", "", 1), "");
    step("remove", unsetenv("CX_EMPTY_T"), 0);
    step("new without overwrite", setenv("CX_EMPTY_T", "", 0), "");
    step("one space", setenv("CX_EMPTY_T", " ", 1), " ");
    step("space to empty", setenv("CX_EMPTY_T", "", 1), "");
    step("another variable", setenv("CX_EMPTY_T2", "y", 1), "");
    step("remove again", unsetenv("CX_EMPTY_T"), 0);
    step("remove what is not there", unsetenv("CX_EMPTY_T"), 0);
    const char *other = getenv("CX_EMPTY_T2");
    int no_name = setenv("", "", 1), sign = setenv("CX=EMPTY", "", 1);
    printf("%s %d %d\n", other ? other : "none", no_name, sign);
    return bad || !other || strcmp(other, "y") || no_name != -1 || sign != -1;
}
