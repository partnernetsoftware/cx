/* An association is one assignment expression, in a constant expression too. */
enum { TWO = _Generic(1, int: 2 3, default: 1) };
int main(void) { return TWO; }
