// covers: C11-6.7.5
/* An alignment is a power of two. */
_Alignas(12) int x;
int main(void) { return x; }
