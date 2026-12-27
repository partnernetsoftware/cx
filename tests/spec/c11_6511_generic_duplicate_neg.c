/* No two associations may name compatible types (C11 6.5.1.1p2). */
int main(void) { return _Generic(1, int: 2, int: 3); }
