// covers: C99-6.5.6
/* A pointer takes an integer for + (C99 6.5.6p2). */
int main(void) { int a[3] = {0}, *p = a; return p + 1.5 != 0; }
