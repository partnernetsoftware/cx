// covers: C99-6.7.1
/* C99 6.7.1p2: at most one storage class specifier in a declaration. */
int static extern x;
int main(void) { return 0; }
