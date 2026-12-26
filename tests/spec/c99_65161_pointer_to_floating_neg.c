// covers: C99-6.5.16.1
/* C99 6.5.16.1p1: a pointer is no floating value. */
int main(void) { int i = 0; double d = 0; d = &i; return d == 0; }
