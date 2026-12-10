#include <stdio.h>
#include <stdlib.h>
int main(void) {
    const char *v;
    setenv("CXO_ENV_T", "off", 1);
    v = getenv("CXO_ENV_T"); printf("1=%s\n", v ? v : "(null)");
    setenv("CXO_ENV_T", "/tmp/x", 1);
    v = getenv("CXO_ENV_T"); printf("2=%s\n", v ? v : "(null)");
    setenv("CXO_ENV_T", "keep", 0);
    v = getenv("CXO_ENV_T"); printf("3=%s\n", v ? v : "(null)");
    unsetenv("CXO_ENV_T");
    v = getenv("CXO_ENV_T"); printf("4=%s\n", v ? v : "(null)");
    return 0;
}
