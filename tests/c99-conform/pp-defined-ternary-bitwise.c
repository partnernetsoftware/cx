// covers: C99-6.10.1
#include <stdio.h>
#define FLAGS 0x29
#if (defined FLAGS && !defined(UNSET)) ? ((FLAGS & 9) ^ 8) : 0
#define CHOSEN 71
#elif FLAGS == 0x29
#define CHOSEN 72
#else
#define CHOSEN 73
#endif
#if UNSET | (FLAGS & 2)
#define MODE 82
#elif ((FLAGS >> 3) | 2) == 7
#define MODE 81
#else
#define MODE 83
#endif
int main(void) { printf("%d %d\n", CHOSEN, MODE); return 0; }
