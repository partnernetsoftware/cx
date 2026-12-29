// covers: C11-6.5.1.1
/* An association names a complete object type (C11 6.5.1.1p2). */
void f(void) {}
int main(void) { return _Generic(0, __typeof__(f()): 1, default: 3); }
