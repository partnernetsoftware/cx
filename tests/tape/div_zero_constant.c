/* These operands must be evaluated by the compiler, unlike div_zero.c. */
#ifdef REMAINDER
static unsigned long long value = 55ULL % 0ULL;
#else
static int value = -55 / 0;
#endif
int main(void) { return value != 0; }
