#include <stdio.h>
#if defined(__linux__) && defined(__aarch64__) && !defined(__x86_64__)
#define PICK 1
#elif defined(__linux__) && defined(__x86_64__)
#define PICK 2
#else
#define PICK 3
#endif
static const long pick = PICK;
int main(void) { printf("pick=%ld\n", pick); return 0; }
