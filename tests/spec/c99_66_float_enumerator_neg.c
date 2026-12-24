// covers: C99-6.6
/* An enumerator needs an integer constant expression; 1.0 is one only as the operand of a cast. */
enum { WHOLE = 1.0 };
int main(void) { return WHOLE; }
