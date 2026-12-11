/* covers: C99-7.13 (expected refusal) */
#include <setjmp.h>
int main(void) { jmp_buf jb; return setjmp(jb); }
