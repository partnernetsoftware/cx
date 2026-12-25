/* A file-scope pointer with external linkage, initialized with a library function: the call reaches the library.
   The exit status counts the wrong results.  tools/check-x64-host-abi-probes.cx and, on Windows,
   tools/win-fnptr-plain-gate.cx run it with the default back end for x86_64.  It is not in tests/oracle: --via-tape and
   the default back end for win/arm64 refuse such an initializer. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

size_t (*length)(const char *) = strlen;
void *(*make)(size_t) = malloc;
void (*drop)(void *) = free;

int main(void) {
    char *p = make(6);
    int wrong;
    strcpy(p, "hello");
    wrong = (length(p) != 5) + (strcmp(p, "hello") != 0);
    printf("%d %d\n", (int)length(p), wrong);
    drop(p);
    return wrong;
}
