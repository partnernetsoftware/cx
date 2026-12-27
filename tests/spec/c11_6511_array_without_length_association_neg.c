// covers: C11-6.5.1.1
/* An association names a complete object type (C11 6.5.1.1p2). */
int main(void) { return _Generic(0, int []: 1, default: 3); }
