// covers: C99-6.8.6.4
/* C99 6.8.6.4p3, 6.5.16.1p1: a returned value converts as if by assignment, and no floating value converts to a pointer. */
int *address(double real) {
    return real;
}
int main(void) { return address(1.0) != 0; }
