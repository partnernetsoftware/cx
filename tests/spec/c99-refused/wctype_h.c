/* covers: C99-7.25 (expected refusal) */
#include <wctype.h>
int main(void) { return iswalpha(65); }
