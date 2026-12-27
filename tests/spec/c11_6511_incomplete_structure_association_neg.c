// covers: C11-6.5.1.1
/* An association names a complete object type (C11 6.5.1.1p2). */
struct s;
int main(void) { return _Generic(0, struct s: 1, default: 3); }
