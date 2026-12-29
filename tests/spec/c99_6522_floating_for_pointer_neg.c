// covers: C99-6.5.2.2
/* An argument is converted as if by assignment (C99 6.5.2.2p7). */
int f(int *a) { return a != 0; }
int main(void) { return f(1.5); }
