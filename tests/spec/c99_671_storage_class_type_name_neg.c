// covers: C99-6.7.1
/* C99 6.7.6: a type name has no storage class specifier. */
int main(void) { return sizeof(int static) == 0; }
