/* Windows keeps an environment of its own beside the one of the C library, and a new process gets that one.  setenv with
 * an empty value leaves the variable in both, and unsetenv takes it out of both.  Run by tools/check-win-a64-run.cx. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned GetEnvironmentVariableA(const char *, char *, unsigned);
unsigned GetLastError(void);
void SetLastError(unsigned);

static int bad;
static void step(const char *what, int result, const char *want) {
    char text[64] = "?";
    const char *v = getenv("CX_EMPTY_T");
    SetLastError(0);
    unsigned n = GetEnvironmentVariableA("CX_EMPTY_T", text, sizeof text);
    int there = n || GetLastError() != 203; /* ERROR_ENVVAR_NOT_FOUND */
    int good = !result && there == !!want && !v == !want && (!want || (!strcmp(v, want) && n == strlen(want) && !strcmp(text, want)));
    if (!good) { bad++; printf("%s: result %d, C library [%s], Windows [%s]\n", what, result, v ? v : "none", there ? text : "none"); }
}

int main(void) {
    step("start", 0, 0);
    step("new", setenv("CX_EMPTY_T", "", 1), "");
    step("empty to text", setenv("CX_EMPTY_T", "text", 1), "text");
    step("text to empty", setenv("CX_EMPTY_T", "", 1), "");
    step("remove", unsetenv("CX_EMPTY_T"), 0);
    if (!bad) puts("empty values ok");
    return bad != 0;
}
