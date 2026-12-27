/* A member has a complete type (C99 6.7.2.1p2); that of the operand is an array of unknown length. */
extern int rows[];
struct s { __typeof__(rows) m; int after; };
int main(void) { return 0; }
