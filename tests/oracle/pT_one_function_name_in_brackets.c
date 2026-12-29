/* C99 6.7.5p6: the only library function that the program declares has its name in brackets. */
int printf(const char *, ...);
double (expm1)(double);
int main(void) { printf("%.17g\n", expm1(0.5)); return 0; }
