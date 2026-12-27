/* A type name has no storage class, with __typeof__ as with int. */
int main(void) { int a = 1; return (int)sizeof(static __typeof__(a)); }
