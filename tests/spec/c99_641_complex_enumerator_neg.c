// covers: C99-6.4.1
/* C99 6.4.1p1: _Complex is a keyword, and a keyword is not an identifier. */
struct s { enum { _Complex } m; };
int main(void) { return 0; }
