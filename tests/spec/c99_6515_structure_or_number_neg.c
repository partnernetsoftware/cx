// covers: C99-6.5.15
/* Both arms are structures of one type or neither is (C99 6.5.15p3). */
struct r { int a; } r;
int main(void) { int n = 1; (void)(n ? r : 1); return 0; }
