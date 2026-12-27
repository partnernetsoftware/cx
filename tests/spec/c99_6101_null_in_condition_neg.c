// covers: C99-6.10.1
/* C99 6.10.1p1: the condition is an integer constant expression, and NULL holds a cast. */
#include <stddef.h>
#if NULL
#endif
int main(void) { return 0; }
