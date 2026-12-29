// covers: C99-6.5.2.2
/* An argument is converted as if by assignment (C99 6.5.2.2p7). */
struct r { int a; } r;
int f(int a) { return a; }
int main(void) { return f(r); }
