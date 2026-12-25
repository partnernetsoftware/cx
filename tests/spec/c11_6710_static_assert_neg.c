// covers: C11-6.7.10
/* A static assertion whose expression is zero ends the translation. */
_Static_assert(sizeof(int) == 8, "int is not eight bytes");
int main(void) { return 0; }
