// covers: C99-6.4.1
/* C99 6.4.1p1: _Imaginary is a keyword, and a keyword is not an identifier. */
struct s { enum { _Imaginary } m; };
int main(void) { return 0; }
